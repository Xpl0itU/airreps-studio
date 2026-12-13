# ULTRA v1.6.0 hardware regression — forensic analysis (Task AP)

**Trigger:** upstream shipped ULTRA v1.6.0 in Studio v1.9.0 and reverted it
in v1.9.2 ("static/reconnect regression") after the maintainer's hardware
report: *"super buggy, won't connect properly, left bud keeps disconnecting
and playing that connection sound and static is back."*

**Verdict up front:** the regression is the **CID 0x0030 session-protocol
rewrite**. v1.6.0 replaced the hardware-proven v1.5.0 wire format —
dispatcher byte order, status PDU layout and numbering, Msg2 structure,
Msg1 requirements, Msg3 verification and the KDF3 link-key construction —
with a new, self-consistent but host-incompatible design. Against a real
Apple host the session can never complete, so no link key is ever derived
and every connection degrades into an authenticate-fail/retry cycle. The
link-key hook's priority flip (stock-first instead of module-first)
aggravates it. The two new D3 (case-sounds) hook sites — the other
headline change — are **exonerated**: placement, trampoline ABI and
compiled code verified clean on all three models, including the S605
"＋0xBE000" question (§5). Static is a downstream artefact of the
reconnect cycle; the audio path is byte-identical to v1.5.0 (§4.3).

Method: source diff of `scripts/magicpairing/` between upstream tags
v1.8.2 (v1.5.0 module) and v1.9.0 (v1.6.0 module); binary diff of the
decrypted v1.5.0 (preserved, `public/firmware/ultra-v150/`) and v1.6.0
(extracted from fork git history at the v1.9.0 commit; whole-file
SHA-256 S865 `ffb9b5fb…`, S705 `a276647f…`, S605 `0b0fe392…`, matching
catalogue §13) packages for all three models; disassembly of the hook
sites in stock context and of the compiled module code (ARM GNU
objdump, Thumb). Nothing was flashed or run on hardware.

---

## 1. What v1.6.0 changed — the delta inventory

Confirmed module-only release: DSP0 (seg0) and ROFS (seg3) are
byte-identical to v1.5.0 on all three models (direct segment compare);
NVDM (seg2) differs in exactly 2 bytes — the FC06 version digit
`5`→`6` and its checksum. Everything below is the CM4 module + hooks.

### 1.1 The CID 0x0030 session protocol was rewritten (the regression)

| Element | v1.5.0 (hardware-proven) | v1.6.0 |
|---|---|---|
| Dispatcher | `op = payload[0]`, `ver = payload[1]` | `ver = payload[0]`, `op = payload[1]` |
| Status PDU | `{0xFF, 0x01, code}` | `{0x01, 0xFF, code}` |
| Status codes | INTERNAL_ERROR 0x01, KEY_NOT_FOUND 0x02, INVALID_PARAMETERS 0x03 | INVALID_PARAMETERS 0x02, INTERNAL_ERROR 0x03, KEY_NOT_FOUND 0x04 |
| Msg1 | requires hint TLV + host rand1 TLV (0x0020) + ratchet TLV | hint only; ratchet optional; rand1 dropped |
| Msg2 | 69-byte TLV-structured message; PT = rand_acc ‖ rand_host ‖ BD_ADDR | 56-byte bare SIV blob; PT = BD_ADDR ‖ rand1 ‖ rand2 (both accessory-generated) |
| Msg3 | verifies PT against local rand, remote rand **and** acc_hint | verifies only the local-rand echo at PT+16 |
| Link key | KDF3 over the host/accessory random pair of the v1.5.0 construction | KDF3 over (local_rand2, host rand taken from PT+0) — a different construction |
| `mp_send_cid30` | `fw_bt_alloc_pkt(0, len + 9)`, payload at +9 | `fw_bt_alloc_pkt(0x04, len + 4)`, payload at +4 |
| Ping (0xF0) / Ratchet (0x04) | silently dropped | answered (this part matches our P2) |

Binary confirmation (S865 v1.6.0 cave): the compiled dispatcher at
0x0822F600 loads `payload[0]` and compares it to 1 (the version gate)
before dispatching on `payload[1]`; the Ratchet/Ping tail compares the
opcode byte against 0x04 / 0xF0. The shipped binary is the committed
v1.9.0 source (the case-sounds code and Ping handling are present and
match the source function-for-function where checked).

**Why this breaks real hosts.** A genuine host speaks the v1.5.0 format
(that is the format the fork's design doc established as interoperating
with iOS and macOS bluetoothd, and the format v1.5.0 ran in production).
Against it, v1.6.0 fails deterministically:

- Host Msg1 `01 01 …` is the *only* message that parses identically in
  both formats (opcode 1 == version 1), so the session *appears* to start.
- The accessory's Msg2 (56 bytes, starting `01 02`) is unparseable by a
  host expecting the 69-byte structured Msg2 (starting `02 01 02 …`).
- If a host somehow reached Msg3, its `03 01 …` is read by the v1.6.0
  dispatcher as version 0x03 → rejected with UNSUPPORTED_VERSION,
  answered in the new format (`01 FF 05`) the host doesn't recognise.
- Even in a hypothetical same-format exchange, the link key the
  accessory caches is derived by a different construction than the
  host's, so BR/EDR authentication would fail anyway.

Upstream's `verify_ultra_v160.py` exercises the module against its own
new framing, so the break is invisible to their verification — a
protocol tested only against itself always passes.

### 1.2 The link-key hook priority flip (aggravator)

v1.5.0 `mp_gap_get_link_key`: consult the module's derived-key cache
**first**; call the stock function only on a miss. v1.6.0: call
`fw_orig_get_link_key` **first**; substitute the module's key only if
the stock lookup leaves `key_type == 0xFF`. Any stock-store entry for
the host (a classic-pairing remnant, or the key the stack stored from
the pairing connection itself) now silently overrides the
MagicPairing-derived key, and the module can no longer rescue
authentication when the session layer is broken. The cache also grew
from 4 to 8 slots — harmless in itself.

### 1.3 BLE advertisement encryption rewrite (contributing candidate)

`mp_ble_adv_encrypt` changed construction completely. v1.5.0 builds the
plaintext from 3 bytes at `adv[0x10..0x12]` in a zero block and writes
the ciphertext at `adv + 0x0F`; v1.6.0 encrypts `adv[0..15]` in place
and writes it back at `adv + 0`. v1.6.0 also **removed** the periodic
RPA rotation from this hook (v1.5.0 rotated every 256 ticks via
`adv_ticks`). If the genuine MagicPairing BLE advertisement expects the
v1.5.0 field placement — the construction the fork's harness encodes
as proven — v1.6.0's advertisements are wrong in content and offset,
degrading iOS proximity recognition, the front door to the whole
iCloud Connect flow.

### 1.4 Provisioning accumulation + scoped DeleteKeys (our P1–P4, upstream's copy)

Accumulating SendKeys state (bits in `reserved[0]`), ratchet-TLV
adoption, scoped DeleteKeys, F3-style identity rotation on full forget.
Behaviourally close to our P1–P6 design (theirs lacks P6 diagnostics
and keeps the old — i.e. new — framing). On its own this is not the
regression: it operates on the AACP provisioning opcodes, not the
session layer. One shared-design hazard worth naming: a fresh accKey
TLV clears HAS_HINT, so `has_cloud_keys` drops until the hint lands —
bounded by host sequencing, present in our design too (§6).

### 1.5 Case sounds (D3) — new hooks, new AWS traffic

Post-registration 0x31/0x40 push (`mp_aacp_post_reg_hook`), the
0x0009-fallback write handler (`mp_aacp_ctrl_trampoline` →
`mp_aacp_handle_ctrl`) with NVKEY persist + **full-record AWS sync on
every tone save**, and the 0x3A second bearer in `mp_aacp_handle_ext`.
Audited in §5: structurally clean. The AWS sync is the one behaviour
with no v1.5.0 precedent, but see §4.1 for why it is not the loop
source.

### 1.6 Minor deltas (not symptom-relevant)

- `mp_atci_stub` return value 1 → 0 (factory AT redirect stubs only).
- AWS RX handler: exact-length requirement relaxed (`len < 101` now
  swallowed as handled instead of passed to stock); `mp_prov_migrate`
  added on RX. Record format unchanged (100 B, same magic/layout).
- `mp_aacp_send_0031_hook`: v1.5.0's opportunistic partner sync on
  every RequestKeys answer was **removed**.
- SIV: upstream adopted our F5 streaming S2V for plaintexts over the
  80-byte buffer (`T[80]`); all protocol plaintexts are ≤ 80 bytes
  (Msg2 PT 38 B, Msg3 PT 64 B), so the buffered path — byte-identical
  between generations — is the only one exercised. **SIV is not a
  factor in this regression.**

---

## 2. Symptom-by-symptom diagnosis

### 2.1 "Left bud keeps disconnecting and playing that connection sound"

The connection prompt plays when a bud (re)establishes its link; the
secondary bud's AWS link follows the primary's connection state. Ranked:

1. **The session/auth failure cycle (§1.1 + §1.2) — primary cause.**
   No CID 0x0030 session can complete → no derived link key → the
   host's connection attempts fail authentication or are torn down
   when iCloud Connect misbehaves → the host retries → ACL up
   (prompt) → failure → drop, indefinitely. The secondary (commonly
   the left bud) tears down and re-establishes its AWS relay in
   sympathy, so the audible cycling presents on the bud that does not
   host the ACL. The state-dependence of §1.2 (which store answers,
   whether the buds rebooted, whether a stock key exists) explains
   why the presentation is *flaky* ("super buggy") rather than a
   clean total failure.
2. **Case-sounds AWS partner sync — exonerated as a loop source.**
   It fires only on tone writes/saves; the RX handler persists with
   `sync_partner = 0` (no echo — code-verified in both generations);
   v1.5.0 already synced the same record on the same provisioning
   events, and v1.6.0 actually *removed* one sync (the 0031-send
   opportunistic sync). No version-skew loop exists either: the
   record is byte-compatible across generations, so a mixed pair
   syncs fine. Residual: it is new traffic on the partner link with
   no field history — worth leaving out of our build (§6), but it
   does not explain a *disconnect loop*.
3. **RPA rotation timing — exonerated.** v1.6.0 rotates on the same
   events as v1.5.0 (dirty SendKeys, full DeleteKeys, init, AWS
   IRK change) and removed the periodic rotation. Rotation frequency
   went *down*.

### 2.2 "Won't connect properly"

1. **Fresh pairing is impossible (§1.1).** The first CID 0x0030
   session after flashing can never complete, so no link key is ever
   derived. This alone predicts the symptom for a fresh pair.
2. **Upgrade-over-v1.5.0 pairing is flaky (§1.2).** Host and stock
   store both hold the v1.5.0-derived key, so base authentication
   *can* succeed — but the host still runs CID 0x0030 for iCloud
   sync on connection, gets garbage back (§1.1), and the module can
   no longer override a stock answer. Intermittent, state-dependent
   failure — matching the report's tone.
3. **BLE advertisement rewrite (§1.3) — contributing.** A malformed
   MagicPairing BLE advertisement degrades the proximity/discovery
   phase before BR/EDR even starts. Mechanism proven as a delta;
   host impact inferred (settling observation in §7).

### 2.3 "Static is back"

**Downstream symptom, not an audio defect.** DSP0 and ROFS are
byte-identical to v1.5.0 on all three models (verified directly);
NVDM changed only in the version tag. No audio-path code, coefficient
or asset changed. AWS audio re-sync on every reconnect cycle produces
exactly this artefact, and stable v1.5.0 connections had eliminated
it — hence "back". The only new code on a real-time-adjacent path,
the AACP control hook, is bounded (a log call for unhandled IDs; at
most one NVKEY write + one AACP send + one AWS sync for 0x31/0x40,
on settings writes only) and cannot tear audio by itself.

---

## 3. The two D3 hook sites — placement & ABI audit (all models)

Verified from the shipped packages against the stock (v1.5.0-image)
bytes:

| Site | S865 | S705 | S605 |
|---|---|---|---|
| Post-reg BL (stock → v1.6.0) | 0x0825AA46: BL→0x0825C210 ⇒ BL→0x0822F964 (cave) | 0x082574FA: ⇒ BL→0x0822F944 | 0x08259564: ⇒ BL→0x0823025C |
| Ctrl B (stock `31490097` → v1.6.0) | 0x0825AB06 ⇒ B→0x082305C4 | 0x082575B2 ⇒ B→0x082305A4 | 0x0825961A ⇒ B→0x08230EBC |
| Stock FMT literal at computed PC-relative address | 0x060B71ED ✓ | 0x060B6D75 ✓ | 0x060B8DC3 ✓ |

- **Post-reg hook** is a plain AAPCS C function called by BL; it calls
  the stock routine first (the compiled hook at 0x0822F964 loads the
  literal 0x0825C211 = `ADDR_AACP_POST_REG` for S865) and then pushes
  the two control packets. Argument (slot in r0 = stock's r4) matches.
- **Ctrl trampoline** (compiled at 0x082305C4 on S865) matches its
  source exactly. The displaced stock instructions
  (`ldr r1, [pc, #196]; str r7, [sp, #0]`) are faithfully emulated:
  the substituted FMT pointer equals the literal word stored at the
  stock site's computed target on all three models (table above);
  the fallback re-stores r7 and resumes at site+4. The handled path
  jumps to the genuine free-exit tail (S865 0x0825A90D — the same
  `mov r0, r5; bl free; b common-exit` tail other completed paths
  use), skipping only the "unknown control" log call, which is all
  the stock path through the site does. Live registers at the site
  (r4 slot, r5 pkt, r6 len−7, r7 control ID, r9 value pointer) are
  all callee-saved and preserved across the AAPCS-conforming C
  handler; no flag is live across the site (the last flag consumer
  is the `beq` immediately before it). Stack discipline is balanced
  (`push {r3, lr}` / pop).
- **S605 verdict: the hooks landed at the intended addresses. There
  is no 0xBE000 misplacement in the shipped packages.** Both D3 words
  sit at flash VMAs 0x08259564 / 0x0825961A with correct in-cave
  targets (cave base 0x0822FBF8). The "+0xBE000" is a numbering
  artefact: 0xBE000 is the S605 CM4 segment's offset *within the
  unpacked raw image* (its DSP0 segment is 0xBE000 long), and
  addresses produced by subtracting it from VMAs (the catalogue's
  "flash 0x0819B564") are raw-image space, not flash space. The
  builder's constants are true VMAs — consistent with the fork's
  `verify_605_targets.py` (CM4_FLASH = 0x081CA000), which passes
  against the stock image. Catalogue §13.2's phrasing should be
  corrected so nobody chases this ghost again; the packages are
  right.

Residual D3 note: the post-reg push fires on every 0x000F
registration, so a host that re-registers gets duplicate state pushes
— harmless, and genuine accessories behave the same way. The write
handler saves/syncs only on actual change for 0x31; a host write-back
of the pushed values is a no-op. No loop mechanism exists in the D3
surface.

---

## 4. Our exposure — `decomp/src/magicpairing/` and the .CUSTOM.v2 build

Our module (fork tree after the v1.9.x union, and AK's work-copy
build — identical in every respect below) is v1.5.0-lineage:

| v1.6.0 defect | Our state | Exposed? |
|---|---|---|
| CID30 framing/status/Msg2/Msg3 rewrite (§1.1) | Op-first dispatcher, `{0xFF, 0x01, code}` status, original code numbering, 69-byte Msg2, v1.5.0 Msg1/Msg3 semantics. Our P2 additions (Ping/Ratchet answers) were added *without* touching the base framing. | **No** |
| Link-key priority flip (§1.2) | Cache-first; stock called only on a miss. Cache is 4 slots. | **No** |
| BLE ADV rewrite (§1.3) | v1.5.0 construction + periodic RPA rotation retained (`adv_ticks`, 256 ticks). | **No** |
| D3 hook sites (§3) | Fork tree carries upstream's `mp_aacp_post_reg_hook` / `mp_aacp_handle_ctrl` as source (v1.9.x union), but `build_segment.py` places neither site — `targets.json` has zero entries for them (verified) — so no source-built package contains the hooks. AK's v2 case-sounds uses the SendKeys send-path push instead, with **no partner sync**. | **No** (and the audited code is clean if the sites are ever placed) |
| Provisioning accumulation (§1.4) | Ours is the original P1–P6 design, inside the proven framing, harness-exercised (split/reordered/duplicated/cross-connection vectors). The HAS_HINT-clearing window exists by design and is bounded by host sequencing. | **By design; no change** |
| ATCI stub return | Separate path (our native decision restores stock handlers as its own gated step). | **No** |

### Recommended changes before the .CUSTOM.v2 integration proceeds

1. **Do not adopt any part of the v1.6.0 session-layer rewrite** —
   framing, status layout/numbering, Msg2/Msg3 construction, KDF3
   inputs, `send_cid30` headroom. Our tree does not contain it; keep
   it that way. (Upstream's own v1.9.2 revert lands on the same
   conclusion.)
2. **Keep the link-key hook cache-first.** If the 8-slot cache is
   ever wanted, take the size only, never the stock-first priority.
3. **Keep a genuine-format session test as a v2 gate:** the Unicorn
   harness's core flow already speaks the v1.5.0/genuine format end
   to end (Msg1→Msg2→Msg3→link-key) — treat its pass as a release
   gate for any module change, so a future framing drift fails in
   the harness instead of on hardware.
4. **Case sounds for v2:** ship AK's send-path push (no new hook
   sites, no partner sync). If the post-reg placement is adopted
   later, this audit clears its ABI; the partner sync of tone state
   should stay out until a hardware observation argues for it — it
   is the one v1.6.0 behaviour with no v1.5.0 precedent and no need.
5. **Correct catalogue §13.2's S605 address phrasing**
   (raw-image space vs flash space) as a drive-by doc fix.

---

## 5. What would settle the remaining candidates

- **`send_cid30` headroom (9 → 4) and alloc type (0 → 0x04).** If
  the stock send path writes a 9-byte header into the reserved
  headroom, v1.6.0 corrupts 5 heap bytes on *every* CID 0x0030 send —
  an independent BT-stack destabiliser. Not needed to explain the
  symptoms (the framing break suffices), but the one mechanism that
  could cause damage beyond protocol failure. Settle by
  disassembling the true `fw_l2cap_send_fixed` body (the targets.h
  address is a logging wrapper) or by running the v1.6.0 module in
  the Unicorn harness with a headroom-checking send stub.
- **Fresh-pair vs upgrade, and which model.** If the maintainer's
  repro was a fresh pairing, §1.1 alone predicts total failure; if
  it was an upgrade over a v1.5.0 pairing, the flaky presentation
  implicates §1.2 more strongly. Knowing the model and the pairing
  history — or a UART capture of the primary bud during a failed
  connect — discriminates.
- **BLE ADV host impact (§1.3).** A BLE capture comparing v1.5.0 and
  v1.6.0 advertisements against the genuine MagicPairing format
  settles whether iOS proximity recognition actually degrades.

*Analysis only — nothing flashed, nothing run on hardware, per the
hard safety rule.*

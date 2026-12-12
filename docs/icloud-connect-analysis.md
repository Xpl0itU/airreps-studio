# iCloud Connect (MagicPairing) — upstream v1.5.0 analysis

Analysis of the Apple iCloud Connect feature that upstream shipped in
AirReps Studio v1.5.0 ("Apple iCloud Connect (MagicPairing CID 0x0030) for
Pro 3 V7 TB & Pro 2 V5.3 TB ULTRA"), merged into this fork, and of the two
bundled ULTRA v1.5.0 FOTA packages. All verification below was done against
the real decrypted v1.5.0 plaintext (analysis/emulator only — nothing was
flashed or run against real hardware).

Sources: `scripts/magicpairing/{magicpairing.c, siv_crypto.c, trampoline.S,
airoha_targets.h, airoha_865.ld, airoha_705.ld}`, the builder/verify scripts,
`src/lib/models.ts`, and the unpacked v1.5.0 images (kept outside the repo).

---

## 1. What upstream shipped

- Native patch source: ~500 lines of C (`magicpairing.c`), ~220 lines of
  crypto (`siv_crypto.c`), two Thumb-2 trampolines (`trampoline.S`), one
  header with per-model stock-firmware addresses (`airoha_targets.h`), and
  two linker scripts (`airoha_865.ld` / `airoha_705.ld`).
- New bundled ULTRA packages for S865 (`V310.1.865.10.ULTRA.v1.5.0`) and
  S705 (`V310.1.705.59.ULTRA.v1.5.0`).
- `src/lib/models.ts`: version strings, feature list and release notes for
  the two ULTRA entries. **Studio has no runtime interaction with the
  feature** — no RACE command, no NVKEY-lab integration, no UI flow or
  warning mentions NVKEY `0xFC20` (grep of `src/` confirms the only hits are
  the models.ts marketing text). iCloud Connect is purely a property of the
  patched firmware; the user's only steps are "flash the ULTRA build, pair
  with the iPhone once".

**Reproducibility gap (finding F1):** the v1.5.0 commit did *not* change
`scripts/build_ultra_launch.py` or `scripts/build_pro2_705_ultra.py`, and no
Makefile/script in the repo compiles the MagicPairing sources or applies
the patch. The shipped packages therefore cannot be rebuilt from the
published source — the compile/link/patch step that produced them is not in
the repo. The verify scripts were likewise not extended to check the
MagicPairing region or hooks (their CM4 diff-range lists predate v1.5.0).

## 2. Mechanism, end to end

MagicPairing is Apple's BR/EDR protocol for distributing a bud's identity
keys through iCloud: pair once with one Apple host, and every other host on
the same Apple account derives the same BR/EDR link key and connects
without re-pairing. It runs on the **L2CAP fixed channel CID 0x0030** and
uses **RFC 5297 AES-SIV** with a ratcheting accessory key.

The patch implements the accessory side in four cooperating pieces:

### 2.1 Persistent state — NVKEY 0xFC20

One 100-byte packed record (`mp_nv_record_t`, magic `'AMP1'` = 0x31504D41):

| Offset | Field | Notes |
|---|---|---|
| 0 | magic u32 | `'AMP1'` |
| 4 | has_cloud_keys u8 | set once a host provisions acc_key+acc_hint |
| 5 | has_fc_cloud u8 | set when the "fc cloud" IRK arrives |
| 8 | acc_ratchet u32 | ratchet counter, starts at 1 |
| 12 | acc_irk[16] | BLE identity resolving key (MagicAccIRK) |
| 28 | acc_enc_key[16] | BLE advertisement encryption key (MagicAccEncKey) |
| 44 | acc_key[16] | ratcheting MagicPairing accessory key |
| 60 | acc_hint[16] | host-recognition hint for acc_key |
| 76 | fc_cloud_irk_wire[16] | second IRK as received on the wire |
| 92 | master_cloud_addr[6] | BD_ADDR of the provisioning host |

At first boot (`mp_init_hook`), if the record is missing/invalid or the IRK
or EncKey is all-zero, the firmware generates a **fresh per-unit random IRK
and EncKey** with the stock firmware's RNG (`ADDR_GEN_RANDOM`) and persists
the record. acc_key/acc_hint are *not* generated locally — they are
provisioned by the first Apple host (§2.2), which is the correct division of
roles for this protocol.

Runtime state lives in a heap allocation whose first field *is* the L2CAP
fixed-channel node registered for CID 0x0030 — `mp_get_state()` finds it by
walking the stock L2CAP EDR user list, so the patch needs no extra static
storage of its own.

### 2.2 Key provisioning — AACP opcodes 0x0030 / 0x0031 / 0x0032

Hooked into the stock AACP ("Newton") unknown-opcode path:

- **0x0030 RequestKeys** → replies with a 0x0031 packet carrying the TLVs
  the host asked for (mask; default 0x0005): type 0x0001 = acc_irk,
  0x0004 = acc_enc_key, 0x0100 = acc_ratchet. This is the same
  proximity-keys exchange LibrePods documents for genuine buds
  (see `librepods-aacp-reference.md` §7) — except that genuine buds are the
  *source* of these keys, and here the values are the per-unit random ones
  from §2.1.
- **0x0031 SendKeys** (host → buds) → stores type 0x0008 = acc_key (and
  resets ratchet to 1), 0x0010 = acc_hint, 0x1000 = fc cloud IRK,
  0x2000 = master cloud address; sets has_cloud_keys once key+hint have
  both arrived; persists and syncs to the partner bud; rotates the BLE RPA.
- **0x0032 DeleteKeys** → clears has_cloud_keys/has_fc_cloud, zeroes
  acc_key/acc_hint, resets ratchet, clears the RAM link-key cache, persists
  and syncs. (But see finding F3: IRK/EncKey are *not* rotated or cleared.)
- A send-side hook (`mp_aacp_send_0031_hook`) replaces the stock firmware's
  own 0x0031 response with the real per-device keys — this is the hook that
  retires the stock canned response (§4.3).

### 2.3 MagicPairing session — CID 0x0030, Msg1 → Msg4

- **Msg1** (host → buds, op 0x01): TLVs 0x0010 = hint, 0x0020 = host rand1,
  0x0100 = host ratchet count. The buds look the hint up against acc_hint
  (mismatch → status 0x02 KEY_NOT_FOUND), ratchet their copy of acc_key
  forward to the host's count (refusing jumps > 64), derive the 32-byte SIV
  key (KDF2), generate their own rand, and keep a single pending session.
- **Msg2** (buds → host, op 0x02): AES-SIV(acc_rand ‖ host_rand1 ‖ own
  BD_ADDR byte-reversed) under the derived SIV key, plus the ratchet count.
- **Msg3** (host → buds, op 0x03): 80-byte SIV blob; the buds decrypt and
  verify it echoes host rand1, their rand, and acc_hint, with the host's
  rand2 in the unchecked middle field. On success the ratchet/key advance
  is committed to NVKEY (and synced), and the BR/EDR **link key is derived
  (KDF3)** from rand2 and the buds' rand and cached against the host's
  BD_ADDR.
- **Msg4** is the status PDU (op 0xFF, here carrying SUCCESS 0x00).

Afterwards, a hook on the stock `bt_gap_get_link_key` path
(`mp_gap_get_link_key`) answers link-key lookups from the RAM cache (key
type 0x05, authenticated combination key) before falling through to the
stock handler — so the host's subsequent BR/EDR encryption setup uses the
MagicPairing-derived key. This is what makes a second Apple host (which
received the keys via iCloud, never paired) able to connect encrypted.

### 2.4 Dual-bud sync — AWS-MCE event 0x5A

Every NV-record change is pushed to the partner bud over Airoha's AWS-MCE
link with custom event ID 0x5A (whole 100-byte record, 101-byte frame). The
receiver adopts the record verbatim (persisting locally, without echoing)
and re-rotates its RPA if the IRK changed. Both buds therefore hold
identical iCloud identity material, which is what keeps role handover
(RHO) from breaking iCloud recognition. There is no per-bud key separation
by design — the pair presents one identity, like genuine AirPods.

### 2.5 BLE identity — RPA rotation + advertisement encryption

- `mp_derive_ble_rpa` implements the Bluetooth `ah()` function over the
  acc_irk (with the byte-order juggling the source documents against
  macOS's LE_AH) and sets the result as the BLE random address; rotation
  happens at init, on key changes, and every 256 advertisement ticks
  (counted in the advertisement-encryption hook).
- `mp_ble_adv_encrypt` replaces the stock BLE advertisement encryption
  function: it AES-128-ECB-encrypts the 3 random bytes from the
  advertisement payload with acc_enc_key and writes the 16-byte result back
  into the payload buffer — the encrypted tail Apple hosts use to recognise
  the buds. If the module state does not exist yet, it falls back to the
  **stock** key at `STOCK_ENC_KEY_FLASH_ADDR` (see finding F7).

### 2.6 Discovery — L2CAP InfoRsp bit 48

A call-site hook ORs 0x00010000 into the high word written for the L2CAP
information response, advertising fixed-channel CID 0x0030 support
(bit 48 of the fixed-channels mask), matching what Apple hosts probe for.

## 3. Patch anatomy

- The compiled module is linked at **0x0822F300 (S865) / 0x0822F2E0 (S705)**,
  length **0x1F80 (8,064 bytes)**, into a region that stock used for the
  `AT+EAUDIO` / `AT+ENVDM` AT-command handlers — those two AT commands are
  collateral: `mp_atci_stub` (returns success, does nothing) replaces their
  behaviour.
- Hooks into stock code (verified in the binaries, §4.2): two whole-function
  branch replacements (AACP unknown-opcode trampoline, AWS RX trampoline —
  both displaced-instruction trampolines from `trampoline.S`), one
  whole-function replacement (BLE advertisement encryption), one
  function-pointer literal patched in a literal pool (`bt_gap_get_link_key`
  path now points at `mp_gap_get_link_key`), and three BL call-site hooks
  (init, 0x0031 send, InfoRsp — by elimination against the source's hook
  list), plus two 2-byte data patches not fully characterised (F8).
- All stock-function addresses are hard-coded per model in
  `airoha_targets.h` (AES driver, RNG, NVKEY read/write, malloc, L2CAP
  send, Newton AACP send/init, AWS send, BLE set-random-address, …). The
  patch is therefore exact-build-only: it fits 865.10 and 705.59 and
  nothing else.

## 4. Verification against the real v1.5.0 plaintext

### 4.1 Segment diffs (new ULTRA v1.5.0 vs old ULTRA v1.4.x, CM4 segment)

| | S865 | S705 |
|---|---|---|
| CM4 bytes changed | 7,967 | 7,975 |
| Changed ranges (merged) | 10 | 10 |
| MagicPairing region | 0x0822F300–0x08231280 (0x1F80) | 0x0822F2E0–0x08231260 (0x1F80) |
| DSP0 segment (seg0) | **bit-identical** to old ULTRA | **bit-identical** |
| NVDM (seg2) / ROFS (seg3) | differ — version tag + v1.4.2 chime/name changes, not MagicPairing | same |

The changed CM4 ranges are exactly: the 0x1F80 module region, seven 3–4-byte
hook patches, and two 2-byte data patches. Nothing else in the 1.6 MB CM4
image moved. The module region in the binaries matches the linker scripts'
ORIGIN/LENGTH to the byte, and both KDF2 constant strings
(`bt_aessivencrypt`, `bt_aessivauthent`) are present inside it.

### 4.2 Hook sites (disassembly of the patched words)

S865 (S705 is the same pattern at its own addresses):

| Site | Patched instruction | Target | Source construct |
|---|---|---|---|
| 0x0825AA72 | `b.w 0x08230078` | AACP trampoline | unknown-opcode hook; resume 0x0825AA76 = `ADDR_AACP_UNK_RESUME` ✓ |
| 0x0825BAE0 | `b.w 0x08230098` | AWS RX trampoline | displaced bytes were `push {r4,r5,r6,lr}; mov r5,r1` — exactly what `trampoline.S` re-executes ✓; resume 0x0825BAE4 ✓ |
| 0x0825F67C | `b.w 0x08230004` | module | whole-function replacement (BLE adv encryption) |
| 0x0821E724 | literal 0x0821E66D → 0x0822FFAD | `mp_gap_get_link_key` | function-pointer patch; original pointed at `ADDR_ORIG_GET_LINK_KEY\|1` ✓ |
| 0x0825AE30 | `bl 0x0822FE14` | module | call-site hook |
| 0x0825AFC8 | `bl 0x0822FEC8` | module | call-site hook |
| 0x0827B5F0 | `bl 0x0822FFA0` | module | call-site hook |

All branch targets land inside the module region, and the two trampoline
resume addresses agree with `airoha_targets.h`/`trampoline.S` exactly.

### 4.3 The stock fixed-key question

Earlier analysis (AACP reference, Task F) found that stock TB rodata
contains a recorded AACP session fragment that parses as a 0x0031
proximity-keys response with a **fixed 16-byte key**, and a separate stock
BLE advertisement encryption key (`STOCK_ENC_KEY_FLASH_ADDR`).

In v1.5.0 **both byte strings are still present, unchanged** — the patch
does not scrub rodata. What changes is behaviour:

- AACP 0x0031 requests are now answered from NVKEY 0xFC20's per-unit random
  IRK/EncKey via the send-side hook (§2.2), superseding the canned response.
- BLE advertisement encryption uses acc_enc_key once the module is
  initialised, but **falls back to the shared stock key** whenever module
  state is unavailable (F7).

So the clonable-identity problem is fixed on the paths the patch controls,
and remains on the fallback path and in the (now unreachable through the
hooked send path) canned blob.

### 4.4 NVDM image

The v1.5.0 NVDM segment contains no `'AMP1'` record — NVKEY 0xFC20 is
created at first boot by `mp_init_hook`, as the source says.

## 5. Crypto review

Implemented in `siv_crypto.c`, all AES via the stock hardware AES driver
(single-block ECB; note the documented quirk that the driver needs a
32-byte output buffer).

- **AES-SIV**: S2V with **zero AD components**, then CTR with the RFC 5297
  masking (clear bit 63 and bit 31 of the synthetic IV). This matches the
  source's claim of having been verified against macOS bluetoothd's
  `ccsiv_one_shot(adata=NULL)`. CMAC is a textbook RFC 4493 implementation
  (K1/K2 via GF(2^128) doubling with the 0x87 polynomial — correct).
- **KDF1 (ratchet)**: acc_key := AES-128-ECB(acc_key, 0¹²⁸), iterated.
- **KDF2 (SIV key)**: AES(acc_key, `"bt_aessivauthent"`) ‖
  AES(acc_key, `"bt_aessivencrypt"`) — both constant strings confirmed
  present in the shipped binaries (§4.1).
- **KDF3 (link key)**: AES(rand2, acc_rand) ⊕ AES(acc_rand, 0¹²⁸).
- **RPA**: Bluetooth `ah(IRK, prand)` with the documented byte reversals.
- `mp_memcmp` is constant-time (accumulating XOR) — good; SIV verification
  failure zeroes the plaintext buffer — good.

Independent check added by this fork: `emulator/magicpairing.ts` is a
host-side reference model of the same constructions (general RFC 5297 SIV
with AD, the zero-AD configuration the patch uses, CMAC, KDF1/2/3, RPA,
and the NVKEY 0xFC20 record codec), tested against the **RFC 5297
Appendix A.1/A.2 vectors** and RFC 4493 CMAC vectors in
`emulator/magicpairing.test.ts`. The upstream C has no tests of its own;
the model gives the fork a regression oracle for any future port or fix.

## 6. Findings and risks

- **F1 — Build is not reproducible from the repo** (§1). No script compiles
  `scripts/magicpairing/` or applies the hooks; the verify scripts don't
  cover the patch. Any future fix (including F3) currently has no
  from-source path. *Highest-value follow-up.*
- **F2 — Ratchet desync window.** The accessory only ratchets *forward* to
  the host's count and refuses jumps > 64 (`MP_MAX_RATCHET_JUMP`). A host
  whose iCloud-restored state is *behind* the buds' stored ratchet (or
  > 64 sessions ahead) gets KEY_NOT_FOUND / verification failure with no
  recovery path short of DeleteKeys + re-provisioning. Genuine-bud
  behaviour here is not publicly documented; flagged as an interop risk,
  not a proven bug.
- **F3 — DeleteKeys leaves identity keys in place.** AACP 0x0032 clears
  acc_key/acc_hint but keeps acc_irk, acc_enc_key, the fc-cloud IRK and the
  master address, and RPA rotation continues on the old IRK. A user
  "forgetting" the buds from iCloud would reasonably expect the BLE
  identity to rotate too. Behavioural mismatch risk; one-line-ish fix in
  `mp_aacp_handle_ext` (regenerate IRK/EncKey on delete) — not applied
  here because of F1 (no way to rebuild/verify a patched binary yet).
- **F4 — Single session slot.** One `mp_session_t`: a second host starting
  Msg1 mid-handshake overwrites the first session. On a product sold with
  multipoint, two Apple hosts racing at connect time will intermittently
  fail one handshake (retry recovers). Availability wart, not a security
  issue.
- **F5 — Latent S2V edge.** `s2v_no_ad`'s staging buffer is 80 bytes; for a
  plaintext > 80 bytes neither branch executes and the SIV output would be
  uninitialised. Unreachable today (callers pass 38/64 bytes) but one
  caller change away from a real bug. Worth a guard clause upstream.
- **F6 — AWS sync confidentiality/integrity rests entirely on the AWS
  link.** The full key record crosses to the partner in the clear at the
  AWS layer (event 0x5A, magic-checked only). That matches the trust model
  of the buds' own inter-ear link, but the record is the *complete* iCloud
  identity — any future AWS-layer weakness becomes an identity-theft
  weakness. Noted, not actionable within this patch's design.
- **F7 — Pre-init fallback to the shared stock EncKey.** Until
  `mp_init_hook` has run (and whenever state lookup fails), BLE
  advertisements are encrypted with the stock key that ships in every unit
  — the clonable-identity issue from the stock analysis persists in that
  window.
- **F8 — Two uncharacterised 2-byte patches** (S865: flash 0x083118D0 and
  0x08311950; S705: 0x08309A54 / 0x08309AD4) ride along with the hook set.
  They are data (not branches); likely ATCI/registration-table adjustments
  for the stubbed AT commands, but this is inference, not verified.
- **F9 — Factory-reset persistence unknown.** Whether the stock
  factory-reset path wipes a *custom* NVKEY id (0xFC20) is not determinable
  from the images. If it survives reset, the iCloud identity survives
  resale. Open question for the emulator/NVDM work.
- **F10 — RAM-only link-key cache is by design, with an eviction wart.**
  Derived link keys are never persisted (correct for MagicPairing — they
  are re-derived per session), but the 4-slot round-robin cache can evict
  a key for a still-connected host under multipoint churn; the stock
  fallback then fails that host's lookup. Minor.
- **Positive notes.** Per-unit random identity keys (the headline fix vs
  stock); constant-time compares; ratchet commits only after SIV
  verification succeeds; partner sync does not echo (no sync loop);
  DSP0/ANC bit-identical, so the feature costs nothing acoustically.

## 7. Comparison with the other identity implementations

- **Huilian persona layer** (`huilian-icloud-reference.md`): Huilian's
  `air_adv_key` is the same architectural idea — persistent per-unit key
  material in a config store anchoring cross-device recognition — but the
  analysed Huilian image shows *advertisement cloning only*: no evidence
  of a MagicPairing session protocol, SIV, ratcheting, or link-key
  derivation. TB v1.5.0 implements the actual key-exchange protocol, which
  is a generation beyond the persona approach: Apple hosts don't just
  *recognise* these buds, they complete the real encrypted handshake and
  derive working link keys. Conversely, Huilian's persona-split *volume*
  policy remains a TB gap that MagicPairing does not address.
- **Genuine Apple MagicPairing** (per LibrePods/public RE): same CID,
  same SIV+ratchet design, same AACP proximity-key opcodes. Apple's
  accessory additionally holds Find My network keys and rotates identities
  under iCloud account control; the TB patch's 0x1000 "fc cloud" IRK slot
  suggests upstream is part-way toward that surface, but no Find My
  network behaviour is implemented or claimed.
- **Stock TB**: canned session fragment with fixed key material (§4.3) —
  v1.5.0 supersedes it at runtime on the hooked paths.

## 8. What this fork added on top (this change)

- This analysis (`docs/icloud-connect-analysis.md`).
- `emulator/magicpairing.ts` — host-side reference model of the patch's
  crypto and NVKEY 0xFC20 record (see §5), with RFC-vector tests
  (`emulator/magicpairing.test.ts`). This is also the level at which the
  emulator can represent iCloud Connect state: Studio itself has no
  runtime surface for it (§1), so the virtual device gains nothing
  user-visible from simulating it today; the record codec is ready for
  the NVKEY lab if Studio ever surfaces 0xFC20.
- `emulator/ab157x.test.ts` — real-image loader coverage for the v1.5.0
  ULTRA images (segment digests, boot decode, MagicPairing region + hook
  word assertions) plus a synthetic v1.5.0-shape loader test that always
  runs. Parser goldens for the v1.5.0 packages already existed
  (`emulator/emulator.test.ts`, refreshed with the upstream merge).

## 9. Open questions / larger follow-ups (not implemented)

1. Reproducible patch build: a script that compiles `scripts/magicpairing/`
   with the repo's ARM toolchain + linker scripts, applies the seven hook
   patches, repacks, and extends the verify scripts to assert the module
   region and hook words (the assertions in `ab157x.test.ts` are a starting
   spec). This unblocks F3/F5 fixes.
2. F3 DeleteKeys semantics: decide (with genuine-bud evidence if obtainable)
   whether IRK/EncKey should rotate on 0x0032, then patch + verify.
3. F9: determine whether stock factory reset clears NVKEY 0xFC20 (NVDM
   default-table analysis in the emulator).
4. Studio NVKEY-lab decoding for 0xFC20 using the codec in
   `emulator/magicpairing.ts` (display-only; editing identity keys from a
   GUI is a footgun and should stay read-only).
5. Emulator: a simulated MagicPairing host (iPhone role) against the
   reference model, to regression-test any future accessory-side rework —
   only useful once item 1 exists.

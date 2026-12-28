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

**F1 status — build reconstructed by this fork (Task H).**
`scripts/magicpairing/build_magicpairing.py` now compiles, links, patches
and repacks the module from source. The recovered build is: Arm GNU
Toolchain **GCC 15.2.1**, `-mcpu=cortex-m4 -mthumb -Os -fno-builtin
-ffreestanding -ffunction-sections -fdata-sections`, linked with an
explicit section order recovered from the shipped module (siv_crypto.o in
cgraph order — `xor16` first — then magicpairing.o, then the trampolines,
then .rodata), 0xFF-padded to the full 0x1F80 slot. The script applies the
complete patch set (module placement, the six B.W/BL hook sites per model
encoded from the linked symbol table, the `bt_gap_get_link_key`
literal-pool pointer, and the two ATCI pointer patches — see F8) and can
repack a patched CM4 into a FOTA package with recomputed region and header
hashes. Its branch encoder reproduces all 12 shipped hook words exactly,
which independently confirms the recovered per-model symbol addresses.

Reproduction verdict — **fully characterised near-match, not
byte-identical**: S865 2,587 of 1,691,648 CM4 bytes differ (99.85%
identical), S705 2,590 of 1,658,880 (99.84%); in both models **zero**
differing ranges fall outside the module region and hook sites, and 11
module functions are byte-identical in place (xor16, the mp_mem*
helpers, mp_aes128_ecb, AES-CMAC, s2v_no_ad, AES-CTR-SIV,
mp_aes_siv_encrypt, mp_write_info_rsp_hi). The residual deltas are
enumerated and all sit in compiler code generation: a 2-byte
AND/BIC canonicalisation in gf128_dbl (the published ternary source form
was also corrected to the shift form the shipped binary proves was used),
a +4-byte block-placement difference in siv_decrypt that shifts downstream
bytes, and block-layout differences of ≤0x10 bytes in five functions
(mp_get_state, mp_send_aacp_keys, mp_l2cap_cid30_cb, mp_init_hook,
mp_gap_get_link_key, mp_aacp_handle_ext/mp_aws_rx_handle). Flag variants
(-O1/-O2/-Og, block-reordering and branch-probability toggles, LTO) were
tried and rejected. The gap is consistent with a GCC 15.2 point/snapshot
difference or minor unpublished source idioms. It does not block
source-level fixes, but binaries built with the reconstructed build must
be described as **behaviourally verified, not byte-identical** to the
shipped build — and behavioural verification now exists (§5,
`scripts/magicpairing/unicorn_harness.py`).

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

*(This section describes this fork's current module. The shipped build's
SendKeys reset the ratchet unconditionally and its RequestKeys answered a
narrower type set; the fork's designs P1/P3 changed both — the design
detail is in the addenda, §§10–11.)*

- **0x0030 RequestKeys** → replies with a 0x0031 packet carrying the TLVs
  the host asked for (mask; default 0x0005): type 0x0001 = acc_irk,
  0x0004 = acc_enc_key, 0x0100 = acc_ratchet, and — once provisioned —
  0x0008 = acc_key and 0x0010 = acc_hint (design P3; unprovisioned, those
  two are omitted, and a mask asking only for unimplemented types falls
  back to the identity set). This is the same
  proximity-keys exchange LibrePods documents for genuine buds
  (see `librepods-aacp-reference.md` §7) — except that genuine buds are the
  *source* of these keys, and here the values are the per-unit random ones
  from §2.1.
- **0x0031 SendKeys** (host → buds) → stores type 0x0008 = acc_key,
  0x0010 = acc_hint, 0x1000 = fc cloud IRK, 0x2000 = master cloud address.
  TLVs are collected, then applied, so key and hint may arrive in separate
  packets; has_cloud_keys is set once both are held. Ratchet handling
  (design P1): a *changed* acc_key resets the ratchet to 1 only when the
  packet carries no ratchet TLV (0x0100); with a ratchet TLV the value is
  adopted instead (the sent key *is* the key at that ratchet); a ratchet
  TLV accompanying an unchanged key is ignored, and one sent with no key
  ratchets the stored key forward under the jump cap. Persists and syncs
  to the partner bud; rotates the BLE RPA.
- **0x0032 DeleteKeys** → clears has_cloud_keys/has_fc_cloud, zeroes
  acc_key/acc_hint, resets ratchet, clears the RAM link-key cache, persists
  and syncs. (But see finding F3: IRK/EncKey are *not* rotated or cleared.)
- A send-side hook (`mp_aacp_send_0031_hook`) replaces the stock firmware's
  own 0x0031 response with the real per-device keys — this is the hook that
  retires the stock canned response (§4.3).

### 2.3 MagicPairing session — CID 0x0030, Msg1 → Msg3 + status PDU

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
- **Status PDU** (op 0xFF): a generic 3-byte reply — op, a version byte
  (0x01), and a status byte (SUCCESS 0x00 here). It is not a fourth
  message in the sequence: the same PDU carries Msg1's error outcomes,
  Msg3's result, and the answers to the standalone Ratchet message and
  to Ping.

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
  length **0x1F80 (8,064 bytes)**, into a region that stock used for
  AT-command handler code. The handlers that lived inside it were
  `AT+ENVDM`'s and `AT+EVIB`'s (F8, resolved below); `AT+EAUDIO`'s handler
  sits just before the region and survived. The two displaced commands are
  collateral: `mp_atci_stub` (returns success, does nothing) replaces
  their behaviour via ATCI table redirection.
- Hooks into stock code (verified in the binaries, §4.2): two whole-function
  branch replacements (AACP unknown-opcode trampoline, AWS RX trampoline —
  both displaced-instruction trampolines from `trampoline.S`), one
  whole-function replacement (BLE advertisement encryption), one
  function-pointer literal patched in a literal pool (`bt_gap_get_link_key`
  path now points at `mp_gap_get_link_key`), and three BL call-site hooks
  (init, 0x0031 send, InfoRsp — by elimination against the source's hook
  list), plus two ATCI table handler-field patches per model redirecting
  the displaced AT commands to `mp_atci_stub` — each changes a 4-byte
  field whose value differs from stock in only its low 2 bytes, which is
  why they first appeared as "two 2-byte patches" (F8, resolved below).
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

**Execution-level verification (Task H).** Upstream's v1.5.0 release
notes state both packages were "verified through full Unicorn ARM
Cortex-M4 emulation against macOS libcorecrypto.dylib & bluetoothd
vectors (KDF1/2/3, AES-SIV, BLE RPA LE_AH, full CID 0x0030 handshake,
AWS Partner sync, InfoRsp bit 48, bt_gap_get_link_key, untouched DSP &
ROFS)" — but the harness itself is not in the repo, any more than the
build was. This fork reconstructed it as
`scripts/magicpairing/unicorn_harness.py`: it loads a module image
(shipped, rebuilt, or fixed) at its link base under Unicorn
(ARMv7-M/Cortex-M4), mocks the stock functions the module calls (AES
driver, RNG, NVKEY store, malloc, L2CAP/AACP/AWS send paths, BLE address
setter) with recording Python stubs, and exercises the real module code:
KDF1/2/3, AES-SIV at lengths 0–200 and BLE RPA against an independent
Python reference; first-boot identity generation; AACP SendKeys
provisioning and partner sync; RequestKeys responses; the full Msg1 →
Msg2 → Msg3 handshake with SIV verified on both sides, ratchet commit,
and the link-key hook serving the KDF3 key without falling through to
the stock lookup; advertisement encryption against the per-unit EncKey;
DeleteKeys semantics; and the ATCI stub/table (F8). Results: the
**shipped** modules for both models pass every check, and the
**reconstructed** build is behaviourally indistinguishable from shipped
on the whole battery — including reproducing the F5 defect (§6), which
the fixed build then passes. Two scope notes: (1) this validates the
module code against protocol/crypto vectors; it says nothing about
on-air behaviour against a real Apple host. (2) Upstream's release-notes
claim likewise covers crypto/handshake vectors checked against macOS
libraries — it does **not** by itself prove that macOS-initiated
provisioning works end to end; that is the separate any-device pairing
question analysed in §10, and the two should not be conflated.

## 6. Findings and risks

- **F1 — Build was not reproducible from the repo** (§1). No script
  compiled `scripts/magicpairing/` or applied the hooks; the verify
  scripts didn't cover the patch. **Status: reconstructed by this fork**
  (`scripts/magicpairing/build_magicpairing.py`, GCC 15.2.1, recovered
  section order; §1 gives the full result). Reproduction is a fully
  characterised near-match (99.85% byte-identical per model, zero diffs
  outside module + hook sites), not byte-identical — the residual
  compiler micro-differences are enumerated in §1. Behavioural
  equivalence with the shipped build is proven under the reconstructed
  Unicorn harness (§5). Fixes built with it (F3/F5) are therefore
  source-verified and behaviour-verified, but must not be described as
  verified reproductions of the shipped binary.
- **F2 — Ratchet desync window.** The accessory only ratchets *forward* to
  the host's count and refuses jumps > 64 (`MP_MAX_RATCHET_JUMP`). A host
  whose iCloud-restored state is *behind* the buds' stored ratchet (or
  > 64 sessions ahead) gets KEY_NOT_FOUND / verification failure with no
  recovery path short of DeleteKeys + re-provisioning. Genuine-bud
  behaviour here is not publicly documented; flagged as an interop risk,
  not a proven bug.
- **F3 — DeleteKeys leaves identity keys in place (shipped).** AACP 0x0032
  clears acc_key/acc_hint but keeps acc_irk, acc_enc_key, the fc-cloud IRK
  and the master address, and RPA rotation continues on the old IRK. A
  user "forgetting" the buds from iCloud would reasonably expect the BLE
  identity to rotate too. Confirmed dynamically under the Unicorn harness:
  after 0x0032 on the shipped modules, IRK/EncKey/fc-IRK/master address
  are byte-identical to before. **Status: fixed in this fork's source**
  (`mp_aacp_handle_ext` now also zeroes the fc-cloud IRK and master
  address and regenerates fresh per-unit IRK/EncKey before save + sync +
  RPA rotation; the fixed semantics are pinned as a spec by the
  `applyDeleteKeys` model and tests in `emulator/magicpairing.ts`).
  Fixed packages for both models were built with the reconstructed build
  and verified: repack hashes valid, non-CM4 segments byte-identical to
  shipped v1.5.0, DeleteKeys behaviour confirmed under the harness, and
  the fixed-vs-reproduction instruction diff confined to the two intended
  functions. The fixed packages stay in the local firmware corpus only —
  per the F1 caveat they are behaviour-verified, not byte-identical
  reproductions, and nothing has been flashed anywhere.
- **F4 — Single session slot.** One `mp_session_t`: a second host starting
  Msg1 mid-handshake overwrites the first session. On a product sold with
  multipoint, two Apple hosts racing at connect time will intermittently
  fail one handshake (retry recovers). Availability wart, not a security
  issue.
- **F5 — Latent S2V edge (shipped).** `s2v_no_ad`'s staging buffer is 80
  bytes; for a plaintext > 80 bytes neither branch executes and the SIV
  output is uninitialised. Unreachable today (callers pass 38/64 bytes)
  but one caller change away from a real bug. Confirmed dynamically:
  under the Unicorn harness the shipped modules' SIV output at 100 and
  200 bytes does not match the RFC 5297 reference. **Status: fixed in
  this fork's source** — `s2v_no_ad` now dispatches long inputs to a
  streaming CBC-MAC (`s2v_no_ad_large`) that computes the exact RFC 5297
  S2V without the staging buffer. The fixed code matches an independent
  Python RFC 5297 reference at every length 0–255 on a host build, and
  the fixed modules match the reference at 100/200 bytes under the
  harness; lengths ≤ 80 are unchanged.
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
- **F8 — RESOLVED: the two "2-byte patches" are ATCI command-table
  handler fields.** The ATCI table uses 16-byte records
  {name_ptr, handler|1, flags/hash, 0}. The stock handlers for
  **AT+ENVDM** and **AT+EVIB** lived inside the region the module
  overwrote, so their table entries were redirected to `mp_atci_stub`:
  S865 record fields at flash 0x083118D0 (AT+ENVDM; was 0x08230D85) and
  0x08311950 (AT+EVIB; was 0x08230B69), both now 0x08230075; S705 at
  0x08309A54 (AT+ENVDM; was 0x08230D65) and 0x08309AD4 (AT+EVIB; was
  0x08230B49), both now 0x08230055. Each field is 4 bytes but shares its
  high halfword with the stock value, hence the 2-byte diff footprint.
  Verified statically (record names resolve in the image) and dynamically
  (the harness calls through to the stub, which returns success, and
  checks the entries in both the shipped and the fork-built CM4s). This
  also corrects §3's earlier wording: the carved space cost ENVDM/EVIB
  their handlers, not EAUDIO's.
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
- **Task H (build reconstruction + fixes):**
  - `scripts/magicpairing/build_magicpairing.py` — the reconstructed
    compile/link/patch/repack build (F1; §1).
  - `scripts/magicpairing/unicorn_harness.py` — the reconstructed
    Unicorn execution harness (§5); shipped, rebuilt and fixed modules
    for both models pass its full battery, with DeleteKeys and >80-byte
    SIV behaviour asserted per build generation.
  - F3 fix in `scripts/magicpairing/magicpairing.c` and F5 fix in
    `scripts/magicpairing/siv_crypto.c` (which also carries the gf128_dbl
    source-form correction the shipped binary proves), with the fixed
    DeleteKeys semantics pinned as a spec by `applyDeleteKeys` +
    tests in `emulator/magicpairing.ts` / `magicpairing.test.ts`.
  - Fixed FOTA packages for both models, built and verified locally;
    they live in the local firmware corpus only (never in git, never
    flashed).

## 9. Open questions / larger follow-ups (not implemented)

1. ~~Reproducible patch build~~ — **done** (Task H, §1/§6-F1):
   `build_magicpairing.py` compiles, links, applies all patches and
   repacks; the Unicorn harness covers the module region behaviourally.
   Remaining gap: byte-identical reproduction (enumerated compiler
   micro-differences, §1) — closing it would need upstream's exact
   toolchain snapshot or source idioms.
2. ~~F3 DeleteKeys semantics~~ — **done in source** (Task H, §6-F3):
   IRK/EncKey rotate and fc-cloud material is cleared on 0x0032, pinned
   by the TS spec tests and verified under the harness on both models.
   Still open: genuine-bud evidence for what Apple's own accessories do
   on DeleteKeys (the fix follows the user's reasonable expectation, not
   a captured genuine-bud trace).
3. F9: determine whether stock factory reset clears NVKEY 0xFC20 (NVDM
   default-table analysis in the emulator).
4. Studio NVKEY-lab decoding for 0xFC20 using the codec in
   `emulator/magicpairing.ts` (display-only; editing identity keys from a
   GUI is a footgun and should stay read-only).
5. Emulator: a simulated MagicPairing host (iPhone role) against the
   reference model, to regression-test any future accessory-side rework —
   only useful once item 1 exists.

## 10. Addendum — pair-first on any Apple device (Task I)

Upstream's setup flow is iPhone-first only; retail buds accept first
pairing from any Apple device. Analysis + patch design (P1–P6:
accumulating provisioning state, full CID 0x0030 message surface,
RequestKeys completeness, scoped DeleteKeys, DID/advertisement audit,
diagnostics flag) live in `~/workspace/airreps/icloud-anydevice-pairing.md`.
Headline: the protocol and the genuine accessory are host-agnostic and
macOS is a full provisioning host, so the gap is in TB's provisioning
phase — handlers fitted to iOS's exact message pattern, plus partially
verified macOS classification signals (DID vendor is the prime suspect).
**Implemented in Task T — see §11.**

## 11. Task T — any-device design implemented, DID audited

All changes are in `scripts/magicpairing/magicpairing.c` (plus build /
harness support in `build_magicpairing.py` / `unicorn_harness.py`).
Nothing was flashed; the rebuilt packages are local-corpus only
(`*_ultra_v150_anydevice_fota.bin`, alongside the F3/F5 packages).

### 11.1 Per-item status (design numbering, §10's doc)

- **P1 accumulating provisioning — done.** Two persistent bits in
  `nv.reserved[0]` (`MP_PROV_HAS_KEY`/`MP_PROV_HAS_HINT`);
  `has_cloud_keys` is now the derived summary, recomputed by
  `mp_prov_sync()` at every mutation. The 0x0031 handler collects TLVs
  first, then applies them, so key/hint/ratchet may arrive in any
  order, in separate packets, across connections. Reset semantics: a
  *changed* accKey invalidates a previously held hint (a hint binds
  its key epoch); DeleteKeys clears held state per its scope; there
  is no wall-clock expiry (the module has no trusted time source, and
  a half-provisioned record is inert — Msg1 keeps answering
  KEY_NOT_FOUND). Records written by the shipped build, or synced
  from a partner running it, are upgraded in place by
  `mp_prov_migrate()` on NV load and on AWS receipt — without it, the
  first hint-only packet against a shipped-provisioned unit would
  have *dropped* its provisioned state.
- **P1 ratchet TLV — done.** In 0x0031: adopted when it accompanies a
  changed accKey (the paper's re-send-after-ratchet flow — the sent
  key *is* the key at that ratchet); ignored when the key is
  byte-identical (a key cannot belong to two ratchet epochs; the key
  wins); applied ratchet-only by ratcheting the stored key forward
  under `MP_MAX_RATCHET_JUMP`. A changed accKey with no ratchet TLV
  still resets the ratchet to 1, so the iOS pattern is unchanged.
- **P2 CID 0x0030 surface — done.** Ping (0xF0) → status SUCCESS.
  Ratchet (0x04) → TLV-parsed; applies forward-only by ratcheting the
  stored accKey (preserving the key↔ratchet invariant Msg1/Msg3 rely
  on), capped, persisted; at/below current value is a no-op SUCCESS;
  over-cap → KEY_NOT_FOUND, mirroring Msg1. Unknown opcodes → status
  INVALID_PARAMETERS instead of the shipped silence.
- **P3 RequestKeys completeness — done.** `mp_send_aacp_keys` answers
  accKey/accHint (0x0008/0x0010) when held and requested; a mask
  asking only for unimplemented types (guest keys) falls back to the
  identity set instead of silence. Send buffer grew 64 → 104 bytes
  (worst case 95).
- **P4 scoped DeleteKeys — done, F3 preserved.** A 0x0032 carrying a
  TLV list deletes only the listed classes (0x0008 key — also resets
  the ratchet — 0x0010 hint, 0x1000 fc IRK, 0x2000 master address);
  identity types and the ratchet are not independently deletable. A
  type-less 0x0032 keeps the full-clear F3 semantics exactly (the
  existing harness expectations pass unchanged), and now also clears
  the provisioning bits — without that, a later hint-only packet
  would have resurrected provisioning around a zeroed key.
- **P6 diagnostics — done.** `-DMP_DIAGNOSTICS` (build flag
  `--diagnostics`) mirrors provisioning events (14 event codes:
  SendKeys key/hint/ratchet/unknown-TLV, provisioned, RequestKeys,
  full/scoped DeleteKeys, Msg1/Msg3, Ping, Ratchet-applied, unknown
  CID opcode, key-changed) into a 64-byte ring record in scratch
  NVKEY 0xFC21. Release builds do not define it and contain no diag
  code paths beyond a no-op macro.

### 11.2 P5 — DID audit result (image-proven)

The SDP database in the CM4 image is a descriptor table
({attr_id u16, len u16, value_ptr u32} entries + {byte_len, attrs_ptr}
record descriptors; 865 table at 0x083292A8, 705 at 0x083211A4;
byte-identical in stock and shipped ULTRA — the patch never touches
it). It holds **two** PnP (UUID 0x1200) records. In the table's
numbering the DID values sit in spec order (SpecificationId,
VendorId, ProductId, Version, PrimaryRecord, VendorIdSource):

| Record | Spec | **Vendor** | Product | Version | Notes |
|---|---|---|---|---|---|
| Full (15 attrs) | 0x0102 | **0x004C Apple** | 0x2027 (865) / 0x2014 (705) | 0x0165 / 0x4C1B | ServiceName "PnP Information", language bases en/fr/de/ja, browse group, vendor attrs 0xA000/0xA001/0xAFFF |
| Minimal (7 attrs) | 0x0103 | **0x0094 Airoha** | 0x0004 | 0x0100 | DID attrs only; the Airoha stack's stock record |

**The design's prime suspect is refuted for the record that looks
like the product identity: TB already presents DID VendorId 0x004C
(Apple)**, with per-model product IDs in Apple's AirPods range. The
residual deviation from the genuine surface is the *second* record:
genuine AirPods expose one PnP record, TB exposes two, and the
minimal one still says Airoha (0x0094 is Airoha Technology Corp.'s
Bluetooth SIG company ID). Which record a given host reads when both
match a PnP service search — and whether macOS cares — is not
determinable from the image; it is exactly what the §4 capture in the
design doc settles.

Correction, classified as a **build-layer data patch** (F8 family,
one byte): the minimal record's vendor value element `09 00 94`
(865 @0x0832938B / 705 @0x08321287) → `09 00 4C`, i.e. byte
`DID_LEGACY_VENDOR_BYTE_ADDR` (0x0832938D / 0x08321289, documented in
`airoha_targets.h`). Implemented in `build_magicpairing.py` as the
**opt-in** `--did-apple-vendor` flag (stock byte asserted before
patching), *not* in the default patch set: the full record already
presents Apple, so the patch ships only if the capture shows a host
reading the legacy record. The BLE proximity-advertisement half of
design P5 (full-length form / pairing-mode status bytes vs the
genuine template) was not audited here and remains open.

### 11.3 Verification (both models, GCC 15.2.1)

- Harness: the full pre-existing battery passes unchanged
  (shipped-pattern provisioning/session vectors, F3/F5 expectations,
  crypto, ATCI/F8 against the newly patched CM4 images). New
  `--anydevice` vectors (27 checks: split provisioning, ratchet
  adoption in all four forms, Ping/Ratchet/unknown-opcode, RequestKeys
  completeness, scoped DeleteKeys) + record-migration test (4 checks)
  pass on the new builds in release **and** diagnostics
  configurations; the diagnostics run also asserts the 0xFC21 event
  mirror. Run against the *shipped* module, exactly those 23
  any-device/migration checks fail and everything else passes — the
  before/after delta is confined to the gap being closed.
- Shipped-module characterisation runs (`--expect-deletekeys
  shipped`, no `--anydevice`) still pass, so the harness keeps its
  dual use.
- Diff audit (`build_magicpairing.py verify` vs shipped v1.5.0):
  **0 diff ranges outside the module region + hook sites** in every
  configuration (release, diagnostics, DID-patched — the DID byte is
  classified as a patch site when the flag is on). Module content
  4,502 / 8,064 bytes (diagnostics 4,838), inside the 0x1F80 slot.
- Repacked packages round-trip: decrypting
  `*_ultra_v150_anydevice_fota.bin` yields exactly the harness-tested
  CM4 segment.

### 11.4 What remains capture-bound (locus A vs B)

**Code-proven fixed (locus B):** every handler-level mismatch the
design found in §2.1 — single-packet completeness, ignored ratchet
TLV, silent Ping/Ratchet drops, partial RequestKeys answers, unscoped
DeleteKeys. If macOS *offers* provisioning to these buds at all, the
accessory side now accepts its documented message patterns.

**Still open (locus A):** whether macOS offers provisioning in the
first place. The DID prime suspect is downgraded (full record already
presents 0x004C), leaving: the duplicate legacy PnP record (§11.2,
patch ready, opt-in), the unaudited pairing-mode BLE advertisement
form, and any undocumented bluetoothd trigger condition. One
Mac-first PacketLogger capture against the stock upstream build —
per the design's §4, observation only — still settles which locus
dominates; the P6 diagnostics build exists to make the follow-up
attempt a one-shot diagnosis once a build with these fixes is
involved.

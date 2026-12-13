# MagicPairing — native-integration specification

Status: **specification for the M3/M5 landing** (Task R, 2026-12-13).
**Update (Task AD, 2026-12-13):** the module's C sources now live in
`decomp/src/magicpairing/` and the segment build of record
(`decomp/tools/build_segment.py`, baseline `ultra150`) compiles them
and places the module, its branch hooks and its pointer sites
through the segment link — no patch step remains in any build path,
and the former build script is an oracle
(`decomp/tools/verify_magicpairing_oracle.py`). Checklist step 1 is
therefore partially landed (the module is link-placed, still at its
shipped slot); steps 2–4 (containing-function promotion, call-site
conversion, ATCI restore) remain open and are the named exceptions
in `segment-build.md`. The site table below is unchanged and still
authoritative.
The MagicPairing module already exists as C source
(`decomp/src/magicpairing/magicpairing.c`, `siv_crypto.c`,
`trampoline.S`; oracle build: `decomp/tools/verify_magicpairing_oracle.py`).
What it does not yet have is a *native* form: today the compiled
module is carved into a stock region and held in place by branch
hooks, trampolines and pointer patches. This document is the
concrete checklist the whole-segment build (plan §4, M3) and the
native landing (M5) execute to turn it into an ordinary source unit
of the recompiled CM4 segment. **The landing itself waits for M3**
— there is no recompiled segment to land in yet — and nothing in
this document changes any current build.

Grounding: `docs/icloud-connect-analysis.md` (hook table, findings
F1–F10), the shipped-form oracle
`decomp/tools/verify_magicpairing_oracle.py` (MODELS, LINK_ORDER —
now data of record in `decomp/src/magicpairing/targets.json`),
`decomp/src/magicpairing/airoha_targets.h`,
`docs/ultra-delta-catalogue.md` §4.

## 1. What the patch form looks like today

Per model (S865 addresses shown; S705 in the build script's table):

- Module: 0x1F80 bytes linked at a fixed base
  (865: `0x0822F300`, 705: `0x0822F2E0`), in a recovered section
  order (LINK_ORDER), placed over stock AT-handler space whose
  original occupants were already stubs in the stock build.
- 6 branch hooks (3 B.W, 3 BL), 3 pointer patches (1 literal-pool
  entry, 2 ATCI table entries).
- 2 assembly trampolines (`trampoline.S`) that exist only to
  preserve/re-execute stock instructions and live registers at
  mid-function entry points.
- The F3/F5 fixes are already in the C (DeleteKeys key rotation,
  streaming S2V) and are not affected by the landing: they ride
  along unchanged.

## 2. Site-by-site native form

For each site: the patch mechanism today, and the ordinary source
construct it becomes in the recompiled segment. "Containing
function" is stated where the decomp track has identified it; the
landing step for every BL/B.W site is the same shape — the tranche
that promotes the containing function to editable tier is a
precondition, and the edit is made in that function's source.

| # | Site (865 / 705) | Patch form today | Native form |
|---|---|---|---|
| 1 | `0x0825AA72` / `0x08257526` (AACP unknown-opcode dispatch) | B.W to `mp_aacp_hook_trampoline`, which shuffles live registers (r4/r5/r6 → args), calls `mp_aacp_handle_ext`, then either exits to the packet-free path (`0x0825A90D`) or resumes the stock log path at site+4 | An ordinary conditional in the dispatch function at the same point: `if (mp_aacp_handle_ext(slot, pkt, len)) goto free_exit;` with the stock unknown-opcode log as the fallthrough. The trampoline retires — its register shuffling exists only because the patch enters mid-function |
| 2 | `0x0825BAE0` / `0x0825851C` (partner AWS RX function entry) | B.W to `mp_aws_rx_trampoline`, which calls `mp_aws_rx_handle` and, if unhandled, re-executes the displaced stock prologue (`push {r4,r5,r6,lr}; mov r5,r1`) and resumes at site+4 | A guard at the top of the stock function: `if (mp_aws_rx_handle(data, len)) return;` followed by the untouched stock body. The trampoline retires; nothing is displaced in source |
| 3 | `0x0825F67C` / `0x0825BD64` (BLE advertisement encryption function entry) | B.W whole-function replacement by `mp_ble_adv_encrypt` | The stock function's body is replaced in its own source file by the `mp_ble_adv_encrypt` logic (per-unit EncKey from NVKEY 0xFC20 state, stock rodata key only as the pre-init fallback — finding F7's fix, when scheduled, changes exactly this fallback line). No branch remains |
| 4 | `0x0825AE30` / `0x082578DC` (AACP send path) | BL to `mp_aacp_send_0031_hook`, a wrapper that inspects/replaces 0x0031 provisioning payloads and calls the original send (`fw_newton_send_aacp`) | The call site in the AACP send function names the wrapper directly in source — it already *is* an ordinary call; the landing is a rename/link, no trampoline exists here. The wrapper keeps its "call the original send" structure |
| 5 | `0x0825AFC8` / `0x08257A06` (subsystem init path) | BL to `mp_init_hook`, which first calls the displaced original (`fw_newton_sub_init`) and then does first-boot provisioning (NVKEY 0xFC20 record, CID 0x0030 list registration, RPA rotation) | An ordinary added call in the init sequence, ordered after the original sub-init call it today re-calls. In source the two calls are adjacent lines; the hook's call-the-original-first structure disappears |
| 6 | `0x0827B5F0` / `0x08277868` (L2CAP information-response path) | BL to `mp_write_info_rsp_hi`, a wrapper that ORs bit 48 (`0x00010000` in the high word) into the value the original helper (`fw_l2cap_write_u32le`) writes | The mask becomes part of the caller's source: the value written is `orig_hi | (1u << 16)` at the same call site, or the wrapper stays as a named helper called from source — either is ordinary code. No patch remains |
| 7 | `0x0821E724` / `0x0821E704` (literal-pool entry in the `bt_gap_get_link_key` dispatch) | Pool word repointed from the stock implementation (`0x0821E66C`) to `mp_gap_get_link_key`, which serves MagicPairing-derived link keys (type 0x05) from its cache and falls back to the stock implementation | The function-pointer initialiser in source names `mp_gap_get_link_key`. Its fallback call to the stock implementation (`fw_orig_get_link_key`) becomes an ordinary direct call to that function's source name. The single-session-slot and cache-eviction findings (F4/F10) are fixed in this function's source when scheduled — they are already ordinary C |
| 8+9 | `0x083118D0`, `0x08311950` / `0x08309A54`, `0x08309AD4` (ATCI command-table entries for AT+ENVDM, AT+EVIB) | Table entries repointed to `mp_atci_stub` (returns 1, does nothing) because the stock handler bodies lived inside the carved module region and were overwritten (finding F8) | See §3 — the restore-or-stub decision |

## 3. The displaced AT+ENVDM / AT+EVIB handlers — decision

Facts: the two stock handlers lived in the region the module was
carved into; in the stock build that region held stub-class AT
handlers. The patch had no choice but to stub the table entries —
the handler bodies no longer existed. In the recompiled segment
**placement is ours**: the MagicPairing unit does not need that
space, so the space conflict that forced the stub disappears.

**Decision for the landing: RESTORE the stock handlers** (their
stock bytes are proven from the stock image; they re-enter the
source tree as ordinary functions and the ATCI table entries point
at them again), because the native system's rule is "ULTRA
behaviour, nothing else changed" — and the stubbing was a space
accident of the patch form, not an ULTRA feature. `mp_atci_stub`
and the two table redirects are then deleted, not converted.

Recorded alternative: if the maintainer wants the factory/test AT
commands (AT+ENVDM, AT+EVIB) to stay dead in our builds as a
deliberate product choice, that is a one-line table decision in
the native build — but it must be made as a decision, not inherited
from the patch's necessity. Until it is made, restore is the
default the M5 checklist executes.

## 4. Execution checklist for M3/M5

In order; each step's gate is named.

1. **Placement freedom.** The whole-segment link map (M3) places
   `magicpairing.c` / `siv_crypto.c` as ordinary translation units.
   The fixed module base, the 0x1F80 slot limit and LINK_ORDER
   retire (keeping the recovered section order inside the unit is
   harmless but no longer load-bearing). Gate: the no-op
   ULTRA-equivalence build (plan Gate B) still passes — the
   module's *bytes* may move with placement; its behaviour may not.
2. **Containing functions to editable tier.** The tranches promote
   the six branch-site containing functions (AACP dispatch, AACP
   send, AWS RX, BLE adv-encrypt, init caller, L2CAP info-response
   caller) plus the `bt_gap_get_link_key` dispatch function.
   Gate: each at byte-identical tier in the ledger before its edit.
3. **Convert sites 1–7** per the table in §2. Trampolines deleted.
   Gate: diff-confinement audit — the CM4 diff vs the patch-layer
   ULTRA build is confined to (a) the module's new placement,
   (b) the seven converted sites, (c) §3's restored region; the
   catalogue's MagicPairing envelope is replaced by this declared
   list.
4. **Restore the AT handlers** per §3 and repoint the ATCI table.
   Gate: the restored handlers byte-match their stock extents;
   AT+ENVDM/AT+EVIB dispatch reaches them in the emulator's
   protocol battery (or, if the maintainer takes the alternative
   decision, the stub stays and the decision is recorded in the
   build configuration instead).
5. **Re-verify behaviour, not bytes.** The Unicorn harness battery
   (`scripts/magicpairing/unicorn_harness.py`) runs against the
   natively-built module (KDF/SIV/RPA vectors, Msg1→Msg3 handshake,
   DeleteKeys semantics incl. the F3 fix, F5 large-input SIV), and
   the TS reference model (`emulator/magicpairing.ts`) stays the
   regression oracle. Gate: all checks pass with
   `--expect-deletekeys fixed --expect-f5 fixed`.
6. **Retire the patch path for this module.** *Done early (Task AD,
   2026-12-13):* the patch path is retired from every build path
   now — the former `build_magicpairing.py` and the ULTRA builder
   are oracles (`decomp/tools/verify_magicpairing_oracle.py`,
   `decomp/tools/verify_ultra_oracle.py`), kept for reproducing
   shipped builds and as verification references; the source build
   never invokes them, and the CI firmware job runs the source
   build's gates plus oracle checks in their checking role. Steps
   2–4 above remain the open landing work.

## 5. What does not change

- The C source itself: handlers, crypto, NVKEY 0xFC20 record
  format, AWS-MCE partner sync (event 0x5A), RPA derivation — all
  already source, all carried over verbatim. The F3/F5 fixes
  included.
- The findings backlog (F2 ratchet window, F4 single session slot,
  F6 clear AWS sync, F7 pre-init stock-key fallback, F9 factory
  reset, F10 cache eviction): these are source-level fixes in the
  module's C, scheduled independently (plan §2.7); the landing
  neither fixes nor worsens them — it makes them ordinary edits.
- Any-device pairing P1–P6 (plan §2.3): implemented in this same C,
  before or after the landing; the landing checklist is unaffected
  except that P1–P6's harness extensions join step 5's battery.

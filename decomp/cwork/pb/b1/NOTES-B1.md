# NOTES-B1 — Task PB-B1: PA-1 + PA-13 (ANC-delta NVKEY records + seal byte)

Branch pb-b1 (off pb-tranche1 a0f8d9983). Worker B1 under the PB
coordinator. No package built, no ledger edits, nothing flashed.

## 1. Registry confirmation (first step, before any code)

Parsed the stock NVDM registry table — 102 entries of
{default ptr, key u32, size u32} at segment raw 0x15EA38
(file offset 0x206A38 in
`firmware/unpacked_V310.1.865.10_fota.bin.raw`). The 102 keys run
0x2022..0xFFFF (audio/config family: 0xE001..0xE449 etc.).
**None of 0xFC23, 0xFC24, 0xFC25, 0xFC26, 0xFC27 appears** —
all five ids are free in the registry, consistent with the map
§0 source-absence grade for the FC block. The records are
runtime-created NVKEY items, like the PEQ custom slots
0xE42C..0xE42F (also absent from the registry). No collision;
no substitute id was needed.

Allocation landed (single Phase B nvkey.h edit, which also
carries B2's define and the stale-PEQ correction):

- `NVKEY_ANC_DELTA_SLOT0..3` = 0xFC23..0xFC26 (base + count defines)
- `NVKEY_PB_WAKE_CAUSE` = 0xFC27 (B2's PA-15 wake-cause record)
- PEQ defines corrected: `NVKEY_PEQ_SLOT_BASE 0xE42C`,
  `NVKEY_PEQ_SLOT_COUNT 4` (AB157x); the AB1562 family values
  (0xF27C, also 4 slots) are noted in the comment.

## 2. Record layout (PA-1 + PA-13) — 16 bytes, LE

Implemented identically in `decomp/src/rust/anc_delta.rs` and
`src/lib/ancDelta.ts`; change them together.

| Byte(s) | Field |
|---|---|
| 0 | magic 0x41 ('A') |
| 1 | magic 0x44 ('D') |
| 2 | layout version, must = 1 |
| 3 | content version, must = 1; anything else is stale, never applied |
| 4 | slot id 0..3, must match the slot read from (NVKEY − 0xFC23) |
| 5 | **seal/occlusion model version (PA-13)** — opaque byte, carried/reported verbatim |
| 6 | flags: bit 0 = enabled; bits 1..7 reserved, must be 0 |
| 7 | reserved, must be 0 |
| 8..9 | ANC delta, s16 LE, 0.01 dB steps |
| 10..11 | PassThru delta, s16 LE, 0.01 dB steps |
| 12..13 | reserved, must be 0 |
| 14..15 | checksum u16 LE: NVDM convention (nvdm_cksum.c) over bytes 0..13 — low byte = even-index byte sum mod 256, high byte = odd-index byte sum mod 256 |

Rules:
- Parse rejects: bad length, bad magic, bad layout version,
  stale content version, slot id out of range, reserved
  bits/bytes nonzero, bad checksum.
- Step rule: the on-record unit IS 0.01 dB (integer centi-dB),
  so every encodable value is on-step by construction; there
  is no sub-step value to reject or round in the module.
  Rounding to the step happens where dB values enter (Studio
  encode, mirroring dspControls' roundToCentiDb).
- Caps clamped at apply (firmware) and at write (Studio):
  ANC −6.00..+3.00 dB (−600..=300), PassThru −6.00..+6.00 dB
  (−600..=600). Out-of-range stored deltas are clamped, not
  rejected.
- Default = stock: no record / unreadable / invalid / stale /
  disabled → the stock gain is returned UNCHANGED. The feature
  activates only on a valid, current, enabled record.
- Slot scan (firmware entry `anc_delta_adjust_anc`): slots
  0..3 in order; the first valid, enabled record whose slot id
  matches its slot wins; a disabled record does not block later
  slots.

Rust surface (`#[no_mangle] pub extern "C"`): `anc_delta_parse`,
`anc_delta_seal_model_version`, `anc_delta_apply_anc_record`,
`anc_delta_apply_passthru_record`, `anc_delta_adjust_anc`
(the only entry that touches firmware, via one `fw_nvkey_read`
wrapper in the MagicPairing shape; per-target NVKEY-read
addresses taken from the MagicPairing module's table).
Idiom standard v2 respected: no copy_from_slice / fill /
sort_unstable / dynamic slice indexing / zero-init array
literals / unwrap / get_unchecked; buffers staged with
MaybeUninit + explicit write loops; every unsafe block carries
a SAFETY comment that matches the code.

## 3. Mode-mapping decision at the two chokepoints (evidence)

**The RACE 0x0E06/0x0F selector does not reach either site.**
The parser fn 0x0824D820 reads `gain = ldrsh [pkt+0xC]` and
`selector = [pkt+0xE]`, then calls the apply fn with
`(state->ctx, gain)` only (dsp-control-parameters.md §9.3
step 1). So at both converted sites the visible arguments are
exactly (ctx, gain) / (gain, ctx): no ANC-vs-PassThru selector,
no mode byte. The single live-gain slot serves ANC or PassThru
depending on that unseen selector (§1 table: "host picks ANC vs
PassThru by the byte-1 selector").

Decision: **apply the ANC delta only** at both sites. Grounds:
both functions are the ANC apply/event path (audio-common ANC
event id 8, subtype 3; fn 0x0824D420 is the ANC gain apply fn),
and ANC is the delta whose mode is defensible there. The
PassThru delta is parsed, clamped, harness-proven
(`anc_delta_apply_passthru_record`) and Studio-editable, but is
**not wired at any converted site** — named gap G2 below, not
a silent guess.

Double-apply hazard, designed out: fn 0x0824D420 reaches
fn 0x082FD8AE directly on one path. The 0824d420 hook therefore
adjusts only its own copies (the queued event 0x6B frame gain
and the state+8 store, via one call into a local adjusted copy)
and passes the ORIGINAL gain to 082fd8ae, which adjusts at its
own entry — after the 0x7FFF no-op sentinel check, so the
sentinel stays a no-op. The delta lands exactly once per path.

Hook gating: both C edits are inside
`#ifdef PB_ANC_DELTA_HOOK`. The default build of both files is
the stock conversion, byte-for-byte (proven in §4). A future
placement tranche defines the macro and links the module;
nothing in this tranche's segment build places the module
(§4, gap G1).

## 4. Gate evidence (verbatim verdicts)

### 4.1 Unicorn harness battery — decomp/cwork/pb/b1/
Built the module through build_segment's own
`build_anc_delta_module_rust`, loaded the ELF in Unicorn
(Cortex-M4), stubbed `fw_nvkey_read` at the S865 stock address
0x081E63E0 with a recording-free Python mock, compared against
the independent Python reference model
(`reference_model.py`, written from §2, not from the Rust):

```
checks: 64 passed, 0 failed
RESULT: all checks passed
```

Coverage: clamp edges both caps both signs (deltas ±999, ±601,
±600, 301, 300, 0, ±1), 0.01 dB step exactness, ANC vs PassThru
selection (record anc=+150 / passthru=−250), bad checksum, bad
magic, bad layout version, stale content version, slot out of
range, reserved flag bits, reserved bytes, disabled record,
absent record (null buffer) = identity, short record, seal
byte round-trip (0x00, 0x01, 0xAB, 0xFF) + invalid → −1, parse
entry fields + rejections, firmware entry slot scan (no record
= identity, slot 2 wins, slot-id mismatch skipped, disabled
slot 0 + enabled slot 1 applies, bad checksum = identity,
clamp at cap through the entry).

Run: `~/workspace/airreps/decomp-tools/venv/bin/python
decomp/cwork/pb/b1/unicorn_harness.py` (exit 0).

### 4.2 fn_diff on the touched records (production daemon)
Command: `decomp/cwork/tools/fn_diff_test.py 0x0824D420
0x082FD8AE` (standing resolver, production Blood pin, no
fallback, no AE2RUN_DAEMON override). Verbatim output:

```
0x0824d420 UNTESTABLE [] — no ledger size for the record
0x082fd8ae UNTESTABLE [] — no Rust port for this record
```

The IDENTICAL verdict the brief asked for is **not obtainable
from this tool for these two records**: both are UNTESTABLE for
pre-existing structural reasons (0x0824D420 is an out-of-census
Ghidra-only entry with no ledger size — its own header says so;
0x082FD8AE has no Rust port, which the tool requires). The
identical command on the pristine pb-tranche1 tree (a0f8d9983)
returns the identical two UNTESTABLE lines, so the outcome is
unchanged by this tranche. This is a named gap (G3), not a pass.

Supplementary leg for the same property (no delta record →
stock behaviour), run instead and recorded as such, NOT as a
substitute fn_diff verdict: both touched C files compiled with
the standing flags, default (no PB_ANC_DELTA_HOOK), before vs
after this tranche —

```
app_fn_0824d420 default-build object bytes IDENTICAL
app_fn_082fd8ae default-build object bytes IDENTICAL
```

and with `-DPB_ANC_DELTA_HOOK` both objects reference exactly
`U anc_delta_adjust_anc` (nm), i.e. the hook is present only
under the macro.

### 4.3 Segment build (model 865, --baseline custom)
- Pre-change baseline (pristine a0f8d9983 worktree):
  segment.bin md5 `737ffd14e75084d1fa6ca0f852b471a6`.
- This tree, switch OFF: md5 `737ffd14e75084d1fa6ca0f852b471a6`
  — byte-identical to the pre-change baseline. ✔
- This tree, `ANC_DELTA_RUST=1`: build prints
  `ANC_DELTA_RUST=1: anc_delta module built (8192 B, elf
  .../865-custom/anc-delta-module/anc-delta-module.elf); not
  placed into the segment`; segment.bin md5
  `737ffd14e75084d1fa6ca0f852b471a6` — identical, so the set of
  differing bytes is empty and confinement is total (the
  module is built standalone and not placed; see G1).
  Module raw content is 808 B, padded to the nominal 8192 B
  slot in anc-delta-module.bin (md5
  `70321736de171b2ae69744a9e9455ac7`).
- Models 705/605: the module function itself is model-generic
  (uses the model's TARGET define from MagicPairing
  targets.json), but the segment gate was run on 865 only, as
  required; no 705/605 segment run was attempted — the existing
  pattern supports them (same call shape as the MP module) but
  no run = no claim. Named in G4.

### 4.4 Studio tests
`npx vitest run src/lib/ancDelta.test.ts src/lib/dspControls.test.ts`:

```
 ✓ src/lib/ancDelta.test.ts (8 tests)
 ✓ src/lib/dspControls.test.ts (33 tests)
 Test Files  2 passed (2)
      Tests  41 passed (41)
```

No peq test file exists in src/lib (there is no peq.test.ts);
dspControls is the neighbouring suite named in the brief and
it passes unchanged. `tsc -b --pretty false`: 192 errors, ALL
under `e2e/` (`Cannot find module 'playwright-core'` + knock-on
implicit-any errors) and ZERO in `src/` — no errors in any B1
file (ancDelta.ts, ancDelta.test.ts, AncDeltaEditor.tsx,
yfy.tsx, en.ts, zh.ts). The e2e errors are an artefact of the
borrowed node_modules in this worktree (playwright-core absent
there), unrelated to this tranche.

Editor: `src/controls/AncDeltaEditor.tsx` (ANC + PassThru
DeviceSliders per the tigerBuilderExpert precedent, seal model
version number input, enabled checkbox, save via
`act("nvWrite", s => asYfy(s).yfy.writeCustomNvkey(...))` — the
NvkeyInspector session write path, partner relay on), mounted
as one expert card in `src/controls/yfy.tsx` (1 import + 1
card). i18n keys only under `ancDelta.*`: en.ts (source) and
zh.ts (the only full-Record locale) were updated; the other
locales are Partial dictionaries and fall back.

## 5. Named gaps / divergence candidates (NOT implemented)

- **G1 — module not placed.** No segment slot has been
  allocated for anc_delta and the C hooks are macro-gated off
  in every current build, so the feature is inert in any
  buildable firmware today. Placement (slot + PB_ANC_DELTA_HOOK
  wiring + a placement gate) is a future tranche's work, same
  as STATE-PB's "no package built" rule requires here.
- **G2 — PassThru delta not applied anywhere.** No converted
  site can see the ANC/PassThru selector (§3). Wiring it needs
  either the parser fn 0x0824D820 converted (selector visible
  there) or a mode source not yet in evidence. The delta is
  fully specified, stored, clamped and proven in the harness;
  only the apply wiring is missing.
- **G3 — fn_diff cannot adjudicate the two touched records**
  (pre-existing UNTESTABLE, §4.2). When/if 0x082FD8AE gains a
  Rust port and 0x0824D420 a ledger size, re-run fn_diff
  before any placement of the hook.
- **G4 — 705/605 segment builds not run** (§4.3).
- **Divergence candidates:** none implemented and none
  proposed beyond the chartered design. The one behavioural
  choice worth naming: a disabled record in an earlier slot
  does not block a later slot's enabled record (§2) — that is
  the module's documented scan rule, chosen so a stored
  disabled record cannot shadow the feature; stock behaviour
  is untouched either way (no record ever existed in stock).

## 6. Files

- `decomp/src/rust/anc_delta.rs` (new)
- `decomp/src/include/nvkey.h` (PA-1 ids, wake-cause id, PEQ fix)
- `decomp/src/app/0824/app_fn_0824d420.c` (hook, macro-gated)
- `decomp/src/app/082f/app_fn_082fd8ae.c` (hook, macro-gated)
- `decomp/tools/build_segment.py` (`build_anc_delta_module_rust`
  + `ANC_DELTA_RUST=1`)
- `src/lib/ancDelta.ts`, `src/lib/ancDelta.test.ts` (new)
- `src/controls/AncDeltaEditor.tsx` (new), `src/controls/yfy.tsx` (mount)
- `src/i18n/en.ts`, `src/i18n/zh.ts` (`ancDelta.*` keys)
- `decomp/cwork/pb/b1/` (this note, harness, reference model)

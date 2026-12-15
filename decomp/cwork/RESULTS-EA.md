# RESULTS-EA — Task EA + Task EB (C-conversion tranche 10)

Task EA terminated mid-flight with real partial progress
staged and no report; Task EB inherited the staged state,
inventoried it, and finished the tranche. This report
covers EA+EB as one tranche. All figures below are from
fresh EB runs unless a sentence says otherwise.

**Yield: 1 promotion** (0x082b506c, coverage-partial →
C-semantic at full block coverage), **2 ledger extent
corrections** (0x0824c12c, 0x0828fb28), **2 harness
defects root-caused and fixed** (the Unicorn ITSTATE
residue, §1; the callee/window collision, §2), 33 records
adjudicated in `cwork/adjudication-ea.json`.

Totals (999-function census population): **286 C-byte +
441 C-semantic + 215 asm + 57 unattempted = 999**, plus
4 labelled out-of-census C-semantic. The ledger diff is
confined to `c_conversion` on 33 records plus the two
declared `size` corrections; verified by record-diff
against HEAD.

## 0. EA's recovered state, item by item

- `cwork/adjudication-ea.json` held exactly one entry
  (0x08289b0c: std PASS, generic case-107 divergence,
  blocks 43/60). Folded into this tranche's adjudication
  and re-run fresh (§6); the verdict stands.
- `cwork/tools/itstate_fix.py` held the full ITSTATE
  root-cause writeup (§1) and a working guard. EB
  established from the files + fresh runs that the guard
  was NOT yet wired into every runner: it was present in
  `ae2_probe._run_vma`, `verify_dn.dn_run` and
  `verify_dp.dn_run_cap` but the wiring was unverified
  and `verify_dp.trace_run` coverage was unconfirmed.
  EB validated the wiring end-to-end (0x082f50a0 std
  case 0 flips FAIL → PASS with the guard active, §1),
  ran the regression sweep EA had staged but not run
  (§1), and adjudicated the three named records under
  the guard (§6).
- `cwork/tools/itstate_probe.py`, `itstate_sweep.py`,
  `verify_ea.py` were staged and usable; EB fixed one
  construction defect in the sweep (§7) and completed
  `verify_ea.py`'s registrations in use (SPAN_EA extent
  overrides, ENV_MODEL for 0x08297810, bespoke builders
  for 0x08297810 and 0x082b506c were all present as EA
  left them and are the constructions used below).
- TBH-extent pair candidates were pre-generated in
  `cwork/dp/` (func_0824c12c, func_0828fb28); their
  adjudication is §3.
- No ledger changes and no RESULTS file existed; the
  work-tree mirror was incomplete. All closed by EB
  (staging via `tools/stage_ea.py` in both trees;
  byte-identity verified, §8).

## 1. The ITSTATE artefact: root cause, guard, sweep

Root cause (Task EA's writeup, in
`tools/itstate_fix.py`, validated by EB): this
Unicorn/QEMU build leaves a residue in the environment's
ITSTATE (CPSR IT bits) after an IT block completes — on
the proven case (0x082f50a0 std case 0) the value 0x12 is
still readable at every hook visit after the `itt mi`
block's arms have executed. When the translation block
then exits, the successor block is looked up and
translated with the phantom IT state in its key, and its
first instruction is translated as an arm of a phantom
IT block: the unconditional `ldrb r4, [r6]` at
candidate+0x9E, fall-through successor of a not-taken
`bmi`, is silently predicated off — no code hook fires
for it, it performs no memory read, and the copy it
belongs to loses one byte per pass. Forced TB-cache
flushes do not help (the lookup key itself carries the
residue); an observer-only hook reproduces it (the
PC-writing callee abstraction is not involved).

The guard: architecturally, ITSTATE is nonzero only
while the next instruction is an IT-block arm. At any
code-hook visit to an instruction that is NOT an IT arm
(per the function's own decode), a nonzero ITSTATE is
residue by construction; clearing the IT bits (NZCV and
everything else preserved) restores the architectural
state. IT-arm visits are never touched. The guard is
wired into `ae2_probe._run_vma`, `verify_dn.dn_run`,
`verify_dp.dn_run_cap` and `verify_dp.trace_run`. It is
a harness correctness fix, not a per-record compare
rule.

Validation (fresh EB runs): 0x082f50a0 std case 0 flips
from the DZ-recorded FAIL to PASS with the guard; the
record adjudicates std PASS (128 cases), generic 8+5
zero failures, blocks 45/47 (§6).

Regression sweep (the DY precedent: promoted IT-bearing
records re-verified under the guard; no verdict may
change): 116 promoted records whose original spans
decode with IT blocks were re-run on the standard
corpus. **108 PASS.** The 8 non-PASS first results were
all sweep-construction artefacts, each proven so:

- 4 divider-cluster wrappers (0x081ca424, 0x081ca444,
  0x081ca44e, 0x081ca468) FAILed because EA's sweep
  script omitted the lo/std-cap/frame-relativization
  registries their promotions were proven under (§7).
  Re-run under their production construction (lo =
  0x081ca1ac): **all 4 PASS**.
- 0x0822b20c INCONCLUSIVE at the sweep's 40k cap; it is
  a registered 3M-cap record. Re-run at its production
  cap (3M): **PASS** (74 cases compared, 54 skipped —
  the original does not complete in the rest).
- 0x08263328 FAILed without frame relativization; it is
  the registered relativize record. Re-run with
  relativization: **PASS** (128 cases).
- 0x08235cf4 FAILed because the sweep built the gen_dp
  render while the record's promoted source is a leaf
  source (`src/unassigned/leaf_mov_ldrd_subs_subs__
  08235cf4.c`). Re-verified with its own source: **PASS
  with the guard on and off** (guard A/B probe).
- 0x0828db40 FAILed identically **with the guard on and
  off** (same case, same differing values) — the std
  corpus cannot form the valid-object state its Task CP
  proof used (steered directed corpus, adjudication-cp
  record); not a guard effect.

Net: **no promoted record's verdict changes under the
guard.** Full record: `cwork/adjudication-ea-sweep.json`.

## 2. Second harness defect: callee/window collision

Found adjudicating 0x0824c12c at its corrected extent
(§3): standard case 114 diverged (r0 orig 0x84, cand
0x06). Root cause, proven by a NOP-patch experiment:
the candidate blob (2,720 bytes) is larger than the
function span (1,928), so the candidate's own `bl`
sites to 0x0824C924 (candidate offset 0x2E6) and
0x0824C928 (0x22A) land INSIDE the candidate's run
window. The callee-abstraction hook only abstracts
targets outside the window, so the candidate executed
its own bytes at those offsets as the "callee", while
the original's identical calls were abstracted (the
original's targets lie outside its span). Patching the
candidate's in-window target bytes to NOPs flips the
case to the original's result, confirming the
mechanism.

Fix: the runners now also abstract the original's
external `bl`/`blx` immediate targets (computed from
the gen_band decode of the original span, targets
outside [lo, addr+span)) even when they fall inside
the candidate's window. Threaded through
`ae2_probe._run_vma`, `verify_dn.dn_run`,
`verify_dp.dn_run_cap`, `verify_dp.trace_run` (a
`callees` parameter; default None = prior behaviour)
and through `semantic_check_vma`, `directed_run_cap`
and `mine_cases`; `verify_dz.run_unit` computes the
set and records it as `window_callees` in the
adjudication entry.

Regression check (new tool `tools/collision_sweep.py`,
record `cwork/adjudication-eb-collision.json`): all
760 promoted records scanned (build + static check);
exactly **one** promoted record has window callees —
0x082115cc — and it re-verifies **PASS** in the
production configuration. No verdict changes.

## 3. TBH-extent pair (extent corrections proven)

Programme CO extent rule applied: adjudicate at the
corrected extent, prove, then correct the ledger.

- **0x0824c12c: size 602 → 1928.** At span 1928, under
  the §2 fix: std PASS (128/128), generic directed
  148+96 zero failures, window callees [0x0824C924,
  0x0824C928, 0x0824CA10], block coverage 19/166. The
  extent correction is proven; the record stays asm
  (coverage-partial): the 17-case TBH dispatch needs a
  bespoke corpus over its case indices and payload
  shapes, the named next step.
- **0x0828fb28: size 636 → 784.** At span 784: std
  PASS, generic 148+96 zero failures, block coverage
  19/53. Stays asm (coverage-partial); named next step
  a bespoke TBH dispatch corpus.

## 4. 0x08297810: indirect-callee model applied

The DZ named unblock was applied exactly as scoped:
`verify_ea.py` ENV_MODEL registers a `call_model` with
the `indirect` key sweeping return values [0, 1, 2, 3]
(the phase loop counts) and the direct callees
returning 0, applied identically to original and
candidate in every corpus and declared in the ledger
reason. Result: std PASS under the model, generic
directed 24+17 zero failures (reduced counts: generic
patterns rarely form valid two-phase states), bespoke
corpus 9 hand-built cases zero failures, block
coverage **47/49**. Stays asm (coverage-partial): the
two uncovered blocks are corpus gaps, not proven
unreachable — 0x082978F6 (the callback block) needs
r7 != 0 at phase exit with a nonzero callback pointer
installed, and 0x082979A4 is the phase-2
length-overflow fall-through. Named next step: extend
the bespoke corpus to those two gates.

## 5. Promotion: 0x082b506c

Bespoke steering (13 hand-built cases in
`verify_ea.py`) on top of the DZ-fixed build: std PASS
(128 cases), generic directed 148+96 zero failures,
bespoke 13 zero failures, block coverage **42/42** →
promoted to C-semantic. Source:
`src/unassigned/func_082b506c__082b506c.c`, proof text
in its header. No environment model (pure byte-table
transform over its argument buffer).

## 6. The ITSTATE suspects and the slow record

- **0x082f50a0**: std PASS under the guard (§1). Stays
  asm at 45/47: the two uncovered blocks (0x082F50F0,
  0x082F5398 — single-branch fall-throughs after the
  Duff's-device loop-exit compares) are gated on
  r8 == 0 / r6 == −1 remainder states and are NOT
  proven unreachable. Named next step: a bespoke
  corpus forming those remainder states. The candidate
  was never at fault and is unchanged.
- **0x082204f0**: std INCONCLUSIVE under the guard —
  the DZ suspicion (ITSTATE class) is **not
  confirmed**. No window callees (the §2 fix does not
  apply). Generic 146+56 zero failures; blocks 33/42.
  Trace evidence: the candidate spins ~2049 iterations
  in its entry loop while the original completes ~25k
  instructions overall — a genuinely divergent loop
  behaviour, not the phantom-predication signature.
  Named next step: per-block PC-sequence diff of the
  first divergence.
- **0x0830603e**: std INCONCLUSIVE under the guard —
  suspicion likewise **not confirmed**. No window
  callees. Generic 36+42 zero failures, seed-mined 1,
  blocks 53/69. Same named next step.
- **0x08289b0c** (EA's one adjudication): std PASS on
  three independent EB runs; generic case 107
  (candidate did not return where the original
  completed) persists unchanged under both harness
  fixes; the record has no window callees. Blocks
  43/60. Stays asm; named next step: trace generic
  case 107 to the first diverging block.

## 7. Sweep-construction fix (EA's sweep script)

EA's `itstate_sweep.py` re-ran records through
`verify_dz.run_unit` with only the SPAN registry
populated, silently dropping the lo overrides,
raised std caps and frame-relativization flags that
several promotions were proven under — the source of
the §1 divider-cluster artefacts. EB fixed the sweep
to build the union registries (LO_ALL / CAPS_ALL /
REL_ALL across verify_dy + verify_dz) before running.
Lesson recorded for future sweeps: a regression sweep
must replay each record's production construction, not
a default one; a sweep FAIL is a construction mismatch
until proven otherwise.

## 8. Coverage-partial batch and staging

25 further coverage-partial records were re-adjudicated
smallest-first under the fixed harness (the 24 of the
tranche list plus 0x081fdd20): all std PASS, generic
directed corpora zero failures, seed-mined cases where
found noted per record in `adjudication-ea.json`; none
reached full coverage, all stay with refreshed reasons
composed from the recorded runs. Notable: 0x081fdd20's
run records window callees [0x081FDE74] under the §2
fix (blocks 7/29).

Staging: `tools/stage_ea.py` run against both trees
(fork-rewrite and the work copy). Ledger record-diff
vs HEAD: exactly 33 records changed, all confined to
`c_conversion` plus the two declared `size`
corrections (§3). Both trees' ledgers are sha256-
identical after mirroring; `src/unassigned` identical;
name scrub over all touched files: 0 matches.

## 9. Remainder, scoped by class

Asm population after EA/EB: **215** (999-population).

- **Coverage-partial, corpora-clean** (the bulk,
  including this tranche's 32 stays): per-record
  bespoke steering at greater depth is the named step
  for each. Two are now precisely gated: 0x08297810
  (two named gates, §4) and 0x082f50a0 (two remainder
  states, §6). The TBH pair (§3) needs dispatch
  corpora over recovered extents — 0x0824c12c's 166
  blocks make it the largest single coverage target
  in the population.
- **Genuine-divergence class** (new this tranche):
  0x082204f0, 0x0830603e (std INCONCLUSIVE, generic
  clean, ITSTATE suspicion cleared) and 0x08289b0c
  (generic case-107 divergence). Each has the same
  named next step: first-divergence PC-sequence diff.
- **Harness-completion class**: 0x08297810's model
  landed (§4); no unmodelled members remain named.
- **ITSTATE class**: closed as a blocker — the guard
  is in the runners, the sweep is clean (§1), and the
  class's type record 0x082f50a0 now sits in the
  coverage-partial class.
- **TBH extent class**: closed — both members
  corrected and proven (§3).
- Untouched populations (unchanged): S705/S605
  tranches, the boot-region remainder, the 7 hook
  functions, the 9 Task U holds, the 3 Xtensa
  MagicPairing modules, and the out-of-census deep
  case 0x08252600. DY's justified stays (caller-frame
  fragments, non-returning fatal paths, the
  FP-protocol signature, the throughput stay
  0x0827A380) were not retried, per their records.

Tooling landed this tranche (all in
`decomp/cwork/tools/`): EA's `itstate_fix.py` (guard),
`itstate_probe.py`, `verify_ea.py` (SPAN_EA extent
registry, ENV_MODEL for 0x08297810, bespoke builders
for 0x08297810 and 0x082b506c); EB's collision fix
threaded through `ae2_probe.py`, `verify_dn.py`,
`verify_dp.py`, `verify_dz.py`; `collision_sweep.py`;
the `itstate_sweep.py` registry fix (§7);
`stage_ea.py`. Adjudication records:
`cwork/adjudication-ea.json`,
`cwork/adjudication-ea-sweep.json`,
`cwork/adjudication-eb-collision.json`.

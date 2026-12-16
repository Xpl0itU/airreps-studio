# RESULTS-EG — steering-synthesis tranche (Task EG, 2026-12-16)

First conversion tranche consuming the Task ED steering-synthesis
tool (`cwork/tools/steering_synth.py`) as the first pass on every
record; hand steering only for residual blocks. Relaxed
behavioural-equivalence standard; no assembly as a resting state;
every promotion individually verified on a fresh run; every stay
carries a mechanism or a named unblock.

Baseline (EE integration): 286 C-byte + 447 C-semantic + 209 asm +
57 unattempted = 999 (census tier), +4 labelled out-of-census.

**Result: 4 promotions. Totals after EG: 286 C-byte + 451
C-semantic + 205 asm + 57 unattempted = 999; raw ledger forms:
485 C-semantic (451 census + 30 in the identified/bounded tier +
4 labelled out-of-census).**

## 1. Item 2 — the two Task EE divergences, both root-caused

Both were harness/generator defects, not candidate defects. Both
fixes are general (not per-record), and both were regression-swept
over the exposed promoted population before the tranche's
adjudications were staged (see §4).

### 0x081e80fc — callee-abstraction re-entry (harness)

EE's bespoke corpus diverged: the candidate looped forever where
the original returns in 1,644 instructions. EE's named hypothesis
(a candidate frame-slot defect at the [sp+0x24] loop-cursor reload)
is **refuted**: the original's store (0x081e8166) and reload
(0x081e822a) map consistently to candidate `_frame + 916`.

Mechanism (watch-verified): the candidate executes a `bl` to callee
0x081e84ac whose return address (LR = 0x081e84ac) is itself a callee
entry (the original's own `bl #0x81e84ac` sits at 0x081e816c). The
runners abstract a callee visit by forcing PC ← LR; on the return
arrival at 0x081e84ac the abstraction fired again with the same
stale LR — an infinite PC ← LR self-loop (candidate hot PC
0x081e84ac ×285,434 of a 300,000 cap).

Fix: `ArrivalTracker` in `cwork/tools/itstate_fix.py`, wired into
all four runner chooks (`ae2_probe._run_vma`, `verify_dn.dn_run`,
`verify_dp.trace_run`, `verify_dp.dn_run_cap`): an in-window callee
visit is abstracted only on a genuine call arrival (previous
executed instruction is a bl/blx whose target is the visited
address); any other in-window arrival executes the window's own
instruction; out-of-window arrivals keep the established
always-abstract semantics.

Fresh adjudication (verify_eg.py): standard PASS (128), generic
148+96, bespoke 7/7, blocks 24/24. **Promoted.**

### 0x082eca14 — caller-memory zeroing + frame displacement

EE's bespoke corpus diverged on the return value: the original
calls callee 0x82ec7f4 twice and returns its second modelled value;
the candidate called once and returned 0. Per-call trace (orig vs
cand) showed the candidate skipping the first call's whole block:
its gate `(argH | sb) != 0` computed 0 because its argH slot read
0 where the original read the poked 7.

Two stacked defects:

1. **gen_band zeroed the caller-memory region.** The render model
   places incoming stack arguments at `_frame + FRAME_PAD` and
   above; the candidate's entry zeroing loop cleared the whole
   `_frame[2048]`, including that region — so a candidate could
   never read a caller-placed stack argument. Fix: gen_band now
   zeroes only the function's own frame extent `_frame[0,
   FRAME_PAD)`; the region at and above FRAME_PAD keeps
   harness/poked content (zeros unless formed, exactly as the
   original finds it). Comment in gen_band records the mechanism.
2. **Frame-base displacement.** The candidate's compiled frame is
   displaced by a constant delta (0x428 here, measured at the argH
   gate read: orig [sp+0x34c] vs cand [sp+0x43c] with frame bases
   0x518 apart) against the render model, so even with (1) fixed
   the argument addresses do not coincide. Remedy, declared
   per-record like DY's relativization: **frame-base alignment**
   (`SP_SHIFT` in verify_dz.py, applied by
   verify_dp.directed_run_cap to directed corpora only): the
   candidate runs with its stack base shifted by the delta; its
   final SP is normalised before comparison.

Fresh adjudication: standard PASS, generic 136+84, bespoke 5/5,
blocks 23/23. **Promoted.**

## 2. Item 1 — EE's 24 base-ladder stays, synthesis-first

Synthesis was run per record on its EE uncovered list (run budget
260 confirming runs per record; 24 records, ~5,900 confirming runs
in total). Synthesised cases were folded into each record's bespoke
corpus and the record re-adjudicated fresh (verify_eg.py). Hand
steering was applied only where synthesis left a closable residual
(two records).

### The field measurement (acceleration programme, first field use)

Per record: blocks the synthesiser's cases reached on the original
(orig-confirmed, from `cwork/synth-eg/<addr>.json`), and the
adjudicated coverage change (both-sides, EE → EG).

| record | EE blocks | synth reached | hand closed | EG blocks |
|---|---|---|---|---|
| 0x081d8aa8 | 6/34 | 9 | 0 | 15/34 |
| 0x081e87d8 | 21/50 | 0 | 0 | 21/50 |
| 0x081ec670 | 12/61 | 0 | 0 | 12/61 |
| 0x081f0f90 | 4/74 | 11 | 0 | 15/74 |
| 0x081fab14 | 4/69 | 0 | 0 | 4/69 |
| 0x08210bcc | 33/54 | 0 | 0 | 33/54 |
| 0x0821a874 | 13/58 | 0 | 0 | 13/58 |
| 0x0823e0a8 | 11/45 | 14 | 0 | 25/45 |
| 0x08246728 | 21/61 | 0 | 0 | 21/61 |
| 0x0824e3c8 | 14/38 | 20 | 0 | 18/38 |
| 0x0826bfb0 | 34/58 | 14 | 10 | **58/58 PROMOTED** |
| 0x08290670 | 13/41 | 6 | 0 | 19/41 |
| 0x0829c930 | 25/49 | 0 | 0 | 25/49 |
| 0x082a386c | 15/46 | 11 | 0 | 26/46 |
| 0x082aa388 | 9/45 | 2 | 0 | 11/45 |
| 0x082b3600 | 25/49 | 14 | 0 | 39/49 |
| 0x082c1650 | 21/39 | 16 | 2 | **39/39 PROMOTED** |
| 0x082c61cc | 25/42 | 2 | 0 | 27/42 |
| 0x082ca640 | 33/55 | 2 | 0 | 35/55 |
| 0x082d9840 | 33/50 | 3 | 0 | 36/50 |
| 0x082e87dc | 5/17 | 6 | 0 | 11/17 |
| 0x082f4b30 | 30/88 | 0 | 0 | 30/88 |
| 0x083540dc | 25/64 | 2 | 0 | 27/64 |
| 0x0835c668 | 21/52 | 1 | 0 | 22/52 |
| **total** | | **133** | **12** | **+129 adjudicated** |

Reading of the measurement:

- Synthesis produced cases for 16 of 24 records and reached 133
  previously-uncovered blocks on the original. 117 of those
  survived both-sides adjudication; hand steering closed 12 more;
  net adjudicated gain +129 blocks and 2 promotions.
- The 16-block gap between orig-confirmed reach (133) and
  both-sides survival (117) is entirely 0x0824e3c8 (§3): 15 of its
  17 synthesis cases form local stack state the candidate cannot
  be given, so they are original-only evidence.
- Zero-yield records (8) share the synthesiser's named ceilings,
  recorded per target in each `synth-eg/<addr>.json`: guarding
  conditions on loop-head provenance, two-level dereferences, and
  demand-page values the constraint miner cannot steer. The
  steepest instance is 0x081d8aa8: a single unsatisfiable edge
  (0x081d8aec, "no satisfying assignment" — argument-r1
  provenance, constant-folded) gates all 19 of its remaining
  blocks.
- Hand steering remains the tool for callee-return gates:
  0x082c1650's last two blocks and all ten of 0x0826bfb0's
  post-synthesis residuals were behind callee returns
  (0x82d287c, 0x8282c98 and chain) that synthesis does not model,
  plus formed memory (flash product table membership, a RAM
  counter at 0x142413fc). Both records promoted on hand cases
  derived from the nearest synthesis cases.

All 24 records: standard PASS, generic corpora zero failures
(figures per record in `cwork/adjudication-eg.json`; the
completion-bound corpora of 0x081e87d8, 0x081ec670 and 0x082f4b30
match their EE figures exactly — no regression).

### 0x0824e3c8 — formed-local cases are original-only evidence

15 of the 17 synthesis cases poke a formed LOCAL stack buffer
(the byte at the original's [sp+0x34] == 1 steers the entry gate
at 0x0824e446). The candidate's locals are a private `_frame`
array, zero-initialised at entry by construction (Task CO), so
the formed local state is unrepresentable for the candidate:
every such case diverges on frame placement alone (verified per
case: orig r0 = 0x08339008, cand r0 = 4 via the fall-through
gate). The 15 cases are excluded from the bespoke corpus
(`EXCLUDE` in verify_eg.py) and the record stays at 18/38 with
the mechanism in its ledger reason. Named unblock: a frame-poke
harness model that writes a case's formed local state into the
candidate's `_frame` after its entry zeroing. (Frame-base
alignment was tried first and is not the mechanism here: the
slot is a local, inside the zeroed extent, at any shift.)

## 3. Item 3 — EC §5 queue remainder (10 records, smallest first)

First adjudication for all ten (verify_eg3.py), synthesis-first
(base ladder → synthesis on the uncovered list → full run).

| record | base | synth cases | EG blocks |
|---|---|---|---|
| 0x08278ce0 | 30/40 | 8 | 37/40 |
| 0x083453c0 | 3/61 | 0 | 3/61 |
| 0x08306904 | 29/39 | 1 | 30/39 |
| 0x0829efb8 | 13/35 | 3 | 16/35 |
| 0x0827590c | 10/55 | 9 | 26/55 |
| 0x081f1460 | 7/61 | 13 | 22/61 |
| 0x0827ad60 | 18/56 | 0 | 18/56 |
| 0x082d3ab0 | 28/56 | 1 | 29/56 |
| 0x082208f4 | 6/42 | 20 | 26/42 |
| 0x081ffbf0 | 31/63 | 18 | 55/63 |
| **total** | | **73** | **+87 adjudicated** |

All ten: standard PASS and zero directed-corpus failures under
their declared rules. Notes:

- 0x081f1460's generic corpus exposed the Task DY frame-pointer
  class on first adjudication (case 1 returns a stack pointer
  differing by the constant frame delta 0x428); it is
  adjudicated under the declared frame-pointer relativization
  rule (registered in verify_eg3.py), under which all corpora
  compare clean and synthesis adds 15 blocks.
- 0x08278ce0 is 3 blocks from full; the residuals sit in a loop
  region no corpus case enters — their local gates are derived
  in its ledger reason, with entry-gate analysis of the
  0x08278eac loop as the named next step.
- 0x083453c0 (3/61) and 0x0827ad60 (18/56): synthesis yield 0;
  the uncovered populations are the deep-state class (seeded
  memory chains / loop provenance), named in their synth-eg
  target notes.

## 4. Regression sweeps for the two general fixes

Population derivation (mechanical, `cwork/tools/sweep_eg.py`):
promoted records exposed to either change — (A) candidate
references `_frame + N`, N ≥ 1024 (gen_band zero-bound), or
(B) original span contains an in-window call target or a recorded
window callee (ArrivalTracker).

- Sub-sweep A: 31 records — 6 standalone records re-run fresh
  through run_unit, all UNCHANGED; the other 25 are sub-entries
  of the multi-entry unit 0x0828a3dc, which was re-run as a unit:
  standard PASS, 131/131, unchanged
  (`cwork/adjudication-eg-sweep.json`).
- Sub-sweep B: 1 record (0x082115cc, the EB collision record):
  standard corpus PASS under the itstate_sweep construction
  (`cwork/adjudication-eg-sweep-b.json`).

No promoted verdict changed under either fix.

## 5. Remainder, by class

- Coverage-partial stays adjudicated in EG: 32 records (22 from
  item 1, 10 from item 3), each with fresh figures and a named
  next step in its ledger reason. Uncovered blocks concentrate
  in the synthesis-ceiling classes: loop-head provenance,
  two-level derefs, demand-page values, callee-return gates
  (hand-steerable at DZ depth, as 0x082c1650 / 0x0826bfb0
  show), entry-flag state (0x082e87dc), formed-local state
  (0x0824e3c8, needs the frame-poke harness model).
- The wider coverage-partial population beyond this tranche's
  36 records, the justified-stay classes (caller-frame
  fragments, non-returning fatal paths, 0x08305330,
  0x0827a380, 0x08252600 at 58/158, 0x0828fb28's TBH corpus,
  0x0824c12c's per-case gates), the S705/S605 tranches, the
  boot-region remainder and the small held populations are
  unchanged from RESULTS-EC §5 / RESULTS-EE scoping.

## 6. Staged files

- Ledger + `src/unassigned/` for 4 promotions and 32 refreshed
  stay reasons, staged by `cwork/tools/stage_eg.py` in both
  trees (record-diff on the 36 EG records: identical).
- `cwork/adjudication-eg.json` (36 fresh adjudications),
  `cwork/adjudication-eg-sweep.json` /
  `adjudication-eg-sweep-b.json` /
  `sweep-eg-population.json` (regression evidence),
  `cwork/synth-eg/` (34 synthesis outputs: 24 item-1 + 10
  item-3 records).
- Tooling: `verify_eg.py`, `verify_eg3.py`, `run_synth_eg.py`,
  `sweep_eg.py`, `stage_eg.py`, `builder_eg.py`,
  `trace_eg.py`, `trace_eg2.py`, `trace_eg2v.py`, `trace_eg3.py`
  (new); `itstate_fix.py` (ArrivalTracker), `verify_dp.py`
  (ArrivalTracker chooks, sp_shift), `verify_dn.py`,
  `ae2_probe.py` (ArrivalTracker chooks), `verify_dz.py`
  (SP_SHIFT registry), `gen_band.py` (zero-bound) — changed.

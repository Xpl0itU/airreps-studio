# C-conversion programme — Tranche 2 results (Task AR, 2026-12-13)

The 32–127 byte band of the 999 byte-identical promoted functions.
Tooling: `cwork/tools/gen_band.py` (generator), `ae2_probe.py` (ladder,
patched for per-candidate `returns_value`), `verify_band.py`
(adjudication), `stage_band.py` (landing). Machine record:
`cwork/results-band2.json` + `cwork/adjudication-band2.json` +
`cwork/dispositions-band2.json`; staged list `cwork/staged-band2.json`.

## Tranche census

The band holds 170 byte-identical functions. 8 already carried
`c_conversion` records from AE2, leaving **162 targets**. A scoping
correction to AE2's label: this is not a leaf band — only 10 of the
170 are leaves. Of the 162 targets: 151 make calls (546 BLs, ~3.4 per
function), 139 push frames, 111 have back-edges, 22 have IT blocks,
none has a tbb/tbh jump table.

- Candidates generated: 161 (SIM backend 161, NAT backend 25 after
  restrictions). 1 function (dynamic stack frame: `sub.w sp, sp, r3`
  + `mov sp, r7`) is unsupported by construction and stayed asm.
- Ladder outcome: **0 C-byte, 136 C-semantic, 25 asm** (incl. one
  unproven, see 0x0827a380 below).
- Adjudication (128-case re-run + basic-block coverage of the
  original, AE2 discipline): of 153 adjudicated, 94 confirmed
  C-semantic, 12 confirmed with the frame-address caveat, 47
  downgraded to asm on coverage. A full-set coverage recovery pass
  (328 cases) rescued 12 of the 59 initial downgrades.
- One further conversion (0x083062e0) rests on a hookless
  full-system differential (below).
- **Final: 107 C-semantic, 0 C-byte, 55 asm** — 162 ledger records
  (`by: "Task AR"`), 107 source files landed in `decomp/src/`.

Asm breakdown (55): 45 coverage downgrades (semantic PASS, ≥1 basic
block unexercised by a 328-case coverage set; uncovered blocks named
in each record), 2 coverage-unmeasurable (Unicorn segfaults executing
the original under the coverage set: 0x08279fc0, 0x08295ff8 — both
semantic PASS at 128 cases), 6 differential-INCONCLUSIVE (two
deliberate non-returning fatal hangs 0x08267dd4/0x08267e20; three
loops unbounded under seeded inputs 0x0826e178/0x08279c4c/0x0827a318;
one that faults on all synthetic inputs because its argument must be
a valid object, 0x08281ef2), 1 structurally unprovable scan
(0x0827a380), 1 ungenerated dynamic frame.

## Programme totals against the 999

| | AE2 close | after Tranche 2 |
|---|---|---|
| C-byte | 150 | 150 |
| C-semantic | 16 | **123** |
| proven asm | 3 | 58 |
| unattempted | 830 | **668** |

(Counts are ledger `c_conversion` records: 331 total.)

## Per-compiler rates: this band vs the easy tranche

Byte-identical rate in this band: **0/160 for every compiler at every
opt level** (GCC 13.2.1, GCC 15.2.1, system clang, LLVM-ET 19.1.5) —
against 88.2 / 87.6 / 83.4 / 83.4 % in the ≤24 B tranche. The
byte tier collapses exactly where AE2's FEASIBILITY.md predicted:
once a function makes calls and carries control flow, free compilers
do not reproduce the original codegen byte-for-byte on this corpus.
The semantic tier carries the band instead: the winning build was
gcc13@-Os for all 136 ladder winners (the ladder tries it first; the
SIM candidates' structure is compiler-insensitive, so first-pass
wins are expected, not evidence of GCC superiority at this tier).

## Generator extensions (gen_band.py)

AE2's `gen_bulk.py` handled straight-line ≤24 B leaves. Tranche 2
needed a real CFG builder plus two backends:

- **CFG builder**: worklist disassembly following control flow only
  (literal pools inside the span are never decoded as code), block
  splitting, successor computation, IT-state reconstruction.
- **SIM backend** (the workhorse, 161 candidates): register-file
  simulation C — locals for r0–r12/lr and CPSR flags, basic blocks as
  goto labels, frame slots in a local array with compile-time
  sp-delta tracking per block (a delta mismatch at a join is
  Unsupported, not a silent error), calls abstracted exactly as the
  VMA runner abstracts them.
- **NAT backend** (25 candidates): natural-expression C restricted
  to forward-only schemas (linear + calls/stores, conditional
  returns, one if/else diamond). Raises Unsupported on IT blocks,
  back-edges, stack-slot access, register-amount shifts, adc/sbc,
  ldm/stm, writeback addressing.

Pattern families added: loops with back-edges, multi-way branches,
frame-slot locals, post-indexed and scaled-index addressing,
ldrd/strd, bfi/ubfx, mrs/cpsid, IT blocks with flag latching.

## Candidate bugs found, and their dispositions

Three genuine generator bugs, each found by an original-vs-candidate
divergence and fixed in the generator (never in the model):

1. **Dropped index scale** (9 functions): wide-encoding scaled-index
   loads/stores carry the shift in capstone's operand `shift` field,
   not `mem.lshift`; reading only lshift silently dropped the scale.
   Exposed by 0x0827a380's table search.
2. **IT conditions not propagated**: gen_band decodes one
   instruction at a time, so capstone never propagated IT conditions
   and both arms rendered unconditionally (0x082954dc stored the
   wrong byte). Fixed with an IT state machine over the decoded map;
   conditions live in a side table because assigning to a capstone
   Insn's `.cc` does not stick.
3. **IT flag latching**: an S-flag arm must not change whether later
   arms execute; the SIM backend now snapshots flags at the IT
   instruction (0x0821ff1c). NAT refuses IT functions outright.

Two model artifacts, recorded rather than tuned away:

- **0x083062e0**: in the callee-abstraction runner, the original's
  `ldr r3, [sp, #8]` after the abstracted call is dropped, so the
  original appears to store through a stale error-code value while
  the (faithful) candidate stores through the reloaded pointer.
  Hookless execution with real callees executes the ldr on both
  sides and they agree exactly (6/6 cases, all gated state). The
  conversion stands on that proof, documented in its header.
- **Pipeline-check scratch divergences** (0x082339f8, 0x082950f2,
  0x0829572c): the leaf pipeline check compares r1–r3, which the
  AAPCS does not gate. The first two re-verified clean under the VMA
  check with full coverage and converted. 0x0829572c also passes the
  VMA check but covers only 8/16 blocks, so it stayed asm.

## Outlook for the remaining bands

668 unattempted: 367 in the <32 B residue (the 25–31 B slice AE2 did
not reach), 47 at 128–255 B, 37 at 256–511 B, 221 at ≥512 B. The
SIM backend has no size assumption — it is CFG-driven — so the same
pipeline applies; what scales against us is not translation but
proof: path counts grow, and the coverage discipline (not the
ladder) is now the binding constraint, as this tranche's 45 coverage
downgrades show. Named follow-ups, in expected-value order:

1. **Callee-return-steered coverage cases** — most unexercised
  blocks sit behind branches on a callee's return value, which the
  abstraction pins to the call-site r0. Steering it over a small
  value set is the direct route to recovering most of the 45.
2. **A valid-object seed family** for functions like 0x08281ef2,
  whose arguments must point at structured objects.
3. **Coverage-runner robustness** — Unicorn segfaults on two
  originals' wild-pointer paths; until that is understood, those
  functions can be semantically proven but never coverage-proven.
4. The ≥512 B band will additionally need the case budget reviewed:
  328 coverage runs of a long function is the dominant cost of this
  tranche's pipeline (the full adjudication took ~5 machine-hours
  across parallel workers on this VM).

MODULES.md was re-rendered from the current `src/modules.json` as
part of this landing: 1012 mapped functions/views — known 3,
evidence 26, locality 249, unassigned 734 (the Task Q-era counts,
454 mapped, were stale).


## Task CA addendum — coverage recovery (2026-12-14)

AR's follow-up #1 (callee-return-steered coverage cases), #3
(coverage-runner robustness) executed. Tooling:
`cwork/tools/steer_recovery.py` (worker) + `steer_driver.py`
(subprocess-per-function driver) + `stage_recovery_ca.py`
(landing). Machine record: `cwork/adjudication-recovery-ca.json`;
staged list `cwork/staged-recovery-ca.json`; AR baseline
uncovered sets in `cwork/baseline-uncovered-ca.json` (from
`recovery-results.json`).

### Method

The steered runner is an `ae2._run_vma` twin whose code hook, on a
call exit, writes a planned value into r0 before resuming at LR.
Two soundness rules for plans, both learned from manufactured
divergences during this task and verified by exit-log forensics:

- A plan is a model of callee behaviour, so a steered value may
  depend only on the callee target and that target's occurrence
  count — never on the global exit index. (An index-cycled plan
  produced a false FAIL on 0x08295ff8: original and candidate
  legitimately differ in exit sequence — the original tail-branches
  to a continuation the candidate's epilogue absorbs.)
- Steering applies at call exits: a bl/blx exit, or any transfer
  to a target in the function's callee set (the original's bl/blx
  targets). GCC -Os compiles a candidate's final
  `return ext_T(...)` to a tail branch while the original makes
  the same call with bl; both forms must receive the same return
  value (false FAILs on 0x0826bbec and 0x082954dc before this
  rule). A tail transfer outside the callee set is a shared
  continuation, never steered.

Directed plans come from a register-provenance analysis
(call-site / argument / memory-load / const tags) over a shortest
CFG path to each uncovered block, proposing steering values,
argument overrides, or initial-memory pokes; a hill-climbing pass
then searches combinations of per-proposal candidates (Phases
B/C rotate one candidate index across all proposals together,
which cannot express conjunctions). Promotion discipline is
unchanged: full block coverage of the original (AR 328-case set ∪
steered runs) AND differential agreement under steering on every
contributing case plus identity/random plan sets (≥6 compared),
compared on the AAPCS-observable state; verify_band's
frame-address caveat is recognised with a constant-delta test.

### Segfault diagnosis (follow-up #3)

The coverage runner segfaulted inside Unicorn 2.1.4 on
0x08279fc0 / 0x08295ff8. Root cause, isolated to a single case
(0x08279fc0 case 68 of the recovery set): the function's seeded
paths store through a NULL-derived pointer (r2=0 → the callee
argument struct pointer is 0 → `strh r7, [r4, #-2]` writes at
0xFFFFFFFE), so the runner's demand-mapping hook maps the page at
0xFFFFF000 — the last page of the 32-bit space, whose end wraps —
and Unicorn handles that edge inconsistently, corrupting native
state; the process then segfaults in a later `emu_start`,
sometimes many cases later (which is why the crash looked
nondeterministic). Fix, in the steered runner only (no existing
check weakened): the demand hook refuses pages ≥ 0xFFFFF000 and
the access faults like any other declined mapping, ending the
run as a non-completing case; on hardware that range is system
space, never RAM, so the guard is also the more faithful model.
With the guard, both functions' full 328-case sets run to
completion in one process (case 68 ×20 repetitions included).

### Outcome

- **33 of the 45 coverage downgrades recovered** to C-semantic
  (35 staged files incl. the segfault pair). 12 stay asm on
  coverage alone — every one of the 12 has a *passing* steered
  differential; no genuine steered FAIL exists in the final
  record (the two apparent FAILs were the plan artifacts above).
- **Both segfault functions recovered.** 0x08279fc0: the guarded
  328-case set alone covers all 7 blocks. 0x08295ff8: the guarded
  set leaves only 0x829600a (the callee-returns-0 error path);
  steering ext_08281ef2 → 0 covers it.
- Frame-address caveat: 0x08277490 recovered with the caveat
  (7 cases, constant delta 0x418); 0x0826c5e0's steered
  differential is likewise caveat-clean (delta 0x418) but two
  blocks remain unexercised, so it stays asm on coverage.
- The 12 remaining, per function (blocks still unexercised;
  gating from the provenance analysis): 0x081fa540 (0x81fa58e —
  three struct bytes at 0x142318b6..b8 AND a callee return in
  conjunction; hill-climb did not find the combination),
  0x081faf9c (0x81fafb6 — two memory bytes + one
  unknown-provenance branch), 0x0820cb74 (0x820cb82 — argument
  r1 in a combination the directed values did not satisfy),
  0x0826c5e0 (0x826c63a, 0x826c63c — memory word at 0x1424142c
  + argument r1), 0x082750e0 (0x8275106 — two memory words),
  0x08275c98 (0x8275cee — three callee returns + a seeded-memory
  load at a non-constant address), 0x082776ec (0x827771a —
  argument r1 + callee return), 0x0827cd28 (0x827cd66 —
  argument r0 + callee return + seeded load), 0x0828dbe8 (five
  blocks — a seeded-memory list walk: the blocks sit behind
  next-pointers read from seeded RAM at non-constant addresses;
  this is the valid-object seed family of AR follow-up #2, not
  steering), 0x08295454 (0x8295460 — argument r0 + seeded load),
  0x0829598c (0x82959de — flags provenance leaves the analysed
  span + seeded load + argument r1), 0x08296754 (0x829677c —
  constant-folded condition + memory word at 0x832e324).
  Steering tried for each: per-block directed plans (all
  proposals on the path, 3 candidate rotations), constant /
  per-target / per-occurrence generic plans, identity over the
  base families, and the hill-climbing combination search —
  exact plan sets and run counts are in the machine record.

### Programme totals after Task CA

| | AE2 close | after Tranche 2 | after Task CA |
|---|---|---|---|
| C-byte | 150 | 150 | 150 |
| C-semantic | 16 | 123 | **158** |
| proven asm | 3 | 58 | **23** |
| unattempted | 830 | 668 | 668 |

MODULES.md was re-rendered as a check: no change (its counts
derive from src/modules.json, which this task does not touch).

### Per-function record

| address | blocks | verdict | still uncovered | diff compared | notes |
|---|---|---|---|---|---|
| 0x081fa448 | 6 | recovered C-semantic | — | 15 |  |
| 0x081fa540 | 9 | stays asm: coverage incomplete | 0x81fa58e | 14 |  |
| 0x081faf9c | 8 | stays asm: coverage incomplete | 0x81fafb6 | 10 |  |
| 0x081fe83c | 5 | recovered C-semantic | — | 15 |  |
| 0x081ff1cc | 4 | recovered C-semantic | — | 14 |  |
| 0x081ff2b0 | 4 | recovered C-semantic | — | 15 |  |
| 0x0820cb74 | 4 | stays asm: coverage incomplete | 0x820cb82 | 14 |  |
| 0x08211064 | 14 | recovered C-semantic | — | 18 |  |
| 0x082173c8 | 6 | recovered C-semantic | — | 15 |  |
| 0x08219dd4 | 7 | recovered C-semantic | — | 17 |  |
| 0x0821e0f4 | 11 | recovered C-semantic | — | 15 |  |
| 0x0821ff74 | 4 | recovered C-semantic | — | 15 |  |
| 0x08265300 | 4 | recovered C-semantic | — | 15 |  |
| 0x0826bbec | 6 | recovered C-semantic | — | 15 |  |
| 0x0826c5e0 | 9 | stays asm: coverage incomplete | 0x826c63a, 0x826c63c | 15 |  |
| 0x08270a28 | 7 | recovered C-semantic | — | 15 |  |
| 0x08271234 | 6 | recovered C-semantic | — | 15 |  |
| 0x0827167c | 14 | recovered C-semantic | — | 10 |  |
| 0x082717c8 | 7 | recovered C-semantic | — | 16 |  |
| 0x08272104 | 3 | recovered C-semantic | — | 15 |  |
| 0x08273b50 | 3 | recovered C-semantic | — | 15 |  |
| 0x08274bc8 | 8 | recovered C-semantic | — | 15 |  |
| 0x082750e0 | 4 | stays asm: coverage incomplete | 0x8275106 | 14 |  |
| 0x0827539c | 4 | recovered C-semantic | — | 15 |  |
| 0x08275c34 | 11 | recovered C-semantic | — | 15 |  |
| 0x08275c98 | 8 | stays asm: coverage incomplete | 0x8275cee | 16 |  |
| 0x08277440 | 7 | recovered C-semantic | — | 15 |  |
| 0x08277490 | 5 | recovered C-semantic | — | 15 | frame-address caveat (delta 0x418, 7 cases) |
| 0x082776ec | 5 | stays asm: coverage incomplete | 0x827771a | 14 |  |
| 0x08279140 | 7 | recovered C-semantic | — | 15 |  |
| 0x08279fc0 | 7 | recovered C-semantic | — | 14 | segfault pair: guarded 328-case set left nothing uncovered |
| 0x0827cd28 | 14 | stays asm: coverage incomplete | 0x827cd66 | 14 |  |
| 0x08281af0 | 7 | recovered C-semantic | — | 15 |  |
| 0x08282b50 | 7 | recovered C-semantic | — | 15 |  |
| 0x08282cb4 | 9 | recovered C-semantic | — | 15 |  |
| 0x0828dad4 | 10 | recovered C-semantic | — | 15 |  |
| 0x0828dbe8 | 8 | stays asm: coverage incomplete | 0x828dbfc, 0x828dc18, 0x828dc22, 0x828dc28, 0x828dc30 | 14 |  |
| 0x0829271c | 9 | recovered C-semantic | — | 15 |  |
| 0x08295454 | 5 | stays asm: coverage incomplete | 0x8295460 | 14 |  |
| 0x082954dc | 4 | recovered C-semantic | — | 15 |  |
| 0x082956ac | 5 | recovered C-semantic | — | 15 |  |
| 0x0829572c | 16 | recovered C-semantic | — | 17 |  |
| 0x0829598c | 13 | stays asm: coverage incomplete | 0x82959de | 8 |  |
| 0x08295d64 | 10 | recovered C-semantic | — | 17 |  |
| 0x08295e70 | 5 | recovered C-semantic | — | 15 |  |
| 0x08295ff8 | 3 | recovered C-semantic | — | 15 | segfault pair: guarded 328-case set left ['0x829600a'] uncovered |
| 0x08296754 | 6 | stays asm: coverage incomplete | 0x829677c | 14 |  |

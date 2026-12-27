# RESULTS-IE — fw-opt pass over the hot×grown top 10 (Task ID §5 order)

Phase 4's first real fw-opt iteration pass, run under
RESULTS-IB's design and §4 keep/discard rule (audio loop
spec §4): a variant is kept only when the daemon verdict
holds at the same form tier (0 failures, comparable and
coverage ≥ the baseline figures) AND build bytes strictly
decrease. All adjudication ran through fw-opt on the
ae2run daemon (the chain guard refuses Python
adjudication); every fw-opt run reported
`tree_restored: true`. Per record, in ID's order: the
config sweep first (every compiler/flag combo not in the
record's recorded config — all 10 records stand at
gcc13@-Os, so gcc15@-Os, gcc13@-O2, gcc15@-O2,
llvm-et@-Os), then, only where no config shrank the
record and the render showed clear excess, ONE
hand-written source variant. No record got more than
that. Population check: none of the 10 sources is in
IB §6's refused class (all entries are `fn_<addr>`).

## §1 The sweep-level outcome: llvm-et@-Os is not applicable

The llvm-et@-Os run aborted on its first record
(`complete: false`, 0 rows): clang rejects the standing
chain recipe's GCC-only flag
`-fno-isolate-erroneous-paths-dereference` — the exact
class RESULTS-IC §5 recorded for 0x0824fe24. Under the
standing recipe, llvm-et@-Os is therefore not a lever
for any of the 10 (the brief's "where the source's flags
allow": they do not). Recorded once here rather than
per row; the run's table is `fw-opt-ie-llvm-Os-table.json`.

## §2 Full table — all 10 records, every lever

Baselines are fw-opt's own measurement under the
recorded config (gcc13@-Os); every variant row in every
run held verdict, comparable, failures and blocks
exactly equal to its baseline — only bytes moved.

| # | address | baseline (gcc13@-Os) | gcc15@-Os | gcc13@-O2 | gcc15@-O2 | source variant | decision |
|---|---|---|---|---|---|---|---|
| 1 | 0x081e6378 | C-sem, 103 cmp, 0 f, 8/8, 180 B | 184 B discard | 188 B discard | 204 B discard | **124 B keep** (gcc13@-Os) | **KEEP — source variant, −56 B** |
| 2 | 0x081e6658 | C-sem, 36 cmp, 0 f, 6/6, 296 B | **292 B keep** | 316 B discard | 312 B discard | not tried (config shrank it) | **KEEP — gcc15@-Os, −4 B** |
| 3 | 0x082665ee | C-sem, 9 cmp, 0 f, 9/9, 204 B | **202 B keep** | 232 B discard | 248 B discard | not tried (config shrank it) | **KEEP — gcc15@-Os, −2 B** |
| 4 | 0x081cee50 | cov-partial, 45 cmp, 0 f, 3/6, 90 B | 90 B no-change | 100 B discard | 100 B discard | not tried (see §3) | **DISCARD — no keep** |
| 5 | 0x0830a0c0 | C-sem, 35 cmp, 0 f, 1/1, 34 B | 34 B no-change | **28 B keep** | 28 B keep | not tried (config shrank it) | **KEEP — gcc13@-O2, −6 B** |
| 6 | 0x081cf478 | C-sem, 36 cmp, 0 f, 3/3, 52 B | 52 B no-change | 52 B no-change | 52 B no-change | **20 B keep** (gcc13@-Os) | **KEEP — source variant, −32 B** |
| 7 | 0x08308e80 | C-sem, 35 cmp, 0 f, 1/1, 34 B | 34 B no-change | **28 B keep** | 28 B keep | not tried (config shrank it) | **KEEP — gcc13@-O2, −6 B** |
| 8 | 0x081e9310 | C-sem, 35 cmp, 0 f, 1/1, 42 B | 44 B discard | **40 B keep** | 48 B discard | not tried (config shrank it) | **KEEP — gcc13@-O2, −2 B** |
| 9 | 0x08309fb0 | C-sem, 35 cmp, 0 f, 1/1, 34 B | 34 B no-change | **28 B keep** | 28 B keep | not tried (config shrank it) | **KEEP — gcc13@-O2, −6 B** |
| 10 | 0x0830a390 | C-sem, 35 cmp, 0 f, 1/1, 34 B | 34 B no-change | **28 B keep** | 28 B keep | not tried (config shrank it) | **KEEP — gcc13@-O2, −6 B** |

Totals: **9 keeps of 10 records, −120 B** of candidate
bytes (56 + 32 from the two source variants; 32 from the
seven config keeps). Where gcc13@-O2 and gcc15@-O2 tied
at 28 B (rows 5, 7, 9, 10), gcc13@-O2 is the recorded
config. Raw tables: `fw-opt-ie-gcc15-Os-table.json`,
`fw-opt-ie-gcc13-O2-table.json`,
`fw-opt-ie-gcc15-O2-table.json`,
`fw-opt-ie-src-table.json` (+ `.md` twins); jobs:
`fw-opt-ie-*.json`; keeps of record:
`fw-opt-ie-keeps.json`; payload:
`adjudication-ie.json` (9 entries, form unchanged —
all C-semantic before and after).

## §3 The two source variants, and the one record with no keep

- **0x081cf478 (52 → 20 B).** The render's observable
  behaviour is one tail call with shuffled/masked
  arguments; its frame saves and register prelude are
  scaffolding. Variant (`decomp/cwork/ie-variants/
  fn_081cf478.c`, staged to `decomp/src/app/081c/
  app_fn_081cf478.c`): the single call as plain C.
  Held exactly: 36 comparable, 0 failures, 3/3.
- **0x081e6378 (180 → 124 B).** The render's per-cmp
  int64 flag models and frame save/restore of r4–r6
  are the excess. Variant transcribed block by block
  from the render (both 0xDEADBEEF return paths, the
  0x14206EB4 + a0·28 table path). Held exactly:
  103 comparable, 0 failures, 8/8.
- **0x081cee50 — no keep, by the rule, not by the
  numbers.** fw-opt's standing recipe measures this
  record's own baseline as coverage-partial (45
  comparable, 3/6), below its ledger standing
  (C-semantic; FR header: 128-case extended PASS, 6/6)
  — the IB §6 / HG config-sensitivity class: the
  harness reports what its recipe measures and never
  rewrites a standing. No config shrank it (90 B at
  best), and no source variant was attempted: coverage
  under this recipe is a property of the chain's formed
  cases, not of the candidate source, so a variant
  cannot lift the record to its standing figures here
  and the §4 keep rule (≥ standing comparable/coverage)
  cannot be certified by this harness. Recorded as a
  discard with the standing untouched.

## §4 Gates (Ship-It)

- (a) Figures vs raw output: every figure in §2 is
  re-derived from the five fw-opt table JSONs; all
  four completed runs report `complete: true` and
  `tree_restored: true`, the llvm run reports
  `complete: false` with the clang error (§1).
- (b) Counts re-derived: 10 records attempted, 9 keeps
  (7 config + 2 source), 1 no-keep; byte deltas sum to
  −120 B; payload carries exactly the 9 keeps.
- (c) Staged sources syntax-checked as a set:
  `arm-none-eabi-gcc -fsyntax-only` PASS on both
  staged files; each staged file is byte-identical
  (cmp) to the variant file fw-opt measured.
- (d) Name scrub: 0 matches for the maintainer's
  personal name across all IE artefacts.
- (e) Confinement with keeps staged:
  `build_segment.py --model 865 --baseline custom`
  reports `confinement_pass: true`; built sha256
  3996c307… equals RESULTS-IC's standing build of
  record — neither source-variant record is
  segment-placed, and config keeps change no shipped
  source, so the segment build is unmoved, as expected.
  Discards restored: fw-opt restored and byte-verified
  the shipped source after every variant (its own
  `tree_restored` check, all runs).

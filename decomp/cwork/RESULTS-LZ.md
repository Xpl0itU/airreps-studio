# RESULTS-LZ — Task LZ: per-function differential tester

Date: 2026-12-28/29. The maintainer's directive (2026-12-28):
"add a way to test individual functions so they behave like
their C counterpart" — and, in the same message, the Rust
port's remit widened to optimising and fixing buggy/broken
code, with existing and future code reviewed that way. The
gap the tester addresses is proven by Task LO: two Rust
ports (0x083439e0, 0x0834615c) held exact-hold standings yet
diverged on boot-exercised paths their gate corpora never
presented. §4 states precisely what this tester does and
does not say about those two records.

## 1. Deliverables

- `decomp/cwork/tools/fn_diff_test.py` — the tester. One
  record address (or a `--list` file of them) in; per
  function, a verdict (IDENTICAL / DIVERGENT with the
  minimised failing case(s) / UNTESTABLE with the named
  reason) plus comparable-case counts per corpus, as JSON
  (`--out`) and one summary line per function on stdout.
- `emulator/fn_diff_harvest.ts` — the corpus-(c) harvester:
  boots a package in the TS emulator and snapshots the
  register file (r0..r12, sp, lr) and the readable memory
  windows around the stack pointer and the pointer-valued
  argument registers at each entry into a target function,
  deduplicated by argument-register signature.
- `decomp/cwork/tools/test_fn_diff.py` — JR-style tests
  (§5).
- Evidence under `decomp/cwork/lz/`: `harvest-boot.json`
  (boot harvest over LO's admissible-set package),
  `convicted-and-seeded.json` (the two convicted records +
  the one boot-executed placed record, all corpora),
  `controls-{1,2,3}-report.json` (the 11 control records),
  `batch24.json` / `controls-*.json` (the named sets).

## 2. Design

Three implementations per record: the stock bytes (from
the chain image), the C candidate, and the Rust port.
Record resolution is automatic: size and build recipe from
the ledger (recipe parsed from the standing proof), the
Rust port from the name registry / `src/rust`, and the C
counterpart from the tree — or, for ports whose keeps
removed the C source of record (IR4 onward), recovered
from git history into `decomp/cwork/lz/csrc/` (the two
convicted records' C sources were recovered exactly this
way). A record with no C counterpart in tree or history,
or no Rust port, is UNTESTABLE with that reason.

Three corpora:

- **(a) The gate corpus** — the chain's own formed +
  steered adjudication (`gi_formed.adjudicate_sized`, the
  fw-opt driver configuration), run per leg. This is the
  corpus the record's standing rests on; the tester
  re-derives it rather than trusting the recorded figures.
- **(b) Directed boundary cases** — built from
  `ft_formed.derive`'s argument structure over the
  existing case-formation machinery (`ft_formed.build_case`;
  inputs extended, no second generator): scalar-field
  boundary values (0, 1, 2, width-max, width-max−1,
  sign-bit) one at a time; each pointer field nulled;
  argument-register sweeps over `scalar_arg_values` plus
  threshold values (0x14/0x15 among them); and stack-window
  gradient cases — every word in the ±2048 B frame window
  around the modelled entry SP filled, self-addressed or
  with distinct pointers into a position-filled scratch
  image — crossed with small values of each argument
  register. The gradients model leftover caller stack, the
  state class the formed profiles never present.
- **(c) Trace-seeded cases** — entry states harvested from
  a real boot (the harvester above), replayed as seeded
  cases (harvested registers; harvested memory windows as
  pokes, restricted to the RAM ranges the pair model can
  seed — SRAM / sysram / scratch — with dropped chunks
  counted). Per record: a record the trace never enters is
  UNTESTABLE-for-(c), stated; a record absent from the
  harvest is reported absent. Neither is silent.

Execution and adjudication: every case runs through the
chain's per-case runner (`ft_formed.run_case`), which
adjudicates in the native ae2run daemon. The tester
orchestrates and reports only; it never adjudicates in
Python (the Task JR settlement; no ground-truth mode is
used anywhere in this task). Comparisons are
candidate-vs-stock per case (the daemon pair job's native
shape); a Rust-vs-C divergence is a case on which exactly
one candidate passes against stock. Both candidates run a
case under the SAME case id — the daemon seeds its
RAM-window fills from the case id, so different ids would
be different inputs, not two runs of one case (this was a
real bug in the first LZ run; see §6). Divergent cases
are minimised greedily (drop overrides, simplify the
register value toward 0/1, halve the poke set) while the
divergence persists. Cases on which both candidates fail
against stock identically are counted separately as
joint-fail — agreement between the candidates, disagreement
with stock, a C-side finding, not a Rust-vs-C divergence.

## 3. Acceptance evidence

### 3.1 The convicted pair, as they stood at conviction

The ports tested are the pre-fix ports in the tree (Task
LX's repairs had not landed when these runs were made;
the C counterparts were recovered from git history by the
tool itself).

| record | corpus (a) | corpus (b) | corpus (c) | verdict |
|---|---|---|---|---|
| 0x083439e0 | 18 comparable, 0 div | 27 comparable, 0 div | untestable: trace never enters | IDENTICAL |
| 0x0834615c | 35 comparable, 0 div | 62 comparable, 0 div | untestable: trace never enters | IDENTICAL |

Corpus (a) reproduces both standings exactly (18 and 35
comparable, 0 failures, both legs) — the tester is reading
the same gate the standings rest on. §4 states how this
differs from LO's boot evidence, and why.

### 3.2 Trace-seeded proof (corpus (c) exercised)

0x08267e78 is the one placed record LO's entry attribution
shows the boot actually executing (entered once, cycle
14,072,862, from 0x08268227). The harvester captured that
entry: cycle 14,072,862, r0..r3 = 0x13, 0x5, 0x8a3, 0x5 —
the same cycle LO recorded. Replayed as a seeded case:
**1 comparable, IDENTICAL**. Full record: corpus (a) 114,
(b) 130, (c) 1 — 245 comparable, IDENTICAL.

### 3.3 Controls

11 known-good placed ports drawn from LO's admissible
226 (the first 11 of the named set with a registry Rust
source and census size ≤ 220 B): **all IDENTICAL** —
corpus (a) 717 comparable, corpus (b) 969 comparable,
0 divergent, 0 joint-fail. Per-record figures in
`controls-{1,2,3}-report.json`.

### 3.4 Batch

The named batch set is the 14 records above (2 convicted
+ 1 trace-seeded + 11 controls), run with all three
corpora and the boot harvest. Tallies: **14 IDENTICAL,
0 DIVERGENT, 0 UNTESTABLE overall**; comparable cases
(a) 884, (b) 1,188, (c) 1 — 2,073 total. Corpus (c) is
untestable for 13 of the 14, each stated (11 absent from
the 3-target harvest, 2 never entered); the full 226 was
not run — box contention (1.5 shared cores, several
tranches' daemons resident) put a full-corpus-(a)+(b)
pass over 226 records outside this run's budget, and the
subset is stated rather than the run silently shortened.

## 4. How this differs from LO's boot evidence (stated precisely)

For the two convicted records the tester reports
IDENTICAL on every case the pair model can express, and
corpus (c) cannot be built: an entry harvest over the
admissible-set boot, extended to any offset inside either
span (256 B windows), records **zero entries into either
span in the entire 50M-cycle boot**. The boot never
executes these functions at all — yet placing their ports
changed the boot's outcome (LO §4.6/§4.7, singleton-proven).
The divergence therefore does not live in the functions'
entry-state → exit-state behaviour, which is the only
space a per-function pair test can sample. It lives in
what placement does with the spans' bytes outside the
functions' own execution — the spans are consumed some
other way at boot (as data, or as a neighbour's literal
pool; the fault signatures — a called pointer fetched
from the span's range in one, a 0xffffffff word read in
the other — are consistent with pointer-valued words
being read out of the spans), and the pair model, which
runs each span as code from its own entry under a
relativized frame, has no axis on which to express that.

Two further model boundaries were measured while building
corpus (b), both worth recording because the gate corpora
share them:

- A difference confined to the frame a function leaves
  for its callee is not observable: mutating the C
  candidate of 0x0834615c to write `count << 3` instead of
  `count << 2` into the descriptor word at frame+908
  passes every corpus-(b) case — the callee is abstracted
  in the pair job, and the frame is the callee's input,
  not the function's compared output.
- The stack-gradient cases (§2) cannot distinguish frame
  geometries: the pair model places both candidates at
  the same entry SP and relativizes the frame in the
  compare, so a frame-relative read at a
  geometry-dependent slot sees identical modelled
  content on both sides. The boot divergence class that
  depends on absolute stack depth against real leftover
  caller stack is exactly the axis the model normalises
  away.

So: the tester closes the corpus-coverage gap for
function-level behaviour — boundary values, nulled
pointers, argument sweeps, leftover-stack-shaped inputs,
and real harvested entry states for records a trace does
enter — and it catches seeded function-level divergences
(§5, T2). It does not replace the boot-trace leg for
placement-level evidence; LO's §7 recommendation stands,
and records a trace never enters are exactly the ones
whose placement only the boot can judge.

## 5. Tests (test_fn_diff.py)

JR-style, on the real fixture record 0x0834615c:

- T1: the known-good record is IDENTICAL on corpus (b)
  (62 comparable).
- T2: a seeded-divergent fixture — the standing port with
  its early-return branch returning entry_value + 1 — is
  caught DIVERGENT, divergent cases named (the minimised
  first case is b-arg0-0: entry value 0 in, 1 out). The
  fixture mutation was chosen on an unmediated observable
  (the exit register) after a threshold-shift mutation
  proved unobservable for the §4 frame-mediation reason;
  the test file records that.
- T3: corpus (a) reproduces the standing on both legs
  (35 comparable, IDENTICAL).
- T4: corpus-(c) bookkeeping is explicit — no-harvest,
  never-entered, and absent each produce their named
  reason, never silence.

Result: **9/9 PASS**, clean exit, on the post-§6-fix run
(an earlier run of the same suite, before the fix, was
OOM-killed by a co-tenant after printing the same
complete record).

## 6. Process note — a bug the tester caught in itself

The first batch run reported 0x083439e0 DIVERGENT with
40 divergent cases. That result was wrong, and the cause
was in the tester: corpus-(b)/(c) execution initially ran
the C and Rust legs of a case under different daemon case
ids, and the daemon seeds its RAM-window fills from the
case id — so the two legs were different inputs, and the
"divergences" were fill-pattern artefacts (typically one
side skip, the other pass). Fixed (same case id on both
legs, with the reason recorded in the code); the
corrected run is §3.1. The pre-fix batch output was
discarded in full and is not cited anywhere in §3.

## 7. Gates

- (a) Every figure in §3 was re-derived from the JSON
  reports in `decomp/cwork/lz/` in this run (control
  totals re-summed programmatically: (a) 717, (b) 969).
- (b) Counts close: batch 14 = 2 convicted + 1 seeded +
  11 controls; comparable totals (a) 884 = 18 + 35 + 114
  + 717; (b) 1,188 = 27 + 62 + 130 + 969; (c) 1.
- (c) `fn_diff_test.py` and `test_fn_diff.py` pass
  py_compile; the harvester is the lo_entries-pattern
  driver and ran to completion on the real boot
  (stop=budget, 50,000,002 cycles).
- (d) Name scrub: 0 hits over the tool, the tests, the
  harvester, the evidence JSONs and this report (pattern
  read from `~/workspace/.scrub-name`, never printed).
- (e) Confinement: the tester builds nothing into the
  segment; it reads the ledger and the image and writes
  only under `decomp/cwork/lz/`. No ledger file was
  touched by this task.
- Runs used `AE2RUN_HOST_OFF=1` after the daemon
  host-admission path wedged under multi-tranche
  contention (gv_admit in uninterruptible sleep for
  >12 min): the variable is the daemon client's own
  supported bypass, spawning the canonical chain binary
  as-is; adjudication stayed in the daemon on every case.
  Nothing was committed, published, or flashed by this
  task beyond the landing described in the parent report.

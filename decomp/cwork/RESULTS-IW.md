# RESULTS-IW — tooling optimisation round 2 (rewrite-era pipeline)

Maintainer request (2026-12-28): further process optimisation
via compiler-flag optimisation or Rust rewriting of our own
tooling, per Google's migrate-to-rust skill (local copy read;
its rule as applied here: port only where measurement shows a
real cost, verify by A/B parity — here: byte-compared outputs
on a ≥20-record regression set — and land optimisations
opt-in, never as an in-place default flip).

Method notes. All Phase-1 runs ran in an isolated git
worktree (`iw-worktree`, detached HEAD) so no source swap or
segment build could collide with the five tranches sharing
the main tree; the ae2run daemon binary was the main tree's
admitted native+PGO binary (symlinked in; warm resolver
return 0.227 s). The box was contended throughout (load
average 4.6–6.1 at start on the ~1.5-core quota, spiking to
16.8 after a host restart mid-round), so absolute walls are
contention-inflated; the stage *shares* and the paired
comparisons are the claims. Agent transcription time is not
tooling cost and is excluded.

## Phase 1 — profile

### Stage timings (one complete adjudication of each kind)

| run | wall | stage split |
|---|---|---|
| segment build alone (`build_segment.py --baseline custom`) | 19.4 s | single stage; child CPU 3.3 s of 19.4 s wall — the rest is process-spawn latency / waiting under quota |
| C driver, one record (0x0823ae2a, 28 cmp) | 25.4 s | adjudicate 20.6 s; standalone gcc compile 0.7 s; pre-adjudication (interpreter start, imports, image read, HA analysis, daemon resolve+spawn) 4.1 s |
| IR baseline leg (C driver, 0x0823abf4, 103 cmp) | 24.6 s | adjudicate 22.1 s; standalone gcc compile 0.3 s; pre 2.2 s |
| IR variant leg (Rust driver, same record) | 25.4 s | adjudicate 22.0 s; standalone rustc compile 0.3 s; pre 3.1 s |
| IS driver route (0x081ceac8, baseline + identity variant) | 45.3 s | two driver calls, each: adjudicate ~20.0 s, standalone compile 0.1 s, pre ~2.5 s; swap/restore+sha in the noise |
| IJ-style fw-opt run (0x0823ae2a, variant_build -O2) | 88.8 s | 3 segment builds + 2 driver adjudications + Rust orchestration; consistent with ~15–19 s/build and ~22 s/adjudication, orchestration residual within noise |

Findings, in cost order:

1. **The daemon adjudication is the wall**: ~20–22 s of
   every ~25 s driver call, independent of comparable count
   in this sample (28, 91 and 103 comparables all ≈ 20–22 s)
   — it is fixed-overhead + queueing under contention, not
   per-case work. HI's quiet-box figure for the verify stage
   was 1.16 s/record; nothing here re-opens HI's settled
   parallelism verdicts (no new evidence: the formed/driver
   route is serial per record by construction, one daemon
   per driver process).
2. **Segment builds are the second wall in fw-opt runs**:
   ~15–19 s each, and an IJ-style iteration pays it three
   times per record (baseline, variant, post-restore). For
   records outside the segment build's placed set (~1,000 of
   7,238; IB §6), the variant build's output cannot change —
   IB §3 recorded exactly that. This is Phase 2's lever.
3. **Compiles are noise**: standalone gcc 0.1–0.7 s, rustc
   0.3 s per record. A persistent compile server would save
   <1 s against a ~22 s adjudication — convicted negative,
   not built.
4. **Python glue is not the cost**: the driver's own Python
   (argv, JSON emit) is <0.1 s; the 2–4 s pre-adjudication
   slice is interpreter start + chain imports + HA analysis,
   which any Rust shim would still have to spawn, because
   the formed chain itself (gi_formed/ft_formed/ha_produce)
   is Python. Porting fw_opt_driver.py / driver_run_is.py /
   ir_run.py to Rust saves nothing measurable — convicted
   negative under the PORT vs FLAGS rule, not built.
5. **Build profiles of the native tools are already at the
   winning shape**: fw-opt and xtensa-rs are opt-level 3 +
   LTO + codegen-units 1 (their Cargo.tomls); xtensa-rs adds
   target-cpu=native via build.sh; ae2run is -O3 + fat LTO +
   C-side PGO (GV). fw-opt lacks target-cpu=native/PGO, but
   its own share of an 88.8 s run is the orchestration
   residual (seconds at most, inside noise) — Phase 2
   measures a native build anyway and reports it as a
   number, not an assumption.
6. **Cold-start is the one brutal cost**: a fresh worktree
   (no daemon binary) triggered the GV resolver's full
   recovery — on-host PGO rebuild + admission — and the run
   was killed at 1,063 s under contention without producing
   a verdict (no verdict rests on it). Warm resolution is
   0.227 s. Consequence: never run the chain from a tree
   without the admitted binaries; this is an operations
   note, not a code lever.
7. **Daemon PGO staleness**: the serving daemon was built
   2026-12-27 with PGO trained on the GR-era sample. A
   retrain on the current mix cannot be measured without
   rebuilding the daemon, which the brief forbids in place
   while other tranches run (and a side tree pays finding
   6's recovery). Deferred to the parent as a between-
   integrations item; no number is claimed for it.

## Phase 2 — optimise

### The one lever that survived: skip the variant segment build for unplaced records

Landed as an opt-in variant, `decomp/tools/fw-opt-iw/`: a
verbatim copy of fw-opt with exactly one marked change —
with `FWOPT_IW_SKIP_UNPLACED_SEG` set, a record outside the
segment build's placed set skips its per-variant segment
build and inherits the baseline build's verdict and sha.
Soundness: build_segment's inputs are the placed set only
(modules.json), so for an unplaced record the variant build
output is the baseline's by construction (IB §3/§6). The
baseline build, the post-restore final build and the
per-record byte-verified restore all still run; placed
records are untouched. Env unset, the binary is the
incumbent.

Regression (the migrate-to-rust skill's A/B parity step,
here byte-compared fw-opt tables): 20 unplaced C-semantic
records, variant_build gcc13@-O2 jobs, incumbent vs
fw-opt-iw with the skip on.

- Job A (10 records): tables **byte-identical as whole
  files**; both complete, tree_restored true, same segment
  sha.
- Job B (10 records): IW run complete in one pass; the
  incumbent needed four attempts under environmental
  aborts (a chain compile OOM-killed at record 7; a later
  attempt lost a daemon to OOM and a callee-sim file the
  clean worktree lacked — copied in and re-run; no verdict
  rests on any aborted run). Assembled per-record rows:
  **20/20 identical** between incumbent and IW across the
  full set (verdicts, comparables, failures, blocks, sizes,
  decisions, variant segment shas).
- Walls: job A paired — incumbent 627.8 s vs IW 586.5 s
  (−41.3 s, −6.6%) under load 10–17. Job B has no clean
  paired wall (see aborts). The structural saving is exact
  even when the wall is noisy: the skip removed 20 variant
  segment builds from the 20-record set; at the Phase-1
  standalone rate (19.4 s cold, ~15 s warm) that is
  ≈300–390 s of build wall per 20-record batch, against
  adjudication queueing variance of the same order — on a
  quiet box the saving should show at close to the
  structural figure; under this contention it showed as
  −6.6% on the one clean pair. Both numbers are reported;
  neither is dressed up.

### Convicted negatives (one line each, with their numbers)

- **target-cpu=native fw-opt**: the binary's own share,
  isolated by a fail-fast job (ledger+modules load only),
  is 0.32–0.70 s incumbent vs 0.29–0.51 s native over 3 runs
  each — overlapping, sub-second against 89–630 s runs.
  Not recommended; the `--native` build script stays in
  the variant crate as the measurement artefact.
- **PGO for fw-opt**: tunes the same sub-second slice the
  native test isolated. Not built, by that measurement.
- **Rust port of the Python glue** (fw_opt_driver.py,
  driver_run_is.py, ir_run.py): the glue's own share is
  <0.1 s/record; the 2–4 s pre-adjudication slice is chain
  imports + HA analysis that any shim must still spawn
  (the formed chain is Python). No port, per the PORT vs
  FLAGS rule: no real cost shown.
- **Persistent compile server / ccache for per-record
  gcc**: standalone compiles measure 0.1–0.7 s against a
  ~22 s adjudication. Not built.
- **xtensa-rs flags/port work**: the DSP core is in none
  of the three profiled adjudication kinds (0 s share);
  its profile is already opt3+LTO+CGU1 with
  target-cpu=native. Untouched.
- **Daemon parallelism knobs**: HI settled them on this
  box (RECORD_PAR default OFF); Phase 1 produced no new
  evidence against those verdicts. Untouched.

### Deferred, with the reason measured

- **ae2run PGO retrain on the current workload mix**: the
  serving binary's profile dates to the GR-era sample.
  Measuring a retrain requires rebuilding the daemon,
  which is an in-place change while other tranches run
  (forbidden by this brief) or a side tree, whose cold
  resolver recovery measured >1,063 s and a killed run in
  Phase 1 (finding 6). No gain is claimed; it is the
  parent's call between integrations.

### Flip recommendations (priority order; the parent flips)

1. **Adopt fw-opt-iw with `FWOPT_IW_SKIP_UNPLACED_SEG=1`
   for IJ/IS-style iteration batches** — 20/20 outputs
   identical, one segment build saved per unplaced record
   (~86% of the census is unplaced). Placed records and
   self-check semantics are unchanged (self-check on
   unplaced records also skips; its zero-delta rows still
   compare two real adjudications).
2. Do not flip anything else. Native-flag fw-opt: no gain
   measured. Daemon PGO retrain: unmeasured, schedule
   between integrations if wanted.
3. Operations note from finding 6: run the chain only
   from trees carrying the admitted daemon binaries; a
   cold tree pays the full GV recovery under contention.

## §gates (Ship-It, adapted)

- (a) Figures from raw outputs: every Phase-1 number is in
  `decomp/cwork/iw/time-*.json` (wall + child rusage + the
  driver's own `secs`/`secs_adjudicate` fields), reproduced
  from those files, not from prose.
- (b) Counts re-derived: stage splits are arithmetic on the
  same files (driver `secs` − `secs_adjudicate` =
  standalone compile; wall − `secs` = pre-adjudication).
- (c) Sources build as a set: no shipped tool source was
  modified in Phase 1; Phase 2 variants are new directories.
- (d) Name scrub: 0 matches for the maintainer's personal
  name across all IW files.
- (e) Ledger/confinement impact: none — IW changes no
  ledger, no shipped source and no default; the profile
  runs ran in a detached worktree and the fw-opt profile
  table's confinement verdict was PASS in that tree.

# P0-W2 — ae2run CPU profile (Task PY Phase 0, measured, no optimising)

Answer first: daemon startup is free (8 ms). CPU goes to (1) daemon
per-case first-touch work (translation + state seeding/fills) and
(2) Python driver fixed cost per invocation. PX's memory caps bought
RAM with CPU: on a 40-record session the PX daemon burns 3.6× the
job CPU of production (27.96 s vs 7.85 s round-trip sum). A warm,
persistent daemon is the biggest lever; fork-after-init is worthless.

## Method

- Binaries: production md5 `32ef6f1f67b95a773cbee8759916a6a1`
  (`fork-rewrite/decomp/tools/ae2run/target-v2/release/ae2run`) and
  PX md5 `8a6e785d4e6c602df627bb85d322375e`
  (`~/workspace/airreps/px-scratch/ae2run-v2-px`), selected via the
  client's supported `AE2RUN_BIN` + `AE2RUN_HOST_OFF=1`.
- Driver: `~/workspace/airreps/decomp-tools/venv/bin/python
  decomp/cwork/tools/fn_diff_test.py`, cwd `decomp/`.
- Timing: no GNU `time` and no `perf` binary on this box;
  `perf_event_paranoid=4` also blocks unprivileged profiling.
  Fallback (black-box, no chain source touched): wrapper rusage
  (`RUSAGE_CHILDREN` delta = driver user/sys), `/proc/<daemon>/stat`
  utime+stime polled at 5 ms, daemon-reported `elapsed_ms` per job,
  and protocol-phase timing by driving the daemon's stdin/stdout
  JSON-line protocol directly. Harness + raw data:
  `decomp/cwork/py/p0w2/` (`measure.py`, `capture.py`, `*.jsonl`).
  Caveat: `/proc` daemon-CPU is sampled; the last burst before the
  driver kills the daemon can be under-read (visible on prod
  control). Daemon round-trip sums from `capture.py` (in-process
  `run_job` wrapper) are the tighter daemon measure and are used
  where both exist.
- All runs serial (one daemon at a time, `batch-run`), ≥3 reps for
  headline workloads; medians reported, spread in brackets.
- Verdicts reproduced everywhere: control `IDENTICAL [a:35]` on both
  binaries, all burst jobs IDENTICAL, session40 tail record
  IDENTICAL on both.

## Workload table

(a) **Control**: `fn_diff_test.py 0x0834615c --corpora a` (140 daemon
jobs per invocation).

| binary | wall s | driver user s | driver sys s | daemon CPU s | daemon peak RSS kB |
|---|---|---|---|---|---|
| PX | 3.25 [2.71–3.34] | 0.67 | 0.45 | 2.70 [2.66–2.77] sampled; job round-trips sum 1.76 | 106,084 |
| prod | 3.26 [2.69–3.99] | 0.70 | 0.53 | 1.90 [1.75–2.17] sampled (under-read, see Method) | 487,692 |

(b) **Long jobs.** Sweep first: all 35 distinct records of PX's
40-job list, corpora a, 1 rep each — slowest 0x081ca518 at 4.06 s;
no corpus-a record is timeout-class. Named long workloads:

(b1) **Slowest single record, full corpora**:
`0x081ca518 --corpora a,b,c` (IDENTICAL [a:46 b:62]).

| binary | wall s | driver user s | driver sys s | daemon CPU s | daemon peak RSS kB |
|---|---|---|---|---|---|
| PX | 6.11 [5.84–7.14] | 1.26 | 0.52 | 5.96 [5.69–5.98] | 134,860 |
| prod | 7.08 [5.94–7.73] | 1.38 | 0.54 | 6.43 [5.59–6.51] | 1,402,092 |

(b2) **Long session**: `--list growth-list.txt --corpora a` — 40
records (39 lines, control ×5), 2,350 daemon jobs, one daemon.

| binary | wall s | driver user s | driver sys s | daemon CPU s | job round-trip sum s | daemon peak RSS kB |
|---|---|---|---|---|---|---|
| PX | 42.46 [41.73–42.67] | 7.51 | 4.83 | 42.11 sampled | 27.96 (median job 10.14 ms) | 149,920 |
| prod | 19.47 [19.28–20.15] | 7.50 | 4.85 | — | 7.85 (median job 2.50 ms) | 699,024 |

PX is 2.2× slower on wall and 3.6× on daemon job time for the long
session, at 4.7× less daemon RSS. Single-record workloads (a, b1)
show no such gap: the cost appears only when many distinct records
share one daemon — the signature of PX's memo caps (wincache 48 MiB
byte cap + ORIG_CACHE 2,048→128) evicting and forcing deterministic
recompute. The two caps are not separated here (needs two
experimental builds; Phase 1 item).

(c) **Burst**: 10 sequential control invocations, fresh driver +
daemon each (production churn pattern).

| binary | batch wall s | per-job wall median s [min–max] |
|---|---|---|
| PX | 29.60 | 2.99 [2.84–3.09] |
| prod | 25.56 | 2.56 [2.30–2.72] |

## Phase breakdown (daemon protocol driven directly, both binaries)

| phase | measured | evidence |
|---|---|---|
| spawn → process exists | 0.6 ms | `measure.py phases` |
| init: send `init_image_path` → `{"image_bytes":2715648,"ready":true}` | 7.1–7.2 ms | both binaries, 3 runs each |
| **daemon startup total (spawn+init+image load)** | **≈8 ms** | `_spawn` wrap in a real control run: 7.7 ms |
| cold job (first run of a captured control case) | daemon `elapsed_ms` 38.3 (prod) / 57.5 (PX); wall 36–59 ms | replay of `p0w2/job1.json` |
| warm repeat of the same job | daemon `elapsed_ms` 1.23–1.74, median ≈1.4; wall ≈1.8 ms | 5 repeats × 3 sessions |
| per-job setup + execution, in-session distinct cases | avg 12.6 ms/job (control, PX: 1.76 s / 140 jobs), falling 15.9→10.3 ms avg across the session | `capture.py` per-job walls |
| teardown | daemon is SIGKILLed by the driver at exit; not separately measurable, <1% by construction | client `_drop_daemon` |

**Re-translation / first-touch tax**: cold − warm for the identical
job = **≈35–55 ms** (job1), i.e. 95%+ of a cold job is first-touch
translation + pool/cache setup, not execution. Averaged over the
control session's distinct cases the excess over the warm floor is
≈10.8 ms/case (12.6 avg vs 1.8 warm wall). Every fresh daemon pays
it for every block its jobs touch; a warm daemon pays ≈1.4 ms
daemon time per repeat job.

**Startup share (control job)**: daemon spawn+init+load = 8 ms of
3,250 ms wall = **0.25%**. Even counting the driver's pre-daemon
phase (daemon first seen at 0.79 s wall — imports are only 0.12 s of
it; the rest is case derivation + candidate compile before the first
job), pure daemon startup is noise. The fork/warm lever's value is
NOT startup: it is the re-translation tax + cache warmth above.

## Driver overhead

- Bare venv python: 0.016 s wall. Import of the full fn_diff_test
  module stack: 0.120 s wall (0.087 user / 0.032 sys).
- Per control invocation the driver burns 1.12–1.23 s CPU
  (user+sys) and ≈0.95 s of non-daemon wall (capture run: total
  2.71 s − job round-trips 1.76 s). That is case derivation,
  candidate C compilation, serialisation and pipe handling — not
  imports.
- Session40: driver-side non-daemon wall 12.2 s (prod) / 13.0 s
  (PX) of 20.1 / 41.0 s total — on the production binary the driver
  is 61% of the long session's wall; daemon and driver overlap
  (driver prepares later cases while the daemon runs), so CPU sums
  exceed wall.

## Phase ranking (share of workload wall)

Control (PX, wall 3.25 s):
1. Daemon per-case work (first-touch translation/seeding dominant,
   execution floor small): job round-trips 1.76 s ≈ 54–65%.
2. Driver fixed cost (derivation + compile + serialisation):
   ≈0.95 s ≈ 29–35%.
3. Daemon startup + image load: 0.008 s ≈ 0.25%.
4. Teardown: <1%.

Session40: PX — daemon jobs 68%, driver 32%. Prod — daemon jobs
39%, driver 61%. Rank flips with binary because of the PX cap tax.

## Ranked CPU levers for Phase 1 (ceiling = best-case removal)

1. **Warm persistent daemon across invocations** (shared daemon /
   longer sessions instead of one daemon per fn_diff call).
   Removes the per-invocation first-touch tax: daemon job sum for
   control falls 1.76 s → ≈0.25 s at the warm floor. Ceiling ≈45%
   of control wall, ≈30% of burst batch wall. (Daemon startup
   itself contributes 0.25% of that — do not sell this as a
   startup optimisation.)
2. **Re-tune PX memo caps** (wincache byte cap and/or ORIG_CACHE,
   A/B'd separately). PX pays +20.1 s daemon job time per
   40-record session vs prod. Ceiling ≈49% of PX session40 wall
   (42.5 → ≈22 s), bought back with RSS: prod session peaks
   699 MB vs PX 150 MB, so the cap decision is a CPU↔RAM trade
   with both ends now measured.
3. **Driver fixed-cost cut**: cache candidate compilation /
   derivation across invocations, batch case generation. Ceiling
   ≈0.95 s per short invocation (≈30% of control and burst wall),
   12–13 s per long session (61% of prod session40 wall).
4. **Execution-loop optimisation** (hot Unicorn loop): warm floor
   is 1.4 ms daemon/job; even halving it removes ≤0.13 s per
   control invocation (≈4% of wall). Low ceiling for gate
   workloads; matters only for cap-heavy records not in these
   corpora.
5. **Fork-after-init / pre-spawn pool**: ceiling 8 ms per
   invocation (0.25%). Dead lever — measured, do not build.

Skipped / not checked: `perf record` (no binary, paranoid=4);
corpus-c harvest jobs (no harvest file supplied — chain-standard);
per-phase split of translation vs seeding inside a cold job (needs
daemon-internal timing; black-box protocol cannot separate them —
the 35–55 ms tax is their sum plus pool setup).

Token-savers: rtk 9 calls, ctx 0 calls

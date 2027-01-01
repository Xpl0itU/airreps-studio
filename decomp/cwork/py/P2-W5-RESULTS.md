# P2-W5 — final configuration: pressure-adaptive wincache cap, warm re-measure, ccache flip, full proof, cap re-derivation (Task PY Phase 2)

Answer first: final binary md5 `50897a933dba8910075f87d5e991efa4`,
pin `~/workspace/airreps/py-scratch/ae2run-v2-py-final`
(non-canonical), **ADMITTED** fresh (parity 8/8, fail probe
36/0). Adaptive cap works: forced high = 9.68 s daemon CPU /
635,308 kB session40; forced low = 43.48 s / 134,600 kB; the
auto run spent its whole session in LOW because the host sat
at MemAvailable ≈1.2 GiB < 2 GiB (log line captured). Warm
daemon now wins big at the 576 MiB cap: **0.40 s daemon CPU
per repeat control vs 1.95 s fresh (−79%)** — recommend
flipping the warm default in a follow-up (not flipped here).
Compile cache re-proven byte-identical and **flipped
default-ON** (`AE2RUN_CCACHE=0` opt-out). Full proof green:
control IDENTICAL, 40-job log diff EMPTY on three routes.
Daemon cap re-derived: **N=2** (default changed 3 → 2,
proven: max live 2, summed RSS 1,317,104 kB, kill −9
recovery clean).

All runs serial under `batch-run` (builds under `fg-run`),
venv python, cwd `decomp/`, `AE2RUN_BIN` = final pin +
`AE2RUN_HOST_OFF=1` unless stated. Host contention varied
all session (MemAvailable swung 1.15 → >2 GiB); daemon CPU
(/proc utime+stime) is the headline metric, walls carry
their spread. Harnesses + raw logs: `decomp/cwork/py/p2w5/`.

## 1. Pressure-adaptive wincache cap (commit e68f525)

`cover.rs` `wincache` mod only, no new unsafe, no new deps:

- Nominal cap 576 MiB (W3 pick, unchanged); effective cap
  drops to 48 MiB (the PX cap) when `MemAvailable` from
  `/proc/meminfo` < 2 GiB. Re-read throttled: at most once
  per 1,024 inserts or 5 s, whichever first; state is one
  small mutex'd struct. Shrink is lazy — it takes effect
  through the existing LRU eviction on the next insert
  (kernel shrinker scan shape, P0-W1 #2/#9).
- `AE2RUN_WINCACHE_MODE=high|low|auto`, default auto;
  high/low force the ends for measurement.
- `/proc/meminfo` unreadable or unparseable → fail to
  HIGH, log once, never wedge a job.
- Mode determinations/changes log one stderr line:
  `[ae2run] wincache cap N MiB (auto, MemAvailable check)`.
- Verdict-safety by construction (the cap sizes a pure
  memo; fills are a pure function of (window, case)) —
  and proven empirically in §4.

Session40 (2,350 jobs, one daemon, `p1w3/sess.py`):

| mode | daemon CPU s | job median ms | peak RSS kB | wall s |
|---|---|---|---|---|
| forced high | 9.68 | 3.38 | 635,308 | 29.01 |
| forced low | 43.48 | 10.92 | 134,600 | 45.79 |
| auto | 45.12 | 12.24 | 134,216 | 62.29 |

Static ends reproduced: high ≈ W3 final (8.69 s /
636,308 kB; 9.68 is inside this box's contention spread —
a second high rep under PSS sampling read 15.14 s CPU at
637,548 kB peak, §6); low ≈ PX static (44.0 s / 148,288 kB;
134,600 is lower because TB flush + malloc_trim, W3's
other defaults, are also active). Auto: exactly one cap
log line, `48 MiB`, for the whole run — the host was under
pressure (MemAvailable 1,177,356–1,516,748 kB sampled
before/after) so auto correctly spent the run at the low
end. Later the same day, with MemAvailable back > 2 GiB,
auto daemons logged `576 MiB` (fresh-bench + admission
runs) — both auto branches exercised live.

## 2. Warm daemon re-measure (final binary, W4's method)

Burst-10 sequential control invocations, `p2w5/bench.py`
(W4 bench retargeted), daemon CPU = exact /proc utime
delta of the persistent warm daemon; fresh daemon CPU from
`p2w5/freshcpu.py` (5 ms /proc poll, 3 reps):

| measure | fresh | warm |
|---|---|---|
| daemon CPU, first control | 1.91–2.00 s (every invocation) | 2.19 s (cold fill) |
| daemon CPU, repeat controls | 1.91–2.00 s | **0.37–0.44 s, flat reps 1–9 (median 0.40)** |
| wall per invocation, median | 4.57 s (burst block) | 2.90 s |
| driver CPU per invocation | 1.24–1.48 s (W4 range, unchanged shape) | 1.24–1.33 s (user+sys this run) |
| daemon RSS across burst | peak 484,168–487,756 kB per spawn | 483,912 → 483,952 kB, flat (no creep) |

The warm win now appears: with the 576 MiB cap the
control's working set survives between invocations, so
repeats skip the first-touch tax W4 showed being re-paid
at PX caps (2.58 s flat there). Saving ≈ **1.55 s daemon
CPU per repeat invocation (−79%)**, ≈1.7 s wall at this
contention level. Single (first) control: warm ≈ fresh,
as expected.

Idle exposure (`p2w5/warmidle.py`, `AE2RUN_WARM_IDLE_S=20`
for the test; production default 60 s): after a 40-record
list through the warm path the daemon held **630,944 kB**,
flat at idle+10 s, **fully released** at idle+35 s (daemon
gone, slot freed). Exposure number: up to ~631 MB
(session40-sized) or ~484 MB (control-sized) held for at
most the idle timeout after the last invocation, plus the
~19 MB warm server (W4). That is inside the §5 per-daemon
ceiling arithmetic (652 MB), so a warm daemon is just one
capped daemon sitting idle — affordable under N=2.

**Recommendation: flip the warm default ON** in a
follow-up step (coordinator's call; not flipped here, per
charter). Numbers support it: −79% daemon CPU on every
repeat invocation, verdict isolation already proven in
W4 and re-proven here (warm 40-list log byte-identical to
production, §4), idle exposure bounded and released.

## 3. Compile cache: re-proof + default flip (commit 4d0b5c3)

On the final binary, isolated cache dir
(`FDT_CCACHE_DIR=~/workspace/airreps/py-scratch/p2w5-ccache`):

- Control uncached vs `AE2RUN_CCACHE=1` cold-cache vs
  warm-cache: all `0x0834615c IDENTICAL [a:35]`, logs
  byte-identical (`diff` empty). 2 cache entries after
  the control.
- 40-record list with cache on: log byte-identical to the
  production log; 26 entries after (matches W4 exactly).
- Flip: `_CCACHE_ON = os.environ.get("AE2RUN_CCACHE") != "0"`
  in `fn_diff_test.py`, header comment updated. Post-flip
  verification: control with no env (default on) and
  control with `AE2RUN_CCACHE=0` (opt-out) both
  byte-identical to the uncached log, exit 0.

No byte differed anywhere; flip landed.

## 4. Full proof on the final binary (fail-closed, all green)

- Control `0x0834615c --corpora a`, fresh: **IDENTICAL
  [a:35]** (multiple reps: freshcpu ×3, uncached, ccache
  cold/warm, default-on, opt-out — all same line).
- 40-job list full log diff vs production log
  (`~/workspace/airreps/px-scratch-w1/growth.log`):
  **EMPTY** on three independent routes — fresh uncached
  (`log40-fresh.txt`), warm (`log40-warm-final.txt`),
  ccache-on (`log40-cc.txt`) — exit code 1 on both sides,
  including the pre-existing `0x081cae68 DIVERGENT`.
- CPU-side control: the 40-job log *is* the verdict-
  relevant output of every job in the list (per-record
  verdict lines + case counts), so the empty diff above
  covers byte-identity of the CPU-side outputs explicitly;
  session40's tail record also IDENTICAL in every mode
  run of §1.
- Fresh admission (standing `gv_admit` route): first run
  REJECTED on sample size (`parity sample too small (2)`)
  — py-wt's `decomp/cwork/fp-band1/` + `fv/` held only the
  tracked 8/45 files. Provisioned the standing way (copied
  from `~/workspace/airreps/fork-rewrite` at identical
  paths, untracked, no gate/threshold touched; 10,018 /
  9,938 files). Re-run: parity 8/8 ok, fail probe 36
  comparisons / 0 mismatches, **ADMITTED**; the
  `ae2run_host.admit()` wrapper confirms
  `ADMIT_OK True`.

## 5. Cap re-derivation + proof (commit d0ba56b)

Worst case per daemon = high-mode ceiling. Arithmetic
(W3 §2, re-measured §6): 576 MiB fills + ≤19 MB ORIG_CACHE
+ ~35 MB pools/TB + 22 MB idle ≈ **652 MB** (measured
session40 peak 635–638 MB). Driver ~115 MB. Budget
2,000 MB:

| N | arithmetic | guaranteed? |
|---|---|---|
| 2 | 2 × (652 + 115) = **1,534 MB** | ✓ ≤ 2,000 |
| 3 | 3 × (652 + 115) = **2,301 MB** | ✗ > 2,000 — needs the shrinker to react in time |

**Pick: N=2** — the only N budget-guaranteed without
relying on the pressure-adaptive cap. Default in
`ae2run_client._max_daemons` changed 3 → 2 (env override
unchanged), in the same commit as this proof.

Proof (`p2w5/capproof.py`, production client path, cap
env unset): 4 concurrent control drivers launched.
**Max live daemons = 2**; **max summed RSS (daemons +
drivers) = 1,317,104 kB = 1,286 MB** (reality number —
below the 1,534 MB arithmetic worst case, same shape as
PX's 635 MB vs 1,545 MB); driver 0 kill −9'd while holding
a slot → the queued driver proceeded with no manual
cleanup; all 3 surviving drivers `IDENTICAL [a:35]`,
exit 0.

## 6. Three-column table

Binaries: production `32ef6f1f…` / PX `8a6e785d…` / PY
final `50897a93…`. Reused cells cite their shard; PY cells
measured this run. PSS method: /proc smaps_rollup sampled
at 5 ms, value at the peak-RSS sample (PY); prod/PX PSS ≈
RSS per PX Phase 0 smaps profile ("99.3% private
anonymous, PSS ≈ RSS, nothing shared") — stated, not
re-measured. Walls are contention-shaped on this box
(W4's fresh burst wall was 50.59 s vs W2's 29.60 s for the
same work); CPU is the comparable column.

(i) Control job (`0x0834615c --corpora a`, one invocation):

| metric | production | PX | PY final |
|---|---|---|---|
| peak RSS kB | 487,716 (RESULTS-PX) | 103,884 (RESULTS-PX) | 485,704 (freshcpu median of 3: 484,168–487,756) |
| PSS kB | ≈ RSS (PX P0) | ≈ RSS (PX P0) | 484,074 (at peak sample) |
| wall s | 3.26 (W2) | 3.25 (W2) | 5.39–5.74 (this run, contended) |
| daemon CPU s | 1.90 (W2, sampled, under-read) | 2.70 (W2) | 1.95 (1.91–2.00) |
| driver CPU s | 1.23 (W2: 0.70+0.53) | 1.12 (W2: 0.67+0.45) | ~1.32 fresh (0.78+0.54); −0.18 with ccache warm (W4) |

(ii) Session40 (40-record list, 2,350 jobs, one daemon):

| metric | production | PX | PY final |
|---|---|---|---|
| peak RSS kB | 699,024 (W2) / 700,048 (RESULTS-PX ceiling) | 149,920 (W2) / 147,396 (RESULTS-PX) | 635,308 (high); 637,548 (PSS rep) |
| PSS kB | ≈ RSS (PX P0) | ≈ RSS (PX P0) | 636,011 at peak |
| wall s | 19.47 (W2) | 42.46 (W2) | 29.01 (high) |
| daemon CPU s | job-sum 7.85 (W2) | job-sum 27.96; sampled 42.11 (W2) | 9.68 (sess rep); 8.69 on W3's identical-config binary |
| job median ms | 2.50 (W2) | 10.14 (W2) | 3.38 |

(iii) Burst-10 (10 sequential fresh control invocations):

| metric | production | PX | PY final |
|---|---|---|---|
| batch wall s | 25.56 (W2) | 29.60 (W2) | 45.9 (sum of bench walls, contended) |
| per-invocation wall median s | 2.56 (W2) | 2.99 (W2) | 4.57 fresh / 2.90 warm |
| per-instance peak RSS kB | 487,692 (W2 control) | 106,084 (W2 control) | 485,704 fresh; warm daemon flat 483,952 |
| daemon CPU per invocation s | 1.90 (W2) | 2.70 (W2) | 1.95 fresh / **0.40 warm (repeats)** |

Reading: PY final ≈ production CPU and ≈ production RSS
on single-daemon workloads, with a hard 576 MiB memo
bound production never had (its worst case was 1.69 GiB,
an aged foreign daemon measured at 1.61 GB by PX), plus
the pressure fallback to the PX memory profile, plus the
warm path at 0.40 s/repeat. PX remains the memory-minimal
config at 3.6× session CPU — that end is now the adaptive
cap's low mode, not a separate binary.

## 7. Residuals (still unbounded or unmeasured, by name)

- `USE_TICK` HashMap in wincache: one u64 per distinct
  case index, unbounded in count (~32 B/entry) — carried
  from W3 §5, unchanged.
- Pool instances are thread-local: pool memory scales
  with driver thread count (`jobs_par`), not session
  length — carried from W3 §5.
- Probe daemon (`ae2run_probe.py`): still outside the
  flock cap and outside the warm shape; bare idle 5,368 kB
  (W4), peak during probe jobs unmeasured.
- Warm daemon idle exposure: up to ~631 MB held for the
  idle timeout (60 s default) after the last job — bounded
  and released, but it is a real standing cost while held;
  counted in §5 only as one capped daemon.
- Adaptive cap shrink is lazy (next-insert eviction) and
  its signal is host-wide MemAvailable, not per-daemon:
  under a fast allocation burst from another tenant the
  cap can react up to 5 s / 1,024 inserts late. This is
  exactly why §5's guaranteed N does not rely on it.
- `recover_c_source` git log/show subprocesses (W4
  residual): unmemoised, ~0.9 s/invocation contention-
  inflated; expected margin small next to the ccache win.
- Session40 daemon CPU spread across reps this run
  (9.68–15.14 s) is contention + PSS-sampling overhead;
  no quieter window existed. Walls throughout are
  contention-shaped; only CPU/RSS are headline numbers.
- Production pin / resolver default still point at the
  old binary: switching production to the final pin is
  the parent's/maintainer's call, not made here.

## Commits (branch py-opt)

- `e68f525` adaptive wincache cap (cover.rs)
- `d0c2c78` p2w5 sess.py raw-output variant
- `f3efb01` warm/fresh bench harnesses
- `4d0b5c3` ccache default ON
- `d0ba56b` daemon cap default 3 → 2 + cap proof harness
- this report + pss40.py + STATE-PY update

Skipped / not checked: warm default flip (recommendation
only, per charter); probe-daemon coverage (probe-side
change, W4); per-record PSS for prod/PX columns (PX P0
smaps verdict PSS ≈ RSS reused instead).

Token-savers: rtk 19 calls, ctx 0 calls

# Task PX Phase 2 — W4: admission completed + driver-enforced ae2run concurrency cap

Date: 2027-01-01 (Europe/Madrid), worker W4. Branch `px-mem`,
cap code commit `fe7a89afd`. Blanket execution authorization
(the maintainer, 2026-12-29, renewed 2027-01-01) covered all
local build/test steps. All proof runs under
`~/workspace/tools/supervisor/batch-run`, chain venv python
(`~/workspace/airreps/decomp-tools/venv/bin/python`), from
`px-wt/decomp`, `AE2RUN_BIN=~/workspace/airreps/px-scratch/ae2run-v2-px`
(md5 `8a6e785d4e6c602df627bb85d322375e`). Raw evidence in
`~/workspace/airreps/px-scratch-w4/`.

## Part A — fresh admission of the Phase 1 binary: ADMITTED

Cause confirmed from source: `gv_admit.py:69-71` fails if
`parity.build_sample(2)` yields < 4 records. `build_sample`
(`decomp/tools/gl/parity.py`) reads `decomp/ledger.json` +
`cwork/adjudication-{gi,ge,fz,fx,gc,fq,fr}.json` (all present
in px-wt) and keeps only records whose `probe_source`/`source`
file exists under `decomp/`. Those source files live in the
untracked corpora directories the main tree carries and a
fresh worktree lacks.

Provisioned the standing way — copied from
`~/workspace/airreps/fork-rewrite` into px-wt at the identical
relative paths, untracked in px-wt too, nothing git-added
(the 8 / 45 already-tracked files in each dir were identical;
`git status` on those paths shows only `??` untracked entries):

| Path (relative to repo root) | Files | Size |
|---|---|---|
| `decomp/cwork/fp-band1/` | 10,018 (was 8) | 76M (was 96K) |
| `decomp/cwork/fv/` | 9,938 (was 45) | 57M (was 220K) |

Re-ran the standing flow, `ae2run_host.admit(pin)`:

```
ADMIT_OK (True, ['parity 0x081cb2d4 ok', 'fail probe ok: 36 comparisons, 0 mismatches', 'gv_admit: ADMITTED /home/hatch/workspace/airreps/px-scratch/ae2run-v2-px'])
```

(`admit()` returns only the last 3 output lines.) Full gate
run by hand for the complete parity list, verbatim:

```
parity 0x0828e88e ok
parity 0x082ba8f8 ok
parity 0x081cb500 ok
parity 0x081cba16 ok
parity 0x081cb512 ok
parity 0x081cbca4 ok
parity 0x081cb26c ok
parity 0x081cb2d4 ok
fail probe ok: 36 comparisons, 0 mismatches
gv_admit: ADMITTED /home/hatch/workspace/airreps/px-scratch/ae2run-v2-px
```

Parity 8/8, fail probe 36/36, **ADMITTED**. No change to
`gv_admit.py`, the sample builder, or any threshold.

## Part B — concurrency cap in the Python client

### Diff summary

One file: `decomp/tools/gl/ae2run_client.py`, +72/−3
(commit `fe7a89afd`).

- `_max_daemons()`: default 3; env `AE2RUN_MAX_DAEMONS`
  parsed defensively — non-integer or < 1 → default 3 plus a
  stderr note naming the bad value.
- `_acquire_slot()`: slot directory
  `Path.home()/".cache"/"ae2run-slots"`, files
  `slot-0.lock` … `slot-(N-1).lock`. Tries
  `fcntl.flock(LOCK_EX|LOCK_NB)` on each in turn; if all are
  held, sleeps 2 s and retries, printing to stderr at 0 s and
  every ~30 s thereafter:
  `ae2run_client: daemon cap reached (N live daemons max, AE2RUN_MAX_DAEMONS); waiting for a free slot (Ts)`.
- `_spawn()` acquires a slot before `Popen` and releases it
  on any init failure. `_drop_daemon()` (the existing
  kill path, also used by respawn-on-dead-daemon in
  `run_job`) releases the slot after killing the daemon.
  Release is idempotent (`_slot_file` set to `None` after
  close), so respawn releases the old slot exactly once and
  a fresh `_spawn` acquires anew — no leak, no
  double-release.
- The slot is an open file held by the driver process;
  `Popen`'s default `close_fds` keeps it out of the daemon
  child. If the driver dies, the kernel drops the flock —
  no PID files, no stale cleanup.
- No change to job semantics, protocol, or verdicts.

### Sizing arithmetic

```
3 x (daemon allowance 400 MB + driver 115 MB) = 1,545 MB <= 2,000 MB budget
```

The 400 MB allowance covers the measured 147,396 kB 40-job
ceiling plus ~250 MB of creep headroom (~150–250 further
distinct jobs at the Phase 1 rate of ~1–2 MB per distinct
job). Plainly: the cap bounds **concurrency**. A single very
long session's creep past its 400 MB allowance is a named
residual, not something this cap claims to bound.
Out-of-cap residual, named per brief: `ae2run_probe.py`'s
separate daemon is not covered — a driver using the probe
holds a second daemon outside these slots.

### Proof 1 — sanity, cap code in place

```
0x0834615c IDENTICAL [a:35]
```
exit 0. (`px-scratch-w4/proof1.log`)

### Proof 2 — cap enforcement, 6 concurrent control drivers

6 × `fn_diff_test.py 0x0834615c --corpora a`, separate
processes, staggered 2 s, sampled every 0.5–1 s
(`proof2.py` / `proof2b.py` / `proof2c.py`, three runs, same
shape every run):

- Max live pin-daemons at any sample: **3** (never above).
- Max summed RSS (live daemons + their driver processes):
  **650,612 kB = 635.4 MB** (runs: 646,516 / 647,308 /
  650,612 kB) — ≤ 2,000 MB at every sample, ~1/3 of budget.
- All 6 drivers exit 0 with `0x0834615c IDENTICAL [a:35]`.
- Queueing shape: completion in two waves — drivers 0–2
  done at t=10.0 / 10.0 / 11.1 s, drivers 3–5 at t=14.3 /
  16.1 / 16.8 s; daemon PID windows (first/last seen):
  1.0–3.0, 4.0–7.1, 6.0–10.6, 8.6–13.7, 11.1–15.7,
  13.1–16.7 s. Honest note: the control job's daemon window
  is short (~2–5 s), so at a 2 s stagger the default-3 run
  produced no stderr wait notices — attempts rarely found
  all 3 slots held. Blocking itself is proven directly in
  Proof 3, and in a supplementary run at
  `AE2RUN_MAX_DAEMONS=1` (3 control drivers, 2 s stagger),
  where driver 2 printed verbatim
  `ae2run_client: daemon cap reached (1 live daemons max, AE2RUN_MAX_DAEMONS); waiting for a free slot (0s)`
  and still finished `IDENTICAL [a:35]` (`proof2d.log`).

### Proof 3 — death release (`proof3.py`, `proof3.log`)

3 long drivers on the 40-job growth list
(`~/workspace/airreps/px-scratch-w1/growth-list.txt`):

- t=2.1 s: 3 daemons live, parents = the 3 long drivers
  (pids 41966/41976/41989 ← 41818/41819/41817). All slots held.
- t=2.1 s: 4th driver (control command) launched.
- t=22.1 s, after 20 s: 4th still running, **no daemon of
  its own**, stderr verbatim:
  `ae2run_client: daemon cap reached (3 live daemons max, AE2RUN_MAX_DAEMONS); waiting for a free slot (0s)`
- t=22.1 s: `kill -9` on long driver 0 (pid 41817) — the
  signal `Process.kill()` sends; no slot files touched, no
  manual cleanup of any kind.
- t=30.4 s: 4th driver finished on its own, exit 0,
  `0x0834615c IDENTICAL [a:35]`. The flock died with the
  killed driver and the waiter took the slot.
- Cleanup afterwards killed the remaining long drivers and
  daemons; 0 pin daemons left.

Skipped / not checked: nothing in the brief. Residuals
named above: single-session creep past the per-daemon
allowance, and `ae2run_probe.py`'s separate daemon outside
the cap.

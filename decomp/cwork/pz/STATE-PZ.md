# STATE-PZ — Task PZ (Steps 1-3 COMPLETE; production switched, RESULTS-PZ.md)

Step 1 branch: pz-signal off py-opt 3bfee8519. Worktree: ~/workspace/airreps/pz-wt.
Steps 2+3 worktree: ~/workspace/airreps/pz-land-wt. Production pin now
serves md5 04d1e0385d22b83848f9284b2d49307e (see bottom section).

## Phase 0 survey (2027-01-01 ~22:57-23:00 CET, measured)
- Global: MemTotal 8,190,780 kB; MemAvailable 5,804,236 -> 6,406,672 kB
  across two reads minutes apart (buff/cache swings); SwapTotal
  1,048,572 kB, SwapFree ~726-732 MB. NOTE: tonight MemAvailable is
  NOT at the chronic 1.4-1.6 GiB from the charter's 22:51 read; it
  fluctuates with cache. The wart stands regardless: the old signal
  keys on other tenants, not on AirReps' own footprint.
- Own population (/proc scan, exe basename starts "ae2run" OR cmdline
  mentions fn_diff_test.py/ae2run_client/capture.py): 0 processes,
  0 kB RSS — AirReps idle. Readable: YES.
- Own cgroup: /proc/self/cgroup = "0::/"; /sys/fs/cgroup has NO
  memory.current / memory.max; cgroup.controllers is EMPTY.
  => no memory controller delegated (confirms prior record). The
  own-cgroup signal does NOT exist on this box; do not rely on it.
- /proc/meminfo MemAvailable: readable: YES (emergency floor input).

## Design (decided, see SHARD-PZ-S1 for full justification)
Hybrid, auto mode: HIGH iff own_pop_rss + 652 MB (one more daemon
allowance) <= 2,000 MB budget AND MemAvailable >= 512 MiB floor;
LOW otherwise. Floor 512 MiB ~ N=2 low-gear footprint
2 x (135 MB low peak + 115 MB driver) = 500 MB.
Fail-safe: own-pop signal unreadable => LOW, log once (reverses
PY's fail-HIGH for meminfo; memory-fail-closed). Proc root is
env-indirectable via AE2RUN_PROC_ROOT (default /proc) so the
fail-safe is testable. high|low overrides unchanged; re-read
throttle unchanged (1024 inserts / 5 s).

## Status
- [x] survey
- [x] implement cover.rs (8772a6b89)
- [x] build + pin (md5 04d1e0385d22b83848f9284b2d49307e)
- [x] proof HIGH (session40 auto x2: CPU 14.68/15.04 s, peak 636,284/637,276 kB, 576 MiB line own_pop=115)
- [x] proof LOW (fillers own 1,475,760 kB; fresh auto 48 MiB, own_pop=1353, budget_ok=false)
- [x] proof fail-safe (AE2RUN_PROC_ROOT=/nonexistent-pz-proc -> 48 MiB LOW line, IDENTICAL)
- [x] spot-check control 0x0834615c a -> IDENTICAL [a:35] (clean auto, HIGH line)
- [x] SHARD-PZ-S1.md written; commit + push in progress

## Steps 2+3 (2027-01-01 ~23:07-23:35 CET) — DONE, see RESULTS-PZ.md
- [x] Landing: ff-merge (linear ancestry, merge-base = main tip
  d19cff2da) in pz-land-wt; push d19cff2da..1b05d29a9 to
  origin/main, no force; content byte-match verified per file.
- [x] Build from landed tree: build.sh --v2, md5
  04d1e0385d22b83848f9284b2d49307e (= Step 1 binary,
  reproducible), sha256 7f17541ec9d05b92bfa3bda25ba91ea2…,
  stamp hostsig 45258db9ba7a15ef.
- [x] Fresh admission (corpora provisioned standing way,
  10,018 / 9,938 files): parity 8/8, fail probe 36 / 0,
  ADMITTED; wrapper ADMIT_OK True in landed tree and in the
  production checkout.
- [x] Switch: pin target-v2/release/ae2run now 04d1e038…;
  outgoing 32ef6f1f… preserved at
  ~/workspace/airreps/pz-scratch/ae2run-outgoing-32ef6f1f67b95a773cbee8759916a6a1.
- [x] Verdict: control IDENTICAL [a:35]; 40-job log diff vs
  outgoing production log EMPTY (0x081cae68 DIVERGENT
  reproduced exactly).
- [x] Concurrency: 4 drivers, max live daemons 2, summed RSS
  1,316,760 kB, kill -9 slot holder → queued drivers proceeded
  unaided, all IDENTICAL.
- [x] Clean shell (env -i): ensure serves 04d1e038… in both
  trees; fresh control IDENTICAL; gear line HIGH
  own_pop=120 MiB, avail=1316 MiB, budget_ok=true,
  floor_ok=true.
- [x] RESULTS-PZ.md written + pushed on origin/main.

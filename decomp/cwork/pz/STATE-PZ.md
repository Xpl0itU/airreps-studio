# STATE-PZ — Task PZ Step 1 (signal change + both-directions proof)

Branch: pz-signal off py-opt 3bfee8519. Worktree: ~/workspace/airreps/pz-wt.
Production pin untouched; experimental pin: ~/workspace/airreps/pz-scratch/ae2run-v2-pz-signal.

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

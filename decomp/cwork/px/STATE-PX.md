# STATE-PX — ae2run memory optimization (Task PX)

Charter: maintainer order 2027-01-01 20:41 CET. All other AirReps campaign work
paused; this workstream's numbers are what unpauses it.
Branch: px-mem · Worktree: ~/workspace/airreps/px-wt · Base: origin/main.

## Live evidence at start (2027-01-01 ~20:44 CET, ps on host)
- Two ae2run daemon instances (oz-wt build) running: RSS 1,128 MB and 811 MB,
  VSZ ~3.5 GB / ~3.3 GB. Drivers: oa_fn_diff.py / blob_gate_driver.py /
  regate190_rust.py (PR Phase 1 regate work, pause order relayed by parent).
- Maintainer's 20:39 measurement: 5 instances 950/850/687/329/328 MB RSS,
  ~0.7 GB Python drivers, AirReps total ~4.0 GB of 8.0 GB.

## Phases
- [x] Phase 0 — profile: DONE 2027-01-01 (shards P0-W1-PROFILE.md,
      P0-W2-CODEAUDIT.md). Reference workload: fn_diff_test.py formed gate,
      control 0x0834615c corpora a (IDENTICAL [a:35]).
      Measured: idle daemon 22 MB; single-job peak 487,560 kB RSS, 99.3%
      private anon, PSS ~= RSS (nothing shared). Growth: +212,500 kB over
      40 jobs, no plateau (per-record retention). Foreign aged daemon:
      1,609,224 kB RSS. Driver: ~115 MB RSS.
      Convicted, ranked: (1) wincache seeded fills (cover.rs:81,93) —
      process-global, <=144 case sets x 12.02 MiB = 1.69 GiB worst, pure
      memoisation of deterministic fills; step +144,548 kB at job 16
      ~= 12 new sets x 12.02 MiB. (2) ORIG_CACHE (runner.rs:1757) —
      <=2048 entries x >=146 KiB ~= 292 MiB worst, cliff-clear only.
      (3) thread-local pools ~49.4 MiB host floor/thread x <=4 threads,
      Unicorn TB cache unbounded by any ctl. Image file is only 2.59 MiB;
      file-backed RSS 1.8 MB — page cache/mmap theories exonerated.
- [ ] Phase 1 — in flight (W3): byte-cap wincache (~48 MiB), ORIG_CACHE
      2048 -> 128 entries; both are verdict-neutral memoisation caps.
      Rebuild --v2 in px-wt, pin at px-scratch (non-canonical), regression:
      control + W1's 40-job list, verdicts vs production binary must match
      exactly; re-measure control peak + 40-job growth. If peak still
      >300 MB, try Unicorn TB-cache ctl next and report.
- [ ] Phase 2 — driver-enforced concurrency cap sized so AirReps total
      <= ~2 GB with a protected build running; enforcement proven live.

## Rules in force
- No adjudication-semantics change. Any verdict delta = optimised build does
  not ship; delta is the headline.
- All long jobs under ~/workspace/tools/supervisor/batch-run (fg-run only for
  priority). Frozen process = paused, never respawn.
- Nothing flashed, nothing published, no ledger changes.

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
- [ ] Phase 0 — profile: reference workload named; per-instance peak breakdown
      (smaps_rollup, smaps by mapping, PSS vs RSS, Unicorn allocations, image
      copies, buffers, growth-over-jobs curve, Python driver footprint).
- [ ] Phase 1 — reduce per-instance peak to <= ~300 MB on the reference test
      (or report measured floor). Regression sample: control 0x0834615c + >=20
      records spanning identical/divergent/untestable, gated before/after,
      verdicts must be IDENTICAL set. Fresh admission, x86-64-v2 stamp.
- [ ] Phase 2 — driver-enforced concurrency cap sized so AirReps total
      <= ~2 GB with a protected build running; enforcement proven live.

## Rules in force
- No adjudication-semantics change. Any verdict delta = optimised build does
  not ship; delta is the headline.
- All long jobs under ~/workspace/tools/supervisor/batch-run (fg-run only for
  priority). Frozen process = paused, never respawn.
- Nothing flashed, nothing published, no ledger changes.

# STATE-PY — Task PY (ae2run optimisation round 2: memory + CPU, kernel-inspired)

Charter: maintainer 2027-01-01 21:37 CET — "Keep optimizing even further,
push every lever" / "Both memory and cpu usage btw" / "Look at the linux
kernel source code for inspiration/ideas". Production switch waits on this
round. Campaign (PR/PU/PW) stays paused. Nothing flashed/published, no ledger.

## Setup
- Branch `py-opt` off px-mem tip 860f3ea5b. Worktree ~/workspace/airreps/py-wt.
- PX binary (round-1 optimised): md5 8a6e785d4e6c602df627bb85d322375e,
  pin ~/workspace/airreps/px-scratch/ae2run-v2-px, ADMITTED.
- Production binary: md5 32ef6f1f… (untouched).
- PX baselines (formed gate, fn_diff_test.py 0x0834615c --corpora a):
  prod peak 487,716 kB; PX peak 103,884 kB; 40-job ceiling 700,048 → 147,396 kB.
- PX residuals in scope: (i) ~1–2 MB/distinct-job creep (TB cache unbounded),
  (ii) probe daemon outside cap, (iii) Python driver ~115 MB each.

## Phases
- [ ] P0-W1 kernel idea mine → decomp/cwork/py/P0-W1-KERNEL.md
- [ ] P0-W2 CPU profile → decomp/cwork/py/P0-W2-CPUPROFILE.md
- [ ] P1 levers (a)–(h), each kept/rejected/parked with numbers
- [ ] P2 proof: control IDENTICAL, 40-job log diff empty, fresh admission,
      cap re-derived + proven, 3-column before/after table
- [ ] RESULTS-PY.md synthesis

## Rules
- Host controls v5: batch-run / fg-run wrappers on every long job.
- Total AirReps ≤ ~2 GB while a protected build runs; daemon cap (3) in force
  for production-path runs; experimental pins respect the same discipline.
- Verdict safety fail-closed: any verdict delta stops landing, headlines report.
- Kernel source = inspiration only; no GPL code copied into the tree.

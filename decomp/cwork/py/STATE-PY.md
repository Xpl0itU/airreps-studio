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
- [x] P0-W1 kernel idea mine → decomp/cwork/py/P0-W1-KERNEL.md (commit 3f05a183e)
      Linux 7.4.0 sparse tree at ~/workspace/tools/src/linux (READ ONLY, flagged).
      14 mechanisms, 7 promising. Top: TB-cache ctl + bounded pools; shrinker
      registry; mmap image (kill 5 to_vec copies); malloc_trim/MADV_FREE;
      PSI-adaptive cap.
- [x] P0-W2 CPU profile → decomp/cwork/py/P0-W2-CPUPROFILE.md (commit bbce6d576)
      Startup 8 ms = 0.25% → fork/pre-spawn DEAD. Retranslation tax ≈35–55 ms
      per job shape cold vs 1.4 ms warm. Driver fixed cost ≈0.95 s/invocation.
      BIG: PX caps cost CPU — session40 daemon job-time 27.96 s (PX) vs
      7.85 s (prod), wall 42.46 vs 19.47 s, at 150 vs 699 MB RSS.
- [ ] P1-W3 memo-cap A/B + retune, TB-cache bound, creep, page return (running)
- [ ] P1-W4 warm persistent daemon + driver fixed-cost cut (running)
      (d) fork REJECTED on P0 evidence; (h) cross-process TB cache PARKED —
      both recorded in W4's report.
- [ ] P2 proof: control IDENTICAL, 40-job log diff empty, fresh admission,
      cap re-derived + proven, 3-column before/after table
- [ ] RESULTS-PY.md synthesis

## Rules
- Host controls v5: batch-run / fg-run wrappers on every long job.
- Total AirReps ≤ ~2 GB while a protected build runs; daemon cap (3) in force
  for production-path runs; experimental pins respect the same discipline.
- Verdict safety fail-closed: any verdict delta stops landing, headlines report.
- Kernel source = inspiration only; no GPL code copied into the tree.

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
- [x] P1-W3 (commit 531078f22/cd02d214f): A/B — wincache cap = 100% of PX's
      3.6× CPU tax (35.2 s), ORIG_CACHE cap = 0.0 s. Caps < working set
      (43–48 sets ≈ 576 MiB) thrash at any size 96–384 MiB. Pick: wincache
      576 + ORIG 128 → session40 daemon CPU 8.69 s, peak 636,308 kB.
      TB flush every 64 pooled runs kept (148,288→136,464 kB at PX caps,
      CPU unchanged; bindings have flush only, no ctl_set_tb_cache).
      malloc_trim kept (−12.4 MB peak-then-idle). Final binary md5
      37e35d80…, pin py-scratch/ae2run-v2-py. Verdicts clean.
- [x] P1-W4 (commits 8731377/8f4023b/feae4de): warm daemon built + isolation
      PROVEN (byte-identical logs, interleave, kill-recovery) but ≈0 CPU
      win at PX caps → re-measure after retune (P2). Compile cache landed
      (driver CPU −14%, outputs byte-identical) → flip recommended.
      (d) fork REJECTED on P0 evidence; (h) cross-process TB cache PARKED.
      Probe daemon stays outside cap/warm; bare idle 5,368 kB.
- [x] P2-W5 (commits e68f525..d0ba56b + RESULTS): pressure-adaptive
      wincache cap landed (576 nominal / 48 under MemAvailable < 2 GiB,
      AE2RUN_WINCACHE_MODE=high|low|auto; forced ends reproduce static
      ends, auto spent a full session40 in LOW under real pressure).
      Warm re-measured: 0.40 s daemon CPU/repeat vs 1.95 fresh (-79%)
      -> flip recommended, NOT flipped. Ccache re-proven + flipped
      default ON (AE2RUN_CCACHE=0 opt-out). Final binary md5
      50897a93..., pin py-scratch/ae2run-v2-py-final, ADMITTED.
      Cap re-derived N=2 (2x(652+115)=1,534 <= 2,000; N=3=2,301 not
      guaranteed), client default 3 -> 2, proven (max live 2, summed
      RSS 1,317,104 kB, kill -9 recovery).
- [x] P2 proof: control IDENTICAL [a:35], 40-job log diff EMPTY
      (fresh + warm + ccache routes), fresh admission ADMITTED
      (parity 8/8, fail probe 36/0; corpora provisioned the standing
      way after a sample-size rejection), cap re-derived + proven,
      3-column before/after table in P2-W5-RESULTS.md.
- [x] RESULTS-PY.md synthesis (coordinator)

## Rules
- Host controls v5: batch-run / fg-run wrappers on every long job.
- Total AirReps ≤ ~2 GB while a protected build runs; daemon cap (3) in force
  for production-path runs; experimental pins respect the same discipline.
- Verdict safety fail-closed: any verdict delta stops landing, headlines report.
- Kernel source = inspiration only; no GPL code copied into the tree.

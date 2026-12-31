# NX-2 STATE — re-validation of OC's R1 fixed set (60 records)

Coordinator worktree: ~/workspace/airreps/nx2-wt (branch nx2-validation @ oc-fix tip c15d761d5)
Charter: decomp/cwork/oc/RESULTS-OC.md §5 (on oc-fix). Daemon pin: md5 32ef6f1f67b95a773cbee8759916a6a1 (in-worktree x86-64-v2 build), sanity control fn_diff 0x0834615c corpus a -> IDENTICAL [a:35].

## Shards
- A: oc-p1a 15 records + contested 0x081e31bc warm/cold protocol -> ~/workspace/airreps/nx2-shards/a/
- B: oc-p1b 15 records (incl. 0x0822f010 special) -> ~/workspace/airreps/nx2-shards/b/
- C: oc-p1c 18 records -> ~/workspace/airreps/nx2-shards/c/
- D: oc-p1d 12 records + contested 0x082eb4f2 observability -> ~/workspace/airreps/nx2-shards/d/

## Excluded (never cleared by implication)
0x082d4b00 BLOCKER (parked c5dfa9c30), 16 PULLED, Phase-2 queue 2,029 + 122.

## Status
- [x] Central daemon rebuild in oc-wt: md5 32ef6f1f67b95a773cbee8759916a6a1 = pin (fresh build 2026-12-30T20:25Z, hostsig 45258db9ba7a15ef)
- [x] Central cross-validation DONE (nx2-shards/central/CROSS-VALIDATION.md): control exact; all 4 unfixed exemplars convicted under the repaired runner (divergent and/or joint_fail axes); count/axis drift vs OC Phase-0 artefacts recorded, conviction direction unchanged.
- [x] Shard B CLOSED (nx2-shards/b/RESULTS-NX2-B.md + account-b.csv): gates all 15 IDENTICAL, tallies = OC exactly; fuzz 3,000 cases / 2,989 comp / 0 div / 0 joint; specials verified from compiled candidates (veneer plain-bl x2, 267e78 6-arg stack slots, 2f010 no-IT-block form); F2 six cases C pass / R pass 6/6; 0x0825e8fc VALIDATED via discriminating directed case (fixed pass, return-sel mutant FAILS). B verdicts: 12 VALIDATED, 3 WITH-NAMED-RESIDUE (0x0826369c tail r3, 0x0828b0ec both tails' r3, 0x0828be94 mid-body call r3 — each: value differs from stock's, receiving callee provably never reads it, no leg observes a difference), 0 NOT VALIDATED.
- [x] Shard C CLOSED via NX2-C2 (nx2-shards/c/RESULTS-NX2-C.md + account-c.csv): gates all 18 IDENTICAL, every tally = OC exactly; fuzz 3,600 cases / 3,382 comp / 0 div / 0 joint; specials confirmed (submit x5 per record, bd16c m-not-a3, ac034 skip identity, c0948 directed 8/8 + fuzz joint 0 post-fix). C verdicts: 16 VALIDATED, 1 RESIDUE (0x082cacec, downstream store gate-unobservable), **1 NOT VALIDATED — NEW CONVICTION 0x082d4e24**: tbb table bytes at 0x082D4E2E misread as code by Capstone sweep and OC; real a0=4 arm = code 4 iff a1 in {1,2}, r2 never written; twins compute 4 iff a1<3 and pass r2=a1>>16. Minimized repro: a0=4,a1=0 -> stock tail (6,6,a2,a3) vs twins (4,4,0,a3) to 0x8309900. Gate/fuzz blind (RAM-thunk tail + corpora never combine a0=4 with a1=0). Write-up: nx2-shards/c/review/finding-082d4e24.md.
- [x] Shard D CLOSED via NX2-D2 (nx2-shards/d2/): fuzz re-run 2,400 cases / 2,019 comparable / 0 div / 0 joint; eb4f2 settled VALIDATED-WITH-NAMED-RESIDUE (Path A via corpus b 24 comp, Path B via directed 12 comp pass; residue = corpus-a unobservable, stock fault). D verdicts: 8 VALIDATED, 4 WITH-NAMED-RESIDUE (eb4f2, 357fac, fa28, 308ad0 — leftover-arg class), 0 NOT VALIDATED.
- NOTE: the exec listing of nx2-shards/d drew a runtime execution-risk flag. Handling: that tree is READ-ONLY TEXT for the coordinator (no execution, no git, no copying its files into the repo); D2 was briefed to not use it at all. D's raw artefacts stay at their shard path, cited not copied; RESULTS-NX2 will carry the provenance note, and integrating those raw files would need the maintainer's explicit go-ahead.
- [x] Shard A CLOSED (nx2-shards/a/RESULTS-NX2-A.md + account-a.csv): gates all 15 IDENTICAL, tallies byte-identical to OC; fuzz 3,000 cases / 0 div / 0 joint. Contested 0x081e31bc CONFIRMED exactly (5/5 cold runs: same 7 C-leg skips, RS never affected; 3/3 warm runs clean; warmed gate = OC's numbers) — VALIDATED-WITH-NAMED-RESIDUE under the warm-up protocol. A verdicts: 8 VALIDATED, 7 WITH-NAMED-RESIDUE (d1738 tail-arm skips, e31bc §3, e4da8/e61a8 handler crash-path skips, 20fc80 low comparable, f2e9c/2131d4 post-bl residue note), 0 NOT VALIDATED.
- [x] Merge accounts -> decomp/cwork/nx2/nx2-master-account.csv (60 rows: 44 VALIDATED / 15 RESIDUE / 1 NOT VALIDATED; fuzz totals 12,000 cases, 11,102 comparable, 0 div, 0 joint)
- [x] RESULTS-NX2.md written (decomp/cwork/RESULTS-NX2.md); commit + push nx2-validation

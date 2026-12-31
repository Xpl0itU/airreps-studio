# RESULTS-OZ-P1E-gates — Task OZ Phase 1-E: relocated gating of the 64 Block-5 graduates packed in-segment by Phase 1-D

Date: 2026-12-31. Worktree `oz-wt`, branch `oz-expansion`.
Per-record account JSONs: `decomp/cwork/oz/p1e/account-<tag>.json`;
runner `p1e/p1e_gate_runner.py`; diagnostic `p1e/diag_inplace.py`;
logs `p1e/gate-<tag>.log`, `p1e/fndiff-<tag>.json`,
`p1e/diag-<tag>-<standing|recipe>.log`, `p1e/diag-fndiff-<tag>.json`.

## Population

The 64 records Phase 1-D moved from Block 5 into Blocks 1/2 with
a pack_fragment: measured rows of `oz-worklist-measured.csv` with
block 1 or 2 whose block in `oz-worklist-ranked.csv` was 5 —
56 into Block 1, 8 into Block 2 (matches RESULTS-OZ-P1D counts).

## Method (exactly Phase 1-A)

Per record: `oa_gate_driver.py <addr> <census_span> <rs_src>
<ledger config> <entry_symbol> <pack_fragment cave>` then
`oa_fn_diff.py <addr> <cave> --corpora a,b,c` (no harvest;
corpus c untestable in every row, expected and stated).
Production Blood daemon on the managed route (oz-wt build,
md5 3244bc5e4d067de62ddc5fd1552c4347, admitted in Phase 1-A;
`AE2RUN_BIN` unset throughout; no rebuild or re-admission was
needed — the admitted binary served every gate).
Build gated = the fit build Phase 1-D measured for the record
(min(standing, recipe) blob in `p1d/size-<tag>.json`):
39 records gated with their snapshot-6 NY recipe env, 25 with
the standing build (no env). Acceptance (gate legs only; the
asm leg is Phase 1-F): gate exact-hold (comparable ≥ baseline,
failures 0, blocks full and ≥ baseline, verdict = baseline
tier) AND fn_diff IDENTICAL AND joint_fail(a+b) == 0.
**No fixes were made; failures are classified only.**

**Score: 59 PASS / 5 FAIL of 64**
(Block 1: 53/56 PASS;
Block 2: 6/8 PASS.)

| addr | block | cave | build gated | gate comparable (base) | gate failures | blocks | fn_diff comparable | joint_fail a+b | verdict |
|---|---|---|---|---|---|---|---|---|---|
| 0x081ca9d8 | 1 | 0x083267e8 | standing | 35 (35) | 0 | 1/1 | 97 | 0 | PASS |
| 0x081ca9e8 | 1 | 0x0832686c | standing | 35 (35) | 0 | 1/1 | 97 | 0 | PASS |
| 0x081ca9fc | 1 | 0x083268ae | standing | 35 (35) | 0 | 1/1 | 97 | 0 | PASS |
| 0x081caa10 | 1 | 0x083268f0 | standing | 35 (35) | 0 | 1/1 | 97 | 0 | PASS |
| 0x081caa24 | 1 | 0x08326932 | standing | 35 (35) | 0 | 1/1 | 97 | 0 | PASS |
| 0x081caa38 | 1 | 0x08326974 | standing | 35 (35) | 0 | 1/1 | 97 | 0 | PASS |
| 0x081cb170 | 1 | 0x0831125e | NY (rs=json c=standing) | 21 (21) | 0 | 2/2 | 87 | 0 | PASS |
| 0x081cb500 | 2 | 0x0832706a | standing | 28 (28) | 0 | 3/3 | 95 | 0 | PASS |
| 0x081cc058 | 1 | 0x083269f8 | standing | 28 (28) | 0 | 1/1 | 90 | 0 | PASS |
| 0x081cc0c6 | 1 | 0x0830e3c4 | NY (rs=json c=o2) | 28 (28) | 0 | 1/1 | 90 | 0 | PASS |
| 0x081cc1d4 | 1 | 0x0830c05a | NY (rs=json c=standing) | 28 (28) | 0 | 1/1 | 90 | 0 | PASS |
| 0x081cc1e6 | 1 | 0x083111ce | NY (rs=json c=o2) | 28 (28) | 0 | 1/1 | 90 | 0 | PASS |
| 0x081cc200 | 1 | 0x083111aa | NY (rs=json c=o2) | 28 (28) | 0 | 1/1 | 90 | 0 | PASS |
| 0x081cc21c | 1 | 0x0830f6b8 | NY (rs=json c=o2) | 28 (28) | 0 | 1/1 | 90 | 0 | PASS |
| 0x081cc354 | 1 | 0x0830c0d8 | NY (rs=json c=standing) | 28 (28) | 0 | 1/1 | 90 | 0 | PASS |
| 0x081cc444 | 1 | 0x08326e9c | NY (rs=json c=o2) | 28 (28) | 0 | 1/1 | 90 | 0 | PASS |
| 0x081cc46c | 1 | 0x08326c4a | NY (rs=json c=o2) | 36 (36) | 0 | 3/3 | 98 | 0 | PASS |
| 0x081cc4c0 | 1 | 0x08326c8c | NY (rs=json c=o2) | 36 (36) | 0 | 3/3 | 98 | 0 | PASS |
| 0x081cc7f0 | 1 | 0x083260de | NY (rs=json c=o2) | 103 (103) | 0 | 1/1 | 233 | 0 | PASS |
| 0x081cc95c | 1 | 0x08326dd6 | NY (rs=json c=o2) | 28 (28) | 0 | 1/1 | 90 | 0 | PASS |
| 0x081cc984 | 1 | 0x08326e18 | NY (rs=json c=o2) | 28 (28) | 0 | 1/1 | 90 | 0 | PASS |
| 0x081cc9ac | 1 | 0x08326e5a | NY (rs=json c=o2) | 28 (28) | 0 | 1/1 | 90 | 0 | PASS |
| 0x081ccc78 | 1 | 0x08326c08 | NY (rs=json c=o2) | 103 (103) | 0 | 3/3 | 233 | 0 | PASS |
| 0x081ccce0 | 1 | 0x0831135a | NY (rs=json c=o2) | 28 (28) | 0 | 1/1 | 90 | 0 | PASS |
| 0x081cd35c | 1 | 0x08326722 | standing | 35 (35) | 0 | 1/1 | 97 | 0 | FAIL — C defect (C-twin only; the Rust port does not mirror it) |
| 0x081cd36a | 2 | 0x083163e0 | standing | 35 (35) | 0 | 1/1 | 97 | 0 | PASS |
| 0x081cd370 | 1 | 0x0832665c | standing | 35 (35) | 0 | 1/1 | 97 | 0 | FAIL — C defect (C-twin only; the Rust port does not mirror it) |
| 0x081cd37e | 1 | 0x083111f2 | NY (rs=json c=o2) | 35 (35) | 0 | 7/7 | 97 | 0 | PASS |
| 0x081cd7ec | 2 | 0x083164a4 | standing | 35 (35) | 0 | 1/1 | 97 | 0 | PASS |
| 0x081ce3d0 | 1 | 0x08325b4e | standing | 35 (35) | 0 | 1/1 | 97 | 0 | PASS |
| 0x081ce434 | 2 | 0x08322b9c | standing | 35 (35) | 0 | 3/3 | 97 | 0 | PASS |
| 0x081ce4c4 | 1 | 0x083269b6 | standing | 35 (35) | 0 | 1/1 | 97 | 0 | PASS |
| 0x081ce4d0 | 2 | 0x08326f62 | standing | 4 (35) | 0 | 1/1 | 7 | 0 | FAIL — testability (comparable shortfall vs stale ledger baseline; no divergent case in either geometry) |
| 0x081ce4e4 | 1 | 0x083267a6 | standing | 35 (35) | 0 | 1/1 | 97 | 0 | PASS |
| 0x081ce4f4 | 1 | 0x08326764 | standing | 35 (35) | 0 | 1/1 | 97 | 0 | PASS |
| 0x081ce5cc | 1 | 0x0832669e | standing | 35 (35) | 0 | 1/1 | 97 | 0 | PASS |
| 0x081ce5e4 | 1 | 0x0832682a | standing | 35 (35) | 0 | 1/1 | 97 | 0 | PASS |
| 0x081cedb0 | 1 | 0x083266e0 | standing | 35 (35) | 0 | 1/1 | 97 | 0 | PASS |
| 0x081cee40 | 1 | 0x08310430 | standing | 103 (103) | 0 | 1/1 | 233 | 0 | PASS |
| 0x081cee80 | 2 | 0x08326fa4 | standing | 1 (35) | 0 | 1/1 | 3 | 0 | FAIL — testability (comparable shortfall vs stale ledger baseline; no divergent case in either geometry) |
| 0x081cf04c | 1 | 0x0832661a | standing | 36 (36) | 0 | 4/4 | 98 | 0 | PASS |
| 0x081d0004 | 1 | 0x08326b84 | NY (rs=json c=o2) | 36 (36) | 0 | 4/4 | 98 | 0 | PASS |
| 0x081d003c | 1 | 0x08326bc6 | NY (rs=json c=o2) | 36 (36) | 0 | 4/4 | 98 | 0 | PASS |
| 0x081d0134 | 2 | 0x08327130 | NY (rs=json c=o2) | 35 (35) | 0 | 1/1 | 97 | 0 | PASS |
| 0x081d053c | 1 | 0x08326ede | NY (rs=json c=o2) | 35 (35) | 0 | 3/3 | 97 | 0 | PASS |
| 0x08228f20 | 1 | 0x0830a58c | NY (rs=json c=o2) | 35 (35) | 0 | 1/1 | 97 | 0 | PASS |
| 0x08228f34 | 1 | 0x08311162 | NY (rs=json c=o2) | 45 (45) | 0 | 3/3 | 107 | 0 | PASS |
| 0x0822a578 | 1 | 0x08326aee | NY (rs=json c=o2) | 35 (35) | 0 | 1/1 | 97 | 0 | PASS |
| 0x08237e78 | 1 | 0x08326f20 | NY (rs=json c=o2) | 21 (21) | 0 | 5/5 | 81 | 0 | PASS |
| 0x08265370 | 1 | 0x08340b0c | NY (rs=json c=o2) | 35 (35) | 0 | 1/1 | 97 | 0 | PASS |
| 0x0826537c | 1 | 0x0830c0cc | NY (rs=json c=o2) | 35 (35) | 0 | 1/1 | 97 | 0 | PASS |
| 0x0828bc5c | 1 | 0x08326b42 | NY (rs=json c=o2) | 79 (79) | 0 | 1/1 | 209 | 0 | PASS |
| 0x0828d694 | 2 | 0x083271f6 | NY (rs=json c=o2) | 35 (35) | 0 | 1/1 | 97 | 0 | PASS |
| 0x0828d720 | 1 | 0x08326756 | NY (rs=json c=o2) | 79 (79) | 0 | 2/2 | 209 | 0 | PASS |
| 0x0828d860 | 1 | 0x08326d94 | NY (rs=json c=o2) | 35 (35) | 0 | 4/4 | 97 | 0 | PASS |
| 0x0828e328 | 1 | 0x08326abe | NY (rs=json c=o2) | 103 (103) | 0 | 1/1 | 233 | 0 | PASS |
| 0x0828e358 | 1 | 0x0830c104 | NY (rs=json c=o2) | 35 (35) | 0 | 1/1 | 97 | 0 | PASS |
| 0x0828e4c8 | 1 | 0x08326b00 | standing | 104 (104) | 0 | 7/7 | 234 | 0 | PASS |
| 0x0828f154 | 1 | 0x08311186 | NY (rs=json c=o2) | 35 (35) | 0 | 1/1 | 97 | 0 | PASS |
| 0x0828f584 | 1 | 0x08326cce | NY (rs=json c=o2) | 28 (28) | 0 | 1/1 | 90 | 0 | PASS |
| 0x0828f63c | 1 | 0x08326d10 | NY (rs=json c=o2) | 28 (28) | 0 | 1/1 | 90 | 0 | PASS |
| 0x0828f65c | 1 | 0x08326d52 | NY (rs=json c=o2) | 28 (28) | 0 | 1/1 | 90 | 0 | PASS |
| 0x082d5528 | 1 | 0x08326a3a | NY (rs=json c=o2) | 103 (103) | 0 | 1/1 | 233 | 0 | PASS |
| 0x082d5550 | 1 | 0x08326a7c | NY (rs=json c=o2) | 0 (103) | 0 | 0/1 | 0 | 0 | FAIL — testability (no comparable case forms in any geometry; sim-render-frame class) |

## Failure classifications (diagnostics in the accounts; `p1e/diag-*.log`)

- **0x081cd35c — C defect (C-twin only; the Rust port does not mirror it).** Relocated gate exact-holds (comparable 35/35, failures 0, blocks 1/1) and the in-place diagnostic agrees exactly under standing AND recipe builds (35/35, 0 failures). fn_diff is DIVERGENT in BOTH geometries with the identical signature: 39 divergent cases, every one c_status=fail / r_status=pass, c_detail 'r0 differs', joint_fail(a+b)=0. The Rust port passes vs stock on every comparable case; the C twin fails 39 of 97. Relocation and recipe are excluded as causes; the failure is the fn_diff IDENTICAL leg only, driven by the C leg. First failing case: fn_diff corpus a case all-one: c_status=fail (r0 differs), r_status=pass (identical relocated and in-place).
- **0x081cd370 — C defect (C-twin only; the Rust port does not mirror it).** Same signature as 0x081cd35c: relocated gate exact-holds (35/35, 0 failures, blocks 1/1); in-place diagnostic identical under standing AND recipe (35/35, 0). fn_diff DIVERGENT in both geometries: 39 divergent cases, all c_status=fail / r_status=pass, 'r0 differs', joint_fail(a+b)=0. Port passes vs stock everywhere; C twin fails 39 of 97. Fails the fn_diff IDENTICAL leg only, driven by the C leg. First failing case: fn_diff corpus a case all-one: c_status=fail (r0 differs), r_status=pass (identical relocated and in-place).
- **0x082d5550 — testability (no comparable case forms in any geometry; sim-render-frame class).** Relocated gate verdict no-comparable (0 comparable, 0 failures, blocks 0/1); in-place diagnostic identical under standing AND recipe builds (0 comparable, 0 failures, no-comparable). fn_diff UNTESTABLE relocated and in-place (0 comparable in corpora a+b). Worklist coverage_class=sim-render-frame, tail_exits=1. No case could form, so no port behaviour was contradicted. First failing case: none - no comparable case formed (gate no-comparable; fn_diff UNTESTABLE, both geometries, both builds).
- **0x081ce4d0 — testability (comparable shortfall vs stale ledger baseline; no divergent case in either geometry).** Relocated: comparable 4 (baseline 35), failures 0, blocks 1/1, tier C-semantic; fn_diff IDENTICAL, comparable 7, joint_fail 0, 0 divergent. In-place is strictly worse, not better: gate comparable 1 with 3 failures (first case arg0=0x3: r0 differs) under standing AND recipe, and in-place fn_diff is IDENTICAL with 0 divergent cases but joint_fail(a+b)=5 - both legs fail the same formed-image cases jointly in-place, a formation property of the in-place geometry for this 14 B tail_exits=1 record, absent at the cave (joint 0). The ledger baseline of 35 comparable is reproduced in neither geometry; no case anywhere shows the Rust leg disagreeing with the C leg or with stock at the cave. First failing case: none at the cave - 0 failures, 0 divergent cases; shortfall is 31 cases non-comparable vs the ledger baseline (in-place first failure, for contrast: case arg0=0x3: r0 differs, joint to both legs).
- **0x081cee80 — testability (comparable shortfall vs stale ledger baseline; no divergent case in either geometry).** Relocated: comparable 1 (baseline 35), failures 0, blocks 1/1, tier C-semantic; fn_diff IDENTICAL, comparable 3, joint_fail 0, 0 divergent. In-place is strictly worse: gate comparable 0 with 1 failure (case arg2=0x1: r0 differs) under standing AND recipe, blocks 0/1; in-place fn_diff IDENTICAL, 0 divergent, joint_fail(a+b)=3 (both legs fail the same formed-image cases jointly in-place; absent at the cave). Ledger baseline 35 comparable reproduced in neither geometry for this 8 B tail_exits=1 record; no leg disagreement exists anywhere. First failing case: none at the cave - 0 failures, 0 divergent cases; shortfall is 34 cases non-comparable vs the ledger baseline (in-place first failure, for contrast: case arg2=0x1: r0 differs, joint to both legs).

## Process notes

- Two VM-restart-class SIGTERM sweeps interrupted the shard
  runs; accounts are written per record, so re-runs resumed
  from disk and every record's account comes from a single
  completed gate + fn_diff pair.
- During the run, an external process deleted tracked files
  under `decomp/cwork/oz/` (RESULTS-OZ-P1D.md, rank_blocks*.py
  and others show as deleted in `git status`) and twice removed
  the untracked P1-E runner from inside the tree. The runner
  was therefore kept outside the worktree during the run and
  is committed here as `p1e/p1e_gate_runner.py`. The deletions
  of other phases' files were NOT restored by this phase —
  they are the coordinator's to reconcile.
- Corpus c untestable in all 64 rows (no harvest supplied,
  per the task's no-harvest invocation).

Skipped: no fixes attempted (separate step after coordinator
review); the asm leg is Phase 1-F, not run here.

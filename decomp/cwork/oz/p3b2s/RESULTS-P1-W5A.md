# RESULTS-P1-W5A — Task PR-P1-W5a: widened re-gate part 1 on the FIXED production daemon

Branch `oz-v8` @ 084038a, worktree `~/workspace/airreps/oz-wt`. Artefacts in
`decomp/cwork/oz/p3b2s/` (drivers + logs in `p1w5/`).

## HEADLINE: set-(b) 33/33 PASS, set-(d) 0/3 PASS (all gate coverage-partial, fn_diff IDENTICAL), census 287/287 complete

Production pin, all verdicts below: `decomp/tools/ae2run/target-v2/release/ae2run`,
md5 **e906c9c621c55534af184225483eb8ea** — verified three times: before the
first verdict, mid-run (after 32/33 set-(b) accounts), and after the last
census leg; identical every time. Control first: 0x0834615c fn_diff
**IDENTICAL, comparable 97** (`bfndiff-w5-control.json`). No admission
refusal was hit at any point.

Method (W4 pattern): drivers `p1w5/regate_build_w5.py` (build form) and
`p1w5/regate190_w5a.py` (recovery form) are the p1w4 drivers with only the
pin assert, daemon md5, `AE2RUN_BIN`/`AE2RUN_HOST_OFF` re-pointed to the
production pin, and w5 account names. Set-(d) accounts use the `w5a` prefix
(`rec190-w5a-*`): the plain `rec190-w5-*` namespace was already in use by the
parallel W5b worker, whose 0x081f8d70 account landed first and made the
first w5 run skip that record; all 3 set-(d) records were therefore re-run
cleanly under `w5a` names (no pz/w4/W5b account overwritten). Standard
unchanged: gate exact-hold AND fn_diff IDENTICAL with joint_fail(a+b) == 0,
per-leg cap 1,200 s. Census instrument verified in-tree, not re-fixed:
`oa_fn_diff.py` lines 49–50 and `blob_fn_diff.py` line 24 pop
`NY_C_OPT`/`NY_C_EXTRA` at startup.

## 1. Set-(b) — 33 relocated build-form records: 33 PASS / 0 FAIL

Accounts `regate-w5-<tag>.json` (+ `bgate-w5-*` / `bfndiff-w5-*`).

| record | gate (comp/base, fail, blocks) | fn_diff (verdict, comp, joint) | verdict |
|---|---|---|---|
| 0x081cc0c6 | 28/28, 0, 1/1 | IDENTICAL 90, 0 | PASS |
| 0x081cc21c | 28/28, 0, 1/1 | IDENTICAL 90, 0 | PASS |
| 0x081cc444 | 28/28, 0, 1/1 | IDENTICAL 90, 0 | PASS |
| 0x081cc46c | 36/36, 0, 3/3 | IDENTICAL 98, 0 | PASS |
| 0x081cc4c0 | 36/36, 0, 3/3 | IDENTICAL 98, 0 | PASS |
| 0x081cc95c | 28/28, 0, 1/1 | IDENTICAL 90, 0 | PASS |
| 0x081cc984 | 28/28, 0, 1/1 | IDENTICAL 90, 0 | PASS |
| 0x081cc9ac | 28/28, 0, 1/1 | IDENTICAL 90, 0 | PASS |
| 0x081ccc78 | 103/103, 0, 3/3 | IDENTICAL 233, 0 | PASS |
| 0x081cd37e | 35/35, 0, 7/7 | IDENTICAL 97, 0 | PASS |
| 0x081d0004 | 36/36, 0, 4/4 | IDENTICAL 98, 0 | PASS |
| 0x081d003c | 36/36, 0, 4/4 | IDENTICAL 98, 0 | PASS |
| 0x081d4440 | 122/122, 0, 13/13 | IDENTICAL 252, 0 | PASS |
| 0x081dc1c0 | 103/103, 0, 1/1 | IDENTICAL 233, 0 | PASS |
| 0x081ec070 | 30/30, 0, 7/7 | IDENTICAL 83, 0 | PASS |
| 0x0820fc80 | 12/12, 0, 5/5 | IDENTICAL 43, 0 | PASS |
| 0x0822f010 | 55/53, 0, 6/6 | IDENTICAL 184, 0 | PASS |
| 0x08237e78 | 21/21, 0, 5/5 | IDENTICAL 81, 0 | PASS |
| 0x0825ef5c | 113/113, 0, 4/4 | IDENTICAL 243, 0 | PASS |
| 0x0826537c | 35/35, 0, 1/1 | IDENTICAL 97, 0 | PASS |
| 0x0826c8e8 | 97/97, 0, 6/6 | IDENTICAL 232, 0 | PASS |
| 0x0828bc5c | 79/79, 0, 1/1 | IDENTICAL 209, 0 | PASS |
| 0x0828d694 | 35/35, 0, 1/1 | IDENTICAL 97, 0 | PASS |
| 0x0828d860 | 35/35, 0, 4/4 | IDENTICAL 97, 0 | PASS |
| 0x0828e328 | 103/103, 0, 1/1 | IDENTICAL 233, 0 | PASS |
| 0x0828e358 | 35/35, 0, 1/1 | IDENTICAL 97, 0 | PASS |
| 0x0828f584 | 28/28, 0, 1/1 | IDENTICAL 90, 0 | PASS |
| 0x0828f63c | 28/28, 0, 1/1 | IDENTICAL 90, 0 | PASS |
| 0x0828f65c | 28/28, 0, 1/1 | IDENTICAL 90, 0 | PASS |
| 0x082c0948 | 21/21, 0, 25/25 | IDENTICAL 94, 0 | PASS |
| 0x082cacec | 79/79, 0, 9/9 | IDENTICAL 214, 0 | PASS |
| 0x082d5528 | 103/103, 0, 1/1 | IDENTICAL 233, 0 | PASS |
| 0x082de898 | 28/28, 0, 1/1 | IDENTICAL 89, 0 | PASS |

Post-fix counting note (case names align 1:1 post-fix): on 3 of the records
that also have pz-era accounts, the new fn_diff comparable is lower than the
pz-era count — that is the pz count inflated by the fault, not lost cases:
0x0828d694 pz 132 → **97**; 0x0828e328 pz 336 → **233**; 0x082de898 pz 117 →
**89**. The other pz-account records match exactly (0x081cd37e 97,
0x081d4440 252, 0x0825ef5c 243, 0x0826c8e8 232). The 7 records that FAILed
in W1B set (b) all PASS here, matching W4's scratch-build proof; the 26
standing PASSes are unmoved.

## 2. Set-(d) — 3 coverage-partial recovery FAILs: 0 PASS / 3 FAIL

Recovery form at the p3b2s recovery caves; accounts `rec190-w5a-<tag>.json`.
All 3 FAIL on the gate leg alone (exact-hold false); fn_diff is IDENTICAL
with joint 0 on all 3. Failure signatures verbatim from the accounts'
gate objects:

| record | cave | gate (comp/base, fail, blocks) | fn_diff (verdict, comp, joint) | verdict |
|---|---|---|---|---|
| 0x081f8d70 | 0x837d9fc | 93/94, 0, 15/16 | IDENTICAL 229, 0 | FAIL |
| 0x082d0d90 | 0x838fcb0 | 86/87, 0, 14/15 | IDENTICAL 230, 0 | FAIL |
| 0x082d1942 | 0x838fd8c | 33/29, 0, 3/5 | IDENTICAL 62, 0 | FAIL |

- 0x081f8d70: `"verdict": "coverage-partial", "formed_verdict": "coverage-partial", "comparable": 93, "failures": 0, "fail_detail": null, "blocks_total": 16, "blocks_covered": 15` (baseline tier `"C-semantic"`, comparable 94, blocks 16/16).
- 0x082d0d90: `"verdict": "coverage-partial", "formed_verdict": "coverage-partial", "comparable": 86, "failures": 0, "fail_detail": null, "blocks_total": 15, "blocks_covered": 14` (baseline tier `"C-semantic"`, comparable 87, blocks 15/15).
- 0x082d1942: `"verdict": "coverage-partial", "formed_verdict": "coverage-partial", "comparable": 33, "failures": 0, "fail_detail": null, "blocks_total": 5, "blocks_covered": 3` (baseline tier `"C-semantic"`, comparable 29, blocks 5/5).

Mode note vs W1B: 0x081f8d70 and 0x082d0d90 are back to their outgoing
(coverage-partial) failure mode on the fixed production daemon — the
W1B-era mode change (gate collapse / DIVERGENT) does not reproduce.
0x082d1942's mode is unchanged, and its fn_diff comparable is 62 here
(post-fix count; the outgoing account's 66 was the inflated count).
These are genuine coverage shortfalls, not daemon artefacts: no candidate
is convicted by this — the standard is exact-hold and the blocks are
simply not all covered.

## 3. Census remainder — 19 legs: all 19 completed, census 287/287

Driver: `p1w2b/census_solo.py` (no args), run under batch-run from `decomp/`
with the decomp-tools venv python. **Re-point (named change):**
`p1w2b/census.py` `run_leg` asserted no pin and popped `AE2RUN_BIN`
(managed path); it now sets `AE2RUN_BIN` to the production pin
(`decomp/tools/ae2run/target-v2/release/ae2run`) and `AE2RUN_HOST_OFF=1`,
the same re-point as the gate drivers. No leg timed out in this run — the
4 rec190 legs that previously hit the 1,200 s cap all completed (the
earlier timeouts were host contention, per W2B).

| camp | record | old → new fn_diff | comp | div | joint | secs |
|---|---|---|---|---|---|---|
| rec190 | 0x081ce5f4 | IDENTICAL → IDENTICAL | 234 | 0 | 0 | 20.7 |
| rec190 | 0x081ff6d4 | IDENTICAL → IDENTICAL | 234 | 0 | 0 | 289.7 |
| rec190 | 0x08277cc4 | IDENTICAL → IDENTICAL | 229 | 0 | 0 | 65.5 |
| rec190 | 0x082840a4 | IDENTICAL → IDENTICAL | 208 | 0 | 0 | 55.9 |
| regate_build_rust | 0x081cd37e | DIVERGENT → IDENTICAL (flip) | 97 | 0 | 0 | 8.1 |
| regate_build_rust | 0x081ec070 | IDENTICAL → IDENTICAL | 83 | 0 | 0 | 7.9 |
| regate_build_rust | 0x0820fc80 | IDENTICAL → IDENTICAL | 43 | 0 | 0 | 19.8 |
| regate_build_rust | 0x0822f010 | IDENTICAL → IDENTICAL | 184 | 0 | 0 | 12.5 |
| regate_build_rust | 0x0826c8e8 | DIVERGENT → IDENTICAL (flip) | 232 | 0 | 0 | 17.6 |
| regate_build_rust | 0x0828b2fc | DIVERGENT → DIVERGENT | 209 | 83 | 0 | 14.5 |
| regate_build_rust | 0x082abf16 | DIVERGENT → DIVERGENT | 132 | 39 | 0 | 10.3 |
| regate_build_rust | 0x082c0948 | IDENTICAL → IDENTICAL | 94 | 0 | 0 | 6.5 |
| regate_build_rust | 0x082cacec | IDENTICAL → IDENTICAL | 214 | 0 | 0 | 14.7 |
| regate_build_rust | 0x082d5528 | IDENTICAL → IDENTICAL | 233 | 0 | 0 | 16.5 |
| regate_build_rust | 0x082de898 | DIVERGENT → IDENTICAL (flip) | 89 | 0 | 0 | 6.8 |
| regate_build_rust | 0x0833d9ee | DIVERGENT → DIVERGENT | 120 | 36 | 0 | 16.1 |
| regate_build_rust | 0x083555cc | DIVERGENT → DIVERGENT | 132 | 39 | 0 | 10.5 |
| regate_build_rust | 0x0835e978 | DIVERGENT → DIVERGENT | 117 | 32 | 0 | 10.6 |
| regate_build_rust | 0x08364062 | DIVERGENT → DIVERGENT | 96 | 32 | 0 | 9.3 |

DIVERGENT legs — first divergent case verbatim from each account
(`divergent_cases[0]`):

- 0x0828b2fc: `{"corpus": "a", "case": "all-one", "c_status": "pass", "r_status": "fail", "c_detail": "", "r_detail": "r0 differs"}`
- 0x082abf16: `{"corpus": "a", "case": "all-one", "c_status": "pass", "r_status": "nonreturn", "c_detail": "", "r_detail": "did not return (instruction cap or wild branch)"}`
- 0x0833d9ee: `{"corpus": "a", "case": "all-one", "c_status": "pass", "r_status": "nonreturn", "c_detail": "", "r_detail": "fault: Invalid instruction (UC_ERR_INSN_INVALID)"}`
- 0x083555cc: `{"corpus": "a", "case": "all-one", "c_status": "pass", "r_status": "nonreturn", "c_detail": "", "r_detail": "did not return (instruction cap or wild branch)"}`
- 0x0835e978: `{"corpus": "a", "case": "all-one", "c_status": "pass", "r_status": "nonreturn", "c_detail": "", "r_detail": "fault: Invalid instruction (UC_ERR_INSN_INVALID)"}`
- 0x08364062: `{"corpus": "a", "case": "all-one", "c_status": "pass", "r_status": "nonreturn", "c_detail": "", "r_detail": "fault: Invalid instruction (UC_ERR_INSN_INVALID)"}`

These 6 legs are fn_diff-only census legs (build-form blob at the build
link, not relocated candidates in the OA sense of set (b)); their
DIVERGENT verdicts stand as recorded and are NOT adjudicated here.

**Census completion statement: 287/287 unique runnable legs now carry a
final verdict** (268 at the W2B pause + these 19; `census_solo.todo()`
re-checked after the run: empty).

## 4. Counts against the standard

- Set-(b): **33 PASS / 0 FAIL** of 33.
- Set-(d): **0 PASS / 3 FAIL** of 3 (all gate coverage-partial; fn_diff
  IDENTICAL, joint 0 on all 3).
- Census remainder: **19/19 legs completed**, 13 IDENTICAL / 6 DIVERGENT,
  0 TIMEOUT-NO-VERDICT; census population complete at **287/287**.

Skipped: nothing in scope. Not done: adjudication of the 6 DIVERGENT
census legs and of set-(d)'s coverage shortfalls (outside this charter).

Token-savers: rtk 12 calls, ctx 0 calls

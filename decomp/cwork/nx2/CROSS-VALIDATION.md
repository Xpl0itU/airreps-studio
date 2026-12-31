# NX-2 central cross-validation (coordinator-run, oc-wt, 2026-12-30)

Daemon: rebuilt in-worktree `bash decomp/tools/ae2run/build.sh --v2` in
oc-wt (fresh build 2026-12-30T20:25:11Z, hostsig 45258db9ba7a15ef).
md5 `32ef6f1f67b95a773cbee8759916a6a1` — byte-identical to the OC
Phase-0 pin. All runs: AE2RUN_BIN=<that binary>, decomp-tools venv python,
sources = oc-wt (pre-fix twins; batch fixes live only on oc-p1a..d).

Sanity control: `fn_diff_test.py 0x0834615c --corpora a`
-> IDENTICAL [a:35]; JSON: cases 35, comparable 35, divergent 0,
joint_fail 0. Exact match to the required reading.
(control-0834615c.json)

Conviction legs — the four NX exemplars' UNFIXED twins under the
repaired runner (fn_diff --corpora a,b; JSONs exemplar-*.json):

| Record | Verdict | a: comp/div/joint | b: comp/div/joint | OC Phase-0 leg 1 (for comparison) |
|---|---|---|---|---|
| 0x081dbf6c | DIVERGENT | 113/1/0 | 130/0/0 | a joint 1/113 |
| 0x082bb9d0 | DIVERGENT | 37/10/0 | 80/1/0 | a joint 1/28, b joint 1/80 |
| 0x082827a8 | IDENTICAL headline, joint_fail-dominated | 65/0/65 | 100/0/76 | a joint 79/79, b joint 35/105 |
| 0x0829d42c | DIVERGENT | 45/45/0 | 62/62/0 | a joint 35/35, b joint 62/62 |

Reading: every unfixed exemplar FAILS under the repaired runner —
on the divergent axis, the joint_fail axis, or both. The runner sees
the tail-call class. Axis labels and comparable counts differ from
OC's Phase-0 artefacts on several rows (e.g. 0x081dbf6c's single
failing case is joint_fail in OC's tally, divergent in this re-run;
0x0829d42c comparable 35 -> 45; 0x082827a8 comparable 79 -> 65 with
14 cases reclassified to skips). This is the drift OC itself
documented (corpora regeneration since NU; formed-state skip
reclassification) and it does not touch the conviction direction:
no unfixed exemplar passes, the control is exact, the daemon is
the pinned bytes.

Verdict: daemon CROSS-VALIDATED for NX-2 use, with the count-drift
caveat above recorded. (The batch run that produced these JSONs was
OOM-killed during teardown after all five invocations had printed
and written their JSONs; all five artefacts parse.)

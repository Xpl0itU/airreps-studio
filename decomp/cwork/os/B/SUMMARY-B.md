# SUMMARY-B — Task OS Phase 1 worker B: fn_diff mirror-vs-runner agreement

Question: does the repaired Python ground-truth mirror (os-work
3c4cef5b2, `ae2_probe.py` _run_vma executes non-call arrivals,
abstracts only calls) produce the same fn_diff tallies and verdict
as the repaired Rust runner?

Modes, per record, corpora a,b, `fn_diff_test.py <addr> --corpora a,b`:
- RS: `AE2RUN_BIN=<daemon>` (chain mode)
- PY: `AE2RUN_CHAIN=0 AE2RUN_GROUND_TRUTH=1` (Python mirror)

Agreement = identical per-corpus comparable / divergent /
joint_fail tallies AND identical headline verdict in both modes.
Raw JSON per record+mode sits beside this file
(`<addr>-rs.json`, `<addr>-py.json`, `<addr>-fixed-{rs,py}.json`),
with the matching `.log` for each run. Nothing committed.

Tallies below are written `comparable / divergent / joint_fail`
(cases = total generated cases where it differs from comparable).

## Set 1 — NX exemplars, UNFIXED twins (os-wt tree)

RS daemon: composed tail-exec build
`/home/hatch/workspace/airreps/nxoa-daemon-src/target-v2/release/ae2run`
(md5 44506103fee29d3fa5b60304ab0f8e9c).

| Record | Mode | Verdict | a | b | Agree? |
|---|---|---|---|---|---|
| 0x081dbf6c | RS | DIVERGENT | 113 / 1 / 0 | 130 / 0 / 0 | YES |
| 0x081dbf6c | PY | DIVERGENT | 113 / 1 / 0 | 130 / 0 / 0 | |
| 0x082bb9d0 | RS | DIVERGENT | 37 / 10 / 0 | 80 / 1 / 0 | YES |
| 0x082bb9d0 | PY | DIVERGENT | 37 / 10 / 0 | 80 / 1 / 0 | |
| 0x082827a8 | RS | IDENTICAL | 79 / 0 / 79 | 105 / 0 / 35 (cases 136) | **NO** |
| 0x082827a8 | PY | IDENTICAL | 6 / 0 / 4 (cases 79) | 16 / 0 / 14 (cases 136) | |
| 0x0829d42c | RS | DIVERGENT | 45 / 45 / 0 | 62 / 62 / 0 | YES |
| 0x0829d42c | PY | DIVERGENT | 45 / 45 / 0 | 62 / 62 / 0 | |

Both modes convict all four records in the sense that no mode
returns a clean pass: three read DIVERGENT, and 0x082827a8's
joint_fail is non-zero in both modes (headline IDENTICAL is the
known fn_diff blind spot for joint failures, cf. RESULTS-OC-P0
Surprise 2).

### Deviations from RESULTS-OC-P0 leg 1 — flagged exactly

OC-P0 reference (oc-wt tree, OC daemon md5 32ef6f1f):
0x081dbf6c a 113/1 jf, b 130/0 jf; 0x082bb9d0 a 28/1, b 80/1;
0x082827a8 a 79/79, b 105/35; 0x0829d42c a 35/35, b 62/62
(comparable / joint_fail, divergent 0 throughout).

Measured here, deviations:

1. **Classification shift, 3 of 4 records.** In os-wt the failing
   cases tally as `divergent`, not `joint_fail`, in BOTH modes:
   0x081dbf6c a divergent 1 / jf 0 (OC-P0: jf 1); 0x082bb9d0
   a divergent 10 / jf 0, b divergent 1 / jf 0 (OC-P0: jf 1 + 1);
   0x0829d42c a divergent 45 / jf 0, b divergent 62 / jf 0
   (OC-P0: jf 35 + 62). I.e. in this tree the C and RS legs no
   longer fail identically on those cases, so fn_diff scores
   them as RS-vs-C divergence. No harness was tuned to change
   this; it is reported as measured.
2. **Comparable counts differ on 2 records.** 0x082bb9d0 corpus a:
   37 cases here vs 28 in OC-P0. 0x0829d42c corpus a: 45 vs 35.
   The other counts match OC-P0 exactly (0x081dbf6c 113/130;
   0x082bb9d0 b 80; 0x082827a8 RS 79/105; 0x0829d42c b 62).
   The set-3 fixed-tree runs reproduce the same 37 / 45 case
   counts, so the difference tracks the tree's case generation,
   not the mode or the daemon. (OC-P0 leg 2b already recorded
   steering drift in case generation since the older runs.)
3. **0x082827a8: modes DISAGREE.** RS reproduces OC-P0 exactly
   (a jf 79, b jf 35). PY does not: only 6 of 79 corpus-a cases
   and 16 of 136 corpus-b cases are comparable at all in PY
   mode, with jf 4 / 14. The headline verdict matches
   (IDENTICAL) but the tallies do not — agreement = NO for this
   record. This is the RAM-resident tail-callee record (chain
   ends in RAM memcpy at 0x04000379); under the mirror most
   cases fall out as non-comparable instead of joint-failing.

## Set 2 — OC clean sample (os-wt tree, same RS daemon as set 1)

Expectation: IDENTICAL, divergent 0, joint_fail 0, both modes,
comparable counts equal. **Met for all 12; RS = PY on every tally.**

| Record | Verdict (both) | a comp/div/jf | b comp/div/jf | Agree? |
|---|---|---|---|---|
| 0x081cb26c | IDENTICAL | 103/0/0 | 130/0/0 | YES |
| 0x081cc090 | IDENTICAL | 29/0/0 | 62/0/0 | YES |
| 0x081cf78c | IDENTICAL | 29/0/0 | 64/0/0 | YES |
| 0x081dbc1c | IDENTICAL | 35/0/0 | 62/0/0 | YES |
| 0x081e3044 | IDENTICAL | 21/0/0 | 61/0/0 (cases 62) | YES |
| 0x08210a60 | IDENTICAL | 113/0/0 | 130/0/0 | YES |
| 0x081ca518 | IDENTICAL | 46/0/0 | 62/0/0 | YES |
| 0x081ca76c | IDENTICAL | 46/0/0 | 62/0/0 | YES |
| 0x081ca9c8 | IDENTICAL | 35/0/0 | 62/0/0 | YES |
| 0x081ca9d8 | IDENTICAL | 35/0/0 | 62/0/0 | YES |
| 0x081ca9e8 | IDENTICAL | 35/0/0 | 62/0/0 | YES |
| 0x081ca9fc | IDENTICAL | 35/0/0 | 62/0/0 | YES |

Cross-check vs OC-P0 leg 3: the counts OC-P0 quoted match
(0x081cb26c 103/130; 0x08210a60 113/130; 0x081e3044 21/61 with
one b case non-comparable in both modes, identically; pool
corpus-a 46, 46, 35, 35, 35, 35; pool corpus-b 62 each).

Run incidents (both retried once, per brief, then completed):
0x081cb26c PY first attempt OOM-killed (rc=137, "Killed" in
run-oswt-main.log); retry rc=0 with the tallies above.
0x081ca9fc PY first attempt was cut off by a runtime restart
with an empty log; retry rc=0, tallies above.

## Set 3 — FIXED twins in their OC batch worktrees

Batch assignment, verified in the batch RESULTS files and
RESULTS-OC.md: 0x081dbf6c FIXED in batch A (oc-p1a-wt);
0x082bb9d0 and 0x0829d42c FIXED in batch C (oc-p1c-wt);
0x082827a8 was **PULLED, not fixed**, in batch B (oc-p1b-wt) —
fix written then reverted, stock standing (RESULTS-OC-P1B.md:
RAM-resident tail callee blocks gate proof).

Method per brief: os-wt's repaired `ae2_probe.py` copied over
the batch worktree's copy for the runs (test scaffolding only),
RS daemon = OC daemon
`/home/hatch/workspace/airreps/oc-wt/decomp/tools/ae2run/target-v2/release/ae2run`
(md5 32ef6f1f67b95a773cbee8759916a6a1), PY = ground-truth env.
Overlay restored after each worktree (`git checkout --`);
verified at the end: 0 modified lines for that file in
oc-p1a-wt, oc-p1b-wt, oc-p1c-wt. Nothing committed anywhere.

| Record | Tree | Mode | Verdict | a | b | Agree? |
|---|---|---|---|---|---|---|
| 0x081dbf6c | p1a FIXED | RS | IDENTICAL | 113/0/0 | 130/0/0 | YES |
| 0x081dbf6c | p1a FIXED | PY | IDENTICAL | 113/0/0 | 130/0/0 | |
| 0x082bb9d0 | p1c FIXED | RS | IDENTICAL | 37/0/0 | 80/0/0 | YES |
| 0x082bb9d0 | p1c FIXED | PY | IDENTICAL | 37/0/0 | 80/0/0 | |
| 0x0829d42c | p1c FIXED | RS | IDENTICAL | 45/0/0 | 62/0/0 | YES |
| 0x0829d42c | p1c FIXED | PY | IDENTICAL | 45/0/0 | 62/0/0 | |
| 0x082827a8 | p1b PULLED | RS | IDENTICAL | 79/0/79 | 92/0/80 (cases 136) | **NO** |
| 0x082827a8 | p1b PULLED | PY | IDENTICAL | 6/0/4 (cases 79) | 16/0/14 (cases 136) | |

The three FIXED records meet the expectation exactly: both
modes IDENTICAL, joint_fail 0, divergent 0 — the fixes re-gate
clean under the repaired mirror as they did under the repaired
runner, and the two modes agree tally-for-tally.

0x082827a8 pulled tree: headline verdict agrees (IDENTICAL in
both modes, stock standing in the tree), but the tallies do not
agree, in the same pattern as set 1: RS joint-fails most
comparable cases (a 79/79; b 80 of 92 comparable), PY makes
most cases non-comparable and joint-fails only 4 / 14. The PY
tallies are identical to the os-wt unfixed PY run (6/4, 16/14);
the RS tallies differ between the two trees on corpus b
(os-wt 105 comp / 35 jf vs p1b 92 comp / 80 jf, same 136 cases).

## Bottom line

- Agreement RS vs PY: 18 of 20 record-runs (12/12 clean, 3/4
  unfixed exemplars, 3/3 fixed twins). The 2 disagreements are
  the same record, 0x082827a8, in both trees (headline verdict
  agrees there; tallies do not).
- The single tally disagreement is 0x082827a8 in both trees it
  was run in: the mirror does not reproduce the runner's
  tallies on the RAM-resident tail-callee record — most cases
  are non-comparable under the mirror where the runner
  joint-fails them.
- Deviations from OC-P0's leg-1 numbers (set 1) are real and
  flagged above: divergent-vs-joint_fail classification shift
  on 3 records and corpus-a comparable counts 37 vs 28
  (0x082bb9d0) and 45 vs 35 (0x0829d42c), consistent across
  both modes and reproduced in the fixed-tree case counts.
  0x082827a8's RS tallies and all other quoted counts match
  OC-P0 exactly.

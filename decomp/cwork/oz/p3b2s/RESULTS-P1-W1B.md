# RESULTS-P1-W1B — Task PR-P1-W1B Step 1 comparability spot re-gate on the production Rust daemon

Branch `oz-v8`, worktree `~/workspace/airreps/oz-wt`.

## HEADLINE: DISAGREE — genuine daemon disagreements survive the fixed instrument; campaign PAUSED by the maintainer's order (2027-01-01 20:41 CET) before any rebuild

Daemon for every Rust-daemon verdict below: production
Rust ae2run, `decomp/tools/ae2run/target-v2/release/ae2run`,
md5 **32ef6f1f67b95a773cbee8759916a6a1** (verified before
the first gate and re-verified after the mid-batch VM
restart). Resolver defaults to rust; `AE2RUN_DAEMON` was
never set to the outgoing daemon. Outgoing verdicts are
B2S's, taken on the outgoing daemon, pin md5
3244bc5e4d067de62ddc5fd1552c4347. Drivers: B2S's exact
`regate_build.py` / `regate190.py` logic, recipe_env
exactly as B2S passed it, copied to rust-named variants
(`regate_build_rust.py`, `regate190_rust.py`,
`regate_build_rustfix.py`) that differ only in the pin
check (Rust pin), the output account names, and (rustfix)
the 7-record filter; instruments and env unchanged by
this task. Standard: exact-hold (comparable >= baseline,
0 failures, full block coverage, tier == baseline) AND
fn_diff IDENTICAL with joint_fail(a+b)==0; per-leg cap
1,200 s. Control at run start: 0x0834615c fn_diff
IDENTICAL [a:35 b:62 c:untestable: no harvest file
supplied], comparable 97, joint 0
(`bfndiff-rust-control.json`).

Per-set outcome:
- (a) 9 in-span build-form FAILs: **9/9 AGREE** — all
  FAIL again, with identical comparable / failures /
  blocks / fn_diff comparable / divergent counts /
  joint 0 on every record (table §2).
- (b) 33 relocated build-form PASSes: **26 PASS / 7 FAIL
  — DISAGREE.** The 7: 0x081cd37e, 0x081d4440,
  0x0825ef5c, 0x0826c8e8, 0x0828d694, 0x0828e328,
  0x082de898. Adjudication §4: all 7 survive the FIXED
  instrument — genuine daemon disagreements, not the
  NY_C_OPT instrument artefact.
- (c) 30-record pre-registered recovery sample: **17
  PASS / 13 FAIL — DISAGREE** (outgoing: all 30 PASS).
  Two of the 13 FAIL accounts carry incomplete legs
  (timeouts, §5) and are not clean verdicts; the other
  11 are complete FAIL adjudications.
- (d) 3 coverage-partial recovery FAILs: all 3 FAIL
  again, but the failure MODE is unchanged for only
  0x082d1942. 0x081f8d70 and 0x082d0d90 changed mode
  (gate tier FAIL instead of coverage-partial, fn_diff
  DIVERGENT instead of IDENTICAL) — **DISAGREE on mode**
  (§6).

Ruling per the rule fixed in advance: at least one of
the set-(b) 7 survives as a genuine daemon disagreement
(in fact all 7 do, §4), so the ruling is **DISAGREE**,
the phase stops before the rebuild (none was started;
no population files touched), and the widened re-gate
the disagreement implies is named in §8.

## PRE-REGISTRATION (set c) — written and committed BEFORE any set-(c) gate ran

Daemon: production Rust daemon
`decomp/tools/ae2run/target-v2/release/ae2run`, md5
**32ef6f1f67b95a773cbee8759916a6a1** (verified this run).
Resolver defaults to rust; `AE2RUN_DAEMON` was never set
to the outgoing daemon.

Control (start of run): 0x0834615c fn_diff IDENTICAL
[a:35 b:62 c:untestable: no harvest file supplied],
comparable 97, joint_fail 0 (`bfndiff-rust-control.json`).

Set (c) sample: seed 20270101, `random.seed(20270101);
random.sample(sorted_passers, 30)` over the sorted list of
186 PASS accounts in `p3b2s/rec190-*.json` (B2S §3).
Machine copy: `p3b2s/p1w1b-sample.json`. Sample (30, in
sample order):

1. 0x08275d20
2. 0x081fea6c
3. 0x082e4570
4. 0x082603a0
5. 0x082fd580
6. 0x081ca76c
7. 0x081fb3b6
8. 0x0822ba44
9. 0x082a0d20
10. 0x081ce5f4
11. 0x08201074
12. 0x082609b8
13. 0x0825f67c
14. 0x083536a4
15. 0x08255fd8
16. 0x08290f52
17. 0x08258c5c
18. 0x08361ab4
19. 0x081d5cf0
20. 0x081cebb4
21. 0x081ce868
22. 0x082156e4
23. 0x08274d3c
24. 0x081ccd18
25. 0x08257b20
26. 0x081e7abc
27. 0x0823920c
28. 0x08264e64
29. 0x082d5f30
30. 0x081cccfc


(Pre-registration committed as ea1a4a7b1 before any
set-(c) gate ran.)

## 2. Set (a) + (b) — full per-record evidence

Format per record: outgoing verdict (outgoing daemon,
pin 3244bc5e…) || Rust-daemon verdict. gate
comparable/baseline, failures, blocks covered/total,
tier, exact-hold; fn_diff verdict, comparable,
divergent count, joint_fail(a+b); recipe_env as passed.

## A in-span
- 0x0828b2fc: outgoing FAIL | gate 0/79 fail 79 blocks 0/2 tier FAIL exact False | fn_diff DIVERGENT comp 209 div 83 joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST FAIL | gate 0/79 fail 79 blocks 0/2 tier FAIL exact False | fn_diff DIVERGENT comp 209 div 83 joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || AGREE
- 0x0828ca60: outgoing FAIL | gate 0/55 fail 55 blocks 0/2 tier FAIL exact False | fn_diff DIVERGENT comp 185 div 59 joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch'} || RUST FAIL | gate 0/55 fail 55 blocks 0/2 tier FAIL exact False | fn_diff DIVERGENT comp 185 div 59 joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch'} || AGREE
- 0x08294d14: outgoing FAIL | gate 0/79 fail 79 blocks 0/2 tier FAIL exact False | fn_diff DIVERGENT comp 209 div 83 joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch'} || RUST FAIL | gate 0/79 fail 79 blocks 0/2 tier FAIL exact False | fn_diff DIVERGENT comp 209 div 83 joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch'} || AGREE
- 0x082abf16: outgoing FAIL | gate 0/35 fail 0 blocks 0/3 tier FAIL exact False | fn_diff DIVERGENT comp 132 div 39 joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST FAIL | gate 0/35 fail 0 blocks 0/3 tier FAIL exact False | fn_diff DIVERGENT comp 132 div 39 joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || AGREE
- 0x082ddb98: outgoing FAIL | gate 0/35 fail 0 blocks 0/1 tier FAIL exact False | fn_diff DIVERGENT comp 132 div 39 joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch'} || RUST FAIL | gate 0/35 fail 0 blocks 0/1 tier FAIL exact False | fn_diff DIVERGENT comp 132 div 39 joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch'} || AGREE
- 0x0833d9ee: outgoing FAIL | gate 0/32 fail 0 blocks 0/6 tier FAIL exact False | fn_diff DIVERGENT comp 120 div 36 joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || RUST FAIL | gate 0/32 fail 0 blocks 0/6 tier FAIL exact False | fn_diff DIVERGENT comp 120 div 36 joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || AGREE
- 0x083555cc: outgoing FAIL | gate 0/35 fail 0 blocks 0/1 tier FAIL exact False | fn_diff DIVERGENT comp 132 div 39 joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST FAIL | gate 0/35 fail 0 blocks 0/1 tier FAIL exact False | fn_diff DIVERGENT comp 132 div 39 joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || AGREE
- 0x0835e978: outgoing FAIL | gate 0/28 fail 0 blocks 0/5 tier FAIL exact False | fn_diff DIVERGENT comp 117 div 32 joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST FAIL | gate 0/28 fail 0 blocks 0/5 tier FAIL exact False | fn_diff DIVERGENT comp 117 div 32 joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || AGREE
- 0x08364062: outgoing FAIL | gate 7/35 fail 0 blocks 7/9 tier FAIL exact False | fn_diff DIVERGENT comp 96 div 32 joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || RUST FAIL | gate 7/35 fail 0 blocks 7/9 tier FAIL exact False | fn_diff DIVERGENT comp 96 div 32 joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || AGREE
## B relocated
- 0x081cc0c6: outgoing PASS | gate 28/28 fail 0 blocks 1/1 tier C-semantic exact True | fn_diff IDENTICAL comp 90 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST PASS | gate 28/28 fail 0 blocks 1/1 tier C-semantic exact True | fn_diff IDENTICAL comp 90 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || AGREE
- 0x081cc21c: outgoing PASS | gate 28/28 fail 0 blocks 1/1 tier C-semantic exact True | fn_diff IDENTICAL comp 90 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST PASS | gate 28/28 fail 0 blocks 1/1 tier C-semantic exact True | fn_diff IDENTICAL comp 90 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || AGREE
- 0x081cc444: outgoing PASS | gate 28/28 fail 0 blocks 1/1 tier C-semantic exact True | fn_diff IDENTICAL comp 90 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST PASS | gate 28/28 fail 0 blocks 1/1 tier C-semantic exact True | fn_diff IDENTICAL comp 90 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || AGREE
- 0x081cc46c: outgoing PASS | gate 36/36 fail 0 blocks 3/3 tier C-semantic exact True | fn_diff IDENTICAL comp 98 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST PASS | gate 36/36 fail 0 blocks 3/3 tier C-semantic exact True | fn_diff IDENTICAL comp 98 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || AGREE
- 0x081cc4c0: outgoing PASS | gate 36/36 fail 0 blocks 3/3 tier C-semantic exact True | fn_diff IDENTICAL comp 98 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST PASS | gate 36/36 fail 0 blocks 3/3 tier C-semantic exact True | fn_diff IDENTICAL comp 98 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || AGREE
- 0x081cc95c: outgoing PASS | gate 28/28 fail 0 blocks 1/1 tier C-semantic exact True | fn_diff IDENTICAL comp 90 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST PASS | gate 28/28 fail 0 blocks 1/1 tier C-semantic exact True | fn_diff IDENTICAL comp 90 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || AGREE
- 0x081cc984: outgoing PASS | gate 28/28 fail 0 blocks 1/1 tier C-semantic exact True | fn_diff IDENTICAL comp 90 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST PASS | gate 28/28 fail 0 blocks 1/1 tier C-semantic exact True | fn_diff IDENTICAL comp 90 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || AGREE
- 0x081cc9ac: outgoing PASS | gate 28/28 fail 0 blocks 1/1 tier C-semantic exact True | fn_diff IDENTICAL comp 90 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST PASS | gate 28/28 fail 0 blocks 1/1 tier C-semantic exact True | fn_diff IDENTICAL comp 90 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || AGREE
- 0x081ccc78: outgoing PASS | gate 103/103 fail 0 blocks 3/3 tier C-semantic exact True | fn_diff IDENTICAL comp 233 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST PASS | gate 103/103 fail 0 blocks 3/3 tier C-semantic exact True | fn_diff IDENTICAL comp 233 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || AGREE
- 0x081cd37e: outgoing PASS | gate 35/35 fail 0 blocks 7/7 tier C-semantic exact True | fn_diff IDENTICAL comp 97 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST FAIL | gate 32/35 fail 3 blocks 4/7 tier FAIL exact False | fn_diff DIVERGENT comp 97 div 7 joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || DISAGREE
- 0x081d0004: outgoing PASS | gate 36/36 fail 0 blocks 4/4 tier C-semantic exact True | fn_diff IDENTICAL comp 98 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST PASS | gate 36/36 fail 0 blocks 4/4 tier C-semantic exact True | fn_diff IDENTICAL comp 98 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || AGREE
- 0x081d003c: outgoing PASS | gate 36/36 fail 0 blocks 4/4 tier C-semantic exact True | fn_diff IDENTICAL comp 98 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST PASS | gate 36/36 fail 0 blocks 4/4 tier C-semantic exact True | fn_diff IDENTICAL comp 98 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || AGREE
- 0x081d4440: outgoing PASS | gate 122/122 fail 0 blocks 13/13 tier C-semantic exact True | fn_diff IDENTICAL comp 252 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch'} || RUST FAIL | gate 2/122 fail 0 blocks 7/13 tier FAIL exact False | fn_diff DIVERGENT comp 252 div 124 joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch'} || DISAGREE
- 0x081dc1c0: outgoing PASS | gate 103/103 fail 0 blocks 1/1 tier C-semantic exact True | fn_diff IDENTICAL comp 233 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch'} || RUST PASS | gate 103/103 fail 0 blocks 1/1 tier C-semantic exact True | fn_diff IDENTICAL comp 233 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch'} || AGREE
- 0x081ec070: outgoing PASS | gate 30/30 fail 0 blocks 7/7 tier C-semantic exact True | fn_diff IDENTICAL comp 83 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST PASS | gate 30/30 fail 0 blocks 7/7 tier C-semantic exact True | fn_diff IDENTICAL comp 83 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || AGREE
- 0x0820fc80: outgoing PASS | gate 12/12 fail 0 blocks 5/5 tier C-semantic exact True | fn_diff IDENTICAL comp 43 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST PASS | gate 12/12 fail 0 blocks 5/5 tier C-semantic exact True | fn_diff IDENTICAL comp 43 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || AGREE
- 0x0822f010: outgoing PASS | gate 55/53 fail 0 blocks 6/6 tier C-semantic exact True | fn_diff IDENTICAL comp 184 div None joint 0 | env {'NY_C_OPT': '-O2'} || RUST PASS | gate 55/53 fail 0 blocks 6/6 tier C-semantic exact True | fn_diff IDENTICAL comp 184 div None joint 0 | env {'NY_C_OPT': '-O2'} || AGREE
- 0x08237e78: outgoing PASS | gate 21/21 fail 0 blocks 5/5 tier C-semantic exact True | fn_diff IDENTICAL comp 81 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST PASS | gate 21/21 fail 0 blocks 5/5 tier C-semantic exact True | fn_diff IDENTICAL comp 81 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || AGREE
- 0x0825ef5c: outgoing PASS | gate 113/113 fail 0 blocks 4/4 tier C-semantic exact True | fn_diff IDENTICAL comp 243 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST FAIL | gate 1/113 fail 0 blocks 3/4 tier FAIL exact False | fn_diff DIVERGENT comp 243 div 116 joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || DISAGREE
- 0x0826537c: outgoing PASS | gate 35/35 fail 0 blocks 1/1 tier C-semantic exact True | fn_diff IDENTICAL comp 97 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST PASS | gate 35/35 fail 0 blocks 1/1 tier C-semantic exact True | fn_diff IDENTICAL comp 97 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || AGREE
- 0x0826c8e8: outgoing PASS | gate 97/97 fail 0 blocks 6/6 tier C-semantic exact True | fn_diff IDENTICAL comp 232 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST FAIL | gate 95/97 fail 1 blocks 4/6 tier FAIL exact False | fn_diff DIVERGENT comp 232 div 2 joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || DISAGREE
- 0x0828bc5c: outgoing PASS | gate 79/79 fail 0 blocks 1/1 tier C-semantic exact True | fn_diff IDENTICAL comp 209 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST PASS | gate 79/79 fail 0 blocks 1/1 tier C-semantic exact True | fn_diff IDENTICAL comp 209 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || AGREE
- 0x0828d694: outgoing PASS | gate 35/35 fail 0 blocks 1/1 tier C-semantic exact True | fn_diff IDENTICAL comp 97 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST FAIL | gate 0/35 fail 0 blocks 0/1 tier FAIL exact False | fn_diff DIVERGENT comp 132 div 39 joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || DISAGREE
- 0x0828d860: outgoing PASS | gate 35/35 fail 0 blocks 4/4 tier C-semantic exact True | fn_diff IDENTICAL comp 97 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST PASS | gate 35/35 fail 0 blocks 4/4 tier C-semantic exact True | fn_diff IDENTICAL comp 97 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || AGREE
- 0x0828e328: outgoing PASS | gate 103/103 fail 0 blocks 1/1 tier C-semantic exact True | fn_diff IDENTICAL comp 233 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST FAIL | gate 0/103 fail 0 blocks 0/1 tier FAIL exact False | fn_diff DIVERGENT comp 336 div 107 joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || DISAGREE
- 0x0828e358: outgoing PASS | gate 35/35 fail 0 blocks 1/1 tier C-semantic exact True | fn_diff IDENTICAL comp 97 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST PASS | gate 35/35 fail 0 blocks 1/1 tier C-semantic exact True | fn_diff IDENTICAL comp 97 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || AGREE
- 0x0828f584: outgoing PASS | gate 28/28 fail 0 blocks 1/1 tier C-semantic exact True | fn_diff IDENTICAL comp 90 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST PASS | gate 28/28 fail 0 blocks 1/1 tier C-semantic exact True | fn_diff IDENTICAL comp 90 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || AGREE
- 0x0828f63c: outgoing PASS | gate 28/28 fail 0 blocks 1/1 tier C-semantic exact True | fn_diff IDENTICAL comp 90 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST PASS | gate 28/28 fail 0 blocks 1/1 tier C-semantic exact True | fn_diff IDENTICAL comp 90 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || AGREE
- 0x0828f65c: outgoing PASS | gate 28/28 fail 0 blocks 1/1 tier C-semantic exact True | fn_diff IDENTICAL comp 90 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST PASS | gate 28/28 fail 0 blocks 1/1 tier C-semantic exact True | fn_diff IDENTICAL comp 90 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || AGREE
- 0x082c0948: outgoing PASS | gate 21/21 fail 0 blocks 25/25 tier C-semantic exact True | fn_diff IDENTICAL comp 94 div None joint 0 | env {'NY_C_OPT': '-O2'} || RUST PASS | gate 21/21 fail 0 blocks 25/25 tier C-semantic exact True | fn_diff IDENTICAL comp 94 div None joint 0 | env {'NY_C_OPT': '-O2'} || AGREE
- 0x082cacec: outgoing PASS | gate 79/79 fail 0 blocks 9/9 tier C-semantic exact True | fn_diff IDENTICAL comp 214 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST PASS | gate 79/79 fail 0 blocks 9/9 tier C-semantic exact True | fn_diff IDENTICAL comp 214 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || AGREE
- 0x082d5528: outgoing PASS | gate 103/103 fail 0 blocks 1/1 tier C-semantic exact True | fn_diff IDENTICAL comp 233 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST PASS | gate 103/103 fail 0 blocks 1/1 tier C-semantic exact True | fn_diff IDENTICAL comp 233 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || AGREE
- 0x082de898: outgoing PASS | gate 28/28 fail 0 blocks 1/1 tier C-semantic exact True | fn_diff IDENTICAL comp 89 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST FAIL | gate 0/28 fail 0 blocks 0/1 tier FAIL exact False | fn_diff DIVERGENT comp 117 div 32 joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || DISAGREE

## 3. (reserved — tables above are §2 in full)

## 4. The 7 set-(b) disagreements — instrument adjudication

Confound: W2B's instrument fix (commit bdcb04e42 —
oa_fn_diff and its blob_fn_diff derivative pop
NY_C_OPT/NY_C_EXTRA at startup) landed mid-campaign.
Per record: (i) env-affected class per W2B §6 derivation
(runner NY_C_OPT vs fn_diff's declared recipe for the
record; census `p1w2b/census/`), (ii) whether this
round's re-run executed pre- or post-fix, (iii) the
fixed-instrument re-run on the production Rust daemon
(`regate_build_rustfix.py`, accounts
`regate-rustfix-*.json`, full standard).

Timing facts (UTC): blob_fn_diff.py fixed on disk at
14:52:00 (oa_fn_diff.py 14:51:38); commit bdcb04e42 at
14:52:18. Every one of the 7 original rust re-runs
executed AFTER that (bfndiff-rust-<tag>.json mtimes
15:00:30–16:55:43 UTC; each leg is a fresh subprocess
reading the instrument at launch) — i.e. all 7 were
already POST-FIX instrument runs. W2B's census
independently re-ran the same legs under the fixed
instrument on the production Rust daemon and reproduced
the identical divergent counts (116 / 39 / 107 / 32 / 2
/ 7 for 0825ef5c / 0828d694 / 0828e328 / 082de898 /
0826c8e8 / 081cd37e; census acc-regate_build-*.json).

- 0x081cd37e — (i) env-affected (NY_C_OPT=-O2 vs
  declared gcc13@-Os). (ii) post-fix. (iii) rustfix:
  FAIL, gate 32/35 fail 3 blocks 4/7, fn_diff DIVERGENT
  comp 97 div 7 joint 0 — identical numbers to the
  earlier rust run. SURVIVES.
- 0x081d4440 — (i) NOT env-affected (c_recipe standing;
  recipe_env carries no NY_C_OPT at all; one of W2B §6's
  5 unaffected regate_build records). (ii) post-fix
  (instrument state irrelevant to this record's env).
  (iii) rustfix: FAIL, gate 2/122 fail 0 blocks 7/13,
  fn_diff DIVERGENT comp 252 div 124 joint 0 —
  identical to the earlier rust run. SURVIVES.
- 0x0825ef5c — (i) env-affected (-O2 vs -Os). (ii)
  post-fix. (iii) rustfix re-run INCOMPLETE (both legs
  hit the 1,200 s cap under host contention, rc -1; no
  adjudication produced). Survival rests on: the
  post-fix original rust run (gate 1/113, fn_diff
  DIVERGENT comp 243 div 116 joint 0, Rust leg
  nonreturn UC_ERR_EXCEPTION — a candidate-execution
  fault, not a C-reference artefact) AND the census
  fixed-instrument re-run reproducing div 116 exactly.
  SURVIVES on that evidence; the rustfix full-standard
  re-run is still owed (resume item R1).
- 0x0826c8e8 — (i) env-affected. (ii) post-fix. (iii)
  rustfix: FAIL, gate 95/97 fail 1 blocks 4/6, fn_diff
  DIVERGENT comp 232 div 2 joint 0 — identical.
  SURVIVES.
- 0x0828d694 — (i) env-affected. (ii) post-fix. (iii)
  rustfix: FAIL, gate 0/35 blocks 0/1, fn_diff
  DIVERGENT comp 132 div 39 joint 0 — identical.
  SURVIVES.
- 0x0828e328 — (i) env-affected. (ii) post-fix. (iii)
  rustfix: gate leg complete — FAIL, gate 0/103 blocks
  0/1, identical to the earlier rust run; fn_diff leg
  killed mid-run (rc -15, no output) — INCOMPLETE leg.
  Survival rests on the gate leg plus the post-fix
  original rust fn_diff (DIVERGENT comp 336 div 107)
  and the census fixed-instrument reproduction
  (div 107). SURVIVES; rustfix fn_diff leg owed
  (resume item R1).
- 0x082de898 — (i) env-affected. (ii) post-fix. (iii)
  rustfix: FAIL, gate 0/28 blocks 0/1, fn_diff
  DIVERGENT comp 117 div 32 joint 0 — identical.
  SURVIVES.

Separation: instrument-caused disagreements among the
7: **none**. The NY_C_OPT artefact's signature is
C-leg fail/absent cases against a passing Rust leg
(W2B §1); these 7 diverge in the opposite direction —
the Rust (candidate) leg faults / nonreturns /
under-covers on the production Rust daemon while the
C leg passes. Daemon-caused: **all 7**.

## 5. Set (c) — full per-record evidence

- 0x08275d20: outgoing PASS | gate 103/103 fail 0 blocks 9/9 tier C-semantic exact True | fn_diff IDENTICAL comp 232 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || RUST PASS | gate 103/103 fail 0 blocks 9/9 tier C-semantic exact True | fn_diff IDENTICAL comp 232 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || AGREE
- 0x081fea6c: outgoing PASS | gate 108/108 fail 0 blocks 14/14 tier C-semantic exact True | fn_diff IDENTICAL comp 238 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || RUST FAIL | gate 103/108 fail 1 blocks 7/14 tier FAIL exact False | fn_diff DIVERGENT comp 238 div 5 joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || DISAGREE
- 0x082e4570: outgoing PASS | gate 8/8 fail 0 blocks 6/6 tier C-semantic exact True | fn_diff IDENTICAL comp 85 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || RUST PASS | gate 8/8 fail 0 blocks 6/6 tier C-semantic exact True | fn_diff IDENTICAL comp 85 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || AGREE
- 0x082603a0: outgoing PASS | gate 103/103 fail 0 blocks 3/3 tier C-semantic exact True | fn_diff IDENTICAL comp 233 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || RUST FAIL | gate 0/103 fail 0 blocks 0/3 tier FAIL exact False | fn_diff DIVERGENT comp 336 div 107 joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || DISAGREE
- 0x082fd580: outgoing PASS | gate 45/45 fail 0 blocks 5/5 tier C-semantic exact True | fn_diff IDENTICAL comp 107 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || RUST PASS | gate 45/45 fail 0 blocks 5/5 tier C-semantic exact True | fn_diff IDENTICAL comp 107 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || AGREE
- 0x081ca76c: outgoing PASS | gate 46/46 fail 0 blocks 13/13 tier C-semantic exact True | fn_diff IDENTICAL comp 108 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || RUST PASS | gate 46/46 fail 0 blocks 13/13 tier C-semantic exact True | fn_diff IDENTICAL comp 108 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || AGREE
- 0x081fb3b6: outgoing PASS | gate 35/35 fail 0 blocks 1/1 tier C-semantic exact True | fn_diff IDENTICAL comp 97 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || RUST PASS | gate 35/35 fail 0 blocks 1/1 tier C-semantic exact True | fn_diff IDENTICAL comp 97 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || AGREE
- 0x0822ba44: outgoing PASS | gate 113/113 fail 0 blocks 9/9 tier C-semantic exact True | fn_diff IDENTICAL comp 243 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST FAIL | gate 0/113 fail 0 blocks 0/9 tier FAIL exact False | fn_diff DIVERGENT comp 346 div 117 joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || DISAGREE
- 0x082a0d20: outgoing PASS | gate 40/40 fail 0 blocks 9/9 tier C-semantic exact True | fn_diff IDENTICAL comp 101 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || RUST FAIL | gate 37/40 fail 1 blocks 3/9 tier FAIL exact False | fn_diff DIVERGENT comp 101 div 3 joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || DISAGREE
- 0x081ce5f4: outgoing PASS | gate 104/104 fail 0 blocks 4/4 tier C-semantic exact True | fn_diff IDENTICAL comp 234 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || RUST FAIL | gate 103/104 fail 1 blocks 3/4 tier FAIL exact False | fn_diff DIVERGENT comp 234 div 1 joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || DISAGREE
- 0x08201074: outgoing PASS | gate 103/103 fail 0 blocks 6/6 tier C-semantic exact True | fn_diff IDENTICAL comp 233 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || RUST PASS | gate 103/103 fail 0 blocks 6/6 tier C-semantic exact True | fn_diff IDENTICAL comp 233 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || AGREE
- 0x082609b8: outgoing PASS | gate 103/103 fail 0 blocks 8/8 tier C-semantic exact True | fn_diff IDENTICAL comp 233 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST PASS | gate 103/103 fail 0 blocks 8/8 tier C-semantic exact True | fn_diff IDENTICAL comp 233 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || AGREE
- 0x0825f67c: outgoing PASS | gate 103/103 fail 0 blocks 3/3 tier C-semantic exact True | fn_diff IDENTICAL comp 233 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || RUST PASS | gate 103/103 fail 0 blocks 3/3 tier C-semantic exact True | fn_diff IDENTICAL comp 233 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || AGREE
- 0x083536a4: outgoing PASS | gate 63/63 fail 0 blocks 5/5 tier C-semantic exact True | fn_diff IDENTICAL comp 125 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || RUST PASS | gate 63/63 fail 0 blocks 5/5 tier C-semantic exact True | fn_diff IDENTICAL comp 125 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || AGREE
- 0x08255fd8: outgoing PASS | gate 87/87 fail 0 blocks 5/5 tier C-semantic exact True | fn_diff IDENTICAL comp 222 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST FAIL | gate 0/87 fail 0 blocks 0/5 tier FAIL exact False | fn_diff DIVERGENT comp 301 div 91 joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || DISAGREE
- 0x08290f52: outgoing PASS | gate 34/34 fail 0 blocks 11/11 tier C-semantic exact True | fn_diff IDENTICAL comp 95 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || RUST PASS | gate 34/34 fail 0 blocks 11/11 tier C-semantic exact True | fn_diff IDENTICAL comp 95 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || AGREE
- 0x08258c5c: outgoing PASS | gate 104/104 fail 0 blocks 3/3 tier C-semantic exact True | fn_diff IDENTICAL comp 234 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || RUST PASS | gate 104/104 fail 0 blocks 3/3 tier C-semantic exact True | fn_diff IDENTICAL comp 234 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || AGREE
- 0x08361ab4: outgoing PASS | gate 15/15 fail 0 blocks 1/1 tier C-semantic exact True | fn_diff IDENTICAL comp 81 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || RUST PASS | gate 15/15 fail 0 blocks 1/1 tier C-semantic exact True | fn_diff IDENTICAL comp 81 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || AGREE
- 0x081d5cf0: outgoing PASS | gate 56/56 fail 0 blocks 5/5 tier C-semantic exact True | fn_diff IDENTICAL comp 118 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || RUST FAIL | gate 53/56 fail 1 blocks 2/5 tier FAIL exact False | fn_diff DIVERGENT comp 118 div 3 joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || DISAGREE
- 0x081cebb4: outgoing PASS | gate 79/79 fail 0 blocks 4/4 tier C-semantic exact True | fn_diff IDENTICAL comp 209 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || RUST FAIL | GATE INCOMPLETE rc=-1 timeout=True err=Expecting value: line 1 column 1 (char 0) | fn_diff None err=[Errno 2] No such file or directory: '/home/hatch/workspace/airreps/oz-wt/decomp/cwork/oz/p3b2s/recfndiff-rust-081cebb4.json' rc=-1 || DISAGREE
- 0x081ce868: outgoing PASS | gate 29/29 fail 0 blocks 5/5 tier C-semantic exact True | fn_diff IDENTICAL comp 91 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || RUST PASS | gate 29/29 fail 0 blocks 5/5 tier C-semantic exact True | fn_diff IDENTICAL comp 91 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || AGREE
- 0x082156e4: outgoing PASS | gate 82/82 fail 0 blocks 6/6 tier C-semantic exact True | fn_diff IDENTICAL comp 212 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || RUST FAIL | gate 81/82 fail 1 blocks 2/6 tier FAIL exact False | fn_diff DIVERGENT comp 212 div 1 joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || DISAGREE
- 0x08274d3c: outgoing PASS | gate 113/113 fail 0 blocks 10/10 tier C-semantic exact True | fn_diff IDENTICAL comp 243 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || RUST FAIL | gate 113/113 fail 0 blocks 10/10 tier C-semantic exact True | fn_diff INCOMPLETE rc=-1 timeout=True err=[Errno 2] No such file or directory: '/home/hatch/workspace/airreps/oz-wt/decomp/cwork/oz/p3b2s/recfndiff-rust-08274d3c.json' | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || DISAGREE
- 0x081ccd18: outgoing PASS | gate 80/80 fail 0 blocks 5/5 tier C-semantic exact True | fn_diff IDENTICAL comp 210 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || RUST PASS | gate 80/80 fail 0 blocks 5/5 tier C-semantic exact True | fn_diff IDENTICAL comp 210 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || AGREE
- 0x08257b20: outgoing PASS | gate 83/83 fail 0 blocks 8/8 tier C-semantic exact True | fn_diff IDENTICAL comp 212 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || RUST FAIL | gate 79/83 fail 1 blocks 4/8 tier FAIL exact False | fn_diff DIVERGENT comp 212 div 4 joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || DISAGREE
- 0x081e7abc: outgoing PASS | gate 63/63 fail 0 blocks 10/10 tier C-semantic exact True | fn_diff IDENTICAL comp 125 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || RUST FAIL | gate 62/63 fail 1 blocks 9/10 tier FAIL exact False | fn_diff DIVERGENT comp 125 div 1 joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || DISAGREE
- 0x0823920c: outgoing PASS | gate 29/29 fail 0 blocks 8/8 tier C-semantic exact True | fn_diff IDENTICAL comp 103 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || RUST PASS | gate 29/29 fail 0 blocks 8/8 tier C-semantic exact True | fn_diff IDENTICAL comp 103 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || AGREE
- 0x08264e64: outgoing PASS | gate 88/88 fail 0 blocks 5/5 tier C-semantic exact True | fn_diff IDENTICAL comp 224 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || RUST PASS | gate 88/88 fail 0 blocks 5/5 tier C-semantic exact True | fn_diff IDENTICAL comp 224 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || AGREE
- 0x082d5f30: outgoing PASS | gate 35/35 fail 0 blocks 8/8 tier C-semantic exact True | fn_diff IDENTICAL comp 97 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST FAIL | gate 0/35 fail 0 blocks 0/8 tier FAIL exact False | fn_diff DIVERGENT comp 132 div 39 joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || DISAGREE
- 0x081cccfc: outgoing PASS | gate 28/28 fail 0 blocks 1/1 tier C-semantic exact True | fn_diff IDENTICAL comp 90 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || RUST PASS | gate 28/28 fail 0 blocks 1/1 tier C-semantic exact True | fn_diff IDENTICAL comp 90 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || AGREE

Incomplete legs inside set (c): 0x081cebb4 (gate leg
and fn_diff leg both hit the 1,200 s cap, rc -1 — its
FAIL account is a timeout account, not an adjudication)
and 0x08274d3c (gate leg complete; fn_diff leg hit the
cap, rc -1, no output). Both are resume items (R2);
their outgoing PASS vs rust FAIL labels are NOT clean
verdicts. The remaining 11 FAILs are complete.

## 6. Set (d) — failure-mode comparison

## D coverage-partial (3)
- 0x081f8d70: outgoing FAIL | gate 93/94 fail 0 blocks 15/16 tier coverage-partial exact False | fn_diff IDENTICAL comp 229 div None joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'} || RUST FAIL | gate 87/94 fail 0 blocks 9/16 tier FAIL exact False | fn_diff DIVERGENT comp 229 div 6 joint 0 | env {'NY_RS_OPT': '3', 'NY_C_OPT': '-O2'}
- 0x082d0d90: outgoing FAIL | gate 86/87 fail 0 blocks 14/15 tier coverage-partial exact False | fn_diff IDENTICAL comp 230 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST FAIL | gate 0/87 fail 0 blocks 0/15 tier FAIL exact False | fn_diff DIVERGENT comp 285 div 90 joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'}
- 0x082d1942: outgoing FAIL | gate 33/29 fail 0 blocks 3/5 tier coverage-partial exact False | fn_diff IDENTICAL comp 66 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'} || RUST FAIL | gate 33/29 fail 0 blocks 3/5 tier coverage-partial exact False | fn_diff IDENTICAL comp 62 div None joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'}

Mode verdicts: 0x082d1942 — mode UNCHANGED
(coverage-partial gate, 0 failures, fn_diff IDENTICAL,
joint 0; fn_diff comparable 66 outgoing vs 62 rust).
0x081f8d70 — mode CHANGED (outgoing coverage-partial
93/94 blocks 15/16 + IDENTICAL; rust gate 87/94 blocks
9/16 tier FAIL + DIVERGENT div 6). 0x082d0d90 — mode
CHANGED (outgoing coverage-partial 86/87 blocks 14/15
+ IDENTICAL; rust gate 0/87 blocks 0/15 + DIVERGENT
div 90). Set (d) therefore DISAGREES on mode for 2 of 3.

## 7. Rustfix accounts (full evidence)

## RUSTFIX 7
- 0x081cd37e: RUSTFIX FAIL | gate 32/35 fail 3 blocks 4/7 tier FAIL exact False | fn_diff DIVERGENT comp 97 div 7 joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'}
- 0x081d4440: RUSTFIX FAIL | gate 2/122 fail 0 blocks 7/13 tier FAIL exact False | fn_diff DIVERGENT comp 252 div 124 joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch'}
- 0x0825ef5c: RUSTFIX FAIL | GATE INCOMPLETE rc=-1 timeout=True err=Expecting value: line 1 column 1 (char 0) | fn_diff None err=[Errno 2] No such file or directory: '/home/hatch/workspace/airreps/oz-wt/decomp/cwork/oz/p3b2s/bfndiff-rustfix-0825ef5c.json' rc=-1
- 0x0826c8e8: RUSTFIX FAIL | gate 95/97 fail 1 blocks 4/6 tier FAIL exact False | fn_diff DIVERGENT comp 232 div 2 joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'}
- 0x0828d694: RUSTFIX FAIL | gate 0/35 fail 0 blocks 0/1 tier FAIL exact False | fn_diff DIVERGENT comp 132 div 39 joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'}
- 0x0828e328: RUSTFIX FAIL | gate 0/103 fail 0 blocks 0/1 tier FAIL exact False | fn_diff INCOMPLETE rc=-15 timeout=False err=[Errno 2] No such file or directory: '/home/hatch/workspace/airreps/oz-wt/decomp/cwork/oz/p3b2s/bfndiff-rustfix-0828e328.json' | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'}
- 0x082de898: RUSTFIX FAIL | gate 0/28 fail 0 blocks 0/1 tier FAIL exact False | fn_diff DIVERGENT comp 117 div 32 joint 0 | env {'RUSTC_BOOTSTRAP': '1', 'NY_RS_TARGET_DIR': '/home/hatch/workspace/airreps/ny-json-scratch', 'NY_C_OPT': '-O2'}

## 8. Widened re-gate implied (named, NOT started — pause order)

At minimum: all 33 set-(b) records under the fixed
instrument on the production Rust daemon (26 currently
stand on post-fix-instrument runs from this round —
their fn_diff legs were post-fix by the §4 timing, but
they have no rustfix-named full-standard re-run), plus
the populations the same mechanism touches: the full
186 recovery passers (set (c) sampled 30 and 13 failed,
so the sample cannot clear the remaining 156), the 3
set-(d) records, and the set-(a) population's fn_diff
legs wherever the census classed them env-affected.
Root-cause of the candidate-leg fault/nonreturn class
on the production daemon is not adjudicated in this
task; it is the resume's first question.

## 9. PAUSE CHECKPOINT (maintainer's order, 2027-01-01 20:41 CET)

State at pause: all chartered gate work is DONE except
the incomplete legs named below. Both in-flight drivers
at the order's arrival (regate190_rust c/d batch,
regate_build_rustfix batch) were allowed to finish;
nothing new was started after the order. No rebuild
work exists. No population files were touched at any
point in this round.

Done:
- Control: IDENTICAL 97 (above).
- Set (a): 9/9 complete, AGREE (§2).
- Set (b): 33/33 complete, 26 PASS / 7 FAIL (§2, §4).
- Rustfix re-runs of the 7: 5/7 complete and identical
  (081cd37e, 081d4440, 0826c8e8, 0828d694, 082de898).
- Set (c): 30/30 accounts produced; 28 complete
  adjudications (17 PASS / 11 FAIL), 2 timeout accounts.
- Set (d): 3/3 complete (§6).
- Commits on oz-v8: ea1a4a7b1 (pre-registration +
  drivers + control), 8d0d6785d (a+b accounts
  checkpoint), plus this report's closing commit.

Mid-flight at pause: nothing. Both drivers exited;
account counts on disk: regate-rust-*.json 42,
regate-rustfix-*.json 7, rec190-rust-*.json 33,
bfndiff-rust-control.json 1.

Next (resume items, in order):
- R1: rustfix full-standard re-runs owed for
  0x0825ef5c (both legs timed out) and 0x0828e328
  (fn_diff leg only; gate leg done, FAIL 0/103).
  Delete/ignore the incomplete regate-rustfix accounts
  for these two and re-run
  `regate_build_rustfix.py records` (skip-done will
  redo only missing/incomplete if the two account files
  are removed first).
- R2: set-(c) re-runs owed for 0x081cebb4 (both legs)
  and 0x08274d3c (fn_diff leg): remove
  rec190-rust-081cebb4.json / rec190-rust-08274d3c.json
  and re-run `regate190_rust.py` with the list in
  p1w1b-list.txt (skip-done covers the rest).
- R3: root-cause the candidate-leg fault/nonreturn
  class on the production daemon before any widened
  re-gate (§8) is scoped.
- Admission note: no admission REFUSAL was hit in this
  round (the PU note's contingency never fired); the
  mid-batch VM restart at ~19:40 CET killed the first
  c/d driver after 11 accounts — relaunched under
  batch-run, skip-done resumed cleanly, pin re-verified
  32ef6f1f… after the restart.

Skipped: nothing chartered. Not done by design: the
rebuild (held by the DISAGREE ruling and the pause).

Token-savers: rtk 15 calls, ctx 0 calls

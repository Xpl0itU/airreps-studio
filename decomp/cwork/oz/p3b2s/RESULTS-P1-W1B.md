# RESULTS-P1-W1B — Task PR-P1-W1B Step 1 comparability spot re-gate on the production Rust daemon

Branch `oz-v8`, worktree `~/workspace/airreps/oz-wt`.

## PRE-REGISTRATION (set c) — written and committed BEFORE any set-(c) gate ran

Daemon: production Rust daemon
`decomp/tools/ae2run/target-v2/release/ae2run`, md5
**32ef6f1f67b95a773cbee8759916a6a1** (verified this run).
Resolver defaults to rust; `AE2RUN_DAEMON` never set to blood.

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

(Full results appended after the gates run.)

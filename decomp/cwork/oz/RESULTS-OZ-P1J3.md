# OZ Phase 1-J3 — Block 4 shard 3: extended-segment gating, ranks 121–180 by gain

Population: Block 4 of `oz-worklist-measured.csv` (400 records), ranks 121–180 by `rs_before_insns`, excluding shard 1 (ranks 1–60, `p1j/ext-assignment-shard1.json`) and shard 2 (ranks 61–120, `p1j2/ext-assignment-shard2.json`). Shard 2's skip-and-replace consumed rank 121 (0x081ce8a0) as its replacement record, so shard 3's effective population is ranks 122–181. Skip-and-replace: **0 skips** — no record in ranks 122–181 carries a newer fixed/pulled/dissolved disposition in any RESULTS-OZ-P1*/P2* file (the only textual hit, 0x081cbf6c in RESULTS-OZ-P1D, is a fragment-fit note, not a disposition; it was gated here and PASSes). 0x0822f010 sits at rank 89, outside this shard's range, and was not touched.

## Cave assignment

Sequential allocation continues from shard 2's end **0x0836E5B8**, 4-byte aligned, in gain order, cave_len = `fit_size_used_B` from the measured CSV, recipe build per snapshot-6. Assignment file: `p1j3/ext-assignment-shard3.json` (same shape as shards 1–2: {entry, cave, cave_len, size, build}). **Shard 3 cave_len sum: 15,312 B; allocation span incl. alignment padding 15,398 B, ending 0x083721C6. Cumulative (shards 1–3): cave_len sum 45,188 B, allocation span 45,254 B from 0x08367084 to 0x083721C6**, well inside the extended region ending 0x08408000.

Note on sizes: the gate's `cand_blob_bytes` exceeds cave_len in 50 of 60 records (including 42 of 48 PASS) — same systematic measure difference as P1-J/P1-J2 (blob includes more than the placed text size `fit_size_used_B` records); recorded, not used as a geometry verdict for any record.

## Gating

Method: P1-A/P1-J per record at its extended cave — `oa_gate_driver.py` (exact-hold vs ledger baseline) + `oa_fn_diff.py --corpora a,b,c` (no harvest), production Blood daemon, no pin. Runner: `p1j3/run_gates.py` (P1-J2 runner reused with only OUT/assignment paths changed). Control: fn_diff of 0x0834615c at its stock entry — IDENTICAL, 97 comparable (account-control.json). Incidents: the gate leg of 0x081de474 took 916 s and its fn_diff leg was terminated after ~26 min without producing a report (see FAIL accounts); the runner was killed once by a service restart at 53 accounts and resumed from the on-disk accounts, as in P1-J/P1-J2. All other 59 accounts are from complete gate + fn_diff runs.

Acceptance: exact-hold AND fn_diff IDENTICAL AND joint_fail(a+b)==0.

**Result: 48 PASS / 12 FAIL** — FAIL by class: C defect 8, testability 4, port defect 0, geometry 0.

## Verdict table

| # | entry | cave | cave_len | build | gate comp/base | gate fail | blocks | fn_diff | joint_ab | verdict |
|---|---|---|---|---|---|---|---|---|---|---|
| 1 | 0x081ce548 | 0x836e5b8 | 190 | NY rs=o3 c=o2 | 0/35 | 1 | 0/1 | IDENTICAL | 4 | FAIL |
| 2 | 0x081cae68 | 0x836e678 | 136 | NY rs=o3 c=o2 | 35/35 | 0 | 1/1 | DIVERGENT | 0 | FAIL |
| 3 | 0x081cc4e8 | 0x836e700 | 130 | NY rs=o3 c=o2 | 35/35 | 0 | 5/5 | IDENTICAL | 0 | PASS |
| 4 | 0x0824511c | 0x836e784 | 128 | NY rs=o3 c=o2 | 0/35 | 35 | 0/1 | IDENTICAL | 97 | FAIL |
| 5 | 0x082f7d78 | 0x836e804 | 112 | NY rs=o3 c=o2 | 35/35 | 0 | 3/3 | IDENTICAL | 0 | PASS |
| 6 | 0x081ca9c8 | 0x836e874 | 72 | NY rs=o3 c=o2 | 35/35 | 0 | 2/2 | IDENTICAL | 0 | PASS |
| 7 | 0x081cd8ac | 0x836e8bc | 120 | NY rs=o3 c=o2 | 35/35 | 0 | 6/6 | IDENTICAL | 0 | PASS |
| 8 | 0x081fb3b6 | 0x836e934 | 96 | NY rs=o3 c=o2 | 35/35 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 9 | 0x081ce50c | 0x836e994 | 98 | NY rs=o3 c=o2 | 35/35 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 10 | 0x081cbf6c | 0x836e9f8 | 80 | NY rs=o3 c=o2 | 35/35 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 11 | 0x08306348 | 0x836ea48 | 86 | NY rs=o3 c=o2 | 35/35 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 12 | 0x0827b290 | 0x836eaa0 | 104 | NY rs=o3 c=o2 | 35/35 | 0 | 3/3 | IDENTICAL | 0 | PASS |
| 13 | 0x082883bc | 0x836eb08 | 102 | NY rs=o3 c=o2 | 35/35 | 0 | 3/3 | DIVERGENT | 0 | FAIL |
| 14 | 0x082434b8 | 0x836eb70 | 98 | NY rs=o3 c=o2 | 35/35 | 0 | 3/3 | IDENTICAL | 0 | PASS |
| 15 | 0x081cef04 | 0x836ebd4 | 64 | NY rs=o3 c=o2 | 0/35 | 34 | 0/1 | IDENTICAL | 94 | FAIL |
| 16 | 0x081ceca8 | 0x836ec14 | 88 | NY rs=o3 c=o2 | 35/35 | 0 | 3/3 | IDENTICAL | 0 | PASS |
| 17 | 0x081ce4a0 | 0x836ec6c | 66 | NY rs=o3 c=o2 | 35/35 | 0 | 3/3 | IDENTICAL | 0 | PASS |
| 18 | 0x081cea64 | 0x836ecb0 | 74 | NY rs=o3 c=o2 | 35/35 | 0 | 9/9 | IDENTICAL | 0 | PASS |
| 19 | 0x081cd0ec | 0x836ecfc | 324 | NY rs=o3 c=o2 | 34/34 | 0 | 12/12 | IDENTICAL | 0 | PASS |
| 20 | 0x08360c94 | 0x836ee40 | 304 | NY rs=o3 c=o2 | 25/25 | 0 | 11/11 | IDENTICAL | 0 | PASS |
| 21 | 0x0821c274 | 0x836ef70 | 186 | NY rs=o3 c=o2 | 29/29 | 0 | 7/7 | IDENTICAL | 0 | PASS |
| 22 | 0x081ce868 | 0x836f02c | 76 | NY rs=o3 c=o2 | 29/29 | 0 | 5/5 | IDENTICAL | 0 | PASS |
| 23 | 0x082f7fec | 0x836f078 | 220 | NY rs=o3 c=o2 | 28/28 | 0 | 12/12 | IDENTICAL | 0 | PASS |
| 24 | 0x081cc1a4 | 0x836f154 | 118 | NY rs=o3 c=o2 | 28/28 | 0 | 5/5 | IDENTICAL | 0 | PASS |
| 25 | 0x081cccfc | 0x836f1cc | 74 | NY rs=o3 c=o2 | 28/28 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 26 | 0x0833cfc4 | 0x836f218 | 120 | NY rs=json c=o2 | 29/29 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 27 | 0x081fb48a | 0x836f290 | 452 | NY rs=o3 c=o2 | 22/22 | 0 | 6/6 | IDENTICAL | 0 | PASS |
| 28 | 0x081d1138 | 0x836f454 | 102 | NY rs=o3 c=standing | 103/103 | 0 | 5/5 | IDENTICAL | 0 | PASS |
| 29 | 0x081cd3e4 | 0x836f4bc | 194 | NY rs=o3 c=o2 | 12/12 | 0 | 10/10 | IDENTICAL | 0 | PASS |
| 30 | 0x08220810 | 0x836f580 | 330 | NY rs=o3 c=o2 | 105/105 | 0 | 10/10 | IDENTICAL | 0 | PASS |
| 31 | 0x081fc234 | 0x836f6cc | 78 | NY rs=json c=o2 | 103/103 | 0 | 6/6 | IDENTICAL | 0 | PASS |
| 32 | 0x083610fc | 0x836f71c | 310 | NY rs=o3 c=o2 | 8/8 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 33 | 0x082006a4 | 0x836f854 | 694 | NY rs=o3 c=o2 | 83/83 | 0 | 20/20 | IDENTICAL | 0 | PASS |
| 34 | 0x082115cc | 0x836fb0c | 3488 | NY rs=o3 c=o2 | 116/116 | 0 | 9/9 | IDENTICAL | 0 | PASS |
| 35 | 0x0820c358 | 0x83708ac | 182 | NY rs=o3 c=o2 | 103/103 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 36 | 0x0825c210 | 0x8370964 | 366 | NY rs=o3 c=o3 | 103/103 | 0 | 5/6 | IDENTICAL | 2 | FAIL |
| 37 | 0x082c3820 | 0x8370ad4 | 106 | NY rs=o3 c=o2 | 35/35 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 38 | 0x0828e428 | 0x8370b40 | 84 | NY rs=o3 c=o2 | 103/103 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 39 | 0x08258c5c | 0x8370b94 | 80 | NY rs=o3 c=o2 | 104/104 | 0 | 3/3 | IDENTICAL | 0 | PASS |
| 40 | 0x0827eeb0 | 0x8370be4 | 202 | NY rs=o3 c=o3 | 103/103 | 0 | 1/1 | IDENTICAL | 14 | FAIL |
| 41 | 0x081d8d58 | 0x8370cb0 | 132 | NY rs=o3 c=o2 | 103/103 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 42 | 0x082cd3b8 | 0x8370d34 | 420 | NY rs=o3 c=o2 | 134/134 | 0 | 26/26 | IDENTICAL | 0 | PASS |
| 43 | 0x081dd85c | 0x8370ed8 | 292 | NY rs=json c=o2 | 113/113 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 44 | 0x081de474 | 0x8370ffc | 354 | NY rs=json c=standing | 26/103 | 0 | 4/5 | — | — | FAIL |
| 45 | 0x083639ac | 0x8371160 | 378 | NY rs=json c=o2 | 0/83 | 80 | 0/3 | IDENTICAL | 212 | FAIL |
| 46 | 0x081eb1b8 | 0x83712dc | 148 | NY rs=o3 c=standing | 104/104 | 0 | 10/10 | IDENTICAL | 0 | PASS |
| 47 | 0x08236f38 | 0x8371370 | 232 | NY rs=o3 c=o3 | 123/123 | 0 | 11/11 | IDENTICAL | 0 | PASS |
| 48 | 0x082e5cb0 | 0x8371458 | 354 | NY rs=json c=o2 | 79/79 | 0 | 3/3 | IDENTICAL | 0 | PASS |
| 49 | 0x082045e0 | 0x83715bc | 140 | NY rs=o3 c=o3 | 103/103 | 0 | 7/7 | IDENTICAL | 0 | PASS |
| 50 | 0x081eaea8 | 0x8371648 | 114 | NY rs=o3 c=o2 | 103/103 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 51 | 0x082201ac | 0x83716bc | 270 | NY rs=json c=o2 | 8/8 | 0 | 8/8 | IDENTICAL | 0 | PASS |
| 52 | 0x08209fbc | 0x83717cc | 312 | NY rs=o3 c=o2 | 114/114 | 0 | 15/15 | IDENTICAL | 0 | PASS |
| 53 | 0x083616c0 | 0x8371904 | 186 | NY rs=o3 c=o2 | 29/29 | 0 | 5/5 | IDENTICAL | 13 | FAIL |
| 54 | 0x082925a4 | 0x83719c0 | 450 | NY rs=json c=o2 | 81/81 | 0 | 12/12 | IDENTICAL | 0 | PASS |
| 55 | 0x082dd6a0 | 0x8371b84 | 514 | NY rs=o3 c=o3 | 72/72 | 0 | 15/15 | IDENTICAL | 0 | PASS |
| 56 | 0x08262d04 | 0x8371d88 | 244 | NY rs=o3 c=o2 | 8/8 | 0 | 12/12 | IDENTICAL | 0 | PASS |
| 57 | 0x08299468 | 0x8371e7c | 468 | NY rs=json c=o2 | 4/35 | 0 | 9/9 | IDENTICAL | 0 | FAIL |
| 58 | 0x082114b8 | 0x8372050 | 94 | NY rs=o3 c=o3 | 113/113 | 0 | 9/9 | IDENTICAL | 0 | PASS |
| 59 | 0x081efe60 | 0x83720b0 | 110 | NY rs=o3 c=o3 | 113/113 | 0 | 3/3 | IDENTICAL | 0 | PASS |
| 60 | 0x0821e90c | 0x8372120 | 166 | NY rs=json c=o2 | 53/103 | 0 | 3/3 | IDENTICAL | 0 | FAIL |

## FAIL accounts (in-place diagnostic, no fixes)

- **0x081ce548** (rank 122, cave 0x836e5b8, cave_len 190, blob 450 B): gate comparable 0/35, failures 1 ("case all-zero: r7 differs"), blocks 0/1, exact_hold False; fn_diff IDENTICAL, 0 divergent, joint_ab 4 (every comparable case in corpora a+b joint-fails). Class: C defect — diagnostic: the failure reproduces at the stock entry through the standing route (`fw_opt_driver_rs.py`, same recipe env: FAIL, comparable 0, failures 1, identical fail_detail), so it is not a relocation effect; the C twin and the Rust port agree with each other everywhere (0 divergent) yet jointly fail stock, i.e. the defect is in the C twin and inherited identically by the port. Its ledger standing (35 comparable, 0 failures) no longer reproduces at this HEAD.
- **0x081cef04** (rank 136, cave 0x836ebd4, cave_len 64, blob 334 B): gate comparable 0/35, failures 34, blocks 0/1, exact_hold False; fn_diff IDENTICAL, 0 divergent, joint_ab 94 (34/34 comparable in a, 60/60 in b). Class: C defect — same shape as 0x081ce548: standing-route diagnostic at the stock entry reproduces FAIL (comparable 0, failures 34, "case all-zero: r0 differs"), and an `oa_gate_driver` run with cave = stock entry gives the identical result; not a relocation effect. Ledger standing no longer reproduces at this HEAD.
- **0x0824511c** (rank 125, cave 0x836e784, cave_len 128, blob 262 B): gate comparable 0/35, failures 35, blocks 0/1, exact_hold False; fn_diff IDENTICAL, 0 divergent, joint_ab 97. Class: C defect — standing-route diagnostic at the stock entry reproduces FAIL (comparable 0, failures 35, "case all-zero: r0 differs"); both twins agree everywhere and jointly fail stock. Ledger standing no longer reproduces at this HEAD.
- **0x083639ac** (rank 166, cave 0x8371160, cave_len 378, blob 378 B): gate comparable 0/83, failures 80, blocks 0/3, exact_hold False; fn_diff IDENTICAL, 0 divergent, joint_ab 212 (80/80 comparable in a, 132/132 in b). Class: C defect — standing-route diagnostic at the stock entry reproduces FAIL (comparable 0, failures 80, "case all-zero: r0 differs"); both twins agree everywhere and jointly fail stock. Ledger standing no longer reproduces at this HEAD.
- **0x081cae68** (rank 123, cave 0x836e678, cave_len 136, blob 398 B): gate exact_hold True (35/35, failures 0, blocks 1/1 — the Rust leg passes in full at the cave); fn_diff DIVERGENT, joint_ab 0, divergent cases all c_status fail / r_status pass with "r0 differs" (a 34/35 divergent, b 61/62). Class: C defect — the port is clean; the C twin alone diverges from stock. Diagnostic: fn_diff repeated with cave = stock entry gives the identical DIVERGENT result (a 34 divergent, b 61 divergent), so the C-twin defect is standing, not a relocation effect.
- **0x082883bc** (rank 134, cave 0x836eb08, cave_len 102, blob 366 B): gate exact_hold True (35/35, failures 0, blocks 3/3); fn_diff DIVERGENT, joint_ab 0, divergent cases all c_status fail / r_status pass with "r0 differs" (a 35/35, b 62/62). Class: C defect — same shape as 0x081cae68; fn_diff at the stock entry reproduces the identical DIVERGENT result, so the C-twin defect is standing.
- **0x0827eeb0** (rank 161, cave 0x8370be4, cave_len 202, blob 252 B): gate exact_hold True (103/103, failures 0, blocks 1/1); fn_diff IDENTICAL, 0 divergent, joint_ab 14. Class: C defect — gate legs pass in full at the cave; the C twin and the Rust port agree with each other on every case yet jointly fail 14 fn_diff cases against stock, i.e. the defect is in the C twin and inherited identically by the port (same shape as P1-J2's 0x082fcbe4).
- **0x083616c0** (rank 174, cave 0x8371904, cave_len 186, blob 372 B): gate exact_hold True (29/29, failures 0, blocks 5/5); fn_diff IDENTICAL, 0 divergent, joint_ab 13. Class: C defect — same shape as 0x0827eeb0 at 13 joint cases.
- **0x081de474** (rank 165, cave 0x8370ffc, cave_len 354, blob 310 B): gate verdict coverage-partial, comparable 26/103, failures 0, blocks 4/5, exact_hold False; gate leg took 916 s (shards 1–2 gate maximum: 261 s). fn_diff produced no report: its ae2run leg was still running at 100% CPU after ~26 min (shards 1–2 fn_diff maximum: 152 s) and was terminated (rc −15, no output file), leaving the account's fn_diff leg as an error entry. Class: testability — formed comparable/blocks collapse at the cave with zero failures and zero divergence observed, and the fn_diff leg is not completable in reasonable time on this record; no port divergence is evidenced.
- **0x0825c210** (rank 157, cave 0x8370964, cave_len 366, blob 422 B): gate verdict coverage-partial, comparable 103/103, failures 0, blocks 5/6 (baseline 6/6), exact_hold False; fn_diff IDENTICAL, joint_ab 2. Class: testability — formed blocks drop 5/6 at the cave and fn_diff's two joint fails are the same class of case; C twin and Rust agree everywhere (0 divergent).
- **0x0821e90c** (rank 181, cave 0x8372120, cave_len 166, blob 156 B): gate comparable 53/103, failures 0, blocks 3/3, exact_hold False; fn_diff IDENTICAL, joint_ab 0. Class: testability — formed comparable collapses at the cave (53 of the baseline 103) with no failures and no divergence anywhere.
- **0x08299468** (rank 178, cave 0x8371e7c, cave_len 468, blob 468 B): gate comparable 4/35, failures 0, blocks 9/9, exact_hold False; fn_diff IDENTICAL, joint_ab 0. Class: testability — formed comparable collapses at the cave (4 of the baseline 35) with no failures and no divergence anywhere.

## Standing-regression note

Four records (0x081ce548, 0x081cef04, 0x0824511c, 0x083639ac) fail identically at their stock entries through the standing validation route: their ledger baselines (the exact-hold references for this shard) no longer reproduce at this HEAD, for both twins jointly. This is reported here as measured; root-causing it is a separate task, and no source was changed in this shard.

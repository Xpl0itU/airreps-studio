# OZ Phase 1-J6 — Block 4 shard 6: extended-segment gating, next 60 by gain (ranks 315–387 with skip-and-replace)

Population: Block 4 of `oz-worklist-measured.csv` (400 records), ranked by `rs_before_insns`, excluding every record in shards 1–5 (`p1j/`, `p1j2/`, `p1j3/`, `p1j4/`, `p1j5/` assignment files; 300 records). 100 records remained unassigned. Skip-and-replace: **27 skips named in total** — the 13 already skipped by earlier shards (0x0822f010 rank 89, 0x082f3108 rank 185, 0x081dbf6c rank 197, 0x082131d4 rank 198, 0x081f4838 rank 260, 0x081e4da8 rank 268, 0x08254a7c rank 269, 0x082b99c8 rank 270, 0x0825e8fc rank 273, 0x08267e78 rank 282, 0x0829d42c rank 284, 0x081f41bc rank 305, 0x08361df4 rank 308) plus 13 new in-window records flagged `oc-source-changed`, each verified directly as J4/J5 did: its on-branch Rust source byte-differs from exactly one oc-p1* branch (the branch carrying its OC fix) and matches the other oc branches, i.e. the fix is absent from this branch — 0x082b54c4 (rank 314, fix on oc-p1c), 0x082c0948 (rank 324, oc-p1c), 0x082cacec (rank 326, oc-p1c), 0x0828b0ec (rank 329, oc-p1b), 0x082ec204 (rank 347, oc-p1d), 0x082eb60e (rank 359, oc-p1d), 0x08357fac (rank 364, oc-p1d), 0x08308ad0 (rank 366, oc-p1d), 0x081e61a8 (rank 371, oc-p1a), 0x082b08f8 (rank 372, oc-p1c), 0x082bb9d0 (rank 374, oc-p1c), 0x0833fa28 (rank 378, oc-p1d), 0x08222f38 (rank 382, oc-p1a) — plus the standing control record 0x0834615c (rank 385), already disposed as the fn_diff control (IDENTICAL, 97 comparable) in RESULTS-OZ-P1G/P1AB/P1J3/P1J4/P1J5 and re-verified as this shard's control below; it is not re-gated as a population record. Gating the oc records would gate pre-fix sources, so they were replaced by the next records by gain, extending the window to rank 387. No other record in ranks 315–387 appears in any RESULTS-OZ-P1*/P2* file. Effective population: ranks 315–387 minus the 14 in-window skips (13 oc + control) = 60 records. 40 Block-4 records remain unassigned for shard 7 (ranks 388–400 plus the 27 skipped records named above).

## Cave assignment

Sequential allocation continues from shard 5's end **0x08376B6C**, 4-byte aligned, in gain order, cave_len = `fit_size_used_B` from the measured CSV, recipe build per snapshot-6. Assignment file: `p1j6/ext-assignment-shard6.json` (same shape as shards 1–5: {entry, cave, cave_len, size, build}). **Shard 6 cave_len sum: 6,798 B; allocation span incl. alignment padding 6,858 B, ending 0x08378636. Cumulative (shards 1–6): cave_len sum 70,722 B, allocation span 71,090 B from 0x08367084 to 0x08378636**, well inside the extended region ending 0x08408000.

Note on sizes: the gate's `cand_blob_bytes` exceeds cave_len in 3 of 60 records (0x082a0d20: 214 vs 204; 0x081e7d04: 126 vs 116; 0x08230c26: 340 vs 70) — same systematic measure difference as P1-J through P1-J5 (blob includes more than the placed text size `fit_size_used_B` records); recorded, not used as a geometry verdict for any record.

## Gating

Method: P1-A/P1-J per record at its extended cave — `oa_gate_driver.py` (exact-hold vs ledger baseline) + `oa_fn_diff.py --corpora a,b,c` (corpus c untestable, no harvest — standing), production Blood daemon (pin re-verified before gating: `decomp/tools/ae2run/target-blood/release/ae2run` md5 **3244bc5e4d067de62ddc5fd1552c4347**). Runner: `p1j6/run_gates.py` (P1-J5 runner reused with only OUT/assignment paths and the docstring changed; per-leg wall-clock cap 1,200 s — **no leg hit the cap in this shard**). Control: fn_diff of 0x0834615c at its stock entry — IDENTICAL, 97 comparable (account-control.json).

Acceptance: exact-hold AND fn_diff IDENTICAL AND joint_fail(a+b)==0.

**Result: 53 PASS / 7 FAIL** — FAIL by class: C defect 4, testability 2, port defect 1, geometry 0. **Cumulative shards 1–6: 304 PASS / 56 FAIL of 360.**

## Verdict table

| # | entry | rank | cave | cave_len | build | gate comp/base | gate fail | blocks | fn_diff | joint_ab | verdict |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | 0x08362708 | 315 | 0x8376b6c | 132 | NY rs=json c=o2 | 29/29 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 2 | 0x0833cab0 | 316 | 0x8376bf0 | 124 | NY rs=json c=o2 | 35/35 | 0 | 7/7 | IDENTICAL | 0 | PASS |
| 3 | 0x0829cc48 | 317 | 0x8376c6c | 124 | NY rs=json c=o2 | 29/29 | 0 | 3/3 | IDENTICAL | 0 | PASS |
| 4 | 0x08225fa0 | 318 | 0x8376ce8 | 112 | NY rs=json c=o2 | 122/122 | 0 | 17/17 | IDENTICAL | 0 | PASS |
| 5 | 0x082a9d28 | 319 | 0x8376d58 | 100 | NY rs=json c=o2 | 36/36 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 6 | 0x082b30e2 | 320 | 0x8376dbc | 96 | NY rs=o3 c=o2 | 22/22 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 7 | 0x081fcf2c | 321 | 0x8376e1c | 190 | NY rs=json c=o2 | 89/89 | 0 | 12/12 | IDENTICAL | 0 | PASS |
| 8 | 0x0829cbf8 | 322 | 0x8376edc | 118 | NY rs=json c=o2 | 29/29 | 0 | 3/3 | IDENTICAL | 0 | PASS |
| 9 | 0x0821abdc | 323 | 0x8376f54 | 102 | NY rs=json c=o2 | 35/35 | 0 | 7/7 | IDENTICAL | 0 | PASS |
| 10 | 0x081dbc1c | 325 | 0x8376fbc | 90 | NY rs=json c=standing | 35/35 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 11 | 0x0836258c | 327 | 0x8377018 | 92 | NY rs=json c=o2 | 35/35 | 0 | 3/3 | IDENTICAL | 0 | PASS |
| 12 | 0x082a0d20 | 328 | 0x8377074 | 204 | NY rs=o3 c=o2 | 40/40 | 0 | 9/9 | IDENTICAL | 0 | PASS |
| 13 | 0x08266534 | 330 | 0x8377140 | 142 | NY rs=json c=o2 | 115/134 | 0 | 11/12 | IDENTICAL | 1 | FAIL |
| 14 | 0x082a6a00 | 331 | 0x83771d0 | 86 | NY rs=json c=o2 | 36/36 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 15 | 0x08264bd4 | 332 | 0x8377228 | 94 | NY rs=json c=o2 | 36/36 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 16 | 0x081dab64 | 333 | 0x8377288 | 90 | NY rs=json c=o2 | 35/35 | 0 | 3/3 | IDENTICAL | 0 | PASS |
| 17 | 0x08279960 | 334 | 0x83772e4 | 286 | NY rs=json c=o2 | 23/29 | 0 | 7/13 | IDENTICAL | 0 | FAIL |
| 18 | 0x082a5ab0 | 335 | 0x8377404 | 92 | NY rs=json c=o2 | 36/36 | 0 | 7/7 | IDENTICAL | 0 | PASS |
| 19 | 0x08355214 | 336 | 0x8377460 | 166 | NY rs=o3 c=o2 | 35/35 | 0 | 5/5 | IDENTICAL | 0 | PASS |
| 20 | 0x082cf578 | 337 | 0x8377508 | 88 | NY rs=json c=o2 | 35/35 | 0 | 3/3 | IDENTICAL | 0 | PASS |
| 21 | 0x0835c4fc | 338 | 0x8377560 | 92 | NY rs=json c=o2 | 35/35 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 22 | 0x082d890c | 339 | 0x83775bc | 118 | NY rs=json c=o2 | 28/28 | 0 | 8/8 | IDENTICAL | 0 | PASS |
| 23 | 0x082a8278 | 340 | 0x8377634 | 88 | NY rs=json c=o2 | 36/36 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 24 | 0x0821c3a8 | 341 | 0x837768c | 104 | NY rs=json c=o2 | 28/28 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 25 | 0x0828f208 | 342 | 0x83776f4 | 90 | NY rs=json c=o2 | 94/94 | 0 | 7/7 | IDENTICAL | 0 | PASS |
| 26 | 0x082263f0 | 343 | 0x8377750 | 80 | NY rs=json c=o2 | 0/45 | 34 | 0/3 | IDENTICAL | 97 | FAIL |
| 27 | 0x082dc472 | 344 | 0x83777a0 | 136 | NY rs=json c=o2 | 21/21 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 28 | 0x082350c4 | 345 | 0x8377828 | 70 | NY rs=json c=o2 | 35/35 | 0 | 3/3 | IDENTICAL | 0 | PASS |
| 29 | 0x081cffcc | 346 | 0x8377870 | 74 | NY rs=json c=o2 | 103/103 | 0 | 3/3 | IDENTICAL | 0 | PASS |
| 30 | 0x082d2250 | 348 | 0x83778bc | 150 | NY rs=json c=o2 | 41/41 | 0 | 9/9 | IDENTICAL | 0 | PASS |
| 31 | 0x082a6ea4 | 349 | 0x8377954 | 90 | NY rs=json c=o2 | 29/29 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 32 | 0x081f061c | 350 | 0x83779b0 | 90 | NY rs=json c=o2 | 38/38 | 0 | 9/9 | IDENTICAL | 0 | PASS |
| 33 | 0x081f46e4 | 351 | 0x8377a0c | 90 | NY rs=json c=o2 | 35/35 | 0 | 6/6 | IDENTICAL | 0 | PASS |
| 34 | 0x082a2698 | 352 | 0x8377a68 | 122 | NY rs=json c=o2 | 37/37 | 0 | 12/12 | IDENTICAL | 0 | PASS |
| 35 | 0x08346e0c | 353 | 0x8377ae4 | 124 | NY rs=json c=o2 | 21/21 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 36 | 0x082d52e8 | 354 | 0x8377b60 | 78 | NY rs=json c=o2 | 35/35 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 37 | 0x081cc9d4 | 355 | 0x8377bb0 | 150 | NY rs=json c=o2 | 35/35 | 0 | 11/11 | IDENTICAL | 0 | PASS |
| 38 | 0x082a0fe0 | 356 | 0x8377c48 | 114 | NY rs=json c=o2 | 34/34 | 0 | 8/8 | IDENTICAL | 0 | PASS |
| 39 | 0x082e28c4 | 357 | 0x8377cbc | 90 | NY rs=json c=o2 | 28/28 | 0 | 7/7 | IDENTICAL | 0 | PASS |
| 40 | 0x0825fa00 | 358 | 0x8377d18 | 154 | NY rs=json c=o2 | 128/128 | 0 | 10/10 | IDENTICAL | 0 | PASS |
| 41 | 0x081e95cc | 360 | 0x8377db4 | 158 | NY rs=json c=o2 | 45/45 | 0 | 8/8 | IDENTICAL | 0 | PASS |
| 42 | 0x081d00fc | 361 | 0x8377e54 | 66 | NY rs=json c=o2 | 36/36 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 43 | 0x0835f558 | 362 | 0x8377e98 | 160 | NY rs=json c=o2 | 29/29 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 44 | 0x0828e2a0 | 363 | 0x8377f38 | 68 | NY rs=json c=o2 | 82/82 | 0 | 8/8 | IDENTICAL | 0 | PASS |
| 45 | 0x082476bc | 365 | 0x8377f7c | 186 | NY rs=o3 c=o2 | 30/30 | 0 | 6/6 | IDENTICAL | 0 | PASS |
| 46 | 0x081e7d04 | 367 | 0x8378038 | 116 | NY rs=o3 c=o2 | 40/40 | 0 | 8/8 | IDENTICAL | 0 | PASS |
| 47 | 0x081ccf70 | 368 | 0x83780ac | 196 | NY rs=json c=standing | 35/35 | 0 | 7/7 | IDENTICAL | 0 | PASS |
| 48 | 0x08365380 | 369 | 0x8378170 | 100 | NY rs=json c=o2 | 28/28 | 0 | 3/3 | IDENTICAL | 0 | PASS |
| 49 | 0x08359d14 | 370 | 0x83781d4 | 68 | NY rs=json c=o2 | 35/35 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 50 | 0x082b0c40 | 373 | 0x8378218 | 226 | NY rs=json c=o2 | 36/36 | 0 | 12/12 | IDENTICAL | 0 | PASS |
| 51 | 0x082d4a34 | 375 | 0x83782fc | 98 | NY rs=json c=o2 | 0/22 | 21 | 0/7 | IDENTICAL | 94 | FAIL |
| 52 | 0x082ba988 | 376 | 0x8378360 | 88 | NY rs=json c=o2 | 28/28 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 53 | 0x082e6690 | 377 | 0x83783b8 | 112 | NY rs=json c=o2 | 3/29 | 0 | 3/4 | IDENTICAL | 0 | FAIL |
| 54 | 0x08358b58 | 379 | 0x8378428 | 64 | NY rs=json c=o2 | 36/36 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 55 | 0x08230c26 | 380 | 0x8378468 | 70 | NY rs=o3 c=o2 | 7/7 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 56 | 0x082d1942 | 381 | 0x83784b0 | 100 | NY rs=json c=o2 | 0/29 | 0 | 0/5 | DIVERGENT | 2 | FAIL |
| 57 | 0x08256e44 | 383 | 0x8378514 | 68 | NY rs=json c=o2 | 28/28 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 58 | 0x082a0c48 | 384 | 0x8378558 | 64 | NY rs=json c=o2 | 28/28 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 59 | 0x0829bda2 | 386 | 0x8378598 | 68 | NY rs=json c=o2 | 0/21 | 21 | 0/1 | IDENTICAL | 82 | FAIL |
| 60 | 0x081cc254 | 387 | 0x83785dc | 90 | NY rs=json c=o2 | 36/36 | 0 | 14/14 | IDENTICAL | 0 | PASS |

## FAIL accounts (in-place diagnostic, no fixes)

- **0x08266534** (rank 330, cave 0x8377140, cave_len 142, blob 136 B): gate comparable 115/134, failures 0 (fail_detail: joint steering case "candidate did not return at cap 300000"), blocks 11/12, exact_hold False; fn_diff IDENTICAL, joint_ab 1. Class: C defect — diagnostic: `oa_gate_driver` at the stock entry reproduces the identical result (comparable 115, failures 0, blocks 11/12, same fail_detail), so it is not a relocation effect; the C twin and the Rust port agree with each other (fn_diff IDENTICAL, 0 divergent) yet jointly fail stock, i.e. the defect is in the C twin and inherited identically by the port. Its ledger standing no longer reproduces at this HEAD.
- **0x08279960** (rank 334, cave 0x83772e4, cave_len 286, blob 276 B): gate comparable 23/29, failures 0 ("None"), blocks 7/13, exact_hold False; fn_diff IDENTICAL, joint_ab 0. Class: testability — diagnostic: `oa_gate_driver` at the stock entry reproduces the identical result (comparable 23, failures 0, blocks 7/13, verdict coverage-partial), so the comparable/block shortfall against the ledger baseline is a standing coverage state at this HEAD, not a cave effect; zero failures and no divergence anywhere (same shape as P1-J5's testability cases).
- **0x082263f0** (rank 343, cave 0x8377750, cave_len 80, blob 72 B): gate comparable 0/45, failures 34 ("case all-zero: r0 differs"), blocks 0/3, exact_hold False; fn_diff IDENTICAL, joint_ab 97. Class: C defect — diagnostic: `oa_gate_driver` at the stock entry reproduces the identical result (comparable 0, failures 34, blocks 0/3), so it is not a relocation effect; the C twin and the Rust port agree with each other (fn_diff IDENTICAL, 0 divergent) yet jointly fail stock, i.e. the defect is in the C twin and inherited identically by the port. Its ledger standing no longer reproduces at this HEAD.
- **0x082d4a34** (rank 375, cave 0x83782fc, cave_len 98, blob 88 B): gate comparable 0/22, failures 21 ("case all-zero: r0 differs"), blocks 0/7, exact_hold False; fn_diff IDENTICAL, joint_ab 94. Class: C defect — diagnostic: `oa_gate_driver` at the stock entry reproduces the identical result (comparable 0, failures 21, blocks 0/7), so it is not a relocation effect; the C twin and the Rust port agree with each other (fn_diff IDENTICAL, 0 divergent) yet jointly fail stock, i.e. the defect is in the C twin and inherited identically by the port. Its ledger standing no longer reproduces at this HEAD.
- **0x082e6690** (rank 377, cave 0x83783b8, cave_len 112, blob 108 B): gate comparable 3/29, failures 0 ("None"), blocks 3/4, exact_hold False; fn_diff IDENTICAL, joint_ab 0. Class: testability — diagnostic: `oa_gate_driver` at the stock entry reproduces the identical result (comparable 3, failures 0, blocks 3/4, verdict coverage-partial), so the comparable collapse against the ledger baseline is a standing coverage state at this HEAD, not a cave effect; zero failures, full fn_diff agreement and no divergence anywhere (same shape as P1-J4's 0x08353534 / P1-J5's 0x082d1e44).
- **0x082d1942** (rank 381, cave 0x83784b0, cave_len 100, blob 100 B): gate comparable 0/29, failures 0 (fail_detail: "candidate did not return at cap 300000 where the original completed (26 case(s); first: case all-one: fault: Invalid instruction (UC_ERR_INSN_INVALID))"), blocks 0/5, exact_hold False; fn_diff DIVERGENT, joint_ab 2. Class: port defect — diagnostic: `oa_gate_driver` at the stock entry reproduces the identical gate result, and fn_diff at the stock entry gives the identical DIVERGENT result with joint_ab 2, so it is not a relocation effect; every divergent case is c_status pass / r_status nonreturn (the Rust port faults with UC_ERR_INSN_INVALID / UC_ERR_EXCEPTION where the C twin passes), i.e. the defect is in the Rust port alone. Its mechanism is the asm leg's job (P1-K6).
- **0x0829bda2** (rank 386, cave 0x8378598, cave_len 68, blob 58 B): gate comparable 0/21, failures 21 ("case all-zero: r0 differs"), blocks 0/1, exact_hold False; fn_diff IDENTICAL, joint_ab 82. Class: C defect — diagnostic: `oa_gate_driver` at the stock entry reproduces the identical result (comparable 0, failures 21, blocks 0/1), so it is not a relocation effect; the C twin and the Rust port agree with each other (fn_diff IDENTICAL, 0 divergent) yet jointly fail stock, i.e. the defect is in the C twin and inherited identically by the port. Its ledger standing no longer reproduces at this HEAD.

## Standing-regression note

Four records (the gate-failing C defects above) fail identically at their stock entries through the standing validation route: their ledger baselines (the exact-hold references for this shard) no longer reproduce at this HEAD, for both twins jointly. The two testability records reproduce their shortfalls identically at their stock entries (coverage-partial standings). This is reported here as measured; root-causing it is a separate task (the asm leg, P1-K6), and no source was changed in this shard.

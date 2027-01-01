# OZ Phase 1-J5 — Block 4 shard 5: extended-segment gating, next 60 by gain (ranks 245–313 with skip-and-replace)

Population: Block 4 of `oz-worklist-measured.csv` (400 records), ranked by `rs_before_insns`, excluding every record in shards 1–4 (`p1j/`, `p1j2/`, `p1j3/`, `p1j4/` assignment files; 240 records). The next 60 by gain are drawn from rank 245 onward. Skip-and-replace: **9 skips**, all flagged `oc-source-changed` in the worklist and verified directly as J4 did — each record's on-branch Rust source byte-differs from exactly one oc-p1* branch (the branch carrying its OC fix) and matches the other oc branches, i.e. the fix is absent from this branch: 0x081f4838 (rank 260), 0x081e4da8 (rank 268), 0x08254a7c (rank 269), 0x082b99c8 (rank 270), 0x0825e8fc (rank 273), 0x08267e78 (rank 282), 0x0829d42c (rank 284), 0x081f41bc (rank 305), 0x08361df4 (rank 308). Gating them would gate pre-fix sources, so they were replaced by the next records by gain, extending the window to rank 313. The four earlier skips (0x0822f010 rank 89, 0x082f3108 rank 185, 0x081dbf6c rank 197, 0x082131d4 rank 198) sit above this shard's window and were already excluded. No other record in ranks 245–313 appears in any RESULTS-OZ-P1*/P2* file. Effective population: ranks 245–313 minus the 9 in-range skips = 60 records.

## Cave assignment

Sequential allocation continues from shard 4's end **0x0837474C**, 4-byte aligned, in gain order, cave_len = `fit_size_used_B` from the measured CSV, recipe build per snapshot-6. Assignment file: `p1j5/ext-assignment-shard5.json` (same shape as shards 1–4: {entry, cave, cave_len, size, build}). **Shard 5 cave_len sum: 9,200 B; allocation span incl. alignment padding 9,248 B, ending 0x08376B6C. Cumulative (shards 1–5): cave_len sum 63,924 B, allocation span 64,232 B from 0x08367084 to 0x08376B6C**, well inside the extended region ending 0x08408000.

Note on sizes: the gate's `cand_blob_bytes` exceeds cave_len in 5 of 60 records — same systematic measure difference as P1-J/P1-J2/P1-J3/P1-J4 (blob includes more than the placed text size `fit_size_used_B` records); recorded, not used as a geometry verdict for any record.

## Gating

Method: P1-A/P1-J per record at its extended cave — `oa_gate_driver.py` (exact-hold vs ledger baseline) + `oa_fn_diff.py --corpora a,b,c` (corpus c untestable, no harvest — standing), production Blood daemon (pin re-verified before gating: `decomp/tools/ae2run/target-blood/release/ae2run` md5 **3244bc5e4d067de62ddc5fd1552c4347**). Runner: `p1j5/run_gates.py` (P1-J4 runner reused with only OUT/assignment paths and the docstring changed; per-leg wall-clock cap 1,200 s — **no leg hit the cap in this shard**). Control: fn_diff of 0x0834615c at its stock entry — IDENTICAL, 97 comparable (account-control.json).

Acceptance: exact-hold AND fn_diff IDENTICAL AND joint_fail(a+b)==0.

**Result: 49 PASS / 11 FAIL** — FAIL by class: C defect 9, testability 2, port defect 0, geometry 0. **Cumulative shards 1–5: 251 PASS / 49 FAIL of 300.**

## Verdict table

| # | entry | rank | cave | cave_len | build | gate comp/base | gate fail | blocks | fn_diff | joint_ab | verdict |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | 0x0829fe1c | 245 | 0x837474c | 112 | NY rs=json c=o2 | 89/89 | 0 | 5/5 | IDENTICAL | 0 | PASS |
| 2 | 0x082d0d90 | 246 | 0x83747bc | 198 | NY rs=json c=o2 | 0/87 | 55 | 0/15 | IDENTICAL | 199 | FAIL |
| 3 | 0x082e8370 | 247 | 0x8374884 | 188 | NY rs=json c=o2 | 50/50 | 0 | 18/18 | IDENTICAL | 0 | PASS |
| 4 | 0x0828dbe8 | 248 | 0x8374940 | 148 | NY rs=json c=o2 | 94/94 | 0 | 8/8 | IDENTICAL | 0 | PASS |
| 5 | 0x0828dc48 | 249 | 0x83749d4 | 148 | NY rs=json c=o2 | 94/94 | 0 | 8/8 | IDENTICAL | 0 | PASS |
| 6 | 0x082609b8 | 250 | 0x8374a68 | 104 | NY rs=json c=o2 | 1/103 | 4 | 4/8 | DIVERGENT | 230 | FAIL |
| 7 | 0x082e4570 | 251 | 0x8374ad0 | 428 | NY rs=o3 c=o2 | 8/8 | 0 | 6/6 | IDENTICAL | 0 | PASS |
| 8 | 0x0828d6b4 | 252 | 0x8374c7c | 132 | NY rs=json c=o2 | 87/87 | 0 | 6/6 | IDENTICAL | 0 | PASS |
| 9 | 0x08288e00 | 253 | 0x8374d00 | 80 | NY rs=json c=o2 | 80/80 | 0 | 3/3 | IDENTICAL | 0 | PASS |
| 10 | 0x08245aa4 | 254 | 0x8374d50 | 138 | NY rs=json c=o2 | 54/54 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 11 | 0x0827923c | 255 | 0x8374ddc | 104 | NY rs=json c=o2 | 79/79 | 0 | 5/5 | IDENTICAL | 0 | PASS |
| 12 | 0x0835b994 | 256 | 0x8374e44 | 214 | NY rs=json c=o2 | 35/35 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 13 | 0x0829ed10 | 257 | 0x8374f1c | 128 | NY rs=json c=o2 | 82/82 | 0 | 6/6 | IDENTICAL | 0 | PASS |
| 14 | 0x0820e544 | 258 | 0x8374f9c | 78 | NY rs=json c=o2 | 79/79 | 0 | 3/3 | IDENTICAL | 0 | PASS |
| 15 | 0x082fcedc | 259 | 0x8374fec | 96 | NY rs=o3 c=o3 | 45/45 | 0 | 7/7 | IDENTICAL | 0 | PASS |
| 16 | 0x08245a30 | 261 | 0x837504c | 132 | NY rs=json c=o2 | 54/54 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 17 | 0x0828e364 | 262 | 0x83750d0 | 68 | NY rs=json c=o2 | 103/103 | 0 | 3/3 | IDENTICAL | 0 | PASS |
| 18 | 0x0828e3a0 | 263 | 0x8375114 | 68 | NY rs=json c=o2 | 103/103 | 0 | 3/3 | IDENTICAL | 0 | PASS |
| 19 | 0x0820e358 | 264 | 0x8375158 | 134 | NY rs=json c=o2 | 105/105 | 0 | 13/13 | IDENTICAL | 0 | PASS |
| 20 | 0x0828e460 | 265 | 0x83751e0 | 126 | NY rs=json c=o2 | 109/109 | 0 | 12/12 | IDENTICAL | 0 | PASS |
| 21 | 0x0828f5bc | 266 | 0x8375260 | 154 | NY rs=json c=o2 | 78/95 | 1 | 4/12 | IDENTICAL | 1 | FAIL |
| 22 | 0x082096c0 | 267 | 0x83752fc | 80 | NY rs=json c=o2 | 103/104 | 0 | 2/3 | IDENTICAL | 0 | FAIL |
| 23 | 0x081d895c | 271 | 0x837534c | 356 | NY rs=json c=o2 | 113/113 | 0 | 29/29 | IDENTICAL | 0 | PASS |
| 24 | 0x0821fd24 | 272 | 0x83754b0 | 92 | NY rs=json c=o2 | 99/99 | 0 | 8/8 | IDENTICAL | 0 | PASS |
| 25 | 0x082b8adc | 274 | 0x837550c | 304 | NY rs=json c=o2 | 96/96 | 0 | 13/13 | IDENTICAL | 0 | PASS |
| 26 | 0x082f7db4 | 275 | 0x837563c | 134 | NY rs=json c=o2 | 36/36 | 0 | 8/8 | IDENTICAL | 0 | PASS |
| 27 | 0x08355554 | 276 | 0x83756c4 | 178 | NY rs=json c=o2 | 35/35 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 28 | 0x0820c2ec | 277 | 0x8375778 | 134 | NY rs=o3 c=o2 | 80/80 | 0 | 11/11 | IDENTICAL | 0 | PASS |
| 29 | 0x082ce82c | 278 | 0x8375800 | 288 | NY rs=json c=o2 | 79/79 | 0 | 13/13 | IDENTICAL | 0 | PASS |
| 30 | 0x08237ea0 | 279 | 0x8375920 | 238 | NY rs=json c=o2 | 135/135 | 0 | 12/12 | IDENTICAL | 0 | PASS |
| 31 | 0x0828f258 | 280 | 0x8375a10 | 64 | NY rs=json c=o2 | 79/79 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 32 | 0x08245b18 | 281 | 0x8375a50 | 158 | NY rs=json c=o2 | 35/35 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 33 | 0x083638dc | 283 | 0x8375af0 | 230 | NY rs=json c=o2 | 28/28 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 34 | 0x082a5d48 | 285 | 0x8375bd8 | 134 | NY rs=json c=o2 | 44/44 | 0 | 10/10 | IDENTICAL | 0 | PASS |
| 35 | 0x082ec2de | 286 | 0x8375c60 | 196 | NY rs=json c=o2 | 36/36 | 0 | 5/5 | IDENTICAL | 0 | PASS |
| 36 | 0x08233944 | 287 | 0x8375d24 | 160 | NY rs=json c=o2 | 87/87 | 0 | 7/7 | IDENTICAL | 0 | PASS |
| 37 | 0x08363000 | 288 | 0x8375dc4 | 258 | NY rs=json c=o2 | 22/22 | 0 | 3/3 | IDENTICAL | 0 | PASS |
| 38 | 0x08212e28 | 289 | 0x8375ec8 | 78 | NY rs=json c=o2 | 103/103 | 0 | 5/5 | IDENTICAL | 0 | PASS |
| 39 | 0x082d1e44 | 290 | 0x8375f18 | 152 | NY rs=json c=o2 | 6/31 | 0 | 3/3 | IDENTICAL | 0 | FAIL |
| 40 | 0x081e9ff8 | 291 | 0x8375fb0 | 104 | NY rs=json c=standing | 79/79 | 0 | 6/6 | IDENTICAL | 0 | PASS |
| 41 | 0x082edcaa | 292 | 0x8376018 | 144 | NY rs=json c=o2 | 35/35 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 42 | 0x08249c34 | 293 | 0x83760a8 | 142 | NY rs=json c=o2 | 79/83 | 1 | 8/9 | IDENTICAL | 14 | FAIL |
| 43 | 0x0826f5b0 | 294 | 0x8376138 | 88 | NY rs=o3 c=o3 | 28/28 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 44 | 0x082c7ce8 | 295 | 0x8376190 | 288 | NY rs=json c=o2 | 79/79 | 0 | 10/10 | IDENTICAL | 0 | PASS |
| 45 | 0x081d4768 | 296 | 0x83762b0 | 110 | NY rs=json c=o2 | 1/104 | 1 | 2/3 | IDENTICAL | 7 | FAIL |
| 46 | 0x082e5e74 | 297 | 0x8376320 | 136 | NY rs=json c=o2 | 35/35 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 47 | 0x08288ee0 | 298 | 0x83763a8 | 64 | NY rs=json c=o2 | 56/56 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 48 | 0x08283940 | 299 | 0x83763e8 | 188 | NY rs=json c=o2 | 79/58 | 0 | 8/8 | IDENTICAL | 0 | PASS |
| 49 | 0x0835e2b0 | 300 | 0x83764a4 | 114 | NY rs=json c=recipe-noop | 0/35 | 35 | 0/1 | IDENTICAL | 97 | FAIL |
| 50 | 0x08238dbc | 301 | 0x8376518 | 216 | NY rs=json c=o2 | 1/21 | 20 | 4/5 | IDENTICAL | 48 | FAIL |
| 51 | 0x082c84b0 | 302 | 0x83765f0 | 104 | NY rs=json c=o2 | 79/79 | 0 | 5/5 | IDENTICAL | 0 | PASS |
| 52 | 0x082b109c | 303 | 0x8376658 | 108 | NY rs=o3 c=o2 | 79/79 | 0 | 7/7 | IDENTICAL | 0 | PASS |
| 53 | 0x082a026c | 304 | 0x83766c4 | 140 | NY rs=json c=o2 | 29/29 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 54 | 0x082d5f30 | 306 | 0x8376750 | 142 | NY rs=json c=o2 | 0/35 | 35 | 0/8 | IDENTICAL | 97 | FAIL |
| 55 | 0x082de568 | 307 | 0x83767e0 | 150 | NY rs=json c=o2 | 0/28 | 1 | 0/1 | IDENTICAL | 1 | FAIL |
| 56 | 0x0836382c | 309 | 0x8376878 | 186 | NY rs=json c=o2 | 28/28 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 57 | 0x081f9894 | 310 | 0x8376934 | 110 | NY rs=json c=o2 | 36/36 | 0 | 12/12 | IDENTICAL | 0 | PASS |
| 58 | 0x0826ef6c | 311 | 0x83769a4 | 216 | NY rs=o3 c=o2 | 45/45 | 0 | 7/7 | IDENTICAL | 0 | PASS |
| 59 | 0x0828b590 | 312 | 0x8376a7c | 146 | NY rs=json c=o2 | 83/83 | 0 | 7/7 | IDENTICAL | 0 | PASS |
| 60 | 0x08288f1c | 313 | 0x8376b10 | 92 | NY rs=json c=o2 | 65/65 | 0 | 6/6 | IDENTICAL | 0 | PASS |

## FAIL accounts (in-place diagnostic, no fixes)

- **0x082d0d90** (rank 246, cave 0x83747bc, cave_len 198, blob 180 B): gate comparable 0/87, failures 55 ("case all-zero: r0 differs"), blocks 0/15, exact_hold False; fn_diff IDENTICAL, joint_ab 199. Class: C defect — diagnostic: `oa_gate_driver` at the stock entry reproduces the identical result (comparable 0, failures 55, blocks 0/15), so it is not a relocation effect; the C twin and the Rust port agree with each other (fn_diff IDENTICAL, 0 divergent) yet jointly fail stock, i.e. the defect is in the C twin and inherited identically by the port. Its ledger standing no longer reproduces at this HEAD.
- **0x082609b8** (rank 250, cave 0x8374a68, cave_len 104, blob 98 B): gate comparable 1/103, failures 4 ("case arg0=0x4003971: r0 differs"), blocks 4/8, exact_hold False; fn_diff DIVERGENT, joint_ab 230. Class: C defect — diagnostic: `oa_gate_driver` at the stock entry reproduces the identical result (comparable 1, failures 4, blocks 4/8), and fn_diff at the stock entry gives the identical DIVERGENT result with joint_ab 230, so it is not a relocation effect; the twins jointly fail stock on 230 cases. The single divergent case (corpus b, r_status nonreturn / c_status pass) also reproduces at the stock entry; its mechanism is the asm leg's job. Standing regression: its ledger baseline no longer reproduces at this HEAD.
- **0x0828f5bc** (rank 266, cave 0x8375260, cave_len 154, blob 154 B): gate comparable 78/95, failures 1 ("case all-one: r0 differs"), blocks 4/12, exact_hold False; fn_diff IDENTICAL, joint_ab 1. Class: C defect — diagnostic: `oa_gate_driver` at the stock entry reproduces the identical result (comparable 78, failures 1, blocks 4/12), so it is not a relocation effect; the C twin and the Rust port agree with each other (fn_diff IDENTICAL, 0 divergent) yet jointly fail stock, i.e. the defect is in the C twin and inherited identically by the port. Its ledger standing no longer reproduces at this HEAD.
- **0x082096c0** (rank 267, cave 0x83752fc, cave_len 80, blob 66 B): gate comparable 103/104, failures 0 ("None"), blocks 2/3, exact_hold False; fn_diff IDENTICAL, joint_ab 0. Class: testability — formed comparable drops by one and one block at the cave with zero failures and no divergence anywhere (same shape as P1-J4's 0x081d4440).
- **0x082d1e44** (rank 290, cave 0x8375f18, cave_len 152, blob 144 B): gate comparable 6/31, failures 0 ("None"), blocks 3/3, exact_hold False; fn_diff IDENTICAL, joint_ab 0. Class: testability — formed comparable collapses at the cave (6 of the baseline 31) with zero failures, full block coverage and no divergence anywhere (same shape as P1-J4's 0x08353534).
- **0x08249c34** (rank 293, cave 0x83760a8, cave_len 142, blob 134 B): gate comparable 79/83, failures 1 ("steering steer-gscalar0x1423ae0e=1: r0 differs"), blocks 8/9, exact_hold False; fn_diff IDENTICAL, joint_ab 14. Class: C defect — diagnostic: `oa_gate_driver` at the stock entry reproduces the identical result (comparable 79, failures 1, blocks 8/9), so it is not a relocation effect; the C twin and the Rust port agree with each other (fn_diff IDENTICAL, 0 divergent) yet jointly fail stock, i.e. the defect is in the C twin and inherited identically by the port. Its ledger standing no longer reproduces at this HEAD.
- **0x081d4768** (rank 296, cave 0x83762b0, cave_len 110, blob 96 B): gate comparable 1/104, failures 1 ("case arg1=0x100: memory writes differ (['win_00000000'])"), blocks 2/3, exact_hold False; fn_diff IDENTICAL, joint_ab 7. Class: C defect — diagnostic: `oa_gate_driver` at the stock entry reproduces the identical result (comparable 1, failures 1, blocks 2/3), so it is not a relocation effect; the C twin and the Rust port agree with each other (fn_diff IDENTICAL, 0 divergent) yet jointly fail stock, i.e. the defect is in the C twin and inherited identically by the port. Its ledger standing no longer reproduces at this HEAD.
- **0x0835e2b0** (rank 300, cave 0x83764a4, cave_len 114, blob 104 B): gate comparable 0/35, failures 35 ("case all-zero: memory writes differ (['win_14000000'])"), blocks 0/1, exact_hold False; fn_diff IDENTICAL, joint_ab 97. Class: C defect — diagnostic: `oa_gate_driver` at the stock entry reproduces the identical result (comparable 0, failures 35, blocks 0/1), so it is not a relocation effect; the C twin and the Rust port agree with each other (fn_diff IDENTICAL, 0 divergent) yet jointly fail stock, i.e. the defect is in the C twin and inherited identically by the port. Its ledger standing no longer reproduces at this HEAD.
- **0x08238dbc** (rank 301, cave 0x8376518, cave_len 216, blob 206 B): gate comparable 1/21, failures 20 ("case all-one: r0 differs"), blocks 4/5, exact_hold False; fn_diff IDENTICAL, joint_ab 48. Class: C defect — diagnostic: `oa_gate_driver` at the stock entry reproduces the identical result (comparable 1, failures 20, blocks 4/5), so it is not a relocation effect; the C twin and the Rust port agree with each other (fn_diff IDENTICAL, 0 divergent) yet jointly fail stock, i.e. the defect is in the C twin and inherited identically by the port. Its ledger standing no longer reproduces at this HEAD.
- **0x082d5f30** (rank 306, cave 0x8376750, cave_len 142, blob 138 B): gate comparable 0/35, failures 35 ("case all-zero: memory writes differ (['win_04000000'])"), blocks 0/8, exact_hold False; fn_diff IDENTICAL, joint_ab 97. Class: C defect — diagnostic: `oa_gate_driver` at the stock entry reproduces the identical result (comparable 0, failures 35, blocks 0/8), so it is not a relocation effect; the C twin and the Rust port agree with each other (fn_diff IDENTICAL, 0 divergent) yet jointly fail stock, i.e. the defect is in the C twin and inherited identically by the port. Its ledger standing no longer reproduces at this HEAD.
- **0x082de568** (rank 307, cave 0x83767e0, cave_len 150, blob 148 B): gate comparable 0/28, failures 1 ("case arg1=0x3@300k: r0 differs"), blocks 0/1, exact_hold False; fn_diff IDENTICAL, joint_ab 1. Class: C defect — diagnostic: `oa_gate_driver` at the stock entry reproduces the identical result (comparable 0, failures 1, blocks 0/1), so it is not a relocation effect; the C twin and the Rust port agree with each other (fn_diff IDENTICAL, 0 divergent) yet jointly fail stock, i.e. the defect is in the C twin and inherited identically by the port. Its ledger standing no longer reproduces at this HEAD.

## Standing-regression note

Nine records (the gate-failing C defects above) fail identically at their stock entries through the standing validation route: their ledger baselines (the exact-hold references for this shard) no longer reproduce at this HEAD, for both twins jointly. This is reported here as measured; root-causing it is a separate task (the asm leg, P1-K5), and no source was changed in this shard.

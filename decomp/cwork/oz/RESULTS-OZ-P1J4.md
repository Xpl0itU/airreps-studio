# OZ Phase 1-J4 — Block 4 shard 4: extended-segment gating, next 60 by gain (ranks 182–244 with skip-and-replace)

Population: Block 4 of `oz-worklist-measured.csv` (400 records), ranked by `rs_before_insns`, excluding every record in shards 1–3 (`p1j/`, `p1j2/`, `p1j3/` assignment files). Shard 2 consumed rank 121 as its replacement and shard 3 ran ranks 122–181, so the next 60 by gain are drawn from rank 182 onward. Skip-and-replace: **4 skips** — 0x0822f010 (rank 89, already skipped by shard 2: OC-fixed disposition restated by Task OF, `oc_status=oc-source-changed`, on-branch source is not the fixed source) plus three records in this shard's range carrying the same newer OF/OC disposition, verified directly: 0x082f3108 (rank 185), 0x081dbf6c (rank 197) and 0x082131d4 (rank 198) are all flagged `oc-source-changed` in the worklist, their ledger proofs restate standings from the fixed sources on branches oc-p1d/oc-p1a, and a byte diff against those fixed sources shows the OC fix absent from the on-branch sources at this HEAD (e.g. 0x082f3108 lacks the GAINS+0x50 output writes; 0x081dbf6c and 0x082131d4 lack their restored exit tail calls). Gating them would gate sources that do not match their ledger standings, so they were replaced by ranks 242–244 (0x08296b54, 0x08202eb8, 0x0829f638). No other record in ranks 182–244 appears in any RESULTS-OZ-P1*/P2* file. Effective population: ranks 182–244 minus the 3 in-range skips = 60 records. Two records (0x08210a60, 0x082c2154) carry MT-B recipe re-gate standings whose baselines the P1-J2 runner's regexes did not parse; the runner was extended with the MT-B baseline pattern (`baseline gate at gcc13@-Os C-semantic N/F B/B`, giving 113/0 6/6 and 98/0 17/17) and their gate config resolves to gcc13@-Oz, the restated standing config.

## Cave assignment

Sequential allocation continues from shard 3's end **0x083721C6**, 4-byte aligned, in gain order, cave_len = `fit_size_used_B` from the measured CSV, recipe build per snapshot-6. Assignment file: `p1j4/ext-assignment-shard4.json` (same shape as shards 1–3: {entry, cave, cave_len, size, build}). **Shard 4 cave_len sum: 9,536 B; allocation span incl. alignment padding 9,606 B, ending 0x0837474C. Cumulative (shards 1–4): cave_len sum 54,724 B, allocation span 54,984 B from 0x08367084 to 0x0837474C**, well inside the extended region ending 0x08408000.

Note on sizes: the gate's `cand_blob_bytes` exceeds cave_len in 10 of 60 records — same systematic measure difference as P1-J/P1-J2/P1-J3 (blob includes more than the placed text size `fit_size_used_B` records); recorded, not used as a geometry verdict for any record.

## Gating

Method: P1-A/P1-J per record at its extended cave — `oa_gate_driver.py` (exact-hold vs ledger baseline) + `oa_fn_diff.py --corpora a,b,c` (no harvest), production Blood daemon, no pin. Runner: `p1j4/run_gates.py` (P1-J2 runner reused with only OUT/assignment paths changed, plus the MT-B baseline pattern and a per-leg wall-clock cap of 1,200 s per the P1-J3 note: a capped leg is recorded as testability/timeout, never retried; **no leg hit the cap in this shard**). Control: fn_diff of 0x0834615c at its stock entry — IDENTICAL, 97 comparable (account-control.json). Incidents: the first runner launch crashed on the then-unparseable OF baseline of 0x082f3108, which is what surfaced the three in-range OC skips above; after the population was corrected the runner completed all 60 records, and the diagnostic runner was killed once by a service restart and resumed from its on-disk outputs (same pattern as P1-J/P1-J2/P1-J3).

Acceptance: exact-hold AND fn_diff IDENTICAL AND joint_fail(a+b)==0.

**Result: 44 PASS / 16 FAIL** — FAIL by class: C defect 14, testability 2, port defect 0, geometry 0.

## Verdict table

| # | entry | rank | cave | cave_len | build | gate comp/base | gate fail | blocks | fn_diff | joint_ab | verdict |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | 0x0823d668 | 182 | 0x83721c8 | 128 | NY rs=o3 c=o3 | 103/103 | 0 | 5/5 | IDENTICAL | 0 | PASS |
| 2 | 0x0825a02c | 183 | 0x8372248 | 248 | NY rs=o3 c=o2 | 79/79 | 0 | 9/9 | IDENTICAL | 0 | PASS |
| 3 | 0x082afc58 | 184 | 0x8372340 | 182 | NY rs=json c=o2 | 103/103 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 4 | 0x081cc874 | 186 | 0x83723f8 | 274 | NY rs=o3 c=o2 | 103/103 | 0 | 8/8 | IDENTICAL | 0 | PASS |
| 5 | 0x08290f52 | 187 | 0x837250c | 88 | NY rs=o3 c=o2 | 34/34 | 0 | 11/11 | IDENTICAL | 0 | PASS |
| 6 | 0x081d4440 | 188 | 0x8372564 | 212 | NY rs=json c=standing | 121/122 | 0 | 12/13 | IDENTICAL | 1 | FAIL |
| 7 | 0x082d09dc | 189 | 0x8372638 | 170 | NY rs=json c=o2 | 0/103 | 103 | 0/7 | IDENTICAL | 233 | FAIL |
| 8 | 0x08210a60 | 190 | 0x83726e4 | 88 | NY rs=o3 c=o2 | 113/113 | 0 | 6/6 | IDENTICAL | 0 | PASS |
| 9 | 0x08361334 | 191 | 0x837273c | 196 | NY rs=json c=o2 | 80/80 | 0 | 3/3 | IDENTICAL | 0 | PASS |
| 10 | 0x08236fe4 | 192 | 0x8372800 | 362 | NY rs=json c=o3 | 117/117 | 0 | 23/23 | IDENTICAL | 0 | PASS |
| 11 | 0x082221b4 | 193 | 0x837296c | 138 | NY rs=o3 c=o3 | 103/103 | 0 | 7/7 | IDENTICAL | 0 | PASS |
| 12 | 0x0828bf00 | 194 | 0x83729f8 | 168 | NY rs=json c=o2 | 80/80 | 0 | 7/7 | IDENTICAL | 0 | PASS |
| 13 | 0x081dc1c0 | 195 | 0x8372aa0 | 124 | NY rs=json c=standing | 1/103 | 4 | 1/1 | IDENTICAL | 230 | FAIL |
| 14 | 0x081dece0 | 196 | 0x8372b1c | 200 | NY rs=o3 c=o2 | 35/35 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 15 | 0x08214188 | 199 | 0x8372be4 | 114 | NY rs=json c=o2 | 104/104 | 0 | 8/8 | IDENTICAL | 0 | PASS |
| 16 | 0x081dc5ec | 200 | 0x8372c58 | 120 | NY rs=json c=o2 | 103/103 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 17 | 0x082d2da8 | 201 | 0x8372cd0 | 140 | NY rs=json c=o2 | 79/79 | 0 | 13/13 | IDENTICAL | 0 | PASS |
| 18 | 0x081d6a90 | 202 | 0x8372d5c | 286 | NY rs=json c=standing | 0/35 | 35 | 0/1 | IDENTICAL | 97 | FAIL |
| 19 | 0x082954dc | 203 | 0x8372e7c | 106 | NY rs=json c=o2 | 0/104 | 3 | 0/4 | IDENTICAL | 9 | FAIL |
| 20 | 0x0826c8e8 | 204 | 0x8372ee8 | 178 | NY rs=json c=o2 | 4/97 | 3 | 4/6 | IDENTICAL | 210 | FAIL |
| 21 | 0x082030dc | 205 | 0x8372f9c | 250 | NY rs=json c=o2 | 103/103 | 0 | 10/10 | IDENTICAL | 0 | PASS |
| 22 | 0x082de898 | 206 | 0x8373098 | 426 | NY rs=json c=o2 | 28/28 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 23 | 0x082075e8 | 207 | 0x8373244 | 132 | NY rs=json c=o2 | 79/79 | 0 | 5/5 | DIVERGENT | 0 | FAIL |
| 24 | 0x08361ab4 | 208 | 0x83732c8 | 190 | NY rs=o3 c=o2 | 15/15 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 25 | 0x082a6a94 | 209 | 0x8373388 | 98 | NY rs=json c=o2 | 104/104 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 26 | 0x0828be3c | 210 | 0x83733ec | 102 | NY rs=json c=o2 | 103/103 | 0 | 6/6 | IDENTICAL | 0 | PASS |
| 27 | 0x0825319c | 211 | 0x8373454 | 102 | NY rs=json c=o2 | 103/103 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 28 | 0x0828dad4 | 212 | 0x83734bc | 144 | NY rs=json c=o2 | 89/89 | 0 | 10/10 | IDENTICAL | 0 | PASS |
| 29 | 0x0823ee18 | 213 | 0x837354c | 126 | NY rs=o3 c=o3 | 37/37 | 0 | 5/5 | IDENTICAL | 0 | PASS |
| 30 | 0x082454dc | 214 | 0x83735cc | 180 | NY rs=o3 c=o2 | 38/38 | 0 | 6/6 | IDENTICAL | 0 | PASS |
| 31 | 0x0825d288 | 215 | 0x8373680 | 96 | NY rs=json c=o2 | 3/103 | 100 | 6/6 | IDENTICAL | 229 | FAIL |
| 32 | 0x0829f4e8 | 216 | 0x83736e0 | 160 | NY rs=json c=o2 | 101/101 | 0 | 10/10 | IDENTICAL | 0 | PASS |
| 33 | 0x08257594 | 217 | 0x8373780 | 88 | NY rs=json c=o2 | 123/123 | 0 | 7/7 | IDENTICAL | 0 | PASS |
| 34 | 0x081f470c | 218 | 0x83737d8 | 94 | NY rs=json c=o2 | 104/104 | 0 | 5/5 | IDENTICAL | 0 | PASS |
| 35 | 0x08254a44 | 219 | 0x8373838 | 90 | NY rs=json c=o2 | 103/103 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 36 | 0x082c2154 | 220 | 0x8373894 | 264 | NY rs=o3 c=o2 | 98/98 | 0 | 17/17 | IDENTICAL | 0 | PASS |
| 37 | 0x08288a30 | 221 | 0x837399c | 412 | NY rs=json c=o2 | 87/87 | 0 | 16/16 | IDENTICAL | 0 | PASS |
| 38 | 0x0822ba44 | 222 | 0x8373b38 | 120 | NY rs=json c=o2 | 0/113 | 103 | 0/9 | IDENTICAL | 233 | FAIL |
| 39 | 0x082d4cc8 | 223 | 0x8373bb0 | 90 | NY rs=o3 c=o3 | 35/35 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 40 | 0x082a5498 | 224 | 0x8373c0c | 222 | NY rs=json c=o2 | 105/105 | 0 | 8/8 | IDENTICAL | 0 | PASS |
| 41 | 0x082603a0 | 225 | 0x8373cec | 110 | NY rs=o3 c=o2 | 0/103 | 103 | 0/3 | IDENTICAL | 233 | FAIL |
| 42 | 0x0820f2dc | 226 | 0x8373d5c | 142 | NY rs=o3 c=o2 | 83/83 | 0 | 5/5 | IDENTICAL | 0 | PASS |
| 43 | 0x0821480c | 227 | 0x8373dec | 80 | NY rs=json c=o2 | 131/131 | 0 | 8/8 | IDENTICAL | 0 | PASS |
| 44 | 0x0836173c | 228 | 0x8373e3c | 94 | NY rs=o3 c=o2 | 54/54 | 0 | 11/11 | IDENTICAL | 4 | FAIL |
| 45 | 0x082867b0 | 229 | 0x8373e9c | 150 | NY rs=json c=o2 | 86/88 | 1 | 5/7 | IDENTICAL | 43 | FAIL |
| 46 | 0x0828f28c | 230 | 0x8373f34 | 78 | NY rs=json c=o2 | 104/104 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 47 | 0x0828e3dc | 231 | 0x8373f84 | 96 | NY rs=json c=o2 | 79/79 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 48 | 0x08353534 | 232 | 0x8373fe4 | 188 | NY rs=json c=o2 | 63/72 | 0 | 8/8 | IDENTICAL | 0 | FAIL |
| 49 | 0x0827cbd8 | 233 | 0x83740a0 | 122 | NY rs=json c=o2 | 105/105 | 0 | 8/8 | IDENTICAL | 0 | PASS |
| 50 | 0x0820e3c4 | 234 | 0x837411c | 120 | NY rs=json c=o2 | 103/103 | 0 | 8/8 | IDENTICAL | 0 | PASS |
| 51 | 0x082155ec | 235 | 0x8374194 | 94 | NY rs=o3 c=o2 | 103/103 | 0 | 3/3 | IDENTICAL | 0 | PASS |
| 52 | 0x08204fc4 | 236 | 0x83741f4 | 262 | NY rs=json c=o2 | 5/122 | 1 | 2/5 | IDENTICAL | 131 | FAIL |
| 53 | 0x08255fd8 | 237 | 0x83742fc | 106 | NY rs=json c=o2 | 0/87 | 79 | 0/5 | IDENTICAL | 214 | FAIL |
| 54 | 0x081d11ec | 238 | 0x8374368 | 114 | NY rs=o3 c=o3 | 35/35 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 55 | 0x081e6378 | 239 | 0x83743dc | 162 | NY rs=json c=o2 | 103/103 | 0 | 8/8 | IDENTICAL | 0 | PASS |
| 56 | 0x082edba0 | 240 | 0x8374480 | 318 | NY rs=json c=o2 | 35/35 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 57 | 0x08226340 | 241 | 0x83745c0 | 72 | NY rs=json c=o2 | 103/103 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 58 | 0x08296b54 | 242 | 0x8374608 | 110 | NY rs=o3 c=o2 | 103/103 | 0 | 7/7 | IDENTICAL | 0 | PASS |
| 59 | 0x08202eb8 | 243 | 0x8374678 | 98 | NY rs=json c=o2 | 0/80 | 1 | 0/4 | IDENTICAL | 10 | FAIL |
| 60 | 0x0829f638 | 244 | 0x83746dc | 112 | NY rs=json c=o2 | 89/89 | 0 | 5/5 | IDENTICAL | 0 | PASS |

## FAIL accounts (in-place diagnostic, no fixes)

- **0x081d6a90** (rank 202, cave 0x8372d5c, cave_len 286, blob 276 B): gate comparable 0/35, failures 35 ("case all-zero: r0 differs"), blocks 0/1, exact_hold False; fn_diff IDENTICAL, 0 divergent, joint_ab 97. Class: C defect — diagnostic: `oa_gate_driver` at the stock entry reproduces the identical result (comparable 0, failures 35, blocks 0/1), so it is not a relocation effect; the C twin and the Rust port agree with each other everywhere (0 divergent) yet jointly fail stock, i.e. the defect is in the C twin and inherited identically by the port. Its ledger standing no longer reproduces at this HEAD.
- **0x081dc1c0** (rank 195, cave 0x8372aa0, cave_len 124, blob 114 B): gate comparable 1/103, failures 4 ("case arg0=0x4003971: r0 differs"), blocks 1/1, exact_hold False; fn_diff IDENTICAL, 0 divergent, joint_ab 230. Class: C defect — diagnostic: `oa_gate_driver` at the stock entry reproduces the identical result (comparable 1, failures 4, blocks 1/1), so it is not a relocation effect; the C twin and the Rust port agree with each other everywhere (0 divergent) yet jointly fail stock, i.e. the defect is in the C twin and inherited identically by the port. Its ledger standing no longer reproduces at this HEAD.
- **0x08202eb8** (rank 243, cave 0x8374678, cave_len 98, blob 88 B): gate comparable 0/80, failures 1 ("case arg0=0x830fe: r0 differs"), blocks 0/4, exact_hold False; fn_diff IDENTICAL, 0 divergent, joint_ab 10. Class: C defect — diagnostic: `oa_gate_driver` at the stock entry reproduces the identical result (comparable 0, failures 1, blocks 0/4), so it is not a relocation effect; the C twin and the Rust port agree with each other everywhere (0 divergent) yet jointly fail stock, i.e. the defect is in the C twin and inherited identically by the port. Its ledger standing no longer reproduces at this HEAD.
- **0x08204fc4** (rank 236, cave 0x83741f4, cave_len 262, blob 242 B): gate comparable 5/122, failures 1 ("case all-zero: r0 differs"), blocks 2/5, exact_hold False; fn_diff IDENTICAL, 0 divergent, joint_ab 131. Class: C defect — diagnostic: `oa_gate_driver` at the stock entry reproduces the identical result (comparable 5, failures 1, blocks 2/5), so it is not a relocation effect; the C twin and the Rust port agree with each other everywhere (0 divergent) yet jointly fail stock, i.e. the defect is in the C twin and inherited identically by the port. Its ledger standing no longer reproduces at this HEAD.
- **0x0822ba44** (rank 222, cave 0x8373b38, cave_len 120, blob 114 B): gate comparable 0/113, failures 103 ("case all-zero: r0 differs"), blocks 0/9, exact_hold False; fn_diff IDENTICAL, 0 divergent, joint_ab 233. Class: C defect — diagnostic: `oa_gate_driver` at the stock entry reproduces the identical result (comparable 0, failures 103, blocks 0/9), so it is not a relocation effect; the C twin and the Rust port agree with each other everywhere (0 divergent) yet jointly fail stock, i.e. the defect is in the C twin and inherited identically by the port. Its ledger standing no longer reproduces at this HEAD.
- **0x08255fd8** (rank 237, cave 0x83742fc, cave_len 106, blob 100 B): gate comparable 0/87, failures 79 ("case all-zero: r0 differs"), blocks 0/5, exact_hold False; fn_diff IDENTICAL, 0 divergent, joint_ab 214. Class: C defect — diagnostic: `oa_gate_driver` at the stock entry reproduces the identical result (comparable 0, failures 79, blocks 0/5), so it is not a relocation effect; the C twin and the Rust port agree with each other everywhere (0 divergent) yet jointly fail stock, i.e. the defect is in the C twin and inherited identically by the port. Its ledger standing no longer reproduces at this HEAD.
- **0x0825d288** (rank 215, cave 0x8373680, cave_len 96, blob 94 B): gate comparable 3/103, failures 100 ("case all-zero: memory writes differ (['win_00000000'])"), blocks 6/6, exact_hold False; fn_diff IDENTICAL, 0 divergent, joint_ab 229. Class: C defect — diagnostic: `oa_gate_driver` at the stock entry reproduces the identical result (comparable 3, failures 100, blocks 6/6), so it is not a relocation effect; the C twin and the Rust port agree with each other everywhere (0 divergent) yet jointly fail stock, i.e. the defect is in the C twin and inherited identically by the port. Its ledger standing no longer reproduces at this HEAD.
- **0x082603a0** (rank 225, cave 0x8373cec, cave_len 110, blob 108 B): gate comparable 0/103, failures 103 ("case all-zero: r0 differs"), blocks 0/3, exact_hold False; fn_diff IDENTICAL, 0 divergent, joint_ab 233. Class: C defect — diagnostic: `oa_gate_driver` at the stock entry reproduces the identical result (comparable 0, failures 103, blocks 0/3), so it is not a relocation effect; the C twin and the Rust port agree with each other everywhere (0 divergent) yet jointly fail stock, i.e. the defect is in the C twin and inherited identically by the port. Its ledger standing no longer reproduces at this HEAD.
- **0x0826c8e8** (rank 204, cave 0x8372ee8, cave_len 178, blob 168 B): gate comparable 4/97, failures 3 ("case arg1=0x5d5054: r0 differs"), blocks 4/6, exact_hold False; fn_diff IDENTICAL, 0 divergent, joint_ab 210. Class: C defect — diagnostic: `oa_gate_driver` at the stock entry reproduces the identical result (comparable 4, failures 3, blocks 4/6), so it is not a relocation effect; the C twin and the Rust port agree with each other everywhere (0 divergent) yet jointly fail stock, i.e. the defect is in the C twin and inherited identically by the port. Its ledger standing no longer reproduces at this HEAD.
- **0x082867b0** (rank 229, cave 0x8373e9c, cave_len 150, blob 144 B): gate comparable 86/88, failures 1 ("joint steering joint@082867b6:ptr(arg0)+0=0x0: r0 differs"), blocks 5/7, exact_hold False; fn_diff IDENTICAL, 0 divergent, joint_ab 43. Class: C defect — diagnostic: `oa_gate_driver` at the stock entry reproduces the identical result (comparable 86, failures 1, blocks 5/7), so it is not a relocation effect; the C twin and the Rust port agree with each other everywhere (0 divergent) yet jointly fail stock, i.e. the defect is in the C twin and inherited identically by the port. Its ledger standing no longer reproduces at this HEAD.
- **0x082954dc** (rank 203, cave 0x8372e7c, cave_len 106, blob 106 B): gate comparable 0/104, failures 3 ("case arg0=0x8294b19: r0 differs"), blocks 0/4, exact_hold False; fn_diff IDENTICAL, 0 divergent, joint_ab 9. Class: C defect — diagnostic: `oa_gate_driver` at the stock entry reproduces the identical result (comparable 0, failures 3, blocks 0/4), so it is not a relocation effect; the C twin and the Rust port agree with each other everywhere (0 divergent) yet jointly fail stock, i.e. the defect is in the C twin and inherited identically by the port. Its ledger standing no longer reproduces at this HEAD.
- **0x082d09dc** (rank 189, cave 0x8372638, cave_len 170, blob 166 B): gate comparable 0/103, failures 103 ("case all-zero: r0 differs"), blocks 0/7, exact_hold False; fn_diff IDENTICAL, 0 divergent, joint_ab 233. Class: C defect — diagnostic: `oa_gate_driver` at the stock entry reproduces the identical result (comparable 0, failures 103, blocks 0/7), so it is not a relocation effect; the C twin and the Rust port agree with each other everywhere (0 divergent) yet jointly fail stock, i.e. the defect is in the C twin and inherited identically by the port. Its ledger standing no longer reproduces at this HEAD.
- **0x082075e8** (rank 207, cave 0x8373244, cave_len 132, blob 116 B): gate exact_hold True (79/79, failures 0, blocks 5/5 — the Rust leg passes in full at the cave); fn_diff DIVERGENT, joint_ab 0, all 208 divergent cases c_status fail/nonreturn / r_status pass (a 79/79, b 129/130; C-side "r0 differs" and Unhandled CPU exception / Invalid instruction faults). Class: C defect — the port is clean; the C twin alone diverges from stock. Diagnostic: fn_diff repeated with cave = stock entry gives the identical DIVERGENT result (a 79 divergent, b 129 divergent), so the C-twin defect is standing, not a relocation effect.
- **0x0836173c** (rank 228, cave 0x8373e3c, cave_len 94, blob 230 B): gate exact_hold True (54/54, failures 0, blocks 11/11); fn_diff IDENTICAL, 0 divergent, joint_ab 4. Class: C defect — gate legs pass in full at the cave; the C twin and the Rust port agree with each other on every case yet jointly fail 4 fn_diff cases against stock, i.e. the defect is in the C twin and inherited identically by the port (same shape as P1-J3's 0x0827eeb0).
- **0x081d4440** (rank 188, cave 0x8372564, cave_len 212, blob 202 B): gate comparable 121/122, failures 0, blocks 12/13, exact_hold False (fail_detail: one joint steering case, candidate did not return at cap 300000); fn_diff IDENTICAL, 0 divergent, joint_ab 1. Class: testability — formed coverage drops by one comparable and one block at the cave with zero failures and no divergence anywhere (same shape as P1-J3's 0x0825c210).
- **0x08353534** (rank 232, cave 0x8373fe4, cave_len 188, blob 170 B): gate comparable 63/72, failures 0, blocks 8/8, exact_hold False; fn_diff IDENTICAL, 0 divergent, joint_ab 0. Class: testability — formed comparable collapses at the cave (63 of the baseline 72) with no failures and no divergence anywhere.

## Standing-regression note

Twelve records (the gate-failing C defects above) fail identically at their stock entries through the standing validation route: their ledger baselines (the exact-hold references for this shard) no longer reproduce at this HEAD, for both twins jointly. This is reported here as measured; root-causing it is a separate task, and no source was changed in this shard.

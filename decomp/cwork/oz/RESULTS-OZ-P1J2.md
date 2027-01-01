# OZ Phase 1-J2 — Block 4 shard 2: extended-segment gating, ranks 61–120 by gain

Population: Block 4 of `oz-worklist-measured.csv` (400 records), ranks 61–120 by `rs_before_insns` (shard 1 = ranks 1–60, `p1j/ext-assignment-shard1.json`, excluded). Skip-and-replace: **1 skip** — 0x0822f010 (rank 89) carries a newer fixed disposition: it is one of the 60 records fixed under Task OC and restated by Task OF (ledger proof describes the fixed source on branch oc-p1b, not merged; the on-branch `src/rust/fn_0822f010.rs` is the pre-fix NX-convicted port with no asm-barrier fix, and the measured worklist flags it `oc_status=oc-source-changed`). Gating it here would gate a source that does not match its ledger standing, so it was replaced by rank 121, 0x081ce8a0 (rs_before_insns 148061, fit 80 B). No other rank 61–120 record appears in any RESULTS-OZ-P1*/P2* fixed/pulled disposition.

## Cave assignment

Sequential allocation continues from shard 1's end **0x0836AAA8**, 4-byte aligned, in gain order, cave_len = `fit_size_used_B` from the measured CSV, recipe build per snapshot-6 (59: NY rs=o3 c=o2; 0x0833a06c: NY rs=o3 c=o3). Assignment file: `p1j2/ext-assignment-shard2.json` (same shape as shard 1: {entry, cave, cave_len, size, build}). **Shard 2 cave_len sum: 15,064 B; allocation span incl. alignment padding 15,120 B, ending 0x0836E5B8. Cumulative (shard 1 + shard 2): cave_len sum 29,876 B, allocation span 30,004 B from 0x08367084 to 0x0836E5B8**, well inside the extended region ending 0x08408000.

Note on sizes: the gate's `cand_blob_bytes` exceeds cave_len in 58 of 60 records (including 54 of 56 PASS) — same systematic measure difference as P1-J (blob includes more than the placed text size `fit_size_used_B` records); recorded, not used as a geometry verdict for any record.

## Gating

Method: P1-A/P1-J per record at its extended cave — `oa_gate_driver.py` (exact-hold vs ledger baseline) + `oa_fn_diff.py --corpora a,b,c` (no harvest), production Blood daemon, no pin. Runner: `p1j2/run_gates.py` (P1-J runner reused with only OUT/assignment paths changed; baseline-parser fallback patterns from P1-J included). The runner was killed twice mid-run by service/runtime restarts (at records 21 and 39) and resumed from the on-disk accounts each time, as in P1-J; all 60 accounts are from complete gate + fn_diff runs.

Acceptance: exact-hold AND fn_diff IDENTICAL AND joint_fail(a+b)==0.

**Result: 56 PASS / 4 FAIL** — FAIL by class: C defect 2, testability 2, port defect 0, geometry 0.

## Verdict table

| # | entry | cave | cave_len | build | gate comp/base | gate fail | blocks | fn_diff | joint_ab | verdict |
|---|---|---|---|---|---|---|---|---|---|---|
| 1 | 0x0828b230 | 0x836aaa8 | 140 | NY rs=o3 c=o2 | 79/79 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 2 | 0x08251160 | 0x836ab34 | 120 | NY rs=o3 c=o2 | 79/79 | 0 | 3/3 | IDENTICAL | 0 | PASS |
| 3 | 0x082207cc | 0x836abac | 114 | NY rs=o3 c=o2 | 79/79 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 4 | 0x081cef2c | 0x836ac20 | 376 | NY rs=o3 c=o2 | 92/92 | 0 | 6/6 | IDENTICAL | 0 | PASS |
| 5 | 0x081cea98 | 0x836ad98 | 94 | NY rs=o3 c=o2 | 91/91 | 0 | 5/5 | IDENTICAL | 0 | PASS |
| 6 | 0x0822d1fc | 0x836adf8 | 858 | NY rs=o3 c=o2 | 87/87 | 0 | 13/13 | IDENTICAL | 0 | PASS |
| 7 | 0x08264e64 | 0x836b154 | 158 | NY rs=o3 c=o2 | 88/88 | 0 | 5/5 | IDENTICAL | 0 | PASS |
| 8 | 0x0828f67c | 0x836b1f4 | 180 | NY rs=o3 c=o2 | 88/88 | 0 | 8/8 | IDENTICAL | 0 | PASS |
| 9 | 0x08257b20 | 0x836b2a8 | 280 | NY rs=o3 c=o2 | 83/83 | 0 | 8/8 | IDENTICAL | 0 | PASS |
| 10 | 0x08246fb4 | 0x836b3c0 | 100 | NY rs=o3 c=o2 | 67/67 | 0 | 6/6 | IDENTICAL | 0 | PASS |
| 11 | 0x08294a64 | 0x836b424 | 272 | NY rs=o3 c=o2 | 82/82 | 0 | 8/8 | IDENTICAL | 0 | PASS |
| 12 | 0x0827ab5c | 0x836b534 | 144 | NY rs=o3 c=o2 | 82/82 | 0 | 5/5 | IDENTICAL | 0 | PASS |
| 13 | 0x0826eba0 | 0x836b5c4 | 212 | NY rs=o3 c=o2 | 80/80 | 0 | 7/7 | IDENTICAL | 0 | PASS |
| 14 | 0x081cea18 | 0x836b698 | 136 | NY rs=o3 c=o2 | 80/80 | 0 | 7/7 | IDENTICAL | 0 | PASS |
| 15 | 0x081ce970 | 0x836b720 | 138 | NY rs=o3 c=o2 | 80/80 | 0 | 7/7 | IDENTICAL | 0 | PASS |
| 16 | 0x081ce9c4 | 0x836b7ac | 138 | NY rs=o3 c=o2 | 80/80 | 0 | 7/7 | IDENTICAL | 0 | PASS |
| 17 | 0x0828f704 | 0x836b838 | 126 | NY rs=o3 c=o2 | 80/80 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 18 | 0x081d6d98 | 0x836b8b8 | 256 | NY rs=o3 c=o2 | 79/79 | 0 | 3/3 | IDENTICAL | 0 | PASS |
| 19 | 0x081ccd94 | 0x836b9b8 | 92 | NY rs=o3 c=o2 | 80/80 | 0 | 5/5 | IDENTICAL | 0 | PASS |
| 20 | 0x081ccd18 | 0x836ba14 | 74 | NY rs=o3 c=o2 | 80/80 | 0 | 5/5 | IDENTICAL | 0 | PASS |
| 21 | 0x081ccdbc | 0x836ba60 | 70 | NY rs=o3 c=o2 | 80/80 | 0 | 5/5 | IDENTICAL | 0 | PASS |
| 22 | 0x082840a4 | 0x836baa8 | 124 | NY rs=o3 c=o2 | 79/79 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 23 | 0x08294bc0 | 0x836bb24 | 114 | NY rs=o3 c=o2 | 79/79 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 24 | 0x08297efc | 0x836bb98 | 116 | NY rs=o3 c=o2 | 79/79 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 25 | 0x08218d80 | 0x836bc0c | 138 | NY rs=o3 c=o2 | 79/79 | 0 | 13/13 | IDENTICAL | 0 | PASS |
| 26 | 0x082cac18 | 0x836bc98 | 292 | NY rs=o3 c=o2 | 79/79 | 0 | 13/13 | IDENTICAL | 0 | PASS |
| 27 | 0x081cebb4 | 0x836bdbc | 104 | NY rs=o3 c=o2 | 79/79 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 28 | 0x081d5cf0 | 0x836be24 | 184 | NY rs=o3 c=o2 | 56/56 | 0 | 5/5 | IDENTICAL | 0 | PASS |
| 29 | 0x083536a4 | 0x836bedc | 378 | NY rs=o3 c=o2 | 63/63 | 0 | 5/5 | IDENTICAL | 0 | PASS |
| 30 | 0x081e7abc | 0x836c058 | 198 | NY rs=o3 c=o2 | 63/63 | 0 | 10/10 | IDENTICAL | 0 | PASS |
| 31 | 0x081ca76c | 0x836c120 | 2372 | NY rs=o3 c=o2 | 46/46 | 0 | 13/13 | IDENTICAL | 0 | PASS |
| 32 | 0x081f0b4c | 0x836ca64 | 298 | NY rs=o3 c=o2 | 48/48 | 0 | 14/14 | IDENTICAL | 0 | PASS |
| 33 | 0x08270758 | 0x836cb90 | 322 | NY rs=o3 c=o2 | 58/59 | 1 | 4/6 | IDENTICAL | 1 | FAIL |
| 34 | 0x0827acc0 | 0x836ccd4 | 246 | NY rs=o3 c=o2 | 58/58 | 0 | 8/8 | IDENTICAL | 0 | PASS |
| 35 | 0x081cbee4 | 0x836cdcc | 178 | NY rs=o3 c=o2 | 56/56 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 36 | 0x082fd580 | 0x836ce80 | 128 | NY rs=o3 c=o2 | 45/45 | 0 | 5/5 | IDENTICAL | 0 | PASS |
| 37 | 0x081ca518 | 0x836cf00 | 1750 | NY rs=o3 c=o2 | 46/46 | 0 | 15/15 | IDENTICAL | 0 | PASS |
| 38 | 0x081e5378 | 0x836d5d8 | 158 | NY rs=o3 c=o2 | 48/48 | 0 | 7/7 | IDENTICAL | 0 | PASS |
| 39 | 0x081d5808 | 0x836d678 | 122 | NY rs=o3 c=o2 | 47/47 | 0 | 5/5 | IDENTICAL | 0 | PASS |
| 40 | 0x0823c6e2 | 0x836d6f4 | 142 | NY rs=o3 c=o2 | 37/37 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 41 | 0x0821ab20 | 0x836d784 | 126 | NY rs=o3 c=o2 | 37/37 | 0 | 11/11 | IDENTICAL | 0 | PASS |
| 42 | 0x08218f68 | 0x836d804 | 152 | NY rs=o3 c=o2 | 36/36 | 0 | 8/8 | IDENTICAL | 0 | PASS |
| 43 | 0x082fcbe4 | 0x836d89c | 138 | NY rs=o3 c=o2 | 35/35 | 0 | 1/1 | IDENTICAL | 14 | FAIL |
| 44 | 0x08240b68 | 0x836d928 | 84 | NY rs=o3 c=o2 | 35/35 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 45 | 0x081f3aa4 | 0x836d97c | 388 | NY rs=o3 c=o2 | 35/35 | 0 | 13/13 | IDENTICAL | 0 | PASS |
| 46 | 0x0834ab7c | 0x836db00 | 132 | NY rs=o3 c=o2 | 35/35 | 0 | 3/3 | IDENTICAL | 0 | PASS |
| 47 | 0x082433ca | 0x836db84 | 180 | NY rs=o3 c=o2 | 35/35 | 0 | 7/7 | IDENTICAL | 0 | PASS |
| 48 | 0x08236162 | 0x836dc38 | 128 | NY rs=o3 c=o2 | 34/35 | 1 | 3/4 | IDENTICAL | 2 | FAIL |
| 49 | 0x081f67d4 | 0x836dcb8 | 134 | NY rs=o3 c=o2 | 41/41 | 0 | 6/6 | IDENTICAL | 0 | PASS |
| 50 | 0x0823ff24 | 0x836dd40 | 140 | NY rs=o3 c=o2 | 31/31 | 0 | 6/6 | IDENTICAL | 0 | PASS |
| 51 | 0x0829afd0 | 0x836ddcc | 618 | NY rs=o3 c=o2 | 38/38 | 0 | 3/3 | IDENTICAL | 0 | PASS |
| 52 | 0x0835833c | 0x836e038 | 282 | NY rs=o3 c=o2 | 38/38 | 0 | 10/10 | IDENTICAL | 1 | FAIL |
| 53 | 0x081cc65c | 0x836e154 | 214 | NY rs=o3 c=o2 | 38/38 | 0 | 7/7 | IDENTICAL | 0 | PASS |
| 54 | 0x0823920c | 0x836e22c | 152 | NY rs=o3 c=o2 | 29/29 | 0 | 8/8 | IDENTICAL | 0 | PASS |
| 55 | 0x08245044 | 0x836e2c4 | 96 | NY rs=o3 c=o2 | 29/29 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 56 | 0x0823ba54 | 0x836e324 | 152 | NY rs=o3 c=o2 | 36/36 | 0 | 3/3 | IDENTICAL | 0 | PASS |
| 57 | 0x0833a06c | 0x836e3bc | 248 | NY rs=o3 c=o3 | 35/35 | 0 | 15/15 | IDENTICAL | 0 | PASS |
| 58 | 0x0834ae68 | 0x836e4b4 | 98 | NY rs=o3 c=o2 | 36/36 | 0 | 3/3 | IDENTICAL | 0 | PASS |
| 59 | 0x081ce838 | 0x836e518 | 80 | NY rs=o3 c=o2 | 36/36 | 0 | 7/7 | IDENTICAL | 0 | PASS |
| 60 | 0x081ce8a0 | 0x836e568 | 80 | NY rs=o3 c=o2 | 36/36 | 0 | 7/7 | IDENTICAL | 0 | PASS |

## FAIL accounts (in-place diagnostic, no fixes)

- **0x08270758** (rank 94, cave 0x836cb90, cave_len 322, blob 694 B): gate comparable 58/59, failures 1, blocks 4/6 (baseline 6/6), exact_hold False; fn_diff IDENTICAL, joint_ab 1. Class: testability — the single gate failure is a formed joint-steering case ("joint steering joint@0827078c:fld1:0=0x4,ptr(arg0)+0=0x30000100: r0 differs"); formed blocks drop 4/6 at the cave and fn_diff's one joint fail is the same class of case; C twin and Rust agree everywhere (0 divergent).
- **0x08236162** (rank 109, cave 0x836dc38, cave_len 128, blob 398 B): gate comparable 34/35, failures 1 ("case arg0=0x0: r0 differs"), blocks 3/4 (baseline 4/4), exact_hold False; fn_diff IDENTICAL, joint_ab 2 (a 1, b 1). Class: testability — formed comparable/blocks drop at the cave; the failing case fails jointly for both legs (fn_diff joint, 0 divergent), so it is not a port divergence.
- **0x082fcbe4** (rank 104, cave 0x836d89c, cave_len 138, blob 396 B): gate comparable 35/35, failures 0, blocks 1/1, exact_hold True; fn_diff IDENTICAL, 0 divergent, joint_ab 14 (all corpus b). Class: C defect — gate legs pass in full at the cave; on fn_diff corpus b the C twin and the Rust port agree with each other on every case yet jointly fail 14 cases against stock, i.e. the defect is in the C twin and inherited identically by the port (the record already stands validated-with-residue in the worklist).
- **0x0835833c** (rank 113, cave 0x836e038, cave_len 282, blob 568 B): gate comparable 38/38, failures 0, blocks 10/10, exact_hold True; fn_diff IDENTICAL, 0 divergent, joint_ab 1 (corpus b). Class: C defect — same shape as 0x082fcbe4 at one case: both legs pass the gate corpus and agree everywhere, one corpus-b case fails jointly against stock.

Per-record accounts, gate logs and fn_diff reports: `p1j2/account-*.json`, `p1j2/gate-*.log`, `p1j2/fndiff-*.json`.

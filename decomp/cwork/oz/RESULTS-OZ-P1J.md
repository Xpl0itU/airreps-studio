# OZ Phase 1-J — Block 4 shard 1: extended-segment cave assignment + relocated gating (top-60 by gain)

Population: Block 4 of `oz-worklist-measured.csv` (400 records), top 60 by `rs_before_insns`. Exclusion check against RESULTS-OZ-P2A / RESULTS-OZ-P1G dispositions (fixed/pulled): no top-60 candidate appears in either disposition set, so no skips and no replacements were taken (0x081ce4d0 is not Block 4 and not in this shard).

## Cave assignment

Extended segment (OA Tier-2 / JV4): erased-flash region 0x08366D04..0x08408000 (NVDM). JV4-used ranges derived from JV4 branch artefacts (`decomp/tools/jv4/oa-rescue-jv4.json`, `oa-rescue-jv4-ext.json`, `decomp/cwork/jv4/extended/ext_build.py`): eight tail caves 0x08366D04..0x08367000 (last ends exactly at the standing segment end) and Artefact B's Tier-2 record 0x082a13e4 at 0x08367000, cave_len 132 (ends 0x08367084). Sequential allocation therefore starts at **0x08367084**, 4-byte aligned, in gain order, cave_len = `fit_size_used_B` from the measured CSV, recipe build per snapshot-6 (all 60: NY rs=o3, c=o2 except 0x0827d4c0 / 0x08263814 / 0x082969e8 at c=o3). Assignment file: `p1j/ext-assignment-shard1.json` (manifest shape of build_segment.py --oa-rescue items {entry, cave, cave_len} plus {size, build}). **Total extended bytes consumed: 14,884 B** (allocation ends 0x0836AAA8, well inside the region ending 0x08408000).

Note on sizes: the gate's `cand_blob_bytes` exceeds cave_len in 58 of 60 records (including 52 of 54 PASS) — the blob measure includes more than the placed text size that `fit_size_used_B` records, so blob>cave_len is systematic and is not used as a geometry verdict for any record.

## Gating

Method: P1-A per record at its extended cave — `oa_gate_driver.py` (exact-hold vs ledger baseline) + `oa_fn_diff.py --corpora a,b,c` (no harvest), production Blood daemon, no pin. Runner: `p1j/run_gates.py` (adapted from p1g; baseline parser extended with two fallback patterns found in ledger proof strings — `baseline C-semantic N/F B/B` and the JD `comparable N == N, failures F, blocks B/B` form — after the primary pattern missed 11 records and halted the first run at record 23; the run then completed, and a second halt at record 51 was a service restart killing the runner mid-fn_diff, resumed from the on-disk accounts).

Tooling finding (negative): the gate driver does **not** refuse out-of-segment CAND_ADDR — all 60 records gated at caves past the standing segment end (0x08367000) with no refusal.

Acceptance: exact-hold AND fn_diff IDENTICAL AND joint_fail(a+b)==0.

**Result: 54 PASS / 6 FAIL** — FAIL by class: C defect 3, port defect 1, testability 2, geometry 0.

## Verdict table

| # | entry | cave | cave_len | build | gate comp/base | gate fail | blocks | fn_diff | joint_ab | verdict |
|---|---|---|---|---|---|---|---|---|---|---|
| 1 | 0x081cd8ec | 0x8367084 | 2784 | NY rs=o3 c=o2 | 103/103 | 0 | 2/2 | DIVERGENT | 0 | FAIL |
| 2 | 0x081d26bc | 0x8367b64 | 634 | NY rs=o3 c=o2 | 134/134 | 0 | 12/12 | IDENTICAL | 0 | PASS |
| 3 | 0x082128a4 | 0x8367de0 | 230 | NY rs=o3 c=o2 | 108/108 | 0 | 9/9 | IDENTICAL | 0 | PASS |
| 4 | 0x0823e438 | 0x8367ec8 | 210 | NY rs=o3 c=o2 | 106/106 | 0 | 10/10 | IDENTICAL | 0 | PASS |
| 5 | 0x0820c6c8 | 0x8367f9c | 176 | NY rs=o3 c=o2 | 106/106 | 0 | 8/8 | IDENTICAL | 0 | PASS |
| 6 | 0x081ccab8 | 0x836804c | 234 | NY rs=o3 c=o2 | 132/132 | 0 | 10/10 | IDENTICAL | 0 | PASS |
| 7 | 0x081e5678 | 0x8368138 | 416 | NY rs=o3 c=o2 | 103/103 | 0 | 6/6 | IDENTICAL | 0 | PASS |
| 8 | 0x08240c60 | 0x83682d8 | 168 | NY rs=o3 c=o2 | 104/104 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 9 | 0x0825f67c | 0x8368380 | 192 | NY rs=o3 c=o2 | 103/103 | 0 | 3/3 | IDENTICAL | 0 | PASS |
| 10 | 0x08236a6c | 0x8368440 | 184 | NY rs=o3 c=o2 | 103/103 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 11 | 0x082369f8 | 0x83684f8 | 176 | NY rs=o3 c=o2 | 103/103 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 12 | 0x08346874 | 0x83685a8 | 214 | NY rs=o3 c=o2 | 103/103 | 0 | 7/7 | IDENTICAL | 0 | PASS |
| 13 | 0x0823cb08 | 0x8368680 | 182 | NY rs=o3 c=o2 | 103/103 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 14 | 0x08265d38 | 0x8368738 | 190 | NY rs=o3 c=o2 | 103/103 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 15 | 0x0825a4d0 | 0x83687f8 | 90 | NY rs=o3 c=o2 | 103/103 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 16 | 0x0827d4c0 | 0x8368854 | 594 | NY rs=o3 c=o3 | 94/94 | 0 | 17/17 | IDENTICAL | 0 | PASS |
| 17 | 0x081ce384 | 0x8368aa8 | 142 | NY rs=o3 c=o2 | 103/103 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 18 | 0x081f8d70 | 0x8368b38 | 130 | NY rs=o3 c=o2 | 87/94 | 1 | 9/16 | IDENTICAL | 1 | FAIL |
| 19 | 0x0823ed18 | 0x8368bbc | 290 | NY rs=o3 c=o2 | 114/114 | 0 | 10/10 | IDENTICAL | 0 | PASS |
| 20 | 0x08274d3c | 0x8368ce0 | 250 | NY rs=o3 c=o2 | 113/113 | 0 | 10/10 | IDENTICAL | 0 | PASS |
| 21 | 0x08228ea0 | 0x8368ddc | 156 | NY rs=o3 c=o2 | 113/113 | 0 | 5/5 | IDENTICAL | 0 | PASS |
| 22 | 0x081cd444 | 0x8368e78 | 106 | NY rs=o3 c=o2 | 113/113 | 0 | 3/3 | IDENTICAL | 0 | PASS |
| 23 | 0x08266a08 | 0x8368ee4 | 124 | NY rs=o3 c=o2 | 113/113 | 0 | 6/6 | IDENTICAL | 0 | PASS |
| 24 | 0x08265674 | 0x8368f60 | 98 | NY rs=o3 c=o2 | 113/113 | 0 | 3/3 | IDENTICAL | 0 | PASS |
| 25 | 0x0828b604 | 0x8368fc4 | 242 | NY rs=o3 c=o2 | 88/88 | 0 | 11/11 | IDENTICAL | 0 | PASS |
| 26 | 0x081fea6c | 0x83690b8 | 342 | NY rs=o3 c=o2 | 108/108 | 0 | 14/14 | IDENTICAL | 0 | PASS |
| 27 | 0x08255668 | 0x8369210 | 238 | NY rs=o3 c=o2 | 104/104 | 0 | 7/7 | IDENTICAL | 0 | PASS |
| 28 | 0x08263814 | 0x8369300 | 264 | NY rs=o3 c=o3 | 103/103 | 0 | 7/7 | IDENTICAL | 0 | PASS |
| 29 | 0x081ed7f0 | 0x8369408 | 172 | NY rs=o3 c=o2 | 104/104 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 30 | 0x081e4fc8 | 0x83694b4 | 276 | NY rs=o3 c=o2 | 103/103 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 31 | 0x081ce640 | 0x83695c8 | 110 | NY rs=o3 c=o2 | 104/104 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 32 | 0x081cd7f0 | 0x8369638 | 214 | NY rs=o3 c=o2 | 5/103 | 0 | 1/1 | IDENTICAL | 0 | FAIL |
| 33 | 0x081ce5f4 | 0x8369710 | 116 | NY rs=o3 c=o2 | 104/104 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 34 | 0x081cbe10 | 0x8369784 | 270 | NY rs=o3 c=o2 | 103/103 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 35 | 0x082969e8 | 0x8369894 | 170 | NY rs=o3 c=o3 | 103/103 | 0 | 5/5 | IDENTICAL | 0 | PASS |
| 36 | 0x081ff6d4 | 0x8369940 | 158 | NY rs=o3 c=o2 | 104/104 | 0 | 10/10 | IDENTICAL | 0 | PASS |
| 37 | 0x081cce6c | 0x83699e0 | 144 | NY rs=o3 c=o2 | 104/104 | 0 | 9/9 | IDENTICAL | 0 | PASS |
| 38 | 0x082777dc | 0x8369a70 | 146 | NY rs=o3 c=o2 | 103/103 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 39 | 0x081cc06c | 0x8369b04 | 122 | NY rs=o3 c=o2 | 103/103 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 40 | 0x08271cdc | 0x8369b80 | 138 | NY rs=o3 c=o2 | 103/103 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 41 | 0x08275d20 | 0x8369c0c | 172 | NY rs=o3 c=o2 | 103/103 | 0 | 9/9 | IDENTICAL | 0 | PASS |
| 42 | 0x0833bed8 | 0x8369cb8 | 136 | NY rs=o3 c=o2 | 103/103 | 0 | 5/5 | IDENTICAL | 0 | PASS |
| 43 | 0x0825e0ec | 0x8369d40 | 428 | NY rs=o3 c=o2 | 103/103 | 0 | 6/6 | IDENTICAL | 0 | PASS |
| 44 | 0x0825a0fc | 0x8369eec | 138 | NY rs=o3 c=o2 | 103/103 | 0 | 4/4 | DIVERGENT | 0 | FAIL |
| 45 | 0x08258c10 | 0x8369f78 | 114 | NY rs=o3 c=o2 | 103/103 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 46 | 0x08201074 | 0x8369fec | 192 | NY rs=o3 c=o2 | 103/103 | 0 | 6/6 | IDENTICAL | 0 | PASS |
| 47 | 0x082156e4 | 0x836a0ac | 274 | NY rs=o3 c=o2 | 82/82 | 0 | 6/6 | IDENTICAL | 0 | PASS |
| 48 | 0x08277cc4 | 0x836a1c0 | 100 | NY rs=o3 c=o2 | 103/103 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 49 | 0x081fdbc8 | 0x836a224 | 274 | NY rs=o3 c=o2 | 103/103 | 0 | 7/7 | IDENTICAL | 0 | PASS |
| 50 | 0x081ceb68 | 0x836a338 | 148 | NY rs=o3 c=o2 | 103/103 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 51 | 0x082110e0 | 0x836a3cc | 468 | NY rs=o3 c=o2 | 103/103 | 0 | 5/5 | IDENTICAL | 0 | PASS |
| 52 | 0x081fd3f4 | 0x836a5a0 | 82 | NY rs=o3 c=o2 | 103/103 | 0 | 1/1 | DIVERGENT | 0 | FAIL |
| 53 | 0x081cbec0 | 0x836a5f4 | 72 | NY rs=o3 c=o2 | 103/103 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 54 | 0x081ccd40 | 0x836a63c | 86 | NY rs=o3 c=o2 | 103/103 | 0 | 5/5 | IDENTICAL | 0 | PASS |
| 55 | 0x081ccd6c | 0x836a694 | 82 | NY rs=o3 c=o2 | 103/103 | 0 | 5/5 | IDENTICAL | 0 | PASS |
| 56 | 0x0827abbc | 0x836a6e8 | 118 | NY rs=o3 c=o2 | 82/82 | 0 | 3/3 | IDENTICAL | 0 | PASS |
| 57 | 0x081dd528 | 0x836a760 | 368 | NY rs=o3 c=o2 | 79/80 | 1 | 9/9 | DIVERGENT | 0 | FAIL |
| 58 | 0x08210f54 | 0x836a8d0 | 170 | NY rs=o3 c=o2 | 80/80 | 0 | 6/6 | IDENTICAL | 0 | PASS |
| 59 | 0x08248f90 | 0x836a97c | 124 | NY rs=o3 c=o2 | 80/80 | 0 | 3/3 | IDENTICAL | 0 | PASS |
| 60 | 0x08251c2c | 0x836a9f8 | 174 | NY rs=o3 c=o2 | 79/79 | 0 | 4/4 | IDENTICAL | 0 | PASS |

## FAIL accounts (in-place diagnostic, no fixes)

- **0x081cd7f0** (cave 0x8369638, cave_len 214, blob 480 B): gate comparable 5/103, failures 0, blocks 1/1, exact_hold False; fn_diff IDENTICAL, joint_ab 0. Class: testability — formed comparable collapse at cave (gate 5/103, fn_diff 9 total); IDENTICAL + joint 0 where testable.
- **0x081cd8ec** (cave 0x8367084, cave_len 2784, blob 3040 B): gate comparable 103/103, failures 0, blocks 2/2, exact_hold True; fn_diff DIVERGENT, joint_ab 0. Class: C defect — exact-hold PASS; fn_diff C twin faults (102 nonreturn: invalid insn / CPU exception) + 4 fail while Rust passes.
- **0x081fd3f4** (cave 0x836a5a0, cave_len 82, blob 340 B): gate comparable 103/103, failures 0, blocks 1/1, exact_hold True; fn_diff DIVERGENT, joint_ab 0. Class: C defect — exact-hold PASS; fn_diff C twin fails all 107 cases, Rust passes all.
- **0x0825a0fc** (cave 0x8369eec, cave_len 138, blob 398 B): gate comparable 103/103, failures 0, blocks 4/4, exact_hold True; fn_diff DIVERGENT, joint_ab 0. Class: C defect — exact-hold PASS; fn_diff C twin 96 nonreturn + 11 fail, Rust passes all.
- **0x081dd528** (cave 0x836a760, cave_len 368, blob 634 B): gate comparable 79/80, failures 1, blocks 9/9, exact_hold False; fn_diff DIVERGENT, joint_ab 0. Class: port defect — gate failure "case all-zero: r0 differs" (79/80, failures 1); fn_diff C passes / Rust fails x5.
- **0x081f8d70** (cave 0x8368b38, cave_len 130, blob 2304 B): gate comparable 87/94, failures 1, blocks 9/16, exact_hold False; fn_diff IDENTICAL, joint_ab 1. Class: testability — formed blocks 9/16 (base 16/16), comparable 87/94; fn_diff IDENTICAL but 1 joint-fail (joint@081f8dc6 fld0 r0 differs, same case as gate failure).

Per-record accounts, gate logs and fn_diff reports: `p1j/account-*.json`, `p1j/gate-*.log`, `p1j/fndiff-*.json`.

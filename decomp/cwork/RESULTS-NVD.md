# RESULTS-NVD — Task NV-D Rust porting batch D (records 91-120 of the NV Phase 1 population)

Date: 2026-12-29. Branch: nv-d. Base: fdfe7e4f1dcab943ddd8e840d60b42636ddf04c6.

Daemon: ae2run-nvd-v2, md5 51ad2e046334ba7131a94dbae42a9a86 (copy of the proven NV v2 build, pinned via AE2RUN_BIN for every chain run).

Cross-validation (before any gating, 1-row selection 0x08258c5c): `0x08258c5c base C-semantic 104/0 3/3 68B -> rs C-semantic 104/0 3/3 80B (+12) keep` — digit-exact against the expected line. Table: decomp/cwork/nvd/table-xval.json.

Selection note: the NV selection rows for 14 records carry a broken `symbol` field (`__attribute__`, the old name `scan_loop__081cee8c`, or `ret_const_0_app`); the C entry names were read from the sources of record themselves and used for the baseline legs, with `rs_symbol = fn_<addr8>` for every record (ledger `name` is null for all 30). The corrected selection used for gating is decomp/cwork/nvd/sel-fixed.json; the original selection as received is decomp/cwork/nvd/sel.json.

## Counts

- keep: 26
- baseline-exclusion: 4
- discard (variant FAIL): 0
- total: 30

## Per-record table

| address | outcome | baseline | variant | LZ | C insns | RS insns |
|---|---|---|---|---|---|---|
| 0x081ce4e4 | keep | C-semantic 35/0 1/1 48B | C-semantic 35/0 1/1 46B | IDENTICAL | 215565 | 143850 |
| 0x081ce4f4 | keep | C-semantic 35/0 1/1 52B | C-semantic 35/0 1/1 52B | IDENTICAL | 215570 | 143905 |
| 0x081ce50c | keep | C-semantic 35/0 1/1 92B | C-semantic 35/0 1/1 98B | IDENTICAL | 216020 | 144445 |
| 0x081ce548 | keep | C-semantic 35/0 1/1 200B | C-semantic 35/0 1/1 190B | IDENTICAL | 217385 | 145740 |
| 0x081ce5cc | keep | C-semantic 35/0 1/1 56B | C-semantic 35/0 1/1 54B | IDENTICAL | 215670 | 143955 |
| 0x081ce5e4 | keep | C-semantic 35/0 1/1 44B | C-semantic 35/0 1/1 44B | IDENTICAL | 215495 | 143815 |
| 0x081ce640 | keep | C-semantic 104/0 4/4 92B | C-semantic 104/0 4/4 110B | IDENTICAL | 641781 | 429616 |
| 0x081ce834 | baseline-exclusion | C-byte 35/0 1/1 4B | - | - | - | - |
| 0x081ce838 | keep | C-semantic 36/0 7/7 80B | C-semantic 36/0 7/7 80B | IDENTICAL | 221824 | 148061 |
| 0x081ce868 | keep | C-semantic 29/0 5/5 84B | C-semantic 29/0 5/5 76B | IDENTICAL | 178675 | 119188 |
| 0x081ce8a0 | keep | C-semantic 36/0 7/7 80B | C-semantic 36/0 7/7 80B | IDENTICAL | 221824 | 148061 |
| 0x081ce970 | keep | C-semantic 80/0 7/7 152B | C-semantic 80/0 7/7 138B | IDENTICAL | 493045 | 329350 |
| 0x081ce9c4 | keep | C-semantic 80/0 7/7 152B | C-semantic 80/0 7/7 138B | IDENTICAL | 493045 | 329350 |
| 0x081cea18 | keep | C-semantic 80/0 7/7 148B | C-semantic 80/0 7/7 136B | IDENTICAL | 493119 | 329424 |
| 0x081cea64 | keep | C-semantic 35/0 9/9 84B | C-semantic 35/0 9/9 74B | IDENTICAL | 215650 | 143797 |
| 0x081cea98 | keep | C-semantic 91/0 5/5 104B | C-semantic 91/0 5/5 94B | IDENTICAL | 560514 | 374058 |
| 0x081ceaf8 | baseline-exclusion | coverage-partial 90/0 4/5 128B | - | - | - | - |
| 0x081ceb38 | baseline-exclusion | coverage-partial 90/0 3/4 100B | - | - | - | - |
| 0x081ceb68 | keep | C-semantic 103/0 4/4 148B | C-semantic 103/0 4/4 148B | IDENTICAL | 635064 | 424647 |
| 0x081cebb4 | keep | C-semantic 79/0 4/4 96B | C-semantic 79/0 4/4 104B | IDENTICAL | 486660 | 324962 |
| 0x081ceca8 | keep | C-semantic 35/0 3/3 92B | C-semantic 35/0 3/3 88B | IDENTICAL | 215765 | 144090 |
| 0x081cedb0 | keep | C-semantic 35/0 1/1 54B | C-semantic 35/0 1/1 58B | IDENTICAL | 215635 | 143955 |
| 0x081cee40 | keep | C-semantic 103/0 1/1 48B | C-semantic 103/0 1/1 48B | IDENTICAL | 634274 | 423227 |
| 0x081cee50 | baseline-exclusion | coverage-partial 45/0 3/6 90B | - | - | - | - |
| 0x081cee80 | keep | C-semantic 35/0 1/1 44B | C-semantic 35/0 1/1 42B | IDENTICAL | 215495 | 143780 |
| 0x081cee8c | keep | C-semantic 28/0 4/4 22B | C-semantic 28/0 4/4 32B | IDENTICAL | 275 | 357 |
| 0x081cef04 | keep | C-semantic 35/0 1/1 68B | C-semantic 35/0 1/1 64B | IDENTICAL | 215775 | 144130 |
| 0x081cef2c | keep | C-semantic 92/0 6/6 100B | C-semantic 92/0 6/6 104B | IDENTICAL | 567103 | 378965 |
| 0x081cf04c | keep | C-semantic 36/0 4/4 56B | C-semantic 36/0 4/4 60B | IDENTICAL | 221867 | 148105 |
| 0x081cf064 | keep | C-semantic 35/0 1/1 34B | C-semantic 35/0 1/1 32B | IDENTICAL | 215425 | 143675 |

## Baseline exclusions

- 0x081ce834: fresh baseline C-byte 35/0 blocks 1/1 4B != standing C-semantic (C-semantic) — excluded per the NV gate rule; the Rust port was deleted and no verdict was manufactured. Recorded standing in the ledger remains the C-semantic form from its original promotion.
- 0x081ceaf8: fresh baseline coverage-partial 90/0 blocks 4/5 128B != standing C-semantic (C-semantic) — excluded per the NV gate rule; the Rust port was deleted and no verdict was manufactured. Recorded standing in the ledger remains the C-semantic form from its original promotion.
- 0x081ceb38: fresh baseline coverage-partial 90/0 blocks 3/4 100B != standing C-semantic (C-semantic) — excluded per the NV gate rule; the Rust port was deleted and no verdict was manufactured. Recorded standing in the ledger remains the C-semantic form from its original promotion.
- 0x081cee50: fresh baseline coverage-partial 45/0 blocks 3/6 90B != standing C-semantic (C-semantic) — excluded per the NV gate rule; the Rust port was deleted and no verdict was manufactured. Recorded standing in the ledger remains the C-semantic form from its original promotion.

Notes: LZ corpus c is `untestable: no harvest file supplied` for every keep (the tester's documented no-harvest status; corpora a+b are IDENTICAL with 0 divergent). Instruction counts are MZ-format iu_driver sums of c_insns over the case-key intersection of the C and RS captures (decomp/cwork/nvd/cap-<addr>-{c,rs}.json; summary in decomp/cwork/nvd/lz-count.json). Gate tables: decomp/cwork/nvd/table-{1,2,3}.json. No placed record was touched; no package was built; nothing was flashed.

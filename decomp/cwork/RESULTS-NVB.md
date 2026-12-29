# RESULTS-NVB — Task NV-B: Rust porting batch B (NV Phase 1 records 31–60)

Date: 2026-12-29. Branch: nv-b. Base: fdfe7e4f1dcab943ddd8e840d60b42636ddf04c6.

Daemon: ae2run-nvb-v2 (copy of the proven nv v2 build), md5 `51ad2e046334ba7131a94dbae42a9a86` — matches the required pin. Every chain run used AE2RUN_BIN=<that path>.

Cross-validation (before any gating, on sel-xval.json): `0x08258c5c base C-semantic 104/0 3/3 68B -> rs C-semantic 104/0 3/3 80B (+12) keep` — digit-exact against the expected line.

Selection repair (recorded): the supplied sel-nvb.json carried a wrong `symbol` for 16 of 30 rows (`__attribute__` for 13 rows; the registry `name` with `__<addr>` suffix for 3 rows) — the baseline driver refuses those (`section .text.<symbol> empty/not found`). The local sel.json was repaired to the actual C entry symbol per source file, with the registry name carried in the separate `rs_symbol` field (rs_symbol = names.json `name` where present, else fn_<addr8>). No source, size, build, form or src_sha256 field was changed.

Batch counts: 30 records — 27 keeps, 3 baseline exclusions, 0 discards, 0 driver refusals, 0 timeouts. LZ differential: IDENTICAL for all 27 keeps (corpus c untestable for every record: no harvest file supplied — the tester's documented blind spot; corpora a and b comparable with 0 divergent).

| # | address | outcome | baseline (form comp/fail blocks C .text) | variant (form comp/fail blocks RS .text) | LZ | C insns | RS insns |
|---|---|---|---|---|---|---|---|
| 1 | 0x081cc1d4 | keep | C-semantic 28/0 1/1 18B | C-semantic 28/0 1/1 22B | IDENTICAL | 224 | 280 |
| 2 | 0x081cc1e6 | keep | C-semantic 28/0 1/1 28B | C-semantic 28/0 1/1 30B | IDENTICAL | 308 | 336 |
| 3 | 0x081cc200 | keep | C-semantic 28/0 1/1 26B | C-semantic 28/0 1/1 30B | IDENTICAL | 308 | 364 |
| 4 | 0x081cc21c | keep | C-semantic 28/0 1/1 44B | C-semantic 28/0 1/1 16B | IDENTICAL | 172396 | 168 |
| 5 | 0x081cc228 | baseline-exclusion | C-byte 28/0 1/1 6B (standing C-semantic) | — | — | — | — |
| 6 | 0x081cc234 | baseline-exclusion | C-byte 28/0 1/1 6B (standing C-semantic) | — | — | — | — |
| 7 | 0x081cc23c | keep | C-semantic 28/0 1/1 56B | C-semantic 28/0 1/1 24B | IDENTICAL | 172481 | 225 |
| 8 | 0x081cc254 | keep | C-semantic 36/0 14/14 132B | C-semantic 36/0 14/14 94B | IDENTICAL | 222087 | 565 |
| 9 | 0x081cc2ac | keep | C-semantic 112/0 14/14 120B | C-semantic 112/0 14/14 94B | IDENTICAL | 691277 | 2493 |
| 10 | 0x081cc344 | baseline-exclusion | C-byte 28/0 1/1 16B (standing C-semantic) | — | — | — | — |
| 11 | 0x081cc354 | keep | C-semantic 28/0 1/1 12B | C-semantic 28/0 1/1 8B | IDENTICAL | 168 | 112 |
| 12 | 0x081cc358 | keep | C-semantic 28/0 1/1 74B | C-semantic 28/0 1/1 48B | IDENTICAL | 172900 | 672 |
| 13 | 0x081cc444 | keep | C-semantic 28/0 1/1 70B | C-semantic 28/0 1/1 44B | IDENTICAL | 172676 | 392 |
| 14 | 0x081cc46c | keep | C-semantic 36/0 3/3 68B | C-semantic 36/0 3/3 44B | IDENTICAL | 221970 | 495 |
| 15 | 0x081cc494 | keep | C-semantic 36/0 3/3 74B | C-semantic 36/0 3/3 42B | IDENTICAL | 222075 | 460 |
| 16 | 0x081cc4c0 | keep | C-semantic 36/0 3/3 68B | C-semantic 36/0 3/3 44B | IDENTICAL | 221970 | 495 |
| 17 | 0x081cc4e8 | keep | C-semantic 35/0 5/5 120B | C-semantic 35/0 5/5 130B | IDENTICAL | 216320 | 144847 |
| 18 | 0x081cc568 | keep | C-semantic 40/0 15/15 160B | C-semantic 40/0 15/15 106B | IDENTICAL | 246549 | 292 |
| 19 | 0x081cc5f4 | keep | C-semantic 36/0 7/7 152B | C-semantic 36/0 7/7 116B | IDENTICAL | 222134 | 379 |
| 20 | 0x081cc65c | keep | C-semantic 38/0 7/7 232B | C-semantic 38/0 7/7 214B | IDENTICAL | 234842 | 156979 |
| 21 | 0x081cc7f0 | keep | C-semantic 103/0 1/1 68B | C-semantic 103/0 1/1 42B | IDENTICAL | 635201 | 1751 |
| 22 | 0x081cc874 | keep | C-semantic 103/0 8/8 164B | C-semantic 103/0 8/8 122B | IDENTICAL | 638551 | 5500 |
| 23 | 0x081cc95c | keep | C-semantic 28/0 1/1 84B | C-semantic 28/0 1/1 60B | IDENTICAL | 172704 | 420 |
| 24 | 0x081cc984 | keep | C-semantic 28/0 1/1 84B | C-semantic 28/0 1/1 60B | IDENTICAL | 172704 | 420 |
| 25 | 0x081cc9ac | keep | C-semantic 28/0 1/1 84B | C-semantic 28/0 1/1 60B | IDENTICAL | 172704 | 420 |
| 26 | 0x081cc9d4 | keep | C-semantic 35/0 11/11 140B | C-semantic 35/0 11/11 152B | IDENTICAL | 216219 | 905 |
| 27 | 0x081ccab8 | keep | C-semantic 132/0 10/10 208B | C-semantic 132/0 10/10 234B | IDENTICAL | 815525 | 545216 |
| 28 | 0x081ccc48 | keep | C-semantic 103/0 4/4 80B | C-semantic 103/0 4/4 48B | IDENTICAL | 634631 | 508 |
| 29 | 0x081ccc78 | keep | C-semantic 103/0 3/3 80B | C-semantic 103/0 3/3 56B | IDENTICAL | 634465 | 525 |
| 30 | 0x081ccce0 | keep | C-semantic 28/0 1/1 60B | C-semantic 28/0 1/1 34B | IDENTICAL | 172480 | 161 |

Baseline exclusions (3): 0x081cc228, 0x081cc234, 0x081cc344. For each, the fresh baseline leg under the pinned chain reproduced at C-byte (byte_identical, 28/0, 1/1) rather than the ledger's recorded C-semantic standing, so ir_run returned baseline-exclusion and no variant verdict was manufactured; the ports written for these three were deleted and are not on this branch. Fresh baseline numbers: all three C-byte 28 comparable, 0 failures, blocks 1/1, C candidate .text 6B / 6B / 16B respectively.

Notes:
- Instruction counts (MZ format, iu_driver IU_COUNT=1 captures summed over the case-key intersection): the C sim renders carry the 1024-iteration volatile frame-zeroing loop, so C counts are dominated by it on gen_band records; RS counts are the port's executed instructions on the same case keys.
- Keeps' .rs files: src/rust/struct_init_fields__081cc1d4.rs, src/rust/leaf_orr_orr_str_str__081cc1e6.rs, src/rust/leaf_movs_str_str_strb__081cc200.rs, src/rust/fn_081cc21c.rs, src/rust/fn_081cc23c.rs, src/rust/fn_081cc254.rs, src/rust/fn_081cc2ac.rs, src/rust/field32_load_off0x50__081cc354.rs, src/rust/fn_081cc358.rs, src/rust/fn_081cc444.rs, src/rust/fn_081cc46c.rs, src/rust/fn_081cc494.rs, src/rust/fn_081cc4c0.rs, src/rust/fn_081cc4e8.rs, src/rust/fn_081cc568.rs, src/rust/fn_081cc5f4.rs, src/rust/fn_081cc65c.rs, src/rust/fn_081cc7f0.rs, src/rust/fn_081cc874.rs, src/rust/fn_081cc95c.rs, src/rust/fn_081cc984.rs, src/rust/fn_081cc9ac.rs, src/rust/fn_081cc9d4.rs, src/rust/fn_081ccab8.rs, src/rust/fn_081ccc48.rs, src/rust/fn_081ccc78.rs, src/rust/fn_081ccce0.rs.
- No placed record's source was touched; nothing in decomp/src/magicpairing/, decomp/src/fastpair/ or the nr-fix records was touched; no package was built and nothing was flashed.

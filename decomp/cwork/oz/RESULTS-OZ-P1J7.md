# OZ Phase 1-J7 — Block 4 shard 7 (FINAL shard): extended-segment gating, remaining 40 records

Population: Block 4 of `oz-worklist-measured.csv` (400 records), ranked by `rs_before_insns`, excluding every record in shards 1–6 (`p1j/` … `p1j6/` assignment files; 360 records). Exactly 40 records remained unassigned. Skip-and-replace does not apply (no replacements exist). **29 of the 40 are ungated remainders, named below with reasons; 11 were gated.**

Ungated remainders (29):
- **26 oc-source-changed records** (fix absent on this branch, per shards 1–6 findings): 0x0822f010 (rank 89), 0x082f3108 (185), 0x081dbf6c (197), 0x082131d4 (198), 0x081f4838 (260), 0x081e4da8 (268), 0x08254a7c (269), 0x082b99c8 (270), 0x0825e8fc (273), 0x08267e78 (282), 0x0829d42c (284), 0x081f41bc (305), 0x08361df4 (308), 0x082b54c4 (314), 0x082c0948 (324), 0x082cacec (326), 0x0828b0ec (329), 0x082ec204 (347), 0x082eb60e (359), 0x08357fac (364), 0x08308ad0 (366), 0x081e61a8 (371), 0x082b08f8 (372), 0x082bb9d0 (374), 0x0833fa28 (378), 0x08222f38 (382).
- **2 further oc-source-changed records in this shard's own window**, verified directly as J6 did (on-branch Rust source byte-differs from exactly one oc-p1* branch — the branch carrying its OC fix — and matches the other three): 0x082bd16c (rank 395, fix on oc-p1c), 0x0820fc80 (rank 399, fix on oc-p1a).
- **Control record** 0x0834615c (rank 385): not gated as a population record; re-verified as this shard's control below (fn_diff IDENTICAL, 97 comparable).

Gating the oc records would gate pre-fix sources. Effective gated population: ranks 388–394, 396–398, 400 = 11 records. No other record in the 40 appears as a disposed population record in any RESULTS-OZ-P1*/P2* file (0x0828f1a8 is mentioned in RESULTS-OZ-P1D only as a Block-4 candidate by size, not disposed; it is gated here).

## Cave assignment

Sequential allocation continues from shard 6's end **0x08378636**, 4-byte aligned (first cave 0x08378638, 2 B alignment padding), in gain order, cave_len = `fit_size_used_B` from the measured CSV, recipe build per snapshot-6. Assignment file: `p1j7/ext-assignment-shard7.json` ({entry, cave, cave_len, size, build}). **Shard 7 cave_len sum: 1,324 B; allocation span 1,340 B from 0x08378638 to 0x08378B74 (1,342 B measured from shard 6's end 0x08378636 incl. the 2 B alignment pad).**

**FINAL cumulative, shards 1–7: cave_len sum 72,046 B; allocation span 72,432 B from 0x08367084 to 0x08378B74**, well inside the extended region ending 0x08408000. This closes the extended allocation for the whole Block-4 programme.

Note on sizes: `cand_blob_bytes` exceeds cave_len in **0 of 11** records in this shard (blobs ≤ cave_len throughout; several equal) — recorded, not used as a geometry verdict for any record.

Special note — 0x08339684 (rank 394): its ledger `c_conversion.proof` was overwritten by the MS-D placement-refusal note ("per-record gate standing unchanged, not impugned") and carries no baseline numbers; the baseline used is the standing recorded in RESULTS-MT3.md (C-semantic 45/0, blocks 33/33), special-cased in `p1j7/run_gates.py` with that citation. Its standing **in-segment** placement refusal (LO/MS-D: contained entry 0x0833979c, TBB dispatch span) is a Phase-3 placement matter and is not impugned by the relocated per-record gate PASS below.

## Gating

Method: P1-A/P1-J per record at its extended cave — `oa_gate_driver.py` (exact-hold vs ledger baseline) + `oa_fn_diff.py --corpora a,b,c` (corpus c untestable, no harvest — standing), production Blood daemon (pin re-verified before gating: `decomp/tools/ae2run/target-blood/release/ae2run` md5 **3244bc5e4d067de62ddc5fd1552c4347**). Runner: `p1j7/run_gates.py` (P1-J6 runner reused with only OUT/assignment paths, the docstring, and the 0x08339684 baseline fallback changed; per-leg wall-clock cap 1,200 s — **no leg hit the cap in this shard**). Control: fn_diff of 0x0834615c at its stock entry — IDENTICAL, 97 comparable (account-control.json).

Acceptance: exact-hold AND fn_diff IDENTICAL AND joint_fail(a+b)==0.

**Result: 8 PASS / 3 FAIL** — FAIL by class: C defect 2, testability 1, port defect 0, geometry 0.

**FINAL cumulative, shards 1–7: 371 records gated of 400 (the other 29 are the ungated remainders named above), 312 PASS / 59 FAIL at gate time.**

## Verdict table

| # | entry | rank | cave | cave_len | build | gate comp/base | gate fail | blocks | fn_diff | joint_ab | verdict |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | 0x082b2024 | 388 | 0x8378638 | 122 | NY rs=json c=o2 | 35/35 | 0 | 3/3 | IDENTICAL | 0 | PASS |
| 2 | 0x081ec070 | 389 | 0x83786b4 | 96 | NY rs=json c=o2 | 1/30 | 1 | 6/7 | IDENTICAL | 77 | FAIL |
| 3 | 0x08239dc0 | 390 | 0x8378714 | 78 | NY rs=json c=o2 | 52/52 | 0 | 8/8 | IDENTICAL | 0 | PASS |
| 4 | 0x0833e464 | 391 | 0x8378764 | 66 | NY rs=json c=o2 | 27/36 | 1 | 3/5 | IDENTICAL | 39 | FAIL |
| 5 | 0x082864c4 | 392 | 0x83787a8 | 66 | NY rs=json c=o2 | 21/21 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 6 | 0x0835ea44 | 393 | 0x83787ec | 100 | NY rs=json c=o2 | 14/14 | 0 | 1/1 | IDENTICAL | 0 | PASS |
| 7 | 0x08339684 | 394 | 0x8378850 | 370 | NY rs=json c=o2 | 45/45 | 0 | 33/33 | IDENTICAL | 0 | PASS |
| 8 | 0x081cc5f4 | 396 | 0x83789c4 | 110 | NY rs=json c=o2 | 36/36 | 0 | 7/7 | IDENTICAL | 0 | PASS |
| 9 | 0x082e6840 | 397 | 0x8378a34 | 78 | NY rs=json c=o2 | 30/30 | 0 | 4/4 | IDENTICAL | 0 | PASS |
| 10 | 0x082afe70 | 398 | 0x8378a84 | 130 | NY rs=json c=o2 | 7/7 | 0 | 6/6 | IDENTICAL | 0 | PASS |
| 11 | 0x0828f1a8 | 400 | 0x8378b08 | 108 | NY rs=json c=o3 | 4/4 | 0 | 6/6 | UNTESTABLE | — | FAIL |

## FAIL accounts (in-place diagnostic, no fixes)

- **0x081ec070** (rank 389, cave 0x83786b4, cave_len 96, blob 90 B): gate comparable 1/30, failures 1 ("case arg2=0x0: r0 differs"), blocks 6/7, exact_hold False; fn_diff IDENTICAL, joint_ab 77. Class: **C defect (standing-regression shape)** — diagnostic (`p1j7/diag_stock.py`): `oa_gate_driver` at the stock entry reproduces the identical result (comparable 1, failures 1, blocks 6/7, same fail_detail), so it is not a relocation effect; the C twin and the Rust port agree with each other (fn_diff IDENTICAL, 0 divergent) yet jointly fail stock, i.e. the defect is in the C twin and inherited identically by the port. Its ledger standing no longer reproduces at this HEAD.
- **0x0833e464** (rank 391, cave 0x8378764, cave_len 66, blob 56 B): gate comparable 27/36, failures 1 ("case all-zero: r0 differs"), blocks 3/5, exact_hold False; fn_diff IDENTICAL, joint_ab 39. Class: **C defect (standing-regression shape)** — diagnostic: `oa_gate_driver` at the stock entry reproduces the identical result (comparable 27, failures 1, blocks 3/5, same fail_detail), so it is not a relocation effect; the twins agree (fn_diff IDENTICAL, 0 divergent) yet jointly fail stock — defect in the C twin, inherited identically by the port. Its ledger standing no longer reproduces at this HEAD.
- **0x0828f1a8** (rank 400, cave 0x8378b08, cave_len 108, blob 108 B): gate exact-hold **passes** (comparable 4/4, failures 0, blocks 6/6), but fn_diff verdict **UNTESTABLE** — "no C counterpart in the tree or in git history" — at the cave and, per diagnostic, identically at the stock entry, so it is not a relocation effect and the IDENTICAL leg of the acceptance cannot be satisfied. Class: **testability**.

## Standing-regression note

The two C-defect records fail identically at their stock entries through the standing validation route: their ledger baselines no longer reproduce at this HEAD, for both twins jointly (same shape as shards 4–6). This is reported as measured; root-causing it is the asm leg's job (P1-K7), and no source was changed in this shard.

Token-savers: rtk 13 calls, ctx 0 calls

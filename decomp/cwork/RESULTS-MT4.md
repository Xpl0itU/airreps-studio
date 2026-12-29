# RESULTS-MT4 — Programme MT Stage 1, batch 2 (Task MT-D): re-gate of guard-A displacement records at gcc13@-Oz — GATING ONLY

Date: 2026-12-29. Tree: worktree mt2-wt, detached HEAD at origin/main 7a6f13b21 (MT-C tip; MT-B had not landed when this batch ran — the work does not depend on it). Scope: gate evidence only. No source edits, no ledger row touched, no placement simulated (that is Task MT-E, on the post-batch-1 ledger). The payload `decomp/cwork/adjudication-mt2.json` is a DRAFT (see `decomp/cwork/mt/mtd-status.json`: {"draft": true, "pending": "MT-E placement simulation on post-MT-B ledger"}).

## 1. Derived population

From MT-A's `decomp/cwork/mt/sweep.json` (63 guard-A displacement rows) with the 4 outliner rows taking their final-recipe z span S_z2 from MT-C's `sweep2.json`: a record is in iff its final-recipe z span is strictly smaller than its s span. **47 records in** (43 at plain z + all 4 outliner records), **16 out** (named in §4, no gate time spent).

| addr | S_s | S_z (final recipe) | outliner row |
|---|---|---|---|
| 0x081cd39c | 74 | 64 | no |
| 0x081e3044 | 90 | 70 | no |
| 0x081e6378 | 162 | 124 | no |
| 0x081fea6c | 342 | 340 | no |
| 0x082006a4 | 694 | 644 | yes — S_z2 from sweep2 |
| 0x08202fd0 | 62 | 56 | no |
| 0x0820c2ec | 134 | 132 | no |
| 0x082155ec | 94 | 92 | no |
| 0x0821e0c0 | 60 | 56 | no |
| 0x082207cc | 114 | 104 | no |
| 0x08220810 | 330 | 308 | no |
| 0x082369f8 | 176 | 168 | no |
| 0x0823920c | 152 | 148 | no |
| 0x0823e438 | 210 | 200 | no |
| 0x08245a30 | 132 | 128 | no |
| 0x08245aa4 | 138 | 132 | no |
| 0x08251160 | 120 | 116 | no |
| 0x08254a44 | 90 | 88 | yes — S_z2 from sweep2 |
| 0x08258c10 | 114 | 108 | no |
| 0x0825a02c | 248 | 236 | no |
| 0x082603a0 | 110 | 104 | no |
| 0x0826c8e8 | 178 | 176 | no |
| 0x08270490 | 68 | 64 | no |
| 0x08271cdc | 138 | 132 | no |
| 0x08275d20 | 172 | 160 | no |
| 0x08277cc4 | 100 | 96 | no |
| 0x0827923c | 104 | 84 | no |
| 0x0827ab5c | 144 | 136 | no |
| 0x0828bf00 | 168 | 124 | no |
| 0x0828f67c | 180 | 172 | no |
| 0x082925a4 | 450 | 420 | no |
| 0x08296b54 | 110 | 104 | no |
| 0x08299468 | 468 | 436 | yes — S_z2 from sweep2 |
| 0x0829cbf8 | 118 | 112 | no |
| 0x0829f638 | 112 | 96 | no |
| 0x082b5eee | 72 | 70 | no |
| 0x082b8a94 | 74 | 68 | no |
| 0x082cac18 | 292 | 284 | no |
| 0x082d2da8 | 140 | 120 | no |
| 0x082d49f8 | 66 | 64 | no |
| 0x082edba0 | 318 | 312 | yes — S_z2 from sweep2 |
| 0x08306348 | 86 | 84 | no |
| 0x08355554 | 178 | 168 | no |
| 0x0835b94c | 76 | 72 | no |
| 0x083652c8 | 186 | 184 | no |
| 0x08365380 | 100 | 96 | no |
| 0x08365c28 | 210 | 204 | no |

## 2. Method

Per record: standing port gated fresh at gcc13@-Os (baseline) and fresh at gcc13@-Oz (candidate), same source, via `fw_opt_driver_rs.py` through the helper `decomp/cwork/mt/mtd_gate.py`; artefacts in `decomp/cwork/mt/gates-mtd/` (`<addr>-s.json`, `<addr>-z.json`). Exact hold (relaxed keep rule): candidate comparable ≥ baseline, 0 failures, full block coverage, tier ≥ baseline (C-semantic > coverage-partial > no-comparable). Sanity: candidate cand_text must equal the sweep's final-recipe size and baseline cand_text the sweep's S_s; a mismatch stops that record. All 47 records passed the sanity check on both legs (94/94).

Environment (standing way): `decomp/cwork/fp-band1/` and `decomp/cwork/fv/` copied from msc-wt (untracked, never committed). Daemon built in mt2-wt via `decomp/tools/ae2run/build.sh`: native md5 f62b722dba3ab5d5d9d03ad54ac30843, hostsig 999f08362a63de18 — bit-identical to the MT-A binary. gv_admit run by hand: **ADMITTED**, parity 8/8, fail probe 36 comparisons / 0 mismatches. Cross-validation before gating: standing port of 0x083439e0 at gcc13@-Os reproduced RESULTS-LX digit-exact — C-semantic, 18 comparable, 0 failures, blocks 6/6, cand_text 144 B (artefact `gates-mtd/0x083439e0-xcheck.json`). The iv4-wt daemon was never pinned; no AE2RUN_HOST_OFF adjudication; no Python adjudication.

## 3. Gate table

**Exact holds: 45 of 47.** Failures: 2 (§5).

| addr | S_s→S_z | baseline (gcc13@-Os) verdict comp/fail blocks | candidate (gcc13@-Oz) verdict comp/fail blocks | hold |
|---|---|---|---|---|
| 0x081cd39c | 74→64 | C-semantic 11/0 3/3 | C-semantic 11/0 3/3 | YES |
| 0x081e3044 | 90→70 | C-semantic 21/0 1/1 | C-semantic 21/0 1/1 | YES |
| 0x081e6378 | 162→124 | C-semantic 103/0 8/8 | C-semantic 103/0 8/8 | YES |
| 0x081fea6c | 342→340 | C-semantic 108/0 14/14 | C-semantic 108/0 14/14 | YES |
| 0x082006a4 | 694→644 | C-semantic 83/0 20/20 | C-semantic 83/0 20/20 | YES |
| 0x08202fd0 | 62→56 | C-semantic 103/0 4/4 | C-semantic 103/0 4/4 | YES |
| 0x0820c2ec | 134→132 | C-semantic 80/0 11/11 | C-semantic 80/0 11/11 | YES |
| 0x082155ec | 94→92 | C-semantic 103/0 3/3 | C-semantic 103/0 3/3 | YES |
| 0x0821e0c0 | 60→56 | C-semantic 103/0 1/1 | C-semantic 103/0 1/1 | YES |
| 0x082207cc | 114→104 | C-semantic 79/0 1/1 | C-semantic 79/0 1/1 | YES |
| 0x08220810 | 330→308 | C-semantic 105/0 10/10 | C-semantic 105/0 10/10 | YES |
| 0x082369f8 | 176→168 | C-semantic 103/0 4/4 | C-semantic 103/0 4/4 | YES |
| 0x0823920c | 152→148 | C-semantic 29/0 8/8 | C-semantic 29/0 8/8 | YES |
| 0x0823e438 | 210→200 | C-semantic 106/0 10/10 | C-semantic 106/0 10/10 | YES |
| 0x08245a30 | 132→128 | C-semantic 54/0 4/4 | C-semantic 54/0 4/4 | YES |
| 0x08245aa4 | 138→132 | C-semantic 54/0 4/4 | C-semantic 54/0 4/4 | YES |
| 0x08251160 | 120→116 | C-semantic 79/0 3/3 | C-semantic 79/0 3/3 | YES |
| 0x08254a44 | 90→88 | C-semantic 103/0 1/1 | C-semantic 103/0 1/1 | YES |
| 0x08258c10 | 114→108 | C-semantic 103/0 1/1 | C-semantic 103/0 1/1 | YES |
| 0x0825a02c | 248→236 | C-semantic 79/0 9/9 | C-semantic 79/0 9/9 | YES |
| 0x082603a0 | 110→104 | C-semantic 103/0 3/3 | C-semantic 103/0 3/3 | YES |
| 0x0826c8e8 | 178→176 | C-semantic 97/0 6/6 | C-semantic 97/0 6/6 | YES |
| 0x08270490 | 68→64 | C-semantic 115/0 6/6 | C-semantic 115/0 6/6 | YES |
| 0x08271cdc | 138→132 | C-semantic 103/0 1/1 | C-semantic 103/0 1/1 | YES |
| 0x08275d20 | 172→160 | C-semantic 103/0 9/9 | C-semantic 103/0 9/9 | YES |
| 0x08277cc4 | 100→96 | C-semantic 103/0 1/1 | C-semantic 103/0 1/1 | YES |
| 0x0827923c | 104→84 | C-semantic 79/0 5/5 | C-semantic 79/0 5/5 | YES |
| 0x0827ab5c | 144→136 | C-semantic 82/0 5/5 | C-semantic 82/0 5/5 | YES |
| 0x0828bf00 | 168→124 | C-semantic 80/0 7/7 | C-semantic 80/0 7/7 | YES |
| 0x0828f67c | 180→172 | C-semantic 88/0 8/8 | C-semantic 88/0 8/8 | YES |
| 0x082925a4 | 450→420 | C-semantic 81/0 12/12 | C-semantic 81/0 12/12 | YES |
| 0x08296b54 | 110→104 | C-semantic 103/0 7/7 | C-semantic 103/0 7/7 | YES |
| 0x08299468 | 468→436 | C-semantic 35/0 9/9 | FAIL 0/0 0/9 | no |
| 0x0829cbf8 | 118→112 | C-semantic 29/0 3/3 | C-semantic 29/0 3/3 | YES |
| 0x0829f638 | 112→96 | C-semantic 89/0 5/5 | C-semantic 89/0 5/5 | YES |
| 0x082b5eee | 72→70 | C-semantic 29/0 9/9 | C-semantic 29/0 9/9 | YES |
| 0x082b8a94 | 74→68 | C-semantic 79/0 7/7 | C-semantic 79/0 7/7 | YES |
| 0x082cac18 | 292→284 | C-semantic 79/0 13/13 | C-semantic 79/0 13/13 | YES |
| 0x082d2da8 | 140→120 | C-semantic 79/0 13/13 | C-semantic 79/0 13/13 | YES |
| 0x082d49f8 | 66→64 | C-semantic 21/0 1/1 | C-semantic 21/0 1/1 | YES |
| 0x082edba0 | 318→312 | C-semantic 35/0 4/4 | FAIL 0/0 0/4 | no |
| 0x08306348 | 86→84 | C-semantic 35/0 1/1 | C-semantic 35/0 1/1 | YES |
| 0x08355554 | 178→168 | C-semantic 35/0 1/1 | C-semantic 35/0 1/1 | YES |
| 0x0835b94c | 76→72 | C-semantic 47/0 9/9 | C-semantic 47/0 9/9 | YES |
| 0x083652c8 | 186→184 | C-semantic 35/0 5/5 | C-semantic 35/0 5/5 | YES |
| 0x08365380 | 100→96 | C-semantic 28/0 3/3 | C-semantic 28/0 3/3 | YES |
| 0x08365c28 | 210→204 | C-semantic 73/0 16/16 | C-semantic 73/0 16/16 | YES |

## 4. Not shrinking — out of population (16, no gate time spent)

0x081f05d4 (86→86), 0x081f46e4 (90→90), 0x081faf6c (88→92), 0x081fb3b6 (96→98), 0x0820e358 (134→152), 0x0821abdc (102→104), 0x0821c3a8 (104→104), 0x08238dbc (216→216), 0x0823ed18 (290→292), 0x082abfb8 (48→48), 0x082cd3b8 (420→424), 0x082d4cc8 (90→92), 0x082dc472 (136→136), 0x082e4570 (428→428), 0x083610fc (310→310), 0x083616c0 (186→186). (S_s→final-recipe S_z from sweep.json; none of the 16 is an outliner row.)

## 5. Failures — keep their old config (2)

- **0x08299468** (outliner row, S_s 468 → S_z 436): baseline gcc13@-Os C-semantic 35/0 blocks 9/9; candidate gcc13@-Oz verdict FAIL, comparable 0, blocks 0/9 — "candidate did not return at cap 300000 where the original completed (35 case(s); first: case all-zero: fault: Invalid instruction (UC_ERR_INSN_INVALID))" Reproduced identically on a fresh re-gate (`gates-mtd/0x08299468-zretry.json`). Excluded from the payload; the record keeps gcc13@-Os. This is a config-only codegen failure surfaced by the gate (the z-compiled candidate faults in the emulator on its first case); no source divergence is involved and nothing was installed.
- **0x082edba0** (outliner row, S_s 318 → S_z 312): baseline gcc13@-Os C-semantic 35/0 blocks 4/4; candidate gcc13@-Oz verdict FAIL, comparable 0, blocks 0/4 — "candidate did not return at cap 300000 where the original completed (35 case(s); first: case all-zero: fault: Invalid instruction (UC_ERR_INSN_INVALID))" Reproduced identically on a fresh re-gate (`gates-mtd/0x082edba0-zretry.json`). Excluded from the payload; the record keeps gcc13@-Os. This is a config-only codegen failure surfaced by the gate (the z-compiled candidate faults in the emulator on its first case); no source divergence is involved and nothing was installed.

The other two outliner records held: 0x082006a4 (694→644) and 0x08254a44 (90→88).

## 6. Payload

`decomp/cwork/adjudication-mt2.json`: 45 rows (the exact holds of §3), house format — flat dict by address, census_row: true, source unchanged, verdict = full restated proof text naming Task MT-D and the recipe re-gate gcc13@-Os/opt-s → gcc13@-Oz/opt-z (with the outliner note on the 2 outliner rows), baseline/candidate figures, cand_text S_s→S_z — plus `"probe_semantic_build": "gcc13@-Oz"` per row. DRAFT: placement is decidable only by the MT-E simulation on the post-batch-1 ledger; a shrink does not by itself clear guard A.

## §gates

- (a) Population re-derived from this tree's own sweep.json + sweep2.json: 63 guard-A rows → 47 shrinking (43 plain-z + 4/4 outliner at S_z2), 16 not shrinking; sizes in §1/§4.
- (b) Daemon admission before gating: gv_admit ADMITTED on the in-worktree build (md5 f62b722d…, parity 8/8, fail probe 36/0); cross-validation gate on 0x083439e0 reproduced RESULTS-LX digit-exact (C-semantic, 18/0, blocks 6/6, 144 B) before any population gate ran.
- (c) All 94 population gates ran fresh through the chain driver (artefacts gates-mtd/): 45 exact holds, 2 failures; both failures re-gated fresh and reproduced identically. Sanity: baseline cand_text = sweep S_s and candidate cand_text = final-recipe S_z on 47/47 records.
- (d) No source edits, no ledger row edited, no config changed in the tree, nothing published as a package, nothing flashed. The payload is a draft for MT-E, not a placement.
- (e) Name scrub: RESULTS-MT4.md, adjudication-mt2.json, mtd-status.json and the gates-mtd artefacts grepped against the pattern in ~/workspace/.scrub-name: 0 hits.

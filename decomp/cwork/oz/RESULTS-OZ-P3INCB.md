# RESULTS-OZ-P3INCB — Task OZ P3-INC-B: incorporate the 28 oc-source-changed fix sources + relocated placement gate

Branch `oz-expansion`. Incorporation commit `6f1e58b0a` (sources only, committed + pushed BEFORE gating, so the gated sources are the committed sources). Evidence: `decomp/cwork/oz/p3incb/` (source-diff.json, incorporation.json, measured-sizes.json, baselines-preof.json, ext-assignment-incb.json, run_gates.py, per-record account-*.json + gate/fndiff logs, runner.log). Ledger untouched. Nothing published, nothing flashed.

## Totals (exact)

- **Incorporated: 28/28.** NOT-INCORPORATED: 0 — every record's fix branch determined unambiguously by byte diff (its Rust source differs from this branch's standing source on exactly one oc-p1* branch, and matches the other three), cross-checked against RESULTS-OZ-P1J4/J5/J6/J7 attributions and the ledger OF proofs (batch/branch/commit named there agree in all 28 cases, e.g. 0x082bd16c oc-p1c, 0x0820fc80 oc-p1a, 0x0822f010 oc-p1b batch B).
- **CLEARED: 19/28. FAILED: 9/28** — all 9 with the identical signature (below). The 19 cleared join the Phase-3 population at their assigned caves.
- **Extended allocation: caves 0x08378B74 → 0x083798F4** (continuing Block-4 from shard 7's end 0x08378B74), cave_len sum 3,426 B, span 3,456 B incl. alignment padding, inside the extended region ending 0x08408000. **Final extended-allocation end after these caves: 0x083798F4.**

## Incorporation

Per record: Rust port copied byte-exact from the fix branch (md5 verified after copy, asserted in incorporate.py); C twin restored at the in-tree path fn_diff prefers (`src/app/<bank>/app_fn_<addr>.c`), byte-identical to the fix-branch text — from its in-tree file there (17 records) or from its untracked lz cache on the fix-branch worktree (10 records: 0x082f3108, 0x08254a7c, 0x0825e8fc, 0x08267e78, 0x08361df4, 0x082ec204, 0x082eb60e, 0x08357fac, 0x08308ad0, 0x0833fa28). Every incorporated C text differs from this branch's pre-fix effective C source (in-tree where present — only 0x0828b0ec — else the oz-expansion history recovery), except the special case: **0x0822f010 — RS-side only fix (OC batch B): Rust port only, C twin untouched, exactly what OC changed.** Full md5s per file in `p3incb/incorporation.json`.

## Assignment

Gain order (rs_before_insns descending, measured CSV), 4-byte aligned, from 0x08378B74. cave_len = fit_size_used_B **re-measured on this branch's incorporated sources** (the worklist figure was taken on the pre-fix sources): standing audited .text via the build_segment cand_blob compile (ledger chain cfg) and NY-recipe compile via fw_opt_driver_rs.rust_compile under the snapshot-6 recipe env, fit = min of the two (standing only where snapshot-6 says recipe-rejected). Re-measured fit differs from the worklist figure for 7 records: 0x082131d4 78 (was 102), 0x082b54c4 76 (86), 0x082c0948 216 (212), 0x082cacec 102 (110), 0x082eb60e 106 (124), 0x08308ad0 118 (142), 0x08222f38 98 (148); the other 21 reproduce the worklist figure exactly. Sizes in `p3incb/measured-sizes.json`; assignment in `p3incb/ext-assignment-incb.json` ({entry, cave, cave_len} + {size, build}).

## Gating

Production Blood daemon, pin re-verified before gating: `decomp/tools/ae2run/target-blood/release/ae2run` md5 **3244bc5e4d067de62ddc5fd1552c4347**. Control first: fn_diff 0x0834615c at stock entry — **IDENTICAL, 97 comparable** (account-control.json); gating proceeded. Method per record at its cave: `oa_gate_driver.py` exact-hold + `oa_fn_diff.py --corpora a,b,c` (corpus c untestable — standing). Per-leg cap 1,200 s — **no leg hit the cap**.

Baseline provenance (named, not hidden): OF's restated ledger proofs for these 28 carry NX-2 fn_diff accounts but no gate baseline, so baseline comparable/failures/blocks and the chain cfg were taken from the **pre-OF ledger** (parent of OF integration commit 73831954f), saved as `p3incb/baselines-preof.json`. Acceptance: comparable ≥ baseline, failures == 0, full block coverage, tier == ledger form, AND fn_diff IDENTICAL AND joint_fail(a+b) == 0.

## The 9 failures — one signature, reported exactly

All 9: gate failures **0**, fn_diff **IDENTICAL**, joint_fail(a+b) **0** — the twins agree with each other everywhere both legs could compare — but the relocated gate's comparable count falls **below** the pre-OF baseline and block coverage is partial, so the gate verdict is `coverage-partial`, not the baseline tier, and exact-hold fails. Class (from the gate signature only): **testability** (coverage shortfall: comparable < baseline, zero failures, twins identical). Mechanism adjudication is not this task's. These sources passed NX-2's in-place fn_diff validation; the shortfall is a relocated-gate coverage finding, new as measured here, and no incorporated source was edited to chase it.

| entry | gate comp/base | blocks | shortfall |
|---|---|---|---|
| 0x081e4da8 | 82/103 | 3/7 | −21 |
| 0x08254a7c | 103/104 | 2/3 | −1 |
| 0x0825e8fc | 88/89 | 4/5 | −1 |
| 0x08361df4 | 103/104 | 2/3 | −1 |
| 0x0828b0ec | 10/79 | 4/5 | −69 |
| 0x082ec204 | 7/28 | 7/8 | −21 |
| 0x082eb60e | 25/35 | 2/3 | −10 |
| 0x081e61a8 | 102/104 | 2/4 | −2 |
| 0x082bd16c | 36/37 | 6/7 | −1 |

## Per-record table

| # | entry | fix branch | RS md5 | C md5 (fix text) | cave | cave_len | build | gate comp/base | fail | blocks | fn_diff | joint_ab | disposition |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | 0x0822f010 | oc-p1b | 5f94e0ce… | — (RS-only) | 0x8378b74 | 194 | NY rs=recipe-rejected c=o2 | 55/53 | 0 | 6/6 | IDENTICAL | 0 | CLEARED |
| 2 | 0x082f3108 | oc-p1d | dce7a61a… | fe65cc48… (lz) | 0x8378c38 | 394 | NY rs=json c=o2 | 55/55 | 0 | 4/4 | IDENTICAL | 0 | CLEARED |
| 3 | 0x081dbf6c | oc-p1a | b31bd686… | 9d2bfcdd… | 0x8378dc4 | 150 | NY rs=json c=o2 | 113/113 | 0 | 5/5 | IDENTICAL | 0 | CLEARED |
| 4 | 0x082131d4 | oc-p1a | 363803de… | db1e6991… | 0x8378e5c | 78 | NY rs=o3 c=o2 | 113/113 | 0 | 6/6 | IDENTICAL | 0 | CLEARED |
| 5 | 0x081f4838 | oc-p1a | 1705c242… | cc70f51b… | 0x8378eac | 84 | NY rs=json c=recipe-noop | 104/104 | 0 | 3/3 | IDENTICAL | 0 | CLEARED |
| 6 | 0x081e4da8 | oc-p1a | b404a622… | 2bc7bd28… | 0x8378f00 | 90 | NY rs=json c=o2 | 82/103 | 0 | 3/7 | IDENTICAL | 0 | FAILED — testability |
| 7 | 0x08254a7c | oc-p1b | ca11429a… | b5b7b154… (lz) | 0x8378f5c | 88 | NY rs=json c=recipe-noop | 103/104 | 0 | 2/3 | IDENTICAL | 0 | FAILED — testability |
| 8 | 0x082b99c8 | oc-p1c | db9491f9… | 348dd37f… | 0x8378fb4 | 202 | NY rs=json c=o2 | 36/36 | 0 | 4/4 | IDENTICAL | 0 | CLEARED |
| 9 | 0x0825e8fc | oc-p1b | 0a20b32e… | c4e9c7c1… (lz) | 0x8379080 | 94 | NY rs=json c=o2 | 88/89 | 0 | 4/5 | IDENTICAL | 0 | FAILED — testability |
| 10 | 0x08267e78 | oc-p1b | 50d7eb01… | 48db77bb… (lz) | 0x83790e0 | 72 | NY rs=json c=o2 | 114/114 | 0 | 5/5 | IDENTICAL | 0 | CLEARED |
| 11 | 0x0829d42c | oc-p1c | a90658d6… | 4dca04f6… | 0x8379128 | 128 | NY rs=json c=o2 | 45/45 | 0 | 7/7 | IDENTICAL | 0 | CLEARED |
| 12 | 0x081f41bc | oc-p1a | 1d41b38d… | ed70f298… | 0x83791a8 | 92 | NY rs=json c=o2 | 97/97 | 0 | 6/6 | IDENTICAL | 0 | CLEARED |
| 13 | 0x08361df4 | oc-p1d | a37707ba… | eb347671… (lz) | 0x8379204 | 70 | NY rs=json c=o2 | 103/104 | 0 | 2/3 | IDENTICAL | 0 | FAILED — testability |
| 14 | 0x082b54c4 | oc-p1c | 4e348710… | e865f8b0… | 0x837924c | 76 | NY rs=o3 c=o2 | 28/28 | 0 | 1/1 | IDENTICAL | 0 | CLEARED |
| 15 | 0x082c0948 | oc-p1c | 560bbbd5… | 39748056… | 0x8379298 | 216 | NY rs=recipe-rejected c=o2 | 21/21 | 0 | 25/25 | IDENTICAL | 0 | CLEARED |
| 16 | 0x082cacec | oc-p1c | 939b6e5b… | 0df44a20… | 0x8379370 | 102 | NY rs=json c=o2 | 79/79 | 0 | 9/9 | IDENTICAL | 0 | CLEARED |
| 17 | 0x0828b0ec | oc-p1b | ecf54049… | d5ac3c12… | 0x83793d8 | 72 | NY rs=json c=o2 | 10/79 | 0 | 4/5 | IDENTICAL | 0 | FAILED — testability |
| 18 | 0x082ec204 | oc-p1d | 93c766d3… | 460f9d97… (lz) | 0x8379420 | 176 | NY rs=json c=o2 | 7/28 | 0 | 7/8 | IDENTICAL | 0 | FAILED — testability |
| 19 | 0x082eb60e | oc-p1d | 2cf30624… | d9416e0f… (lz) | 0x83794d0 | 106 | NY rs=json c=o2 | 25/35 | 0 | 2/3 | IDENTICAL | 0 | FAILED — testability |
| 20 | 0x08357fac | oc-p1d | ec033ebe… | bc7a6d75… (lz) | 0x837953c | 138 | NY rs=json c=o2 | 22/22 | 0 | 7/7 | IDENTICAL | 0 | CLEARED |
| 21 | 0x08308ad0 | oc-p1d | 9fefe763… | 93deeccf… (lz) | 0x83795c8 | 118 | NY rs=json c=o2 | 37/37 | 0 | 8/8 | IDENTICAL | 0 | CLEARED |
| 22 | 0x081e61a8 | oc-p1a | b27ddde7… | 76c25d02… | 0x8379640 | 88 | NY rs=json c=standing | 102/104 | 0 | 2/4 | IDENTICAL | 0 | FAILED — testability |
| 23 | 0x082b08f8 | oc-p1c | de3c4cf9… | 7897f10a… | 0x8379698 | 72 | NY rs=json c=o2 | 28/28 | 0 | 1/1 | IDENTICAL | 0 | CLEARED |
| 24 | 0x082bb9d0 | oc-p1c | df1fb627… | d2864d57… | 0x83796e0 | 106 | NY rs=json c=o2 | 37/37 | 0 | 6/6 | IDENTICAL | 0 | CLEARED |
| 25 | 0x0833fa28 | oc-p1d | 291cd4a1… | ca6d49f2… (lz) | 0x837974c | 72 | NY rs=json c=o2 | 35/35 | 0 | 3/3 | IDENTICAL | 0 | CLEARED |
| 26 | 0x08222f38 | oc-p1a | 59def7ed… | decce0f9… | 0x8379794 | 98 | NY rs=o3 c=o2 | 35/35 | 0 | 6/6 | IDENTICAL | 0 | CLEARED |
| 27 | 0x082bd16c | oc-p1c | 73f2af70… | 97b8e492… | 0x83797f8 | 158 | NY rs=json c=o2 | 36/37 | 0 | 6/7 | IDENTICAL | 0 | FAILED — testability |
| 28 | 0x0820fc80 | oc-p1a | 304b0217… | 2f0f228f… | 0x8379898 | 92 | NY rs=json c=o2 | 12/12 | 0 | 5/5 | IDENTICAL | 0 | CLEARED |

(md5 prefixes above; full md5s in `p3incb/incorporation.json`. "(lz)" = fix-branch C text taken from that worktree's untracked lz cache and restored at the in-tree path.)

Note on blob vs cave_len: the gate's cand_blob_bytes exceeds cave_len for 3 cleared records (0x082131d4 102 > 78, 0x082b54c4 86 > 76, 0x08222f38 148 > 98) — the standing shard-1 finding (blob measure includes more than the audited .text fit size) applies; it was not used as a geometry verdict for any record.

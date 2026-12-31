# DERIVATION-P0A — Task OZ Phase 0-A: ranked-worklist dataset (raw)

Builder: `build_worklist.py` in this directory (sources only; nothing
rebuilt, nothing committed). Output: `oz-worklist-raw.csv`, **495 rows**
+ header, exactly the Rust ports NOT placed in v7 Artefact A.

## Population (reconciles)

- Source: `port-coverage.csv` (Task OX, in the airreps goal files;
  branch `ox-analysis`, `RESULTS-OX.md` §d) — filter
  `rust_state=ported AND placed_v7=no` → **495** (666 pool − 116 A
  in-span − 54 A relocated − 1 B-only = 495 ✓; OX §d states the same 495).

## Per-column derivation

| Column | Source |
|---|---|
| address, region, area | OX `port-coverage.csv` columns `address`, `region` (64 KiB bank), `area` |
| name | OX `name` column — **empty for all 495 rows** (ledger `name` is also null for these records; no name is recorded anywhere in the sources, none invented) |
| audio_subsystem / audio_class | OX `area`/`audio_class` (NC audio census join in OX): `yes` + class where `audio_class` non-empty (68 rows), else `no` |
| validation_state | OX `validation` column mapped to the OX §c partition: `VALIDATED*`→validated, `VALIDATED-WITH-*`→validated-with-residue, `VALIDATED (OE…)`→validated-after-fix, `FAILED (NX)`→failed-not-fixed, `NOT VALIDATED (NX-OA)`→fix-written-leg-owed, `not recorded`→no-verdict. Counts in this set: validated 452, validated-with-residue 22, validated-after-fix **0**, failed-not-fixed 17, fix-written-leg-owed 3, no-verdict 1 (= 495 ✓). Raw verdict kept in `validation_raw` |
| placed_v5 | OX `in_v5` column (NX account `in_v5_placed`): yes 54, no 441 |
| jv4_disposition | The 47 named in JV4: 42 `no-cave-fit` (RESULTS-RELOCATION-JV4 §2 rows marked REFUSED-NO-CAVE), 4 `cleared-nothing-cave-too-small` (same file, REFUSED-GATE rows 0x081fc234, 0x08256e44, 0x082864c4, 0x082afe70; RESULTS-JV4 wording "4 cave-too-small"), 1 `named-not-placed-0x0822f010` (RESULTS-JV4 §"Named non-placement"). All other 448 rows: `never-gated` (task-prescribed label: never chartered/gated for placement in JV4) |
| size_standing_B | OA `decomp/cwork/oa/oa-sizes.json` `audited_text_size` (config gcc13@-Os, standing recipe) where present; else JV4 `segment/guard-refused-recipe.json` `standing_audited`. Recorded for 329 rows |
| size_recipe_ny_B | JV4 `segment/guard-refused-recipe.json` `recipe_audited` (NY snapshot-6 recipe) — the only per-record NY-recipe compiled-size artefact found. Recorded for 46 rows (all also have standing) |
| size_source | `recorded` if either size above exists (329 rows), else `unrecorded` (166 rows) — per brief, no rebuild was done to fill these |
| census_span_B | `decomp/ledger.json` (main) `size` — stock census span, NOT a compiled size; kept separate so it is never confused with one |
| fits_inseg / fits_inseg_fragment / fit_size_used_B | Against the JV4 post-rescue fragment pool (see Disagreement 1). For the 46 JV4-named rows the JV4 verdict is authoritative (`no`; the 4 gate rows keep their assigned cave in the fragment column). For other rows with a recorded size: static best-fit of `min(recipe, standing)` against the operative fragment list; fragment column = best-fit fragment start. **This is a per-record fit check against the initial pool, not a joint packing** — the same fragment can be named for several rows; a coordinator packing pass must consume fragments sequentially. Counts: yes 106, no 223, unknown (no recorded size) 166 |
| fits_extended | Only where `fits_inseg=no`: `yes` if the fit size ≤ 660,220 B — OA Tier-2's measured erased region above the CM4 segment (RESULTS-OA, Tier-2 consolidation: "the full 278-record clean set (46,813 B) fits the measured 660,220 B erased region"). Per-record capacity check only; cumulative block size is a later phase. All 223 `no` rows are `yes` here; 272 rows blank (fits inseg or unknown) |
| rs_before_insns / rs_after_insns / insn_gain_rs | OX columns `rs_before`/`rs_after`, cross-checked cell-by-cell against `decomp/cwork/nb-benchmarks-snapshot6.csv` (`rs_before_insns`/`rs_after_insns`) — zero mismatches. rs_before present 494/495 (absent only for 0x081e672c, unmeasured per OX §f), rs_after present 449/495 (blank for the OC-77 population snapshot 6 excluded by design, per OX §e). `insn_gain_rs = rs_before − rs_after` where both present |
| oc_status | OX `oc_status` column (snapshot 6 / OC): blank 450, `oc-source-changed` 28, `pulled-by-oc` 16, `oc-pending-decision` 1 |
| tail_affected / tail_exits / tail_unknown | OC Phase-2 static census `decomp/cwork/oc/phase2-census.csv` (branch `oc-census`, commit 8204b2cb0; identical parsed content in the `oc2-wt` worktree copy — see Disagreement 5). Present for all 495 rows: affected=True 76, False 419; UNKNOWN-class exit (`exits`/`detector_notes` contains UNKNOWN) 7. Static candidate flag only — RESULTS-OC-P2-static is explicit that affected ≠ proven defect |
| coverage_state / coverage_class | Snapshot 6 `verify_before_verdict`/`verify_before_class`: ARTEFACT 76, CONFIRMED 1, blank in snapshot 6 for 418 rows (marked `not-verified-in-snapshot6`) |
| oa_refusal_subclass | OA `oa-sizes.json` `audit_subclass` where present (e.g. `bss-bearing`) |
| blocked_class | The 17 FAILED + 3 OI pulls, classified from RESULTS-OC §2/§3 and RESULTS-OI: formed-state 8 (0x081cc2ac, 0x081d014c, 0x081df6e0, 0x082d4b00, 0x08361c0c + OI's 0x08294340, 0x082aeb40, 0x081e6128), ram-callee 9 (0x0823ca1c, 0x0825d514, 0x0823cce8, 0x082827a8, 0x082deafc, 0x082dec90, 0x0833b188, 0x08309870, 0x082d901c), geometry 2 (0x08226c14 frame-geometry; 0x081d9e5c placement span overwrites live neighbour 0x081d9e68), corpus 1 (0x081dec34 — see Disagreement 4). Total 20 |
| standing_placement_refusal | `yes` only for 0x081cbf6c (OX §f: audited span overshoots its census span onto live boot-path bytes; JV4 honoured the refusal) |

## Source disagreements — flagged, not smoothed

1. **Fragment pool count.** JV4's text (RESULTS-RELOCATION-JV4 §1,
   RESULTS-JV4) states the post-rescue pool as **6,815 B in 181
   fragments, largest 118 B**. Reproducing `reloc/assign.py` from its
   actual inputs (`oa/oa-caves.json` candidate runs minus
   `reloc/assignment.json` `used_ranges`) gives 181 fragments /
   6,815 B **only before** assign.py's even-address adjustment; the
   operative list assign.py actually assigns from is **177 fragments /
   6,775 B** (largest still 118 B). `fits_inseg` here uses the
   operative (even-adjusted) list. No standalone fragment-list file
   exists in the OA/JV4 artefacts — the list is assign.py's
   construction from `oa-caves.json` + `assignment.json`, which is
   what was used.
2. **Standing size, 0x0820f2dc.** OA `oa-sizes.json` audited_text_size
   = **140 B**; JV4 `guard-refused-recipe.json` standing_audited =
   **108 B**. CSV keeps the OA value (its `size_standing_source`
   says so); the record's JV4 disposition is no-cave-fit under either
   value, so no fit verdict changes.
3. **0x0828be94.** RESULTS-RELOCATION-JV4 §2/§3 marks it
   REFUSED-JOINTBUILD (C-twin duplication), but RESULTS-JV4's final
   reconciliation and `placed-a.json` count it **placed** in Artefact
   A (relocated). It is therefore not in this 495 set; noted here
   because the two JV4 sources disagree on the record adjacent to
   this dataset.
4. **0x081dec34 blocked class.** OC's stated mechanism is a
   continuation call-model limit (the gate's call model returns the
   input r0, not the continuation's real return), which is none of
   the four prescribed classes exactly. Mapped to `corpus` as the
   nearest gate-model class and flagged here; OC §3 lists it
   separately from both of its follow-up groups.
5. **phase2-census.csv copies.** The `oc-census` branch extraction
   and the `oc2-wt` worktree file differ byte-wise (line endings);
   parsed row-by-row they are identical (7,441 rows, 0 differing
   rows). No content disagreement.
6. **Validated-after-fix is empty in this set.** OX §c's single
   validated-after-fix record, 0x082d4e24 (OE fix, OE-CHECK), is
   placed in v7 Artefact A (relocated), so the category legitimately
   has 0 rows here — not a missing-data gap.
7. **0x081e672c** (the 666th port): no ledger `.rs` reference and no
   audit verdict (OX §f); in this set it is the sole `no-verdict`
   row and the sole row with no snapshot-6 insn counts.

## Coverage summary

| Measure | Count |
|---|---|
| Rows | 495 |
| Size recorded (any) | 329 (standing 329, NY-recipe 46) |
| Size unrecorded | 166 |
| rs_before present | 494 |
| rs_after present | 449 |
| Tail flag present (phase2 row) | 495 (affected 76, UNKNOWN-class 7) |
| Blocked (17+3) | 20 |
| Audio subsystem | 68 |
| Placed in v5 | 54 |
| fits_inseg yes / no / unknown | 106 / 223 / 166 |

Token-savers: rtk 19 calls, ctx 0 calls

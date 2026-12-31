# RESULTS-OZ-P1D — Task OZ Phase 1-D: Block-5 size measurement (compile-only) + re-rank

Date: 2026-12-31. Worktree `oz-wt`, branch `oz-expansion` @ c71845eaf.
COMPILE-ONLY throughout: no daemon gate ran, nothing was placed,
no source was edited. Measurement driver `p1d/measure_sizes.py`;
per-record accounts `p1d/size-<tag>.json`; re-rank script
`rank_blocks2.py`; output `oz-worklist-measured.csv` (495 rows) +
`oz-blocks-summary-measured.json`.

## Method

Each of the 148 Block-5 records was compiled through the exact
path the OA gate uses to produce `cand_blob_bytes`:
`oa_reloc.make_relocated_compile` wrapping `fw_opt_driver_rs`
(`rust_compile` + `ft_formed._link_extract`, blob = .text +
trailing .rodata at linked offsets), with the adjudication step
omitted. Cave := the record's stock entry — blob length is
link-address independent on this path (the mod4-2 prefix is
stripped in both geometries). Config per record = the ledger
proof's chain recipe (`gcc13@-Os` class) with the OA gate's cfg
construction. Two builds per record:

- **standing**: no NY env.
- **NY snapshot-6 recipe**: all 148 records have `rs_after`
  present in snapshot 6, so all 148 got a recipe build —
  rs_recipe `o3` (73 records) → `NY_RS_OPT=3`; rs_recipe `json`
  (75 records) → `RUSTC_BOOTSTRAP=1` +
  `NY_RS_TARGET_DIR=~/workspace/airreps/ny-json-scratch`.
  `c_recipe` does not touch the Rust blob and was not applied.

## Measurement outcome

- **148 of 148 measured, both builds. 0 compile failures,
  0 still unrecorded.**
- Recipe vs standing blob: smaller 74, equal 1, larger 73
  (fit uses min(standing, recipe), the build_worklist rule).
  Fit sizes: min 4 B, median 72 B, max 3,488 B.
- Cross-check against ledger proof text: 147 of 148 proofs quote
  a Rust candidate .text size; 146 match the measured standing
  blob exactly. The one difference is explained, not a defect:
  0x081cd37e proof quotes .text only (22 B); the measured blob
  is 22 B text + 8 B .rodata = 30 B (verified in the linked
  ELF's section table), which is the `cand_blob_bytes`
  definition. 1 record's proof quotes no size.

## Re-rank (rank_blocks2.py)

Pool reconstruction and the committed Blocks 1–3 packing were
replayed inside the script and asserted: every committed
`pack_fragment` reproduced, pool state after Blocks 1–3 =
**169 fragments / 6,107 B**, largest remaining fragment
**62 B** (asserts in the script; a mismatch aborts the run).
Graduates were then classified by the unchanged `block_of`
rules with fits recomputed against that remaining pool, and
packed sequentially in gain order.

Graduate distribution (of 148):

| to block | n | note |
|---|---|---|
| 1 | 56 | all packed in-segment |
| 2 | 8 | all packed in-segment |
| 3 | 0 | both validated-with-residue records (0x081cbf6c fit 80 B, 0x0828f1a8 fit 108 B) exceed the 62 B largest remaining fragment → Block 4 |
| 4 | 84 | all via fits_inseg=no vs the remaining pool; 0 via pack-overflow |
| 5 | 0 | nothing left unmeasured |
| 6 | 0 | no Block-5 record carries a blocked/failed state |

**64 of 64 graduates classified into Blocks 1–2 actually pack
in-segment** (exactly the 64 with fit ≤ 62 B). Pool after
graduate packing: 145 fragments / 3,629 B left.

## New block totals (all 495 rows; gain = rs_before_insns, as in oz-blocks-summary.json)

| block | n | gain_insns | packed |
|---|---|---|---|
| 1 | 63 | 4,012,712 | 63 |
| 2 | 11 | 838,027 | 11 |
| 3 | 0 | 0 | 0 |
| 4 | 400 | 48,980,603 | 0 |
| 5 | 0 | 0 | 0 |
| 6 | 21 | 1,082,081 | 0 |

Non-Block-5 rows are byte-identical to oz-worklist-ranked.csv
(verified field-by-field in the run's checks: 0 changed rows).

Skipped: no gating of the 64 newly packed graduates (that is
the next phase's work, at the pack_fragment caves recorded in
oz-worklist-measured.csv); no C-leg sizes (the worklist fit
rule consumes the Rust blob only).

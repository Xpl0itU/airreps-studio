# RESULTS-OZ-P0 — ranked worklist for the 495 unplaced Rust ports

Task OZ Phase 0. Sources: RESULTS-OX.md + port-coverage.csv (branch ox-analysis),
RESULTS-JV4.md + jv4 artefacts, snapshot 6, OC Phase-2 census, OA/JV4 cave data.
Dataset: `oz-worklist-raw.csv` (495 rows, derivation in DERIVATION-P0A.md),
ranked: `oz-worklist-ranked.csv` (builder `rank_blocks.py`, counts in
oz-blocks-summary.json). Tooling recon: TOOLING-P0B.md.

## Population reconciliation

495 = 666 ports − 170 in v7 A − 1 in B only. In-set validation: validated 452,
validated-with-residue 22, failed-not-fixed 17, fix-written-leg-owed 3,
no-verdict 1. placed_v5 = 54. JV4-named = 47 (42 no-cave-fit, 4 cave-too-small,
0x0822f010); the other 448 were never put through any placement gate.

## Ordering rule

Safety gradient first, gain inside the gradient. A record's block is decided by,
in order: (1) blocked class or non-validated state → Block 6 (testability work,
Phase 2); (2) compiled size unrecorded → Block 5 (measure, then re-rank);
(3) no in-segment cave fit → Block 4 (extended-segment block build);
(4) validated-with-residue → Block 3; (5) validated with an open tail-class
question → Block 2 (the new asm leg is decisive there); (6) validated, tail
clean, fits → Block 1. Inside a block, records order by executed-instruction
weight (snapshot 6 `rs_before`), heaviest first — that is the gain the firmware
spends time in. Cave assignment for Blocks 1–3 is a sequential best-fit packing
against JV4's operative fragment pool (177 fragments, 6,775 B, largest 118 B —
DERIVATION-P0A disagreement #1: JV4's text figure 181/6,815 is the pre-adjustment
list; the operative list is used here).

## Blocks

| Block | n | Gain (insns) | Audio | Content |
|---|---|---|---|---|
| 1 — validated, tail-clean, in-seg fit | 7 | 1,147,639 | 0 | all 7 pack |
| 2 — validated, tail question open, in-seg fit | 3 | 3,256 | 0 | all 3 pack |
| 3 — validated-with-residue, in-seg fit | 0 | 0 | 0 | empty: no residue record fits in-seg at a recorded size |
| 4 — validated/residue, extended segment only | 316 | 36,590,283 | 6 | incl. 0x0822f010 (194 B) and all pack-overflow |
| 5 — size unrecorded, measure first | 148 | 16,090,164 | 59 | graduates re-rank into 1–4 |
| 6 — Phase 2 testability classes | 21 | 1,082,081 | 3 | 17 failed-not-fixed + 3 leg-owed + 1 no-verdict; blocked_class: formed-state 8, ram-callee 9, geometry 2, corpus 1 (0x082d4b00 and 0x081e672c in this block) |

Total gain weight of the 495: 54,913,423 insns (rs_before basis).

## Execution order (Phase 1–2)

B1 → B2 (10 records, in-segment, production daemon) → B5 measurement
(compile-only size pass, no gating) → B4 as ONE extended-segment block build
(B5 graduates + pack-overflow join) → B6 with OY's formed-state/RAM tooling as
it lands → Phase 3 candidate. Rationale: the in-segment pool is nearly
exhausted (largest fragment 118 B), so most remaining gain (Block 4+5 =
52.7M of 54.9M insns) is extended-segment or unmeasured; the maintainer's
gain-per-risk order is honoured by taking the 10 zero-new-risk in-segment
records first and measuring before building.

## The asm leg (new porting rule, operationalised)

TOOLING-P0B §4 is decisive: the standing relocated gate compares stock bytes
executed in the pair model against the candidate — there is no direct
C-vs-Rust leg and no disassembly-derived reference. OZ therefore adds, per
record, a static asm audit: stock disassembly of the record's span reduced to
a checklist (exit forms and tail targets, TBB/TBH dispatch tables and their
bytes, register-indirect targets, literal-pool loads, callee set) checked
against the C twin and the Rust port. Any asm-vs-C disagreement is recorded
as a C-side finding and fixed C-first under the standing rules before the
port is re-checked. Gate acceptance per record (NX-OI form): relocated gate
exact-hold AND fn_diff IDENTICAL AND joint_fail(a+b) == 0 AND asm audit clean.

## Carried disagreements (from DERIVATION-P0A, unresolved by design)

0x0820f2dc size 140 B (OA) vs 108 B (JV4) — fit unchanged. 0x0828be94 placed
per JV4, REFUSED-JOINTBUILD per RESULTS-RELOCATION-JV4 — not in this set.
0x081dec34 blocked_class mapped to `corpus` (mechanism is a continuation
call-model limit). Fragment pool: operative 177/6,775 B used throughout.

Token-savers: rtk 6 calls, ctx 0 calls

# Task IJ7 — C-byte readability rewrite, batch 2

Batch 1 (IJ5) restated 150 of 363 C-byte records to C-semantic.
This batch attempts the next 150: IJ5's 56-record reproducing
surplus first (baselines already measured; one surplus baseline,
0x082961e2, smoke-verified by a fresh fw-opt run before use —
reproduced IJ5's stored figures exactly, 35/0, 1/1, C-byte), then
94 fresh records drawn from the 144 never-drawn eligible records.
All variants follow IJ/IJ5's rules verbatim, including the
2026-12-28 proper-naming rule; entry names held as-is (tranche IS
owns rename mechanics — no IS naming standard had landed in the
tree when this batch ran; RESULTS-IS.md absent).

## 1. Population recount

Main ledger rows with `c_conversion.form == "C-byte"` after IJ5's
integration: **213** (matches the brief). Of those, 8 have sources
under `src/reference/` → excluded (`ij7/reference-excluded.json`).
**Eligible: 205** = 56 IJ5 surplus + 144 never drawn + IJ5's 2 true
baseline exclusions + IJ5's 3 route-refused (the last five are
standing non-attempts, §3).

## 2. Fresh baselines (144 never-drawn records)

The fw-opt binary route's detached job processes were killed
twice by this box's session cleanup (four parallel jobs, then two
detached fill jobs; 27 binary-route rows survive in
`ij7/base-table-*.json` and are used as-is). The remaining 117
baselines were measured through the direct fw-opt driver route on
the shipped sources — the same gi_formed chain IJ5 used for its
one driver-route baseline and for all variant adjudications —
resumable chunks, figures in `ij7/driver-base.json`. No verdict in
this batch rests on a killed run: every baseline used is a
completed per-record result read back from disk.

Outcomes over the 144:

| outcome | count |
|---|---|
| C-byte standing reproduced outright | 134 |
| Tier-exception class (below) | 6 |
| True baseline exclusion (below) | 1 |
| Route-refused (below) | 3 |
| **Total** | **144** |

**Tier-exception class (6 records: 0x08283306, 0x082832fc,
0x0820e4aa, 0x082914c4, 0x0826bbac, 0x082786cc).** Same class as
IJ5's 20: full formed figures but the baseline verdict reads
C-semantic because the candidate carries undefined `ext_` symbols
and the standalone section compile cannot claim byte identity.
Verified mechanically per record (`cprobe.compile_obj` +
`undefined_symbols` over the shipped source, run inside
`ij7/classify.py`). Four of the six (0x08283306, 0x082832fc,
0x0820e4aa, 0x082914c4) fell inside the 94-record attempt cutoff
and were attempted and kept, with the tier note in their payload
proof texts; the other two (0x0826bbac, 0x082786cc) fell beyond
the cutoff and sit in the batch-3 surplus with baselines measured.

**True baseline exclusion (1): 0x082ba8f8.** Full figures
(22 comparable, 0 failures, 1/1 blocks) but byte identity does not
hold under the recorded build and the candidate carries NO
undefined symbols; its ledger proof is an emulator differential,
not a byte-compare proof. Standing untouched; figures in
`ij7/fresh-classes.json`.

**Route-refused (3): 0x08274398, 0x0828bc24, 0x08238184.**
Verified on both routes: the driver route errors and a binary-route
job (`ij7/base-job-h.json`) produced no rows for any of them.
0x08274398 (`void` fn, struct-pointer parameter) and 0x0828bc24
(`int` fn, `void *` parameter) have entry signatures outside the
chain's derivation forms; 0x08238184 is an llvm-et@-Os record whose
build the driver route's standing config rejects (GCC-only flags
passed to clang). Standings untouched; per-record reasons in
`ij7/route-refused.json`.

## 3. Attempt set and gate

Attempt set: the 56 surplus records, then reproducing fresh
records (outright + tier-exception) in stratified draw order
(seed 20270104) to a total of 150. The remaining 46 reproducing
fresh records were not attempted and form the surplus for a
future batch.

Gate (IJ5's, verbatim): a rewrite KEEPS only on an exact hold of
the baseline's figures — same comparable count, 0 failures,
blocks_covered ≥ baseline, blocks_total equal — proven at the
C-semantic tier (variant formed_verdict == 'C-semantic'). Variant
adjudication ran through the direct driver route (symbol from
argv; no tree swapping), as in IJ5.

**Result: 150 attempted, 150 KEEP, 0 discards.** Every variant
held its baseline's figures exactly. Gate applied mechanically by
`ij7/final_gate.py` over the raw tables; a 15-record random sample
of keeps was re-derived from the raw chunk files by an independent
script (`ij7/finish.py`) with zero mismatches.

Of the 150 keeps:
- **144 compile byte-identical in fact** (payload still restates
  them C-semantic per the direction, fact noted in each proof
  text). 6 differ in compiled bytes: five are ext_-carrying
  wrappers whose standalone sections carry relocation placeholders
  (byte-delta 0 each), and 0x08364cc4 grows +2 B under its own
  recipe and is not segment-placed.
- Byte deltas (variant .text − stock span, per-record driver
  recipes): net **+2 B** over the 150 keeps.
- **58 are segment-placed**; the built segment is nevertheless
  bit-for-bit unchanged (see §gates (e)).
- **5 are tier-exception-class keeps** (1 surplus + 4 fresh;
  proof texts carry the baseline-tier note).

## 4. Proper naming (maintainer rule, 2026-12-28 06:21)

Parameter accounting over the 150 records (600 parameters),
measured mechanically from the staged variants
(`ij7/param-names.json`):

| class | count |
|---|---|
| Renamed to a supportable role name | 128 |
| Neutral (kept aN), used in the body | 20 |
| Neutral (kept aN), never read in the body | 452 |

Every neutral-used parameter sits in one of the 5 wrapper/
forwarding records (0x08297fa0, 0x08283306, 0x082832fc,
0x0820e4aa, 0x082914c4 — each forwards its arguments to a single
ext_ callee, verified mechanically, `ij7/param-wrapper-records.json`),
where the parameter's role belongs to the callee's ABI. Every
parameter that participates in its own function's data flow
carries a role name. Cross-check: the style metrics' residual
temp-identifier count after the rewrite is 472, exactly the
neutral parameter count (20 + 452).

## 5. Style metrics (IJ's definitions, IJ5's symbol-aware finder)

Over the 150 keeps, shipped source → rewrite:

| metric | before | after |
|---|---|---|
| lines | 1,020 | 852 |
| gotos | 22 | 0 |
| casts | 410 | 401 |
| distinct locals | 738 | 642 |
| temp-style identifiers | 660 | 472 (all counted neutral params) |

## 6. Remaining C-byte population

213 − 150 restated = **63 records still stand C-byte**: 46
eligible reproducing records with baselines already measured
(the batch-3 surplus), 8 reference-excluded, IJ5's 2 baseline
exclusions + 3 route-refused, and this batch's 1 baseline
exclusion + 3 route-refused. The 9 standing non-reproducing
records (2 + 3 + 1 + 3 across both batches, plus the 8
reference-excluded) are named in `ij5/baseline-excluded.json`,
`ij5/route-refused.json`, `ij7/fresh-classes.json` and
`ij7/route-refused.json`; all standings untouched.

## 7. Throughput

Surplus variants were gated at the start (56 records). Fresh
baselines: 117 driver-route records at ≈ 8.5 s/record in
resumable chunks (27 more from the binary route before it was
abandoned). Fresh variant adjudication: 94 records in ≈ 13 min
of chunk wall time under contention with IJ6/IS/IR3. The batch's
wall clock also absorbed a service restart and the baseline-route
recovery in §2; no figure in this report rests on either killed
run.

## §gates (Ship-It)

(a) **Promotion headers vs raw chain output:** the payload's 150
proof texts are generated from the gate's keeps table, which is
built from the raw base/var tables; a 15-record random sample was
re-derived from the raw chunk files by an independent script,
zero mismatches. Every tier-exception keep carries its mechanism
note.
(b) **Counts re-derived from raw files:** population 213/205/8
recounted from the ledger at start; draw/baseline/attempt/keep
counts all computed from the artefact JSONs by script
(`select.py`, `classify.py`, `final_gate.py`, `finish.py`).
(c) **Staged sources syntax-checked as a set:** all 150 staged
sources pass `arm-none-eabi-gcc -fsyntax-only` under gcc13 AND
gcc15 (0 failures each). Staged file == variant file for all 150
keeps (sha-256 compared at staging).
(d) **Name scrub:** 0 hits over the staged sources, the variants
and the payload.
(e) **Segment confinement with sources staged:** PASS
(`build_segment.py --model 865 --baseline custom` on the staged
tree; `ij7/confinement.log`). Built sha256 **unchanged**:
3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148,
`confinement_pass: true`, and the report's
`span_adjustments_census_to_section` holds only the one
pre-existing entry (0x81ca180) — none of the 150 IJ7 records. So
although 58 keeps are segment-placed, at the segment build's own
compile every rewritten source produces section bytes identical
to the source it replaced, and the built segment is bit-for-bit
the standing build. No .CUSTOM package was built or published.

Artefacts: `decomp/cwork/ij7/` (population, surplus, draw-order,
base jobs/tables, driver-base, fresh-classes, route-refused,
attempt, variants/, before/, keeps.json, discards.json,
param-names.json, style-metrics.json, gate/finish scripts).
Payload: `decomp/cwork/adjudication-ij7.json` (150 entries, form
C-semantic restated in the proof text per the merge convention).
The ledger was not touched; the parent integrates.

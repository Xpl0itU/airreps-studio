# Task IJ5 — C-byte readability rewrite, batch 1

Maintainer direction (2026-12-28): "Rewrite c-byte too." The trade is
accepted by him: a rewrite re-proves only to C-semantic, so each keep
relinquishes its byte identity for readability. Mid-batch the
maintainer added the proper-naming rule (2026-12-28 06:21): variables
AND entry parameters get proper role names derived from the data flow
wherever supportable; entry names hold as-is (a separate tranche, IS,
proves rename mechanics). All IJ5 variants follow the naming rule;
see §5.

## 1. Population recount

Main ledger rows with `c_conversion.form == "C-byte"`: **363**
(matches IJ's count). Of those, 8 have sources under
`src/reference/` → excluded (`ij5/reference-excluded.json`).
**Eligible: 355.** The boot track's 9 C-byte rows live in
`ledger-bootregion.json` — a separate ledger, OUT of scope.

Size buckets (census span): XS ≤ 8 B = 280, S 9–24 B = 62,
M 25–64 B = 13. No C-byte row exceeds 64 B.

## 2. Draw and baselines

Stratified draw by size bucket, seed 20261231: **211 records**
(XS 166 / S 37 / M 8). Baselines measured live via fw-opt for every
drawn record at the record's own build (build = first compiler token
in the ledger proof text, else gcc13@-Os; drawn builds: gcc13@-Os
202, gcc15@-Os 7, gcc13@-O1 1, llvm-et@-Os 1).

Outcomes over the 211 drawn:

| outcome | count |
|---|---|
| C-byte standing reproduced outright | 185 |
| Tier-exception class (below) | 20 |
| Reproduced via the direct driver route (void entry) | 1 |
| True baseline exclusions (below) | 2 |
| Route-refused (below) | 3 |
| **Total drawn** | **211** |

(207 baselined through the binary route + 3 route-refused + 1
driver-route = 211; the 207 split into 185 reproduced outright and
22 standing-mismatches, which the mechanical undefined-symbol check
then split into the 20 tier-exceptions and the 2 true exclusions.
Reproducing total = 185 + 20 + 1 = 206 = 150 attempted + 56
surplus. Per-address truth is in `ij5/base-table-*.json` +
`ij5/driver-base.json`.)

**Tier-exception class (20 records).** The candidate carries
undefined `ext_` symbols; fw-opt's standalone section compile cannot
claim byte identity (documented caveat: byte identity requires no
undefined symbols), so the baseline verdict reads C-semantic despite
full formed figures (0 failures, full blocks). Verified mechanically
per record (`cprobe.compile_obj` + `undefined_symbols` over the
shipped source): all 20 carry at least one undefined `ext_` symbol.
Their byte identity rests on the records' original linked proofs.
These records were attempted; 19 of the 20 are in the attempt set
and all 19 kept (the 20th is in the surplus).

**True baseline exclusions (2): 0x082d9650, 0x082eb4c8.** Full formed
figures, but byte identity does not hold under the recorded build
and the candidates carry NO undefined symbols; their ledger proofs
are emulator differentials, not byte-compare proofs, so fw-opt
cannot certify the C-byte baseline. Recipe-sensitivity treatment:
standings untouched, figures in `ij5/baseline-excluded.json`.

**Route-refused (3): 0x0829548c, 0x08303ab0, 0x083046e8.** Entry
signatures outside the chain's derivation forms (pointer/struct
parameter; float leaves of the FP_HARD class). Standings untouched,
listed in `ij5/route-refused.json`.

## 3. Chain fix (prerequisite, landed first)

fw-opt's batch route and `gi_formed.adjudicate_sized` refused
descriptive-symbol sources (IB §6 class): the derivation honoured
only `fn_<addr>`/`func_<addr>` definitions, so all descriptive C-byte
sources failed with "section.text.fn_<addr> empty after VMA link".
Fix in `decomp/cwork/tools/gi_formed.py` (commits ac601a72 +
e7ee9bd1): a fallback that fires ONLY when the fn_/func_ pattern does
not match — honour the definition whose name ends `_<addr:08x>` with
the `(uint32_t a0…` signature or void return. Strictly additive.
Smoke-verified: 0x081cb184 baseline reproduces C-byte (28 cmp, 0 f,
3/3); regression record 0x082afe70 reproduces IJ's figures exactly.

A second relaxation (commit 10050e02) followed the proper-naming
rule: both derivation patterns now accept any first-parameter NAME
(`\(uint32_t \w+`); a0-style sources derive identically (regression:
0x081cb184 baseline still C-byte 28/0/3/3). Because the fw-opt
binary's own entry finder still anchors on the literal name `a0`,
IJ5 variant adjudication ran through the direct driver route
(symbol from argv; the driver adjudicates the variant file at its
own path — no tree swapping). Baselines used the binary route on
the shipped (a0-style) sources.

## 4. Gate and results

Gate (the brief's, tier clause as written): a rewrite KEEPS only on
an exact hold of the baseline's figures — same comparable count,
0 failures, blocks_covered ≥ baseline, blocks_total equal — proven
at the C-semantic tier (variant formed_verdict == 'C-semantic').

Attempt set: the first 150 reproducing records in pool order
(reproducing = outright reproduction, tier-exception class, or the
driver-route record). The remaining 56 reproducing records are the
surplus (`ij5/surplus.json`), carried to batch 2 untouched.

**Result: 150 attempted, 150 KEEP, 0 discards.** Every variant held
its baseline's figures exactly. Gate applied mechanically by
`ij5/final_gate.py` over the raw tables; a 12-record random sample
of keeps was re-derived from the raw chunk files with zero
mismatches.

Of the 150 keeps:
- **128 compile byte-identical in fact** (the rewrite changed only
  the header, names, or expression forms the compiler folds to the
  same bytes). Their payload entries are still restated C-semantic
  per the direction, with the fact noted in the proof text.
- **22 differ in compiled bytes** from the stock span.
- **122 are segment-placed** — their keeps change the built segment
  (see §gates (e)).
- **19 are tier-exception-class keeps** (proof text carries the
  baseline-tier note).

Byte deltas (variant .text − stock span, measured by the driver
route at each record's own recorded build recipe): total **+4 B**
over the 150 keeps; 147 unchanged in size, 2 grow (0x0827c5ae +2,
0x08284138 +4), 1 shrinks (0x081cb184 −2). These are standalone
per-record recipe measurements; at the segment build's own compile
the same sources produce byte-identical sections (see §gates (e)).

## 5. Proper naming (maintainer rule, 2026-12-28 06:21)

Applied to all 150 attempt variants before gating (the first
variant batch run under the old a0–a3 style was killed before any
record was gated; one mid-swap source, 0x081cb184, was restored
byte-exact from the pre-run snapshot).

Parameter accounting over the 150 records (600 parameters),
measured mechanically from the shipped variants
(`ij5/param-names.json`):

| class | count |
|---|---|
| Renamed to a supportable role name | 111 |
| Neutral (kept aN), used in the body | 64 |
| Neutral (kept aN), never read in the body | 425 |

Every neutral-used parameter sits in a wrapper/forwarding record,
where the parameter's role belongs to the callee's ABI and cannot be
established from this function's own data flow (16 records, listed
in `ij5/param-names.json`). Every parameter that participates in
this function's own data flow carries a role name (obj, value, str,
head, key, node/slot/mode, src/dst, x, val/sub, lo/hi, ptr/size, …).
Local variables follow the same rule (IJ's discipline, extended):
register temporaries from the renders were renamed from their data
flow (diff/carry/neg, stored byte/word, node, …).

Cross-check: the style metrics' residual temp-identifier count
after the rewrite is 489, exactly the neutral parameter count
(64 + 425) — the only aN-shaped identifiers left in the rewritten
bodies are the counted neutral parameters.

Entry names: held as-is for this batch, per the rule (tranche IS
proves rename mechanics separately).

## 6. Style metrics (IJ's definitions, symbol-aware span finder)

Over the 150 keeps, shipped source → rewrite:

| metric | before | after |
|---|---|---|
| lines | 911 | 743 |
| gotos | 17 | 0 |
| casts | 222 | 141 |
| distinct locals | 738 | 680 |
| temp-style identifiers | 663 | 489 (all counted neutral params) |

## 7. Remaining C-byte population

363 total − 150 restated = **213 records still stand C-byte**:
205 eligible (56 reproducing surplus + 144 never drawn + 2 baseline
exclusions + 3 route-refused) and 8 reference-excluded. Batch 2 can
start from the 56-record surplus (baselines already measured) plus a
fresh draw over the 144.

## 8. Throughput

Wall-clock ≈ 2.4 h end-to-end for the batch, including baselines
for 211 drawn records, the chain fix, the naming-rule rework of all
variants mid-batch, and 150 variant adjudications. Gate-only rate
on the driver route ≈ 85 records/h (tiny records; the daemon is
shared with a concurrent tranche).

## §gates (Ship-It)

(a) **Promotion headers vs raw chain output:** the payload's 150
proof texts are generated from the gate's keeps table, which is
built from the raw base/var tables; a 12-record random sample was
re-derived from the raw chunk files, zero mismatches. Every
tier-exception keep carries its mechanism note.
(b) **Counts re-derived from raw files:** population 363/355/8
recounted from the ledger at start; draw/baseline/attempt/keep
counts all computed from the artefact JSONs by script
(`final_gate.py`, `ij5_metrics.py`, parameter accounting script).
(c) **Staged sources syntax-checked as a set:** all 150 staged
sources pass `arm-none-eabi-gcc -fsyntax-only` under gcc13 AND
gcc15 (0 failures each). Name scrub: 0 hits over the staged set.
(d) **Name scrub:** see (c).
(e) **Segment confinement with sources staged:** PASS
(`build_segment.py --model 865 --baseline custom` on the staged
tree, run twice including once from a deleted build directory;
`confinement.log`/`confinement2.log`). Built sha256 **unchanged**:
3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148,
`confinement_pass: true`, and the report's
`span_adjustments_census_to_section` holds only the one pre-existing
entry (0x81ca180) — none of the 150 IJ5 records. So although 122 of
the keeps are segment-placed and 22 of them differ by a few bytes
under their per-record driver recipes, at the segment build's own
compile every rewritten source produces section bytes identical to
the source it replaced, and the built segment is bit-for-bit the
standing build. The brief's expectation that placed keeps would
move the sha does not materialise for this batch; the fact is
recorded here rather than the expectation. No .CUSTOM package was
built or published. (Two earlier build attempts failed on shared
resources — a full /tmp tmpfs and a cluster object being rewritten
by a concurrent tranche's fw-opt run; both are environmental, and
the passing runs above are on the final staged tree.)

Artefacts: `decomp/cwork/ij5/` (population, pool, attempt, surplus,
base/var tables, driver tables, variants/, before/, keeps.json,
discards.json, param-names.json, style-metrics.json, gate scripts).
Payload: `decomp/cwork/adjudication-ij5.json` (150 entries, form
C-semantic restated in the proof text per the merge convention).

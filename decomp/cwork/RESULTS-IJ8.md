# Task IJ8 — C-byte readability rewrite, final batch

Batches 1–2 (IJ5, IJ7) restated 300 of 363 C-byte records to
C-semantic. This batch attempts the remaining 46 reproducing
records — IJ7's batch-3 surplus, baselines already measured by
IJ7 — and closes the C-byte rewrite programme. All variants
follow IJ/IJ5/IJ7's rules verbatim, including the 2026-12-28
proper-naming rule; entry names held as-is (tranche IS owns
rename mechanics — no IS naming standard had landed in the tree
when this batch ran; RESULTS-IS.md absent).

## 1. Attempt set and baseline smoke-verify

Attempt set: the 46 reproducing records of IJ7's fresh draw that
fell beyond its 94-record attempt cutoff (draw-order minus
fresh-attempt minus IJ7's 4 fresh non-reproducing records),
recomputed from `ij7/draw-order.json`, `ij7/fresh-attempt.json`,
`ij7/fresh-classes.json` and `ij7/route-refused.json`. It
includes the 2 unattempted tier-exception records (0x0826bbac,
0x082786cc). Baselines are IJ7's measured figures (binary-route
base tables + `ij7/driver-base.json`), carried in
`ij8/attempt.json`.

Smoke-verify (IJ7's precedent): one stored baseline, 0x081e458c,
was re-measured by a fresh fw-opt binary-route run before the
rest were relied on (`ij8/smoke-job.json` / `ij8/smoke-table.json`).
It reproduced IJ7's stored figures exactly: C-byte, 35
comparable, 0 failures, 1/1 blocks, 4 B cand_text, byte-identical,
standing_match true.

## 2. Gate and results

Gate (IJ5's, verbatim): a rewrite KEEPS only on an exact hold of
the baseline's figures — same comparable count, 0 failures,
blocks_covered ≥ baseline, blocks_total equal — proven at the
C-semantic tier (variant formed_verdict == 'C-semantic'). Variant
adjudication ran through the direct driver route (symbol from
argv; no tree swapping), as in IJ5/IJ7.

**Result: 46 attempted, 46 KEEP, 0 discards.** Every variant held
its baseline's figures exactly. Gate applied mechanically by
`ij8/final_gate.py` over the raw tables; a 12-record random
sample of keeps was re-derived from the raw chunk files by an
independent script (`ij8/finish.py`) with zero mismatches.

Of the 46 keeps:
- **44 compile byte-identical in fact** (payload still restates
  them C-semantic per the direction, fact noted in each proof
  text). The 2 that differ are the tier-exception wrappers
  (0x0826bbac, 0x082786cc): their standalone sections carry
  relocation placeholders for the ext_ callee, byte-delta 0 each.
- Byte deltas (variant .text − stock span, per-record driver
  recipes): net **0 B** over the 46 keeps.
- **2 are tier-exception-class keeps** (0x0826bbac, 0x082786cc;
  proof texts carry the baseline-tier note).
- At least 8 keeps are segment-placed (7 carried by IJ7's
  binary-route base rows, plus 0x081e458c per the smoke table;
  the driver-base rows do not carry the placement flag). The
  built segment is nevertheless bit-for-bit unchanged (see
  §gates (e)).

## 3. Proper naming (maintainer rule, 2026-12-28 06:21)

Parameter accounting over the 46 records (184 parameters),
measured mechanically from the staged variants
(`ij8/param-names.json`):

| class | count |
|---|---|
| Renamed to a supportable role name | 24 |
| Neutral (kept aN), used in the body | 8 |
| Neutral (kept aN), never read in the body | 152 |

Every neutral-used parameter sits in one of the 2 wrapper/
forwarding records (0x0826bbac, 0x082786cc — each forwards its
arguments to a single ext_ callee, verified mechanically,
`ij8/param-wrapper-records.json`), where the parameter's role
belongs to the callee's ABI. Every parameter that participates
in its own function's data flow carries a role name (value for
the 16 identity leaves, obj/value for the field leaves). The
batch is dominated by constant-return and identity leaves, whose
parameters are never read; that is why the neutral-unused count
is high. Cross-check: the style metrics' residual temp-identifier
count after the rewrite is 160, exactly the neutral parameter
count (8 + 152).

## 4. Style metrics (IJ's definitions, IJ7's symbol-aware finder)

Over the 46 keeps, shipped source → rewrite:

| metric | before | after |
|---|---|---|
| lines | 196 | 194 |
| gotos | 0 | 0 |
| casts | 11 | 12 |
| distinct locals | 193 | 192 |
| temp-style identifiers | 187 | 160 (all counted neutral params) |

The population is 2–8 B leaves that were already near-minimal C;
the rewrite's work here is the header, the role names and the
register-local cleanup in the two arithmetic leaves (the one
added cast is the uintptr_t in 0x08346df4's pointer arithmetic,
matching IJ7's field-access form).

## 5. C-byte programme — closing statement

Final population accounting over the 363 main-ledger C-byte
records the programme started with (IJ §8 / IJ5 §1):

| outcome | count |
|---|---|
| Rewritten and restated C-semantic (IJ5 150 + IJ7 150 + IJ8 46) | **346** |
| Standing C-byte, reference-excluded (sources under `src/reference/`) | 8 |
| Standing C-byte, true baseline exclusions | 3 |
| Standing C-byte, route-refused | 6 |
| **Total** | **363** |

The 17 standing records, by class (all standings untouched):

- **Reference-excluded (8):** 0x081e4488, 0x081fae8c,
  0x08235c6c, 0x082423f8, 0x0828329a, 0x082961d6, 0x082d55d0,
  0x0833d9d2 — sources live under `src/reference/` (raw reference
  renders), out of the rewrite population by the programme's
  standing exclusion (`ij7/reference-excluded.json`).
- **True baseline exclusions (3):** 0x082d9650, 0x082eb4c8
  (IJ5), 0x082ba8f8 (IJ7) — full formed figures, but byte
  identity does not hold under the recorded build and the
  candidates carry no undefined symbols; their ledger proofs
  are emulator differentials, not byte-compare proofs, so
  fw-opt cannot certify the C-byte baseline a rewrite must hold
  (`ij5/baseline-excluded.json`, `ij7/fresh-classes.json`).
- **Route-refused (6):** 0x0829548c, 0x08303ab0, 0x083046e8
  (IJ5: entry signatures outside the chain's derivation forms —
  pointer/struct parameter; FP_HARD float leaves) and
  0x08274398, 0x0828bc24, 0x08238184 (IJ7: struct-pointer and
  `void *` parameters; one llvm-et@-Os record whose build the
  driver route's standing config rejects), verified on both
  routes (`ij5/route-refused.json`, `ij7/route-refused.json`).

Of the 346 rewritten records, the overwhelming majority still
compile byte-identical in fact (128/150 in IJ5, 144/150 in IJ7,
44/46 here — 316 of 346); the rest differ by a few bytes under
their per-record recipes, and at the segment build's own compile
every batch left the built segment bit-for-bit unchanged (sha
3996c307… after each batch, §gates (e) here). The C-byte
population is now closed: every record that the chain can
certify has been rewritten under the maintainer's direction,
and the 17 that stand do so for a named, measured reason. The
boot track's 9 C-byte rows live in `ledger-bootregion.json` — a
separate ledger, untouched by this programme.

## 6. Throughput

Variant adjudication: 46 records in ≈ 3 min of chunk wall time
(4 parallel driver-route chunks) under contention with IJ6/IS/
IR4. Baselines were carried from IJ7 (one fresh smoke re-run).
No figure in this report rests on a killed or partial run: every
variant row used is a completed per-record result read back from
disk (the shell wrapper's exit-1 was its final `tail` invocation,
after all four chunks had written complete logs).

## §gates (Ship-It)

(a) **Promotion headers vs raw chain output:** the payload's 46
proof texts are generated from the gate's keeps table, which is
built from the raw base/var tables; a 12-record random sample
was re-derived from the raw chunk files by an independent
script, zero mismatches. Both tier-exception keeps carry their
mechanism note.
(b) **Counts re-derived from raw files:** population 363/346/17
recounted across the IJ5/IJ7/IJ8 artefacts; attempt set
recomputed from IJ7's draw/attempt/class files; gate counts
computed from the artefact JSONs by script (`final_gate.py`,
`finish.py`).
(c) **Staged sources syntax-checked as a set:** all 46 staged
sources pass `arm-none-eabi-gcc -fsyntax-only` under gcc13 AND
gcc15 (0 failures each). Staged file == variant file for all 46
keeps (sha-256 compared at staging).
(d) **Name scrub:** 0 hits over the staged sources, the variants
and the payload.
(e) **Segment confinement with sources staged:** PASS
(`build_segment.py --model 865 --baseline custom` on the staged
tree; `ij8/confinement.log`). Built sha256 **unchanged**:
3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148,
`confinement_pass: true`, and the report's
`span_adjustments_census_to_section` holds only the one
pre-existing entry (0x81ca180) — none of the 46 IJ8 records. So
although at least 8 keeps are segment-placed, at the segment
build's own compile every rewritten source produces section
bytes identical to the source it replaced, and the built
segment is bit-for-bit the standing build. No .CUSTOM package
was built or published.

Artefacts: `decomp/cwork/ij8/` (attempt, smoke job/table, before/,
variants/, driver-var tables + run logs, keeps.json,
discards.json, param-names.json, param-wrapper-records.json,
style-metrics.json, gate/finish/metrics scripts, confinement.log).
Payload: `decomp/cwork/adjudication-ij8.json` (46 entries, form
C-semantic restated in the proof text per the merge convention).
The ledger was not touched; the parent integrates.

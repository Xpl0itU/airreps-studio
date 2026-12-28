# RESULTS — Task IJ4: readability rewrite scale-up, batch 3

Date: 2026-12-28. Tree: fork-rewrite, branch main. Method: IJ's verbatim
rewrite rules and exact-hold gate, IJ2's batch method and §5 lessons,
IJ3's §6 lessons. Adjudication only via fw-opt / the wired daemon chain.
All figures below are re-derived from the raw fw-opt tables in
`decomp/cwork/ij4/`.

## 1. Outcome

**150 attempted → 149 KEEP, 1 DISCARD, 0 skipped.**

- Attempt set, in order: (1) IJ3's 26 baselined-but-unattempted
  reproducing records — **26 KEEP, 0 discard**; (2) the first 124
  reproducing records of a fresh stratified draw — **123 KEEP,
  1 discard**.
- Cumulative readability programme: 336 (IJ 55 + IJ2 140 + IJ3 141)
  + 149 = **485 of 6,870 C-semantic** rewritten and re-proven.
- Census unchanged: S865 **7,238 in C of 11,228 active (64.5%)**, 422
  dissolved. This batch restates standings only
  (`adjudication-ij4.json`, 149 PROMOTE restatements). The C-byte
  population (363) remains untouched per IJ §1; the trade-off decision
  is still the maintainer's.

## 2. Selection and baselines

- Eligible pool: IJ2's definition (ledger C-semantic, shipped source,
  not `src/reference/`, not `src/boot/`, span ≥ 40 B, `fn_`/`func_`
  entry) = 3,263 records, minus all records drawn by IJ (75), IJ2
  (210) and IJ3 (170 + its 25 surplus head) = **2,883 never-baselined
  eligible remaining** at batch start, all class regsim
  (`ij4/population.json`).
- Leftover 26 derived mechanically: IJ3 reproducing (151) minus IJ3
  attempt-drawn (125), in IJ3 pool order (`ij4/leftover.json`; the
  derivation asserts the count in code). Their baselines were
  extracted verbatim from IJ3's raw base tables (all 26
  `standing_match: true`); a fresh fw-opt baseline re-run of
  0x081ed7f0 reproduced the extracted figures field-for-field
  (C-semantic, 104 cmp, 0 f, 4/4, 164 B).
- Fresh draw: proportional stratified sample (class × size bucket)
  from the 2,883, seed **20261230** → **170 records** (S 115 / M 48 /
  L 7) (`ij4/pool.json`).
- Baselines for the 170 (six fw-opt batches, all `complete: true`):
  **152 reproduce** the ledger standing exactly; **18
  baseline-excluded** — every one measures coverage-partial under the
  standing recipe (the recipe-sensitivity class; full list with
  figures in `ij4/baseline-excluded.json`). Standings untouched,
  never forced. Attempt set = leftover 26 + first 124 reproducing
  drawn in pool order (`ij4/attempt-drawn.json`); the remaining **28
  reproducing drawn records stay baselined for a future batch**.
- Remaining eligible pool after this batch: 2,883 − 170 drawn =
  **2,713 never-baselined** records, plus the 28 baselined-unattempted
  above = 2,741 unattempted eligible. The baseline-exclusion class
  now totals 72 records (35 IJ2 + 19 IJ3 + 18 IJ4) whose standings
  stand untouched; no keep can be certified for them under fw-opt's
  standing recipe (IE/IF precedent).

## 3. Discard (1, final — shipped source untouched, no debug-fitting)

| address | baseline | variant |
|---|---|---|
| 0x0833cd94 | C-semantic 51 cmp 0 f 5/5 | FAIL 0 cmp 29 f 0/5 |

0x0833cd94 was transcribed twice (a structured rewrite, then a
register-faithful rewrite); both fail identically (0 cmp, 29 f).
Control: the shipped source submitted as its own variant passes
exactly (C-semantic, 51 cmp, 0 f, 5/5, `var-table-selftest.json`), so
the record is rewritable in principle; the divergence was not located
by disassembly comparison either. Verdict stands as DISCARD with the
reason recorded here; the shipped source is untouched.

Three further records were discarded once and re-gated to KEEP after a
proven transcription error was found by re-reading the render (the
only permitted fix class; no debug-fitting against the chain):

- 0x0820c6c8 (batch 8 → 9): an inverted guard — the render returns 0
  when a1 == 0 OR a0 != 0; the working path requires a1 != 0 AND
  a0 == 0.
- 0x0820e358 (batch 12 → 13): the out-of-set byte arm routes through
  the render's shared block that zeroes the result register; the
  first transcription returned the lookup result instead of 0.
- 0x082cab84 (batch 28 → 29): the render reloads the header halfword
  after its first store (the store can land on the header itself);
  the first transcription reused the pre-store sum for both stores
  and for two of the call arguments.

Final figures take the latest verdict per record from the raw tables;
the per-batch discards files therefore still list these three, and
`ij4/final-counts.json` records the reconciled set.

## 4. Size (candidate .text, from the raw tables; recorded, never gated)

- Keeps (149): 24,820 → 20,130 B (**−4,690 B**).
- All attempted (150): 25,084 → 20,350 B (−4,734 B).

## 5. Style metrics (IJ's `ij_metrics.py`, over the entry span)

Attempted set (150), before = `ij4/before/` snapshots, after =
variants:

| metric | before | after |
|---|---|---|
| lines | 13,063 | 4,048 |
| gotos | 583 | 2 |
| casts | 6,715 | 2,899 |
| distinct locals | 5,656 | 1,422 |
| temp-style locals | 4,426 | 650 |
| mean temp-style % | 79.9% | 53.6% |
| mean identifier length | 3.38 | 2.18 |

Keeps only (149): lines 12,893 → 3,992; gotos 580 → 2; casts
6,554 → 2,821; locals 5,606 → 1,398; temp-style 4,396 → 646; mean
temp-style % 80.0% → 53.8%; mean identifier length 3.38 → 2.18. Of
the keeps' 646 residual temp-style identifiers, 596 are the entry
parameters a0–a3 (149 × 4, names fixed by the chain's signature
convention), 49 are the render's own `_p` frame-prelude variable in
frame-retained files, and 1 is a register-named carry local. The 2
residual gotos are both in 0x0822d1fc, whose loop tail the rewrite
kept in the render's shape; the record holds its standing exactly.

## 6. Incidents

1. One exec call died in a service restart mid-batch-7; the batch's
   var table was absent while its job/gated files existed. fw-opt was
   simply re-run and completed cleanly (3 KEEP). No partial table was
   ever used; every figure comes from complete raw tables.
2. Gate (c) found three batch-8 keeps (0x082f7fec, 0x081dece0,
   0x0823920c) whose staged copies in `decomp/src/` were still the
   original shipped sources — the batch-8 staging had not survived
   (the loss window matches incident 1's restart period). The gated
   variants were staged at that point, sha-256 re-verified, and
   committed separately before the confinement gate ran. All other
   146 keeps were already staged byte-identical to their variants.
3. A speculative variant for 0x0830816a exists in `ij4/variants/` but
   the record is not in the attempt set (it sits in the
   baselined-unattempted remainder); it was never gated, never
   staged, and is counted nowhere.

## 7. Throughput (this box, contended, as observed)

Whole batch ≈ 2.8 h wall end-to-end (selection, 170 baselines in 6
fw-opt batches, 150 transcriptions, 31 variant batches of 2–26
records, staging, checkpoints). Later variant batches of 4–5 records
ran ≈ 30–90 s each through fw-opt; transcription remained the
binding cost, at roughly the IJ3 rate (~40 functions/hour
end-to-end).

## §gates (Ship-It, as IJ/IJ2/IJ3 ran them)

(a) **Promotion figures vs raw tables:** `adjudication-ij4.json`
    verdict strings were generated from the raw var-table JSON by
    `ij4/finish.py`, not transcribed; a 22-record sample (every 7th
    keep, 15%) was re-checked field by field against the raw
    tables — 0 mismatches. The gate script also verified, for every
    record in every batch, that the baseline embedded in each var
    table equals the separately measured base table — 0 problems
    across all 31 batches.
(b) **Counts re-derived from raw tables alone:** 149 keeps / 1
    discard / 150 attempted reproduced independently of the gate
    script's own output files (latest verdict per record wins);
    baseline exclusions re-derived: 18, all coverage-partial.
(c) **Staged sources syntax-clean as a set:** all 149 staged files
    pass `arm-none-eabi-gcc -fsyntax-only` under gcc 13.2.1 **and**
    gcc 15.2.1 — 0 errors under both. Staged file == variant file
    for all 149 keeps (sha-256 compared, 0 mismatches after the §6.2
    correction).
(d) **Name scrub:** 0 occurrences of the maintainer's personal name
    in the staged sources, variants, and adjudication-ij4.json.
(e) **Confinement:** `build_segment.py --model 865 --baseline
    custom` with all 149 sources staged: **confinement_pass: true**;
    built segment sha256
    `3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148`,
    unchanged from the pre-IJ4 build (none of the 149 records is
    segment-placed, as in IJ/IJ2/IJ3).

## Artefacts

- Rewritten sources: `decomp/src/` (149 files, staged from
  `decomp/cwork/ij4/variants/`).
- Payload: `decomp/cwork/adjudication-ij4.json` (149 PROMOTE
  restatements, IJ3 format).
- Batch artefacts: `decomp/cwork/ij4/` — `select.py`,
  `population.json`, `leftover.json`, `pool.json`,
  `reproducing.json`, `attempt-drawn.json`,
  `baseline-excluded.json`, `base-table-{s,smoke,0..5}.json`,
  `var-table-{s,0..30}.json` (+ `.md`), `var-table-selftest.json`,
  `keeps-*.json`, `discards-*.json`, `gated-*.json`, `gate.py`,
  `finish.py`, `final-counts.json`, `metrics-{attempted,keeps}-*.json`,
  `before/` (196 snapshots), `variants/` (150 attempt variants + the
  §6.3 out-of-attempt draft).

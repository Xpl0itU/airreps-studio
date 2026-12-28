# RESULTS — Task IJ3: readability rewrite scale-up, batch 2

Date: 2026-12-28. Tree: fork-rewrite, branch main. Method: IJ's verbatim
rewrite rules and exact-hold gate, IJ2's batch method and §5 lessons.
Adjudication only via fw-opt / the wired daemon chain. All figures below
are re-derived from the raw fw-opt tables in `decomp/cwork/ij3/`.

## 1. Outcome

**150 attempted → 141 KEEP, 9 DISCARD, 0 skipped.**

- Attempt set, in order: (1) IJ2's 25 surplus reproducing records
  (baselined by IJ2, unattempted) — **25 KEEP, 0 discard**; (2) the
  first 125 reproducing records of a fresh stratified draw — **116 KEEP,
  9 discard**.
- Cumulative readability programme: 195 (IJ 55 + IJ2 140) + 141 =
  **336 of 6,870 C-semantic** rewritten and re-proven.
- Census unchanged: S865 **7,238 in C of 11,228 active (64.5%)**, 422
  dissolved. This batch restates standings only
  (`adjudication-ij3.json`, 141 PROMOTE restatements). The C-byte
  population (363) remains untouched per IJ §1; the trade-off decision
  is still the maintainer's.

## 2. Selection and baselines

- Eligible pool: IJ2's definition (ledger C-semantic, shipped source,
  not `src/reference/`, not `src/boot/`, span ≥ 40 B, `fn_`/`func_`
  entry) = 3,263 records, minus IJ2's drawn pool (210) and IJ's pool
  (75) = **3,053 eligible remaining**, all class regsim
  (`ij3/population.json`).
- Surplus 25 derived mechanically: IJ2 base-ok (175) minus IJ2 attempted
  (150), in IJ2 pool order (`ij3/surplus.json`). Their baselines were
  extracted verbatim from IJ2's raw base tables (all 25
  `standing_match: true`); a fresh fw-opt baseline re-run of 0x0828bf00
  reproduced IJ2's figures exactly (C-semantic, 80 cmp, 0 f, 7/7, 172 B).
- Fresh draw: proportional stratified sample (class × size bucket) from
  the 3,053, seed **20261229** → **170 records** (S 116 / M 47 / L 7)
  (`ij3/pool.json`).
- Baselines for the 170 (six fw-opt batches): **151 reproduce** the
  ledger standing exactly; **19 baseline-excluded** — every one measures
  coverage-partial under the standing recipe (the recipe-sensitivity
  class; full list with figures in `ij3/baseline-excluded.json`).
  Standings untouched, never forced. Attempt set = surplus 25 + first
  125 reproducing drawn in pool order (`ij3/attempt-drawn.json`); the
  remaining **26 reproducing drawn records stay baselined for a future
  batch**.
- Remaining eligible pool after this batch: 3,053 − 170 drawn =
  **2,883 never-baselined** records, plus the 26 baselined-unattempted
  above = 2,909 unattempted eligible. The baseline-exclusion class now
  totals 54 records (35 IJ2 + 19 IJ3) whose standings stand untouched;
  no keep can be certified for them under fw-opt's standing recipe
  (IE/IF precedent).

## 3. Discards (9, all final — shipped sources untouched, no debug-fitting)

| address | baseline | variant |
|---|---|---|
| 0x0823ff60 | C-semantic 45 cmp 0 f 17/17 | FAIL 1 cmp 28 f 7/17 |
| 0x082eccc4 | C-semantic 8 cmp 0 f 7/7 | FAIL 7 cmp 1 f 3/7 |
| 0x082dd314 | C-semantic 35 cmp 0 f 15/15 | FAIL 0 cmp 35 f 0/15 |
| 0x08353490 | C-semantic 35 cmp 0 f 11/11 | FAIL 24 cmp 11 f 7/11 |
| 0x08364908 | C-semantic 35 cmp 0 f 1/1 | FAIL 0 cmp 35 f 0/1 |
| 0x082dcd38 | C-semantic 35 cmp 0 f 1/1 | FAIL 28 cmp 7 f 1/1 |
| 0x083441e4 | C-semantic 35 cmp 0 f 4/4 | FAIL 0 cmp 35 f 0/4 |
| 0x0820c460 | C-semantic 106 cmp 0 f 8/8 | FAIL 103 cmp 1 f 5/8 |
| 0x082e46d8 | C-semantic 30 cmp 0 f 9/9 | FAIL 27 cmp 2 f 7/9 |

No record was skipped as ambiguous in IJ3. Frame reads beyond the frame
(the `_frame + 1024` stack-argument slot, e.g. 0x0820c460) were
transcribed verbatim, never modelled, per the standing rule.

## 4. Size (candidate .text, from the raw tables; recorded, never gated)

- Keeps (141): 21,472 → 16,802 B (**−4,670 B**).
- All attempted (150): 23,162 → 18,046 B (−5,116 B).

## 5. Style metrics (IJ's `ij_metrics.py`, over the entry span)

Attempted set (150), before = `ij3/before/` snapshots, after = variants:

| metric | before | after |
|---|---|---|
| lines | 12,655 | 3,836 |
| gotos | 630 | 0 |
| casts | 6,288 | 2,357 |
| distinct locals | 5,821 | 1,535 |
| temp-style locals | 4,437 | 646 |
| mean temp-style % | 77.9% | 49.4% |
| mean identifier length | 3.46 | 2.19 |

Keeps only (141): lines 11,738 → 3,509; **gotos 573 → 0**; casts
5,803 → 2,174; locals 5,412 → 1,404; temp-style 4,170 → 607; mean
temp-style % 78.6% → 50.3%; mean identifier length 3.44 → 2.20. Of the
keeps' 607 residual temp-style identifiers, 564 are the entry parameters
a0–a3 (141 × 4, names fixed by the chain's signature convention); the
rest are the render's own `_p` frame-prelude variable in frame-retained
files and a small number of register-named carry locals, each noted in
its file header.

## 6. Incidents

1. **Batch 3's fw-opt table was truncated** (`complete: false`, 4 of 8
   rows). The 4 missing records were re-run in batch 4 (6 keeps of 7
   there, 1 discard); every figure in this report comes from the raw
   tables, with batch 4's rows superseding batch 3's partial set.
2. Two records transcribed before baselines landed (0x08360b04,
   0x082ce68c) turned out baseline-excluded; their variant files were
   deleted so the artefact set stays clean. Standings untouched.
3. Two system-delivered background-completion summaries during the run
   carried figures that did not match the raw artefacts; they were
   disregarded. All state in this report is derived from the raw
   tables, keeps/discards JSONs, and sha-256 comparisons of staged vs
   variant files.

## 7. Throughput (this box, contended, as observed)

Baselines: 170 records / 6 fw-opt batches ≈ 15 min wall plus one
silent-failure re-run. Variant gates: 18 batches of 2–25 records,
≈ 21–300 s each (≈ 85 records/hour gate-only at batch size 6).
Transcription dominated the end-to-end time, as in IJ2 (~42
functions/hour end-to-end there). Checkpoint commits landed at least
every ~40 adjudicated records (9 checkpoints).

## §gates (Ship-It, as IJ/IJ2 ran them)

(a) **Promotion figures vs raw tables:** `adjudication-ij3.json` verdict
    strings were generated from the raw var-table JSON, not transcribed;
    a 21-record sample (every 7th keep, 15%) was re-checked field by
    field against the raw tables — 0 mismatches. The gate script also
    verified, for every record in every batch, that the baseline
    embedded in each var table equals the separately measured base
    table (surplus baselines: IJ2's tables) — 0 problems.
(b) **Counts re-derived from raw tables alone:** 141 keeps / 9 discards
    / 150 attempted reproduced independently of the gate script's own
    output files; baseline exclusions re-derived: 19, all
    coverage-partial.
(c) **Staged sources syntax-clean as a set:** all 141 staged files pass
    `arm-none-eabi-gcc -fsyntax-only` under gcc 13.2.1 **and** gcc
    15.2.1 — 0 errors under both. Staged file == variant file for all
    141 keeps (sha-256 compared, 0 mismatches).
(d) **Name scrub:** 0 occurrences of the maintainer's personal name in
    the staged sources, variants, and adjudication-ij3.json.
(e) **Confinement:** `build_segment.py --model 865 --baseline custom`
    with all 141 sources staged: **confinement_pass: true**; built
    segment sha256
    `3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148`,
    unchanged from the pre-IJ3 build (none of the 141 records is
    segment-placed, as in IJ/IJ2).

## Artefacts

- `decomp/cwork/adjudication-ij3.json` — 141 PROMOTE-restatements.
- `decomp/cwork/ij3/` — select.py, population.json, surplus.json,
  pool.json, reproducing.json, attempt-drawn.json,
  baseline-excluded.json, base-job/base-table {0..5} + base-table-s,
  var-job/var-table {s,0..17}, keeps-{s,0..17}.json,
  discards-{1..17}.json, gate.py, variants/ (150 files), before/
  (195 pre-batch shipped sources), metrics-{before,after}.json + the
  metrics list files.
- Commits: 9 checkpoints during the run; the final commit carries
  RESULTS-IJ3.md, adjudication-ij3.json and the metrics artefacts.

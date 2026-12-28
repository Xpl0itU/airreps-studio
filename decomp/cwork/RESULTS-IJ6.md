# Task IJ6: readability rewrite scale-up batch 4 (C-semantic series)

Date: 2026-12-28. Population, rules and gate as in RESULTS-IJ.md,
RESULTS-IJ2.md §5, RESULTS-IJ3.md §6, RESULTS-IJ4.md. Adjudication only
via fw-opt (gcc13@-Os), exact-hold gate throughout. Entry symbols and
signatures unchanged; entry renames held for the IS tranche. Per the
maintainer's standing rule change mid-batch, entry parameters and
locals carry data-flow role names wherever supportable; neutral names
(a0..a3 / arg0..arg3) remain only where the role cannot be established
and are counted below.

## 1. Population and attempt set

- Eligible (IJ2 definition): 3,263. Drawn by IJ/IJ2/IJ3/IJ4: 522.
  Unattempted at IJ6 start: 2,741 (2,713 never-baselined + 28
  baselined-unattempted reproducing from IJ4).
- The 28 baselined-unattempted were attempted first; baselines were
  extracted verbatim from IJ4's raw base tables and smoke-verified
  (0x082a9cf8 reproduced field-for-field by a fresh fw-opt run).
- Fresh stratified draw (class x size bucket, seed 20270101): 170
  baselined; 164 reproducing, 6 baseline-excluded (all
  coverage-partial under the standing recipe; standings untouched,
  never forced). Attempts taken in pool order to 150 total
  (28 leftover + 122 drawn).
- Baseline exclusions this batch: 6. Cumulative with IJ2/IJ3/IJ4: 78.

## 2. Outcome

- Attempted: 150. Keeps: 131. Discards: 19.
- 7 of the 131 keeps are correction keeps: discarded at first gate,
  a render-proven transcription error corrected once, re-gated to an
  exact hold (0x082d42b0, 0x082dfc2c, 0x082693b0, 0x08346f10,
  0x08298fe8, 0x081da798, 0x081f0f5c). No silent fitting anywhere;
  every other discard stands as gated.
- Discards (19): 0x0829b2b0, 0x0820bfc4, 0x082517dc, 0x082e7920,
  0x0826b74c, 0x081e180c, 0x08356394, 0x081cf944, 0x08364a60,
  0x082200bc, 0x081e1c54, 0x081d3da8, 0x082c3e58, 0x0829c8f0,
  0x082edc68, 0x081fed14, 0x08220054, 0x0822baa8, 0x082b5cec.
  All 19 shipped sources verified byte-identical to their pre-batch
  snapshots (discards leave shipped sources untouched).
- 0x082e7920 (256-byte table-fill loop) failed totally (0/28) on two
  independent transcription passes and on a frame-retention variant;
  no render-proven error was found, so the discard stands.
- 0x081f0f5c needed two passes: the first "correction" was itself
  wrong (its raw table was then lost in a restart window, §5). The
  regenerated gate discarded it; a full render re-read of the chained
  compares proved the true routing (a0 == 2 returns 2 uncalled,
  a0 == 3 calls with arg3 0 and an a2 fallback, a0 == 1 calls with
  arg3 -2 and no fallback); the second, documented correction gated
  to an exact hold (batch 32c).

## 3. Size delta (raw var tables)

- Keeps: candidate .text 20,488 -> 16,354 B (delta -4,134 B).
- Attempted: 24,562 -> 19,572 B (delta -4,990 B).

## 4. Style metrics (decomp/cwork/ij/ij_metrics.py, entry spans)

Mean per function; totals in parentheses.

| set | lines | gotos | casts | locals | temp % | mean len |
|---|---|---|---|---|---|---|
| attempted before | 89.63 (13,444) | 4.37 (655) | 43.11 | 38.73 | 78.08 | 3.46 |
| attempted after | 35.09 (5,264) | 0.70 (105) | 17.43 | 12.97 | 20.36 | 3.34 |
| keeps before | 85.70 (11,227) | 4.20 (550) | 40.08 | 38.20 | 78.89 | 3.43 |
| keeps after | 23.26 (3,047) | 0.00 (0) | 10.68 | 8.70 | 12.79 | 3.29 |

Attempted-after counts discards at their shipped (unchanged) text.

## 5. Neutral-name count (proper-naming rule)

Derived from the gated variant entry signatures: 432 neutral
parameters across the 131 keeps (of 524 parameter slots); the rest
carry data-flow role names. Per-record counts are in
ij6-figures.json (neutral_params_nonzero).

## 6. Throughput

First draw baseline 05:44 UTC, final gate 14:55 UTC: 9 h 11 min wall
for 150 attempts (131 keeps), about 16 attempts/hour end-to-end,
including all incident recovery in §7. The IW fw-opt flip
(FWOPT_IW_SKIP_UNPLACED_SEG) was not adopted; the incumbent fw-opt
ran every batch.

## 7. Incidents (all repaired and re-derived clean)

- First draw-baseline run measured 141 reproducing / 29 excluded
  under duplicate-fw-opt swap contention; superseded by a clean
  single-instance re-run: 164 / 6. RESULTS figures use only the
  clean run.
- Phantom FAILs from concurrent fw-opt runs (0x08243fe0, 0x082990e8,
  and the batch-18/26/30/33 gate outputs) were all re-run clean;
  several early checkpoints' counts were wrong for the same reason
  and are superseded by the finish derivation from raw artefacts.
- Prematurely staged variants (batch 2) broke fw-opt's entry finder
  ("no entry definition found"): the finder needs the original
  a0-form signature in the shipped source. Originals restored,
  batch 2b re-gated clean (3 keeps).
- Batch 39's table never landed (empty) yet its keeps were staged
  on a phantom gate output; both records were transcribed fresh and
  gated in batches 51+ (0x081e561e keep, 0x082d5a9c keep).
- Restart-window losses: 8 staged keeps reverted to originals
  (restaged from variants, sha-verified), batch-25/29/30/32/38/40
  artefacts recommitted from the surviving working tree, and the
  30b/32b raw tables regenerated by re-gating (0x081da798 keep
  confirmed; 0x081f0f5c see §2).
- Killed fw-opt runs (OOM / SIGTERM) twice left a variant mid-swap
  in the tree (0x081fed14, 0x08212a14); both restored from the
  before/ snapshots and re-gated clean.
- Transient driver "compilation terminated" failures (0x082a6a38,
  0x08343024, 0x0821bf88) and build_segment contention failures
  (batches 58, 59 twice, 61) all cleared on clean single-instance
  re-runs; no source changes were made for any of them.
- Git index.lock collisions and non-fast-forward pushes throughout
  (concurrent tranches); checkpoints are committed locally in order
  and ride the upstream-sync merges.

## 8. Cumulative programme state

- C-semantic readability rewrites: 485 (IJ..IJ4) + 131 = 616 of
  6,870 (9.0%).
- Eligible unattempted after IJ6: 2,585 (2,543 never-baselined +
  42 baselined-unattempted reproducing).
- Census unchanged: no record changed standing class; every keep is
  a restatement of its C-semantic standing (adjudication-ij6.json).

## 9. Gates (Ship-It)

(a) Verdict figures in adjudication-ij6.json were generated from the
    raw var tables by finish6.py; an independent sample of 16 of 131
    payload entries was re-checked field-by-field against the raw
    rows: 0 mismatches.
(b) Counts re-derived from the gate files and raw tables alone:
    150 attempted = 131 keeps + 19 discards; asserted in finish6.py.
(c) All 131 staged sources are syntax-clean under arm-none-eabi-gcc
    13.2.1 and 15.2.1 using the segment build's force-include method
    (two files whose shipped prelude lacks stdint.h fail a bare
    standalone check exactly as their shipped originals do; with the
    build's -include stdint.h both are clean). Staged == variant
    sha-256 verified for every keep, and staged == before snapshot
    for every discard, before the confinement gate.
(d) Name scrub: 0 occurrences of the maintainer's personal name in
    staged sources, variants, payload and this file.
(e) Confinement: python3 decomp/tools/build_segment.py --model 865
    --baseline custom with all keeps staged: confinement_pass true,
    built sha256 3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148
    (unchanged; no IJ6 keep is segment-placed), all diff bytes inside
    the declared change set.

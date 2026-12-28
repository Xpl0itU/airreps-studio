# RESULTS — Task IJ2: readability rewrite, scale-up batch 1

Date: 2026-12-27/28. Discipline: identical to Task IJ (RESULTS-IJ.md) — same
rewrite rules, same exact-hold gate, same Ship-It gates. IJ's two ambiguous
records (0x0827ecac, 0x082bac60) did not appear in this batch's eligible
population at all (verified against population.json), so no skip decision
arose from them.

## 1. Population and selection

Eligible population (ledger C-semantic rows with a shipped source, not
`src/reference/`, not `src/boot/`, ledger span ≥ 40 B, `fn_`/`func_` entry,
excluding IJ's 75-record baseline pool): **3,263 records**, all classified
regsim by IJ's source-class test (the ghidra/other classes do not occur at
span ≥ 40 B outside IJ's pool), so the fw-opt route covers the whole batch;
no driver-route records. Builds: 3,260 gcc13@-Os, 3 gcc15@-Os (the record's
standing `probe_semantic_build` where present, else gcc13@-Os). Strata:
S (≤96 B) 2,220 / M (97–256 B) 912 / L (>256 B) 131.

Pool: proportional stratified sample, seed **20261228** → **210 records**
(S 143 / M 59 / L 8). Baselines measured for all 210 through fw-opt's
standing recipe (`base-table-{0..6}.json`).

- **175 reproduce** the ledger standing exactly (C-semantic, 0 failures,
  standing_match).
- **35 baseline-excluded** — every one measures **coverage-partial** under
  the standing recipe (the recipe-sensitivity class IJ catalogued):
  standings untouched, not forced. Full list with figures in
  `ij2/baseline-excluded.json`; addresses: 0x08355330, 0x08211fb4,
  0x08266178, 0x081f6ba6, 0x08281c98, 0x083430a4, 0x0821265c, 0x0834fa9a,
  0x082e4274, 0x082de080, 0x0834ec1c, 0x0825fd34, 0x081d1f6c, 0x0825c6e8,
  0x083599e0, 0x081ce8d0, 0x082d22a8, 0x082575e8, 0x0826685c, 0x08357b2c,
  0x08229e0c, 0x0829bbf4, 0x081f4bec, 0x081cd780, 0x081ed3dc, 0x08358d40,
  0x081ff7fc, 0x0835b230, 0x0833a39c, 0x0835b754, 0x082a8d18, 0x08206ab8,
  0x082659d4, 0x08279d94, 0x0833a4c8.

Attempted set: the **first 150 reproducing records in pool order**
(baseline batches 0–4 in full: 131, plus the first 19 reproducing of
batch 5). The remaining 25 reproducing records (2 in batch 5, 23 in
batch 6) were baselined but not attempted; they are the head of the next
batch's pool.

## 2. Outcome

**150 attempted → 140 KEEP, 10 DISCARD, 0 skipped.**

Per variant batch: b0 26/26 keep; b1 26 keep, 2 discard; b2 26/26 keep;
b3 20 keep, 3 discard; b4 26 keep, 2 discard; b5 16 keep, 3 discard.

Discards (shipped sources untouched; baseline → variant figures from the
raw var tables):

| record | baseline | variant |
|---|---|---|
| 0x0820e544 | C-semantic, 79 cmp, 0 f, 3/3, 112 B | FAIL, 0 cmp, 79 f, 0/3, 72 B |
| 0x08259d18 | C-semantic, 21 cmp, 0 f, 9/9, 148 B | FAIL, 7 cmp, 14 f, 8/9, 116 B |
| 0x08212d78 | C-semantic, 103 cmp, 0 f, 6/6, 132 B | FAIL, 96 cmp, 7 f, 3/6, 100 B |
| 0x08217880 | C-semantic, 104 cmp, 0 f, 5/5, 128 B | FAIL, 44 cmp, 59 f, 4/5, 132 B |
| 0x082d51d0 | C-semantic, 7 cmp, 0 f, 1/1, 144 B | FAIL, 0 cmp, 7 f, 0/1, 144 B |
| 0x0834a9dc | C-semantic, 35 cmp, 0 f, 4/4, 98 B | FAIL, 28 cmp, 7 f, 4/4, 96 B |
| 0x0829803c | C-semantic, 80 cmp, 0 f, 1/1, 136 B | FAIL, 0 cmp, 80 f, 0/1, 136 B |
| 0x081ed224 | C-semantic, 104 cmp, 0 f, 9/9, 240 B | FAIL, 99 cmp, 4 f, 3/9, 248 B |
| 0x0826bc54 | C-semantic, 35 cmp, 0 f, 4/4, 164 B | FAIL, 34 cmp, 1 f, 3/4, 120 B |
| 0x083558ac | C-semantic, 29 cmp, 0 f, 7/7, 148 B | FAIL, 0 cmp, 28 f, 0/7, 116 B |

No discard was debug-fitted or re-run; a hold short of exact ends the item
(IJ rule). No record was skipped as ambiguous in this batch: the three
frame-retained records that read the stack-argument slot at `_frame + 1024`
(0x08226c14, 0x082fcbe4, 0x0834615c) transcribe the read verbatim rather
than modelling the value, so no ambiguity had to be resolved in our
favour; all three held exactly.

## 3. Size (candidate .text, from the raw var tables)

- Keeps (140): 21,906 → 17,112 B (**−4,794 B**).
- All attempted (150, discards included): 23,356 → 18,392 B (−4,964 B).
Size was recorded, never gated (IJ rule).

## 4. Style metrics (IJ's `ij_metrics.py`, over the entry span)

Attempted set (150), before = shipped sources (snapshotted from git HEAD
into `ij2/before/` before any staging), after = variant files:

| metric | before | after |
|---|---|---|
| lines | 13,050 | 3,485 |
| gotos | 663 | 2 |
| casts | 6,329 | 1,886 |
| distinct locals | 5,812 | 1,482 |
| temp-style locals | 4,435 | 609 |
| mean temp-style % | 78.3% | 48.2% |
| mean identifier length | 3.45 | 2.18 |

Keeps only (140): lines 12,261 → 3,234; **gotos 626 → 0**; casts
5,921 → 1,754; locals 5,420 → 1,385; temp-style 4,139 → 569; mean
temp-style % 78.3% → 48.4%; mean identifier length 3.46 → 2.17.

The 2 residual gotos are both in discard 0x081ed224 (a deliberate
`goto tail` pair); no keep retains a goto. Of the keeps' 569 residual
temp-style identifiers, 560 are the entry parameters a0–a3 (140 × 4,
names fixed by the chain's signature convention). The remaining 9, in
5 files: register-carry locals r5/r7/r8/r9/r10 in 0x0827d4c0 (kept under
their register names, tracked in its header comment), the render's own
`_p` prelude variable in the three frame-retained files above, and the
helper name `a130` in 0x08299468 (named after its callee family, not a
variable). Temp-style non-parameter identifiers excluding those three
named classes: 0.

## 5. Incidents

1. **Orphan-section tripwire (Task DZ), twice.** Batch 4's first run
   aborted at 0x08299468: its static helpers `c10`/`wait5`/`a130` were
   emitted out-of-line (`.text.wait5`), which the chain's candidate
   extraction drops, tripping the orphan tripwire. Same class then
   aborted the re-run at 0x0827d4c0's `b34pair` helper. Fix in both:
   helpers declared `static inline __attribute__((always_inline))` —
   the shipped renders' own convention for their sh_ helpers. After the
   fix both records held exactly (0x08299468 keep at −24 B; 0x0827d4c0
   keep). Partial tables from the aborted runs were discarded in full;
   all batch-4 figures above are from the final complete run.
2. **Job-format defect (ours, pre-gate).** The first batch-4 launch
   aborted in 0.6 s: `var-job-4.json`/`var-job-5.json` had been written
   as bare arrays; fw-opt requires a `{"records": [...]}` object.
   Wrapped and relaunched; no adjudication had run.
3. **Frame-prelude correction (pre-gate).** Six early variants zeroed
   the full `_frame[2048]`; the shipped renders zero only
   `_frame[0, 1024)` — the +1024.. area holds harness-poked stack
   arguments. All frame-retained variants were corrected to the 1024
   bound before any gating.
4. Checkpoint commit 1 (30397574) was verified after the fact to contain
   the shipped original of one batch-2 file that fw-opt had mid-swap at
   status time — committed content byte-compared against the pre-batch
   snapshot; no ungated variant entered the tree. Later checkpoints
   stage keeps' files explicitly, with no fw-opt run in flight.

## 6. Throughput (this batch)

All timings on this box (~1.5 shared cores) with other tracks running;
contention-inflated, stated as observed:

- Baselines: 210 records, 7 fw-opt batches, 22:39:08 → 23:38:06 =
  59.0 min wall (~3.6 records/min, ~17 s/record).
- Variant gate runs: b0 1,471.7 s (26), b1 1,471.7 s (28), b2 859.5 s
  (26), b3 938.6 s (23), b4 714.2 + 895.4 s incl. two aborted partial
  runs (28), b5 604.1 s (19). Clean-run total ≈ 6,346 s for 150
  adjudications (~42 s/record, ~85 records/hour gate-only).
- End-to-end (selection → staged keeps, incl. transcription): ~3.6 h
  wall for 150 attempted (~42 functions/hour), in line with IJ's pilot
  rate (~43/hour).

## 7. Cumulative programme state

Readability rewrites kept on exact holds: **IJ pilot 55 + IJ2 140 =
195 of the 6,870-record C-semantic population (2.8%)**. Census unchanged:
S865 **7,238 in C of 11,228 active (64.5%)**, 422 dissolved — this batch
restates standings only (`adjudication-ij2.json`, 140 PROMOTE
restatements). The C-byte population (363) remains untouched per IJ §1;
the trade-off decision is still the maintainer's.

## §gates (Ship-It, as IJ ran them)

(a) **Promotion figures vs raw tables:** adjudication-ij2.json verdict
    strings were generated from the raw var-table JSON, not transcribed;
    a 20-record sample (every 7th keep, 14%) was re-checked field by
    field against the raw tables — 0 mismatches. The gate script also
    verified, for every record in batches 0–5, that the baseline
    embedded in each var table equals the separately measured base
    table — 0 problems.
(b) **Counts re-derived from raw tables alone:** 140 keeps / 10
    discards / 150 attempted reproduced independently of the gate
    script's own output files; baseline exclusions re-derived: 35, all
    coverage-partial.
(c) **Staged sources syntax-clean as a set:** all 140 staged files pass
    `arm-none-eabi-gcc -fsyntax-only` under gcc 13.2.1 **and** gcc
    15.2.1 — 0 errors under both. Staged file == variant file for all
    140 keeps (sha-256 compared, 0 mismatches).
(d) **Name scrub:** 0 occurrences of the maintainer's personal name in
    the staged sources, variants, and adjudication-ij2.json.
(e) **Confinement:** `build_segment.py --model 865 --baseline custom`
    with all 140 sources staged: **confinement_pass: true**; built
    segment sha256
    `3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148`,
    unchanged from the pre-IJ2 build (none of the 140 records is
    segment-placed, as in IJ).

## Artefacts

- `decomp/cwork/adjudication-ij2.json` — 140 PROMOTE-restatements.
- `decomp/cwork/ij2/` — population.json, pool.json, base-job/base-table/
  base-ok {0..6}, var-job/var-table {0..5}, keeps-{0..5}.json,
  discards-{1..5}.json, baseline-excluded.json, gate.py, variants/
  (150 files), before/ (150 pre-batch shipped sources),
  metrics-{before,after}.json + the metrics list files.
- Commits: checkpoint 1 `30397574` (52 keeps + batch artefacts);
  final commit carries the remaining 88 keeps, RESULTS-IJ2.md and
  adjudication-ij2.json.

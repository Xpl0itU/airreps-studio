# Task NY — VERIFY-AFTER: audit of the Phase-2 AFTER numbers

Branch `ny-verify-after`. Evidence: `va-scratch/` (analysis scripts,
classifications, disassembly dumps in `va-scratch/dis/`, recount rows).
Per-leg verdicts: `verify-after.csv` (216 checked legs).

## Population and headline totals — reproduced digit-exact

666 Phase-2 rows (p2a 167 + p2bcd 499). Comparable pool = 589 records:
the 666 minus the 77 OC-affected (`oc-overlap.json`). Of the 589, 588
carry integer counts; the 589th, 0x081e672c, is the known
byte-checked-only special (its after cell is `unmeasured` by design in
ny_run). All totals below are over the 588 counted records.

| language | before | after | Δ | Δ% |
|---|---|---|---|---|
| C | 115,072,111 | 60,933,783 | −54,138,328 | −47.05% |
| RS | 57,288,990 | 16,763,016 | −40,525,974 | −70.74% |

Both totals under audit reproduce exactly from the landed rows.

## Verdicts

Checked legs: every comparable leg with after/before ≤ 0.5 or ≥ 2.0
(203 legs: 191 RS, 12 C; **no leg ≥ 2.0 exists**) plus the top-15 |Δ|
contributors per language full-checked (union = 216 legs in
`verify-after.csv`).

- **CONFIRMED 216 / ARTEFACT 0 / WRONG 0 / CONVICTED 0.**
- No port does less work under the new recipes: in all 74 disassembly
  jobs (37 records × both languages) **zero store eliminations** in
  either language; every after leg's gate is pass/keep and LZ is
  IDENTICAL, with one exception noted below.
- Triple-check (independent recount): ny_run re-run digit-exact on
  **15/15 legs across 5 records** — 2 control records (before legs:
  38, 114, 2571, 3497) and 3 full-check records on all available legs,
  including the #1 RS contributor (0x081cd8ec: 1,366,398 / 944,098 /
  952,338 / 329,600), the #1 C contributor (0x08237ea0: 971,430 /
  417,798 / 1881) and an FZ-both extreme sample (0x081ca9c8: 215,705 /
  108,045 / 144,620 / 38,290). Rows: `va-scratch/recount-*.jsonl`.
  The first worker's recount attempts had errored on sim sources
  missing from this worktree (only 8 of 7,427 tracked here); the
  missing files were linked from the main worktree for the recount
  only (scratch, not committed).

## The one mechanism behind both deltas: the frame-zero preamble

Classification (`va-scratch/fz-class.json`, classify2.py): a record is
FZ when its candidate source carries the harness frame-zero preamble —
a `volatile` byte-store loop zeroing a 1024/2048 B stack frame
(`for (volatile uint8_t *_p = _frame; _p < _frame + N; _p++) *_p = 0;`
in C; the `write_volatile` equivalent in Rust). 266 of 588 records
carry it in C, 180 in Rust, 179 in both.

| class | n | C before→after | C Δ share | RS before→after | RS Δ share |
|---|---|---|---|---|---|
| FZ-both | 179 | 75,664,875→38,845,353 (−48.66%) | 68.0% | 53,838,697→13,815,676 (−74.34%) | 98.8% |
| FZ-C-only | 87 | 35,816,408→18,602,260 (−48.06%) | 31.8% | 155,921→130,233 (−16.48%) | 0.1% |
| FZ-RS-only | 1 | 862→880 | −0.0% | 937→883 | 0.0% |
| noFZ | 321 | 3,589,966→3,485,290 (−2.92%) | 0.2% | 3,293,435→2,816,224 (−14.49%) | 1.2% |

**The after recipes' pool effect is, to 99.8% (C) / 98.8% (RS), the
frame-zero preamble getting cheaper — not general code optimisation.**
With the FZ class separated, the residual general-code effect of the
recipes is C −2.92% and RS −14.49% on the noFZ subset. The headline
−47.05% / −70.74% are arithmetically correct and the counts are real,
but they must never be quoted as "the ports got 47%/71% faster": the
measured work is dominated by a harness preamble loop that the
optimiser restructures.

### (a) RS −70.74%

By recipe: `o3` (249 records) 56,047,010→15,559,848 = **−72.24%**;
`json` (339 records) 1,241,980→1,203,168 = −3.13%. The o3 set holds
176 of the 178 records with rs_before ≥ 100k; those 178 records carry
99.1% of the RS pool delta, median after/before ratio 0.266.

Mechanism (disassembly, `va-scratch/dis/`): at the standing recipe the
Rust `write_volatile` frame loop compiles to a per-byte loop (1 strb +
induction/compare/branch ≈ 4–5 insns per store). At `-O3` LLVM
**unrolls it ×64**: 64 `strb.w` per iteration under one back-branch
(0x081ca9c8 RS section 72→318 B; same pattern 0x081cd8ec,
0x082128a4, 0x081ccab8, 0x081d26bc; 25 of 37 RS dis jobs show store
unrolling). All 1024/2048 volatile stores still execute — nothing is
eliminated — the saving is loop overhead amortised 64-fold, hence
ratio ≈ 0.265 across the class.

Panel reconciliation: the 40-record panel contained only 3 FZ-both +
3 FZ-C-only comparable records (9 panel records are OC-excluded, 10
outside the comparable counted set); its RS o3 subset was 12 mostly
small records. On Phase-2 rows the panel measures RS o3 −32.05% /
json −11.65% (panel's own pre-Phase-2 runs reported −28.4% / −0.33%).
The panel simply under-sampled the FZ class that carries 98.8% of the
pool delta; there is no contradiction, only composition.

### (b) C −47.05%

By recipe: `o2` (530 records) 109,940,442→58,282,584 = **−46.99%**;
`o3` (30) 5,020,223→2,539,753 = −49.41%; standing/recipe-noop (28)
unchanged. The FZ classes carry 99.8% of the delta (table above).

Mechanism (disassembly): at `-Os` the C frame loop executes ≈6 insns
per store (separate add/cmp/branch plus a loop-back jump; full dump of
0x081ca9c8 in `va-scratch/dis/`). At `-O2` GCC rotates the loop to a
post-increment store: **3 insns per store** (strb [ip],#1 / cmp / bne)
— per-FZ-record ratio ≈ 0.51, matching the class's −48%. At `-O3` GCC
additionally partially unrolls (×8–×10 `strb.w`, back-branch gone:
0x081d11ec, 0x08202fd0; 7 of 37 C dis jobs show unrolling). No store
is eliminated and none is widened in any of the 37 C jobs.

Panel reconciliation: same composition effect — the panel's C total
on Phase-2 rows is −22.68% (its own runs reported −20.7%/−20.9%),
because panel records are mostly small noFZ records, where the true
recipe effect is only −2.92%.

### (c) sim-render class × after recipes

The BEFORE leg's sim-render class (93 records; 85 in the comparable
pool) is a **subset of the FZ class** (85/85). Figures with the class
separated:

| set | n | C before→after | RS before→after |
|---|---|---|---|
| sim-render | 85 | 36,025,836→18,704,280 (−48.08%; 32.0% of C pool Δ) | 148,317→122,985 (−17.08%; 0.1% of RS pool Δ) |
| pool excl. sim-render | 503 | 79,046,275→42,229,503 (−46.58%) | 57,140,673→16,640,031 (−70.88%) |

Does −O2/−O3 word-store-convert or dead-store-eliminate the frame
render in C? **No — neither, in any of the 37 C disassembly jobs.**
The stores are `volatile`, so both are forbidden, and the dumps
confirm byte stores preserved 1:1 in count of stores executed; −O2
only rotates the loop (6→3 insns/store), −O3 partially unrolls it.
On the RS side likewise no elimination: `-O3` unrolls the
`write_volatile` loop ×64. The class's share of the after deltas is
therefore through the same FZ mechanism: 32.0% of the C delta, 0.1%
of the RS delta (the RS twins of sim-render records carry no frame
render, so their RS counts are tiny and barely move). Excluding the
class changes neither headline materially (C −46.58%, RS −70.88%).

## Notes and gaps

- 0x0828f1a8: LZ-untestable on both legs (no C counterpart in tree or
  git history). Counts small (C 24,692→12,396, ratio 0.502, not an
  extreme leg); verdict rests on gate=keep only. Named, not hidden.
- Inherited BEFORE-side note: 20 records' landed `rs_before` differs
  from the snapshot5/NV baseline files (max |Δ| 2,664, all small
  records; e.g. 0x08210a60 landed 5,273 vs baseline 4,827). None is an
  extreme leg or a top-15 contributor, so no AFTER verdict changes;
  correcting before-side cells belongs to the BEFORE audit, not here.
- Recount coverage is 5 records / 15 legs, not the full 37-record
  full-check set; the remaining full-check legs rest on disassembly
  (74/74 jobs done) plus class-level arithmetic. This is the one leg
  of the original method completed at sample depth rather than full
  depth.
- Panel figures as originally measured (−28.4% etc.) are not
  reproducible digit-exact from Phase-2 rows — the panel ran before
  Phase 2 on its own runs. The reconciliation above is compositional
  (same records, Phase-2 rows), which is the strongest check the
  surviving state supports.

## Bottom line

AFTER totals CONFIRMED as counted: C −47.05%, RS −70.74%, zero
convictions, zero corrections. But the honest reading is the
class-separated one: frame-zero preamble optimisation = 99.8% (C) /
98.8% (RS) of the delta; general-code recipe effect = C −2.92%,
RS −14.49% (noFZ subsets); sim-render separated: C −46.58% /
RS −70.88% for the rest of the pool.

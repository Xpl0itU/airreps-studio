# RESULTS-MM — recipe-sensitivity re-certification

Task MM, 2026-12-29. The recipe-sensitivity class — standings
whose verdicts are known or suspected to depend on the
measurement recipe (build config / compiler / corpus
construction) rather than on the code — is re-certified end to
end: the union population is built for the first time, every
record is re-adjudicated on the current chain through the
daemon route only, and each record is classified CONFIRMED,
RECIPE-DEPENDENT or CORRECTED. Payload:
`decomp/cwork/adjudication-mm.json` (166 rows: corrections and
recipe annotations only — CONFIRMED records carry no row, per
the brief's rule). The ledger was not touched; integration,
including the six deliberate demotions, is the parent's with
explicit override, per precedent. All work ran in a scratch
worktree (`mm-wt`) on origin/main dd9ad2e25; the shared tree
was only read.

## 1. Population — the union, built from the artefacts

**207 unique records** (218 source memberships; 11 records sit
in two sets). Every cited set was reconstructed from its
tranche's own machine artefacts; no set failed to reconstruct.

| source | n | reconstruction |
|---|---|---|
| IJ2 baseline exclusions | 35 | `ij2/baseline-excluded.json` + base-table builds |
| IJ3 baseline exclusions | 19 | `ij3/baseline-excluded.json` |
| IJ4 baseline exclusions | 18 | `ij4/baseline-excluded.json` |
| HG config-sensitive | 117 | `hg-toggle-results.json` keys (119) minus the 2 HG resolved itself (0x081cad98 re-classed, 0x081d719c promoted) |
| IT2 baseline refusals | 13 | `it2-rows.jsonl` validation-failed rows, last-wins |
| JD batch-1 exclusions | 7 | RESULTS-JD §4 (6 coverage-partial + 1 no-comparable) |
| JR coverage drift | 4 | RESULTS-JR §4 |
| IS2 pair | 2 | RESULTS-IS2 §1 (0x0836457c, 0x0834f110) |
| MF pair | 2 | RESULTS-MF §3 (0x0825c4bc, 0x08238184) |
| IV4 keep-rule case | 1 | RESULTS-IV4 §2 (0x081fcf2c) |

Notes: (a) IT2's RESULTS text groups its 13 as "coverage-
partial (10)" + FAIL (3); its rows file — which governs —
gives 7 coverage-partial, 3 no-comparable and 3 FAIL, the
no-comparable three being the balance of the partial-coverage
group. (b) The two individually named records in the brief,
0x0836457c and 0x0834f110, are IS2's pair (their sensitivity
was recorded there, from Task GJ standings). (c) The 11 dual
memberships are all IJ∩HG. (d) Standings at measurement: 165
C-semantic, 1 C-byte (0x08238184), 41 asm (all HG stays).
Population file: `decomp/cwork/mm/population.json` (builder:
`build_population.py`), each record tagged with its source
tranche(s), the mechanism as recorded, and its recorded build
(206 × gcc13@-Os, 1 × llvm-et@-Os).

## 2. Method

**Route.** One instrument for every record: the current
standard one-record route, `decomp/tools/fw-opt/
fw_opt_driver.py` (GU/HB+HM formed-chain configuration, daemon
only; the GV guard refuses Python adjudication), at the
ledger span size, on the record's candidate — the shipped
ledger source for C standings; for the 41 asm stays, the
HG-era candidate file, which exists only in the shared tree's
uncommitted stratum and was borrowed read-only (sha256 of
each in `mm/borrowed-candidates.json`; the copies in this
worktree are deliberately not committed, the LJ/LR pattern).
0x08218f68, whose ledger source is now a Rust port, was run
through `fw_opt_driver_rs.py` (its C-driver error row is
superseded by the supplementary rs leg).

**Recipes.** Leg A = the record's recorded build config;
leg B = the current standard build gcc13@-Os, run separately
only where A ≠ B (for 206 records A == B and the single run
serves both; the source tranche's own era measurement is the
second witness). For HG records the recorded-recipe witness
is HG's own sweep+toggle pair (era-tranche config on the
corrected chain, declaration declared vs suppressed).

**Daemon — build and cross-validation.** Built in-worktree
from the committed source via `tools/ae2run/build.sh`
(native). The chain's managed path was NOT used: resolving
through `ae2run_host` triggered its PGO recovery build and
left the first leg waiting on it (the MF pattern; pinning
the canonical path itself routes through the managed path,
because the client treats canonical-path pins as managed).
The gates therefore pinned the in-worktree binary copied to
a non-canonical scratch path (`mm/ae2run-mm`, md5
598fb3e976e7090251125b40461eee1e — the build.sh binary after
the managed rebuild from the same committed source) via
AE2RUN_BIN + AE2RUN_HOST_OFF=1, the LV/MF mechanism.
Cross-validation, before any verdict was trusted and
continuing through the run — the daemon reproduces era
figures digit-for-digit wherever the era figure is itself a
driver-route measurement:

- 0x0825c4bc (MF): FAIL, 34 comparable, 1 failure, blocks
  4/5 — exact.
- IT2's FAIL trio: 0x081ca424 / 0x081ca444 FAIL cmp 1 f 34;
  0x081ca468 FAIL cmp 31 f 4 — exact, comparable included.
- IT2's 0x082d2f80 / 0x082d32a0: coverage-partial cmp 1,
  blocks 4/6 — exact.
- 0x0836457c (IS2): coverage-partial 98 / 0, blocks 13/24 —
  exact.
- 0x08355330 (IJ2): coverage-partial 114 / 0, blocks 5/6 —
  exact.

**Span size is part of the recipe** (recorded because it bit
during this task): a detail-capture re-run of 0x082ba358 at
size 432 (its candidate .text bytes) measured C-semantic
88/0, blocks 30/30; at the ledger span 286 it FAILs (3
comparable, 74 failures, blocks 13/28), reproducing the
batch row exactly. The 432 run is discarded and named here
so nobody cites it.

## 3. Results

Strata, in the brief's order: S1 the migration-blocking 15
(IT2 13 + MF 2); S2 the IJ/JD/JR/IS2 sets (85); S3 the HG set
(117 memberships, 106 fresh runs + 11 already measured in
S2); plus the IV4 special case. **All 207 records measured;
0 unresolved.**

| class | n | meaning |
|---|---|---|
| CONFIRMED | 40 | current route reproduces the standing exactly (full pass, 0 failures) |
| CORRECTED — caveat restatement | 113 | candidate passes every comparable case (0 failures) but the current case set leaves blocks unexercised; standing's full-coverage claim not re-certified; form unchanged (the KQ shape) |
| CORRECTED — demotion | 6 | candidate FAILs (failures > 0) on the current route |
| CORRECTED — promotion | 41 | asm stays whose candidate passes fully on both recipes |
| RECIPE-DEPENDENT | 6 | standing measurable only under its era recipe; payload annotates the binding; form unchanged |
| keep-rule case | 1 | §4; no standing action |

Per source (memberships): IJ2 29 corrected / 6 confirmed;
IJ3 17 / 2; IJ4 15 / 2 / 1 recipe-dependent; HG 85 / 32;
IT2 10 / 3 recipe-dependent; JD 4 / 2 / 1; JR 3 / 1; IS2 2
corrected; MF 1 corrected / 1 recipe-dependent.

### Demotions (6) — deliberate; parent integrates with override

| record | MM measurement | first failure | corroboration |
|---|---|---|---|
| 0x081ca424 | FAIL, 1 cmp, 34 f, 1/1 | case all-zero: r0 differs | IT2's own baseline: identical figures |
| 0x081ca444 | FAIL, 1 cmp, 34 f, 1/1 | case all-zero: r0 differs | IT2's own baseline: identical figures |
| 0x081ca468 | FAIL, 31 cmp, 4 f, 1/1 | case arg0=0x1: r0 differs | IT2's own baseline: identical figures |
| 0x0825c4bc | FAIL, 34 cmp, 1 f, 4/5 | case arg1=0x0: r0 differs | MF's baseline on its own rebuilt daemon: identical figures |
| 0x082197b8 | FAIL, 6 cmp, 1 f, 9/12 | case arg2=0x0: r0 differs | HG's sweep could not link the candidate in either arm; Task IG already recorded this source as a standing non-certification |
| 0x082ba358 | FAIL, 3 cmp, 74 f, 13/28 | case count2: r0 differs | HG's sweep: FAIL in both toggle arms |

### Promotions (41)

All 41 HG asm stays: HG's sweep measured C-semantic in both
toggle arms (era config), and the current standard route
measures a full pass (C-semantic, 0 failures, full block
coverage) for every one. The stays rested on era-chain
verdicts that neither recipe reproduces. Each payload row
names the candidate path and its sha256; **the candidate
files exist only in the shared tree's uncommitted stratum**
(§2) — the integrating task must stage them (an LR-style
commit of that stratum would settle the whole class).

### RECIPE-DEPENDENT (6)

- 0x08238184 (C-byte): its recorded build llvm-et@-Os cannot
  be built through the route — the route's clang rejects the
  chain's GCC-only flag at the baseline compile, reproducing
  MF's recorded error exactly; under gcc13@-Os the candidate
  FAILs (1 cmp, 27 f). Its standing proof is config-scoped
  by its own text (byte-identical under six named clang
  configs) and is unrefuted under those configs; no current
  route can execute them. The payload row makes the binding
  explicit; the form stands.
- No-comparable five (0x081cc1ca, 0x082f50a0, 0x0834328e —
  IT2; 0x08225e0c — JD; 0x082fd8c8 — IJ4): the current
  route's case generation produces zero comparable cases
  for these entries (0 comparable, 0 failures). Neither
  confirmed nor contradicted — measurable only under their
  era recipes; payload rows annotate the binding.

### CONFIRMED (40) — era exclusions that no longer bite

The current chain reproduces these standings exactly,
including several whose era measurements failed to: the
IJ∩HG records 0x08206ab8, 0x08282f68, 0x082d22a8,
0x08357b2c, 0x081fc368; JD's 0x081fb38c and 0x0828c26c;
JR's 0x081fa320 (its drifted block is exercised again —
coverage drift runs in both directions); and 32 HG in-C
records whose sweep verdict was coverage-partial but which
measure full passes today. Full list in
`mm/classification.json`. No payload rows.

### The two named singles

- 0x0836457c (IS2): coverage-partial 98/0, blocks 13/24 —
  digit-identical to IS2's measurement; caveat row.
- 0x0834f110 (IS2): after IS's 24-minute stall and IS2's
  unfinished run, MM's solo leg completed in 564.3 s:
  coverage-partial, 7 comparable, 0 failures, blocks 6/10;
  caveat row. The record is adjudicable, just slow — three
  tranches' worth of "unmeasurable" was a budget property,
  not a verdict property.

### Net census effect of the payload (if integrated in full)

+41 promotions − 6 demotions = **+35** on the base this
tranche measured against (7,295 in C of 11,228 at
dd9ad2e25) → 7,330. Caveat and recipe-binding rows move the
headline by zero.

## 4. The keep-rule question (0x081fcf2c) — recommendation

**Recommendation: relax the exact-hold keep rule from
comparable EQUAL to comparable ≥ baseline, gated on
0 failures, full block coverage, tier ≥ baseline, and a
recorded explanation of the increase's origin — with the
explanation requirement doing the work equality did.**

Evidence, all measured in this task or re-measured for it:

1. **Comparable counts are chain-state, not code.** MM
   re-ran IV4's gate pair on the current chain: the
   baseline (standing port, `iv4/before/`) measures **89**
   comparable today against IV4's recorded **80**; the
   variant measures **89**, as it did for IV4. Both legs:
   C-semantic, 0 failures, blocks 12/12, candidate .text
   190 B. The 9-case gap that discarded the variant was
   the baseline's under-measurement at IV4 time; under
   today's chain the discard would not happen — the pair
   passes the EQUAL rule exactly. Nothing about either
   file changed.
2. **Drift runs in both directions.** JR's four: three
   still measure one block short (coverage loss vs the
   band2 era), the fourth (0x081fa320) measures full
   coverage again. A rule that treats a count as a code
   property will convict and acquit the same code as the
   chain moves.
3. **Scale of the noise.** Of HG's 76 in-C records, HG's
   sweep (post-GI config) measured 74 coverage-partial;
   the current route measures 32 of the 76 as full passes.
   The case/coverage formation has moved materially twice
   since the standings in question were recorded.
4. **What equality was protecting against** is a variant
   that quietly narrows the evidence — comparable DROPPING
   below baseline, or coverage shrinking. A ≥ rule with
   0 failures, full coverage and tier ≥ keeps that
   protection where it belongs: decreases still discard;
   increases are admitted only with the increase explained
   (case-set change, block-formation change) in the row.

What this task does NOT do: change the rule, or re-admit
0x081fcf2c's variant. The record's standing port stands;
the variant file (`iv4/variants/copy_adjust_table__
081fcf2c.rs`) is preserved, and under the recommended rule
it would be a keep on today's measurements (89 ≥ 89,
0 failures, 12/12, +0 B) if a future IV batch re-gates it.
The decision is the parent's.

## 5. Incidents

1. **Daemon cold start (the standing trap, again).** The
   first S1 attempt routed through ae2run_host's managed
   path, which launched a PGO recovery build and left the
   leg waiting ~25 min at 0 CPU. Killed; solved by the
   scratch-path pin (§2). No verdict was taken from any
   managed-path run.
2. **Service restart mid-S2** killed the runner on the
   0x0834f110 leg; 72 S2 rows were already checkpointed in
   rows.jsonl and the remaining 12 were run as an explicit
   address list. 0x0834f110 was deferred to a solo run
   (§3), which completed.
3. **Wrong-span detail run** (0x082ba358 at 432) — caught
   because its verdict contradicted the batch row;
   discarded, recorded in §2 and
   `mm/rows-supplementary.json`.

## §gates

(a) **Payload figures vs raw output:** every payload row's
    figures were generated from `mm/rows.jsonl` (+ the
    supplementary legs) by `mm/classify.py`, not
    transcribed; a programmatic check re-verified that each
    row's comparable figure matches its raw row — 0
    mismatches over 166 rows. Cross-era digit-exactness
    (§2) covers 8 further records against three tranches'
    independent measurements.
(b) **Counts re-derived:** population 207 = 218 memberships
    − 11 dual; classes 40 + 113 + 6 + 41 + 6 + 1 = 207;
    payload 166 = 160 corrected + 6 recipe-dependent;
    per-source tallies recomputed from classification.json.
(c) **Staged sources syntax-checked:** no shipped source
    was modified by this task; nothing to stage.
(d) **Name scrub:** 0 matches over all MM artefacts, the
    payload and this file (pattern read from
    `~/workspace/.scrub-name`, never printed).
(e) **Confinement:** `build_segment.py --model 865
    --baseline custom` on the final tree:
    `"confinement_pass": true` (8,012 diff bytes, all
    inside the change set — the standing figure; MM
    touches no segment source).
(f) **Ledger:** untouched. The payload's demotions are
    deliberate and flagged for the parent's explicit-
    override integration; the promotions require the
    candidate staging named in §3.

## Artefacts

- `decomp/cwork/adjudication-mm.json` — 166 payload rows.
- `decomp/cwork/mm/population.json` — the union population
  with per-record provenance, mechanisms, recorded builds.
- `decomp/cwork/mm/rows.jsonl` — 206 batch rows;
  `rows-supplementary.json` — the rs leg + fail details +
  the discarded wrong-span run; `rows-iv4.json` — the
  keep-rule pair re-run.
- `decomp/cwork/mm/classification.json` — per-record class
  and rationale for all 207.
- `decomp/cwork/mm/build_population.py`, `mm_run.py`,
  `mm_iv4.py`, `classify.py` — the tooling;
  `borrowed-candidates.json` — sha256 of the 41 borrowed
  candidate files.

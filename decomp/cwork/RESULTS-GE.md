# RESULTS-GE — Task GE: the last untriaged band-4 populations

Date: 2026-12-23. Tree: fork-rewrite main @ 5823a365. Scope: S865
only (the maintainer's 2026-12-19 re-scope). Payload:
`decomp/cwork/adjudication-ge.json` (1,084 rows: population A
717/717, population B 367/367). GE does not touch the ledgers
and dissolves nothing; the parent integrates.

**Headline: 558 promotions** (553 C-semantic + 5 C-byte; 549
by GE's own chain + 9 Task GC promotions carried forward for
population-B entries GC already adjudicated), **524 stays**,
**2 DISSOLUTION-CANDIDATE flags** for the maintainer's
decision (§2). With GE, every one of band 4's 5,018 census
rows and all 367 Ghidra-only entries carries a verdict.

## §1 Population A — the 717 Ghidra-unseen census rows

Derivation (tools/ge_populations.py): FU's own classification
rule (diff_census.py `containing()`, verbatim) over
population-fs-band4.json — not a Ghidra entry, and no Ghidra
[min,max] span walked back from the nearest preceding entry
contains the row. The count reproduces FU's 717 exactly.
GC's correction is recorded per row: only **10 of the 717 lie
inside any true Ghidra body range** (gc-ghidra-bodies.json);
they were probed individually at their census spans per GC's
loose-in-body precedent (4 of the 10 promoted). The other 707
are outside every Ghidra body — but "Ghidra does not see it"
turned out to mean very little:

| outcome | rows |
|---|---|
| **PROMOTE C-semantic** | **458** (formed 360, verify 97, steer 1) |
| coverage-partial | 103 |
| no-comparable-cases | 79 |
| candidate-nontermination | 38 |
| no-candidate | 13 |
| divergence | 12 |
| extended-FAIL (10 INCONCLUSIVE + 1 FAIL) | 11 |
| thin | 1 |
| DISSOLUTION-CANDIDATE | 2 |

Pipeline accounting: probe (fp_probe per record) produced
177 C-semantic winners of 717; verify confirmed 97, steered
1 more; the formed chain (FT seeder + FW build fixes + FY
compare fixes + FZ joint steering) took the 550 records the
std chain left no-comparable or coverage-partial and
promoted 360 of them. **64% of the rows Ghidra never saw are
now proven C.** FU's read of this class as dissolution
suspects is refuted as a population claim: these are
overwhelmingly real functions in a stratum Ghidra's
first-pass analysis simply did not reach (census confidence
was already soft: 671 probable, 34 heuristic, 12 confirmed;
150 rows carry census caller evidence).

Stay classes are the programme's standing ceilings, not new
shapes: the 103 coverage-partials join the steering-
vocabulary population (their arms' reaching conditions are
outside the joint-steering vocabulary, per-block reasons in
the formed blocks); the 79 formed no-comparables sit at the
seeder's named shape ceilings; the 38 candidate-
nonterminations (candidate does not return where the
original completes, probe-level) are the largest
unconvicted class GE leaves — a plausible single generator
shape for this stratum, named here as the next conviction
look, not worked around.

## §2 Dissolution evidence — 2 candidates of 100 examined

The 100 population-A rows the chain produced nothing for
(no candidate, or no comparable case at any stage) were put
through the FS evidence standard per record
(tools/ge_dissolution.py): decode coherence (linear sweep +
gen_band reachable set), prologue/epilogue structure,
neighbourhood winner behaviour (±8 census rows), census
caller evidence. **97 of the 100 decode coherently with
closing reachable sets** — real functions the input
formation could not feed; they stay as named-ceiling stays.
Only 2 meet the full bar (incoherent decode AND no caller
evidence):

- **0x0831b002** (36 B, heuristic, prologue_scan only,
  caller_count 0): linear sweep desyncs after 14 B;
  gen_band refuses — undecodable at 0x0831b010.
- **0x0831b00a** (28 B, heuristic, prologue_scan only,
  caller_count 0): linear sweep desyncs after 6 B; the
  same undecodable point 0x0831b010.

Both rows' spans run into the byte sequence at 0x0831b010,
8 B below the first — adjacent fragments of one incoherent
patch, just under 9 KB below the dissolved region's start
(0x08313424); their ±8-row neighbourhood is mixed (3 in C,
1 dissolved, 12 other stays), so the flag rests on the
per-record decode evidence, not on a region claim. The
payload carries DISSOLUTION-CANDIDATE verdicts with the
full evidence blocks (`ge_dissolution`). GE dissolves
nothing; the decision is the maintainer's.

The one Ghidra entry inside the dissolved region,
FUN_0832ee54 (population B, 564 B), was adjudicated too:
the generator produced no candidate for its span and GE's
structural classifier finds no coherent function shape
from its entry. It neither converts nor proves itself a
function; GE's negative data points are recorded in its
payload entry and it remains a band-X manual-look item.

## §3 Population B — the 367 Ghidra-only entries

Derivation: Ghidra entries in the CM4 app segment with no
census row; size = true body bytes (GC body ranges).
Buckets reproduce FU exactly: 173 ≥ 64 B, 79 of 16–63 B,
115 < 16 B. None is called by any census row (the census
call graph never references them), and none lies inside
another Ghidra body.

Structural classification (tools/ge_classify.py — capstone
reachable walk confined to each entry's true body ranges):

| class | ≥64 | 16–63 | <16 | total |
|---|---|---|---|---|
| whole | 164 | 61 | 73 | 298 |
| tail | 6 | 12 | 13 | 31 |
| case-body | 0 | 4 | 2 | 6 |
| thunk | 0 | 0 | 10 | 10 |
| undecodable | 3 | 2 | 17 | 22 |

Two classifier defects were caught and fixed before any
verdict rested on the output, and are recorded here so the
numbers are not misread later: the first run treated `bl`
as an unconditional branch (217 false "tail" calls), the
second missed `pop.w` as a return (103 false "undecodable"
calls). The table above is the third run. The chain then
refuted the classifier in the other direction where proofs
exist: 5 entries classified tail/undecodable promoted
through the full chain (0x0822a4b8, 0x0828d80c, 0x082c0d44,
0x083594b4, 0x0835aad0) — classification is triage
evidence, the chain is the verdict, per the FU/GC lesson.

Adjudication routing: the 20 ≥64 B entries GC already
adjudicated as unit heads carry GC's verdicts forward
verbatim (9 of them promotions; marked `ge_note`). The
remaining ≥64 B entries and the 61 mid-size entries
classified whole were probed at reachable-set adjudicated
spans (all 215 closed inside the Ghidra span; 17 payload
entries declare an adjudicated span differing from the
Ghidra body byte count). Sub-16 B entries and mid-size
non-whole entries received classification verdicts only
(132 entries), each naming its deflection target where it
has one: the 10 thunks are lone `b.w` veneers (4 B each);
the tails exit to named function entries; the case-bodies
exit into named interiors.

| outcome (all 367) | rows |
|---|---|
| **PROMOTE** | **100** (C-semantic 95, C-byte 5; formed 54, verify 27, steer 5, probe C-byte 5, prior-GC 9) |
| classification only | 132 |
| coverage-partial | 94 |
| candidate-nontermination | 16 |
| no-comparable-cases | 7 |
| no-candidate | 5 |
| extended-FAIL | 4 |
| divergence | 4 |
| thin | 3 |
| tooling-error | 1 |
| probe-timeout | 1 |

One toolchain incident, named: verify_band's first B run
died uncaught on 0x08304398 — an FP_HARD winner whose
candidate is an integer bit-pattern render, so verify_dn's
mechanism check voids its hard-float build (the FR class).
The record was adjudicated by FR's fr_fp_adjudicate route
(semantic PASS, s0 observed bit-exact; coverage-partial
6/33, steered, formed — it sits in the coverage-partial
class), and the remaining 58 winners verified normally.
No other record in either population is FP_HARD.

## §4 Process notes

Every stage checkpointed per record; the box killed or
restarted runners repeatedly (probe wrappers OOM-killed
after their data was saved, formed/steer shards SIGTERM'd
mid-run) and every stage resumed from its checkpoints —
gate (b) re-derives every outcome from the raw files, so
no record was lost or double-counted. All runs set TMPDIR
into the workspace (the FS /tmp lesson); formed runs held
at 2-shard concurrency (the GC OOM lesson). External
generation route: used nowhere — generation never bound in
either population.

## §5 Band 4 — closing account

Band 4 (5,018 census rows) is now fully adjudicated:
the 3,048 Ghidra-confirmed rows (FV 354 + FX 1,414 +
FY/FZ tranches), the 1,253 inside-larger rows and their
units (GC: 739 promotions, 60 unit dissolutions), the 74
FW fragments and their parents (GC/GD), and GE's 717
unseen rows (458 promotions). The 367 Ghidra-only entries
are triaged (100 promotions recorded out-of-census with
`"census_row": false`, 132 classification verdicts, the
rest named stays). What band 4 leaves behind, as stood-up
populations for successor tranches:

- **Coverage-partials**: GC's 307 + GE's 197 (103 A + 94 B)
  on top of the earlier bands' — the steering-vocabulary
  tranche remains the largest single successor.
- **Divergences**: GC's 70 + GE's 16, plus GE's 54
  candidate-nonterminations (38 A + 16 B) as an
  unconvicted single-shape suspect class.
- **Formed no-comparables**: GC's 113 + GE's 86 — seeder
  shape ceilings.
- **The maintainer's desk**: the 2 dissolution candidates
  of §2, and FUN_0832ee54's manual look in the dissolved
  region.

S865 in-C total moves by +549 promotions on the parent's
integration (558 payload promotions minus the 9 already
counted via GC), plus 100 of them out-of-census (the
parent recounts against the 11,278-row active census;
out-of-census promotions carry `"census_row": false`).

## §gates — Ship-It gates (tools/ge_gates.py, fresh run)

- (a) Header-vs-raw: 515 promotions checked — all 460
  mechanism promotions (every population-B promotion and
  every formed-chain promotion) plus a 55-record ≥10%
  sample of the rest; staged headers' coverage figures
  match the deciding raw entries and payload verify/
  formed blocks equal the raw entries. 0 problems. (The
  first gate run caught a real defect: C-byte promotions
  were staged with the semantic header, which does not
  carry the byte-pass builds; a C-byte header form in
  the established shape was added to ge_assemble and
  the payload re-assembled — the run reported here is
  the re-run, green.)
- (b) Counts re-derived from the raw probe/verify/
  steer/formed files by an independent implementation
  of the precedence rules: 549 re-derived promotions
  + 9 prior-GC = 558 payload promotions, 0 mismatches;
  popA 717/717 and popB 367/367 payload coverage
  asserted; 20 GC-carried and 132 classification-only
  entries accounted.
- (c) All 558 staged sources syntax-clean as a set
  (arm-none-eabi-gcc -fsyntax-only). 0 failures.
- (d) Name-scrub: 567 GE product files scanned
  (payload, populations, classify/dissolution files,
  staged sources, ge tools) — the maintainer's personal
  name occurs in none. (RESULTS-GE.md itself was
  scrub-checked separately after writing.)
- (e) Segment confinement with sources staged:
  `build_segment.py --model 865 --baseline custom` —
  confinement_pass true, diff_bytes_total 8,012 (the
  standing custom-baseline diff). Pre-integration
  caveat: the payload is not integrated into the
  ledger, so the staged sources are inert for the
  build until the parent integrates
  adjudication-ge.json; the post-integration rebuild
  is the parent's check.

Deliverables: `adjudication-ge.json` (1,084 verdicts;
promotions carry `source`, population-B entries carry
`"census_row": false`, staged per the FG2 layout under
`src/app/<band>/` with FG2-form proof headers),
`population-ge-a.json`, `population-ge-b.json`,
`population-ge-b-big.json`, `ge-classify-b.json`,
`ge-dissolution.json`, `ge-nooutput-a.json`, raw chain
files `results-ge-probe-{a,b}-*.json`,
`adjudication-ge-raw-{a,b}.json` (+ `-b-fp`),
`adjudication-ge-steer-{a,b}.json`,
`adjudication-ge-formed-raw-*.json`, tools
`ge_populations.py`, `ge_classify.py`, `ge_steer_run.py`,
`ge_formed_run.py`, `ge_dissolution.py`,
`ge_assemble.py`, `ge_gates.py`. Payload + this file
mirrored to the old work copy's `decomp/cwork/`.

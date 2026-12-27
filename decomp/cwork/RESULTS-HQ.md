# RESULTS-HQ — Task HQ: main-track sweep for the gen_band umlal carry-loss class

S865 census: **7,236 in C of 11,228 active (64.4%)**,
unchanged by this task (0 promotions, 0 impugned
promotions, 1 record re-classed). Payload:
`adjudication-hq.json`, **1 entry** (the brief's rule:
the payload carries only records whose evidence
actually changes). All adjudication ran on the wired
ae2run daemon (hm_run, the GU/HB/HM configuration);
no Python adjudication anywhere.

## Headline

**No main-track candidate was ever generated with the
buggy umlal render, and no promoted record is
impugned.** The buggy emission existed for ~45 minutes
of generator history (added by Task HO at dc6ca2f5,
2026-12-27 09:07; fixed by Task HP at 4b2ebd91,
09:52), and in that window it was exercised only by
the boot track. Before HO, gen_band had **no
umlal/smlal/umaal emission at all** — the render
switch fell through — so main-track bodies using
those instructions could not be generated, let alone
generated wrong. The sweep's one affected record
(below) is a no-candidate stay whose first-ever
candidate, generated with the fixed generator,
exonerates the umlal sites by isolation control and
diverges on a different, named class.

## Item 1 — the fix on this tree

Confirmed: `decomp/cwork/tools/gen_band.py` (the
umlal/smlal/umaal render, ~line 1729) builds the
accumulator as `(((uint64_t)rhi << 32) |
(uint64_t)rlo)` and emits `_p = {acc} + {prod}` — the
accumulator is parenthesised before the `+`, so the
low word's carry into the high word is preserved.
HP's fix (commit 4b2ebd91) is an ancestor of this
tree's HEAD and is the only emission site.

Emission-pattern history (git, gen_band.py since
HM's cff5957f): exactly two commits touch the file —
dc6ca2f5 (HO: the umlal emission ADDED, in the buggy
unparenthesised form) and 4b2ebd91 (HP: the
parenthesisation fix). No other generator change
exists in the window, which is what makes the
regression controls below exact.

## Item 2 — pattern census, by ledger state

Two censuses, both mechanical:

**(A) Source-form census** (`tools/hq_census.py`, the
hm_census1 shape): every main-track candidate source
on disk (staged sources of record + generator outputs
via the newest payload priors) scanned for
umlal-class header instructions whose rendered block
carries the buggy accumulator form
(`<< 32) | (uint64_t)rlo +`, no closing parenthesis
before the `+`). **9,827 candidate sources checked;
population 0.** No main-track source — promoted or
stay — contains the buggy render, or indeed any
umlal-class instruction in its header listing at all.

**(B) Descent census** (`tools/hq_census2.py`):
gen_band.Func (recursive descent — the generator's
own body definition) constructed for every census
row at its ledger span plus its adjudicated span
where a size correction is on record; 138 rows are
not constructible (they fail descent for unrelated
reasons and never had candidates either). **Exactly
1 record's body contains umlal-class sites:**

| record | form | sites | state |
|---|---|---|---|
| 0x081ca518 | asm | 0x081ca562/56a/572, all umlal | no-candidate stay (Task GT: "generator produced no candidate for the adjudicated span"; GT probe detail: "no candidate generated (both backends unsupported)") |

Split by ledger state, as briefed: **promoted
(C-byte/C-semantic): 0. Asm stays: 1** (diagnosis
no-candidate). The census accounting is the
deliverable for the other 11,227 active rows: their
bodies contain no umlal-class instruction, so the
defect class cannot touch them.

## Item 3 — re-adjudication of the stay (0x081ca518)

Candidate regenerated with the fixed generator
(`cwork/hq-gen/sim/fn_081ca518__081ca518.c`): all
three umlal sites render in the fixed form.
Re-adjudicated on the wired chain (hm_run):
**FAIL, 21 comparable, block coverage 5/15**, first
divergence `case arg1=0x0: r0 differs`. The record is
re-classed **no-candidate → divergence stay**; it
remains asm.

**Isolation control (the HM stop-rule treatment,
run before recording):** the pre-fix buggy candidate
was reconstructed from the fixed one (accumulator
unparenthesised at the 3 sites, nothing else
touched; `cwork/hq-gen-buggy/`) and adjudicated
under the identical chain: FAIL, 14 comparable, 5/15.
Per-case attribution:

- **7 cases FAIL under the buggy candidate and PASS
  under the fixed candidate** — all-zero, all-one,
  count2, count4, count8, field-index, string. These
  exercise the umlal accumulation; the carry loss
  was their deciding divergence. The HP fix is
  proven live on a main-track record.
- The remaining divergences (arg1/arg3 sweeps) occur
  under **both** candidate forms, so they are not
  the umlal defect and not a generator regression:
  they are this record's own divergence class — the
  FP-cluster entry-state family Task HP worked on
  the boot-track twin of this routine shape
  (RESULTS-HP item 1: entry callee-saved state read
  after stubbed calls, reachable only inside the
  abstraction). Convicting or modelling that class
  is bug-hunt work, outside this sweep; the payload
  entry records the attribution so the next tranche
  starts from it.

## Item 4 — promoted-set re-verification

The promoted population is empty (Item 2), so there
is nothing to re-verify and **no promotion is
impugned**: no fixed candidate FAILs where a buggy
one passed, because no promoted candidate ever
contained the render. Named here at the top level,
per the brief, rather than buried: the impugned set
is empty by census, not by omission.

## Item 5 — regression spot-check (pattern-scoping)

Generator level: 8 HM-era records (3 HM promotions,
1 HM reconfirmed C-semantic, 4 HM stays — the
item-1 specimen 0x081ca76c among them), none with
umlal bodies, regenerated with the current gen_band:
**8/8 byte-identical** to their sources of record
(`hq-regen-diff.json`). Since cff5957f the generator
changed only in the two umlal commits, identical
output on non-umlal bodies proves the change is
pattern-scoped.

Chain level: 6 of the 8 re-adjudicated under the
current wired chain with the HM configuration:
**6/6 reproduce their HM verdicts** — 0x082174a8,
0x081e412c, 0x082b9adc C-semantic; 0x081ca76c
coverage-partial (35 comparable, 10/12 — HM's
figures exactly); 0x0824cec0 coverage-partial (30,
3/8 — exact); 0x08223954 C-semantic (37 comparable,
5/5 — exact) once the HM frame-shift registry is
loaded via hm_run's `--shifts` (a first run without
it FAILed 36/4-of-5: the operator omission is
recorded here because it is exactly the kind of
false regression this spot-check exists to catch;
with the registry, HM's promotion figures reproduce
to the case).

## §gates (Ship-It) — tools/hq_gates.py

- (a) Headers vs raw: 0 promotions (vacuous); the
  payload's single entry's formed figures + the
  isolation-control figures re-derived from
  hq-raw.json / hq-raw-buggy.json — 100% of the
  payload checked — **PASS**.
- (b) Counts re-derived: censuses recounted (9,827
  checked / 0 buggy sources; 1 descent-body record);
  regen diff 8/8 identical; regression verdicts 6/6
  reproduced — **PASS**.
- (c) Sources syntax-checked as a set: no sources
  staged into decomp/src (no promotions); the
  regenerated fixed candidate + the buggy control
  candidate pass arm-none-eabi-gcc -fsyntax-only
  under the harness types header — **PASS**.
- (d) Name scrub over the payload, this file, the
  census files, the HQ tools and the regenerated
  candidate — **PASS** (0 matches).
- (e) Segment confinement build
  (`build_segment.py --model 865 --baseline custom`)
  with nothing new staged: `"confinement_pass":
  true` — **PASS**.

## Named remainders

- 0x081ca518 stays asm as a divergence stay: its
  residual class is the FP-cluster entry-state
  family (RESULTS-HP), not the umlal defect. Its
  first candidate now exists, so future tranches
  adjudicate it as an ordinary divergence record.
- The 138 descent-non-constructible rows were not
  body-censused by descent; they never had
  candidates under any generator vintage, so no
  buggy candidate was ever adjudicated for them —
  nothing in this defect class is owed there.

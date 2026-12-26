# Task GZ — the extent oracle, and the fragments re-adjudicated against it

Date: 2026-12-26. Baseline: fork `2e3ce025` (Task GY).
S865 at task start: **7,189 in C of 11,232 active census
rows (64.0%)**; 418 dissolved rows retained for audit.
Population: Task GY's 358 fragment rows. The maintainer
chose this route explicitly (2026-12-26): build the
stronger extent oracle, then re-adjudicate the fragments
against it.

## 1. Phase 1 — the oracle, and its calibration

`tools/gz_oracle.py` reconstructs function extents across
the whole S865 segment from fused independent evidence:

- **Roots, tiered by evidence strength** (12,069 roots):
  T0 known entry points + census vector-table entries
  (18); T1 Ghidra true body entries (6,481); T2 ledger
  call-graph (caller_count > 0, or a target in any row's
  `calls`) (988); T3 address-taken (aligned segment word
  equal to addr|1: ≥2 references, or 1 reference plus a
  prologue at the entry) plus **every census entry** — a
  census entry is itself a vote (4,536); T4 prologue scan
  (`push {...,lr}` / `stmdb sp!, {...,lr}`) over bytes no
  T0–T3 closure covered (46).
- **Per-root reachable-set closure** over the instruction
  stream with the programme's own descent engine
  (`tools/gen_band.py` `Func`: branches, cbz/cbnz, TBB/TBH
  and word-table jumps), over a 64 KiB window with **no
  next-root cap** — GY's rooted-head test capped closure
  at the next rooted head or 16,384 B, which is exactly
  the ceiling this task removes. Extent = the end of the
  furthest reachable instruction.
- **Per-extent record**: span, reachable instruction
  count, return count (`bx lr` / `pop {pc}` / `mov pc,lr`),
  external call targets, whether the closure crosses
  another root, and an ASCII fraction over the extent
  bytes. An extent whose bytes are ≥55% printable/whitespace
  over ≥32 B is classed **data-suspect** — the tiled region
  is dense with string tables (ATCI command strings,
  lock-source names) that a pure descent happily "closes"
  over; reachability alone is not code evidence there.
- **Confidence**: proven (a proven span exists; it
  overrides) > strong (tier ≤ 2, has a return, closed, not
  data-suspect) > moderate (tier 3, same tests) > weak /
  data-suspect / error.

**Proven spans** (the calibration ground truth, 7,222):
every promoted row's adjudicated span from the tranche
payloads' declared size corrections (verdicts starting
PROMOTE), Task GC's adjudicated extents for rows now in C,
and ledger sizes of C-form rows whose proof text carries
no unit/enclosing/fragment caveat. **Where the oracle
disagrees with a proven span, the proven span is the
map's span** (`span` = proven, `oracle_span` preserved,
`proven_source` recorded).

### Calibration (mandatory gate, run before any use)

| class | count |
|---|---|
| exact | 6,895 |
| within 8 B | 7 |
| oracle-larger | 293 |
| oracle-smaller | 2 |
| closure-error | 25 |
| **agreement (exact + within-8)** | **6,902 / 7,222 = 95.6%** |

Disagreement classes, as data about the oracle:

- **oracle-larger (293, 4.1%)** — closure over-merge: the
  descent follows tail branches and fallthroughs into
  shared code past the proven end. Worst shape: tiny
  proven helpers whose closures absorb their neighbours
  (0x081ca424: proven 10 B, oracle 30 B; 0x081cd36a:
  proven 6 B, oracle 956 B). Proven wins in the map; an
  oracle-larger extent is never used as a parent span
  unless it independently passes the phase-2 unit bar.
- **oracle-smaller (2)** — 0x0824ff04 (proven 1,488 B,
  oracle 1,446 B) and 0x082fdc7c (proven 6,320 B, oracle
  6,298 B): the proven spans carry tail bytes the descent
  cannot reach (unreachable padding/dead tails inside the
  adjudicated span). Immaterial to parentage.
- **closure-error (25, 0.3%)** — descent failures,
  concentrated on 2 B census rows inside the data region
  (0x0830efee, 0x0830f112, 0x083107ba, all proven span
  2 B): not code at all; the error is the correct read.
- One calibration caveat, recorded plainly: agreement is
  measured over **adjudicated spans**. GY's thunk head
  0x0828d720 counts as exact (adjudicated span 15,748 B =
  oracle span) even though its proof exercised only its
  2-block reachable set — span agreement is not proof
  coverage. Phase 2 therefore keeps GY's accounting rule
  (conversion follows proof coverage, not span
  containment), enforced in `gz_assign.py` by excluding
  any head whose own promotion verdict states partial
  coverage ("promotes alone / no other row converts /
  reachable code only") from acting as a class-(a)
  container. That exclusion is what keeps 0x0828ecec,
  0x0828f0e4 and 0x08290a72 out of class (a).

**Verdict: the oracle is calibrated** (95.6% agreement,
every disagreement class enumerated, proven spans
authoritative). Phase 2 proceeded.

### Bogus-extent census

Among non-proven census rows, **212 rows** carry a
strong/moderate oracle extent differing from the census
size: the oracle corrects 212 census extents. The delta
distribution is bimodal (full per-row list in
`extent-oracle-gz.json` `bogus_rows`): most corrections
grow the extent (closure past the census's TBB/TBH
cut-off — the census walker under-closes), and a tail of
very large negative deltas (−150 KB … −825 KB) are census
rows whose "size" was a window-scale bogus extent of the
0x0828d720 kind, corrected down to the reachable closure.
These corrections are evidence in the map; GZ rewrites
no ledger size on their basis alone (a size correction
still requires an adjudication, per programme practice).

Deliverables: `extent-oracle-gz.json` (12,069 roots with
extent, containment inputs, confidence, evidence votes),
`calibration-gz.json` (per-proven-row classes).

## 2. Phase 2 — the fragments against the oracle

Assignment under GY's (a)/(b)/(c) rules exactly
(`tools/gz_assign.py`): **(a) 3 rows, (b) 33 rows in 31
units, (c) 322 rows.**

**(a) Dissolution candidates — 3, unchanged from GY.**
0x0831175e, 0x083117ae, 0x083117c6, inside GD's promoted
unit 0x08311728+188. Evidence only; nothing dissolved;
the maintainer's decision is still awaited. The oracle
added no new (a) rows — and, per the §1 caveat, correctly
refused three false ones inside the thunk's span.

**(b) Parents established — 33 rows in 31 units** (21
units adjudicated fresh in GZ, 10 reused from GY's run at
identical spans rather than re-run). Units adjudicated as
wholes on the wired chain (`tools/gz_run.py`: fp_probe at
the oracle span, then the formed chain with the full GC
fix set; promotion bar ≥4 comparable, zero failures, full
block coverage). Outcomes over the 31 units:

| outcome | units |
|---|---|
| PROMOTE | 1 |
| coverage-partial (zero failures) | 19 |
| no-comparable / no-candidate | 8 |
| FAIL | 3 |

- **The one promotion: unit 0x082ba358+298** (oracle
  confidence moderate: address-taken + census votes; the
  census had this row as a standalone fragment-class row,
  and the oracle's closure confirms it is a complete body
  at 298 B). 88 comparable formed cases, block coverage
  30/30, zero failures → **C-semantic**, staged at
  `src/app/082b/app_fn_082ba358.c`. The head is itself the
  population row; no member converts with it.
- The 3 FAILs: 0x08216ea0+23828 (the oracle's one
  over-merged moderate extent that reached adjudication;
  the formed run diverges on r0 in a field-index case —
  recorded as a unit-granularity divergence, NOT a
  candidate defect: the span itself is an over-merge, so
  the candidate was built over bytes that are not one
  body); 0x08238688+162 (the GX sp-flavour fragment shape
  reproduced at unit granularity: `sp differs` on the
  all-zero case); 0x08286b30+840 (GY's reused
  placement-clobber record, steering non-return).
- The 19 coverage-partial units are real bodies the
  formed case set does not cover whole (the GU ceiling
  classes apply unchanged); their 32 member rows stay (b)
  with the unit evidence recorded.

**(c) No parent establishable — 322 rows: the class's
terminal state under the oracle.** The oracle's evidence
for these rows is recorded per row in the payload: 160
are covered only by below-parent-grade extents (weak,
data-suspect, error, or proven extents of other rows that
do not contain them in their proven span); 116 lie inside
the dissolved region's address range (not themselves
dissolved) where the only covering extents are headed
inside the region or are data-suspect string-table
closures. The tiled region's true bodies, where they
exist, are entered by fallthrough from heads the closure
cannot separate from the surrounding data — no fusion of
the available evidence (call graph, Ghidra, address-taken,
prologue structure, closure) establishes them at parent
grade. **This is not a tranche-shaped residue**: the
remaining routes are the programme decisions GX/GY
already named — a slice-aware compare gate, or
maintainer-side dissolution — not another extent pass.

**Headline: 7,189 + 1 = 7,190 in C of 11,232 active
census rows (64.0%)** once the parent integrates this
payload (1 census promotion, 373 stay/evidence rows of
which 16 are unit-head rows outside the population).
Zero candidate defects convicted, consistent with GX:
the single new divergence (0x08216ea0+23828) is an
over-merge artefact of the oracle itself, convicted as
such above.

Payload: `adjudication-gz.json`, 374 rows (358 population
+ 16 unit-head rows), each with its GY prior reason and
its GZ class.

## 3. §gates

`tools/gz_gates.py`, all PASS:

- (a) Headers vs raw: the unit promotion's staged header
  and payload carry the raw run record's numbers (88
  comparable, 30/30 blocks); the calibration agreement
  rate re-derived from `calibration-gz.json` (95.6% over
  7,222 proven spans) and matched against the oracle map.
- (b) Counts re-derived: payload covers all 358
  population rows; the (a)/(b)/(c) split 3/33/322 sums to
  358; pre-integration headline re-derived from the
  ledger (7,189 in C of 11,232 active, 418 dissolved);
  bogus-extent census re-checked (212).
- (c) Staged sources syntax-checked as a set
  (`arm-none-eabi-gcc -fsyntax-only`): the 1 promoted
  source passes.
- (d) Name-scrub over all GZ products: 0 hits.
- (e) Segment confinement with sources staged:
  `build_segment.py --model 865 --baseline custom`
  reports `"confinement_pass": true`. Pre-integration
  caveat as usual: the payload is not yet in the ledger;
  the parent's post-integration rebuild is the deciding
  check.

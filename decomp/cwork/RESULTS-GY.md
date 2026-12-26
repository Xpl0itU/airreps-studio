# RESULTS — Task GY: fragment-parent completion

Date: 2026-12-26. Model: S865 (Pro 3 V7 TB) only.
Census of record at GY start (post-GX integration):
7,188 in C of 11,232 active census rows (64.0%). GY does
not touch the ledger — the parent merges
`adjudication-gy.json` by the standard record-diff
procedure.

## 1. Population

Rule (derived mechanically by `tools/gy_population.py`
from the ledger + the FQ..GX payload set): every census
row still `asm` whose standing diagnosis is the fragment
exit-state class —

| Set | Source | Rows |
|---|---|---|
| A | Task GX `gx_class` ∈ {convicted-fragment, convicted-fragment-sp} | 275 |
| B | Task GD payload fragment verdicts, not in A | 45 |
| C | explicit FQ/GC/EW fragment diagnoses in the current ledger reason | 34 |
| D | the GX structural test applied programme-wide (see below) | 4 |
| **Total** | | **358** |

Set D needs a note: GX's test is a FAIL's differing
register being callee-saved AND the span showing live-in
callee-saved reads or unpaired callee-saved writes. A
bare structural scan without the FAIL half over-matches
badly — 1,347 of 4,044 asm rows carry the span shape
(most partial spans do) — so the scan was run in its
faithful form: every tranche payload was searched for a
recorded FAIL with a callee-saved differing register,
confirmed structurally. Yield: 4 rows (FR's 0x0828f0e4,
whose std extended-FAIL differs only in r4, and GD's
three swallowed rows 0x0831175e / 0x083117ae /
0x083117c6). Two GX rows whose *deciding* FAIL is r0
(0x0824f324, 0x08359f4c; an r4 diff appears only in a
secondary declared-model run) were tested and excluded —
GX classed them unresolved-flat on exactly that basis
and GY does not overrule it.

## 2. Method

1. **Containment** (`tools/gy_contain.py`): each row
   against (i) promoted census spans (ledger adjudicated
   spans), (ii) Ghidra true body ranges
   (`gc-ghidra-bodies.json`, the GC re-export).
2. **Container walk** (`tools/gy_units.py`, gd_units
   generalised to the full population): iterated
   containers — established GY units, GC adjudicated
   spans, census ledger spans, Ghidra bodies, then the
   nearest preceding census rows whose gen_band
   reachable set closes covering the span — up to 10
   climbs, top span settled by the gd own_span ladder.
   Result: 239 distinct walked units for 355 rows, 17
   rows with no walked unit. As in GD, most walk tops in
   the tiled region are NOT rooted entries.
3. **Rooted-head covering test** (`tools/gy_parents.py`):
   a true parent must be a ROOTED head (ledger callers,
   call-graph membership, Ghidra entry, or an entry
   instruction pushing lr) whose reachable set closes
   covering the fragment. Closed spans computed once per
   rooted head (ladder: ledger span, then next-rooted
   bound ≤ +16,384).
4. **Assignment** (`tools/gy_assign.py`): explicit
   rules — parent span must cover the fragment, be ≥ the
   fragment's size and ≤ 16,384 (larger reachable sets
   are gen_band over-approximations through branch
   tables, not established bodies); a self-parent counts
   only when its closed span strictly exceeds the census
   span; Ghidra-entry heads get an extra ladder rung at
   their Ghidra body span; units headed inside the
   dissolved data region are recorded but never
   adjudicated.
5. **Unit adjudication** (`tools/gy_run.py`, the gd_run
   pattern): fp_probe at the unit span, then
   `gc_formed.adjudicate_sized` with the GC fix set (FW
   build fixes, FRAME_RELATIVIZE, ENTRY_APSR=0, joint
   steering) on the wired chain (ae2run daemon via the
   ae2run_host resolver; no Python adjudication).
   Promotion bar (the GC formed bar): ≥4 comparable
   cases, zero failures, full block coverage.

Accounting rule (applied uniformly): a unit promotion
converts only rows whose bytes the unit's proof actually
exercised. A member converts when the promoted unit's
adjudicated span is a genuine body extent covering it —
not when it merely falls inside a bogus census extent
the proof's reachable set never touched (§4).

## 3. Outcomes (358 population rows + 1 unit head)

| Class | Rows | Meaning |
|---|---|---|
| (a) dissolution candidate | 3 | inside a promoted unit's adjudicated span; covered by its proof |
| (b) parent established, unit adjudicated, stayed | 16 | parent is real; the unit does not convert at full standard, so the fragment stays a slice of an unconverted body |
| (c) no true parent establishable | 339 | stay, structural evidence recorded per row |
| PROMOTE (unit head, not a population row) | 1 | 0x0828d720, §4 |

**Class (a)** is exactly GD's swallowed rows
0x0831175e, 0x083117ae, 0x083117c6: GD's promoted unit
0x08311728+188 covers them and its proof stands. They
are marked dissolution candidates in the payload —
evidence only; GY dissolves nothing (same treatment as
GT's 39).

**Class (b)**: 16 rows in 14 units. Unit outcomes: 12
coverage-partial (zero failures, partial block coverage
— the bodies are real but the formed case set does not
cover them whole; the GC §3 finding at GY scale), 1
fragment-shape FAIL at unit granularity
(0x081ca468+66: r4 differs — the head's own extent
correction does not cure the slice shape), 1 candidate
non-return on a steering case (0x08286b30+840 —
reproduces GD §3's individually diagnosed
placement-clobber record at its census span; GD's
diagnosis stands). No member converts.

**Class (c)**: 339 rows. The evidence is uniform in
shape and recorded per row in the payload: the iterated
walk tops at a head that is not a rooted entry; the
rooted-head covering test is negative; Ghidra body
containment is absent for 342 of the 355 non-(a) rows
(Ghidra created no bodies over most of the tiled
region). Specimen re-check (0x0830c474, GD's smallest
convicted parent): the nearest rooted heads above it
are a 16 B-spaced veneer field (0x0830a3b0–0x0830a400,
each closing at +10) and two prologue heads whose
reachable-set construction dies on undecodable words
inside their spans (0x0830ac24, 0x0830ad0a) — the
containing body is not establishable from the
programme's extent evidence. 116 of the (c) rows lie
inside the dissolved data region's address range (the
rows themselves are not dissolved); 1 further row's
only rooted covering head is a unit headed inside that
region (0x0831841a+1566), held unadjudicated under the
maintainer's ruling (GD §4 precedent).

## 4. The one promotion, and the accounting rule at work

Unit 0x0828d720+15748 promoted — and the headline span
is the trap. The head's census span is itself the bogus
15,748 B extent (an FS-era census artefact containing
116 census rows, 74 of them already in C). The code at
the head is a 2-block thunk (`b.w 0x082914a0; ldr
r0,[pc]; bx lr` at the target) whose formed proof is
clean: 79 comparable cases, block coverage 2/2, zero
failures. The head row therefore promotes to C-semantic
on its own proof, staged at
`src/app/0828/app_fn_0828d720.c`.

Its assigned member, fragment 0x08290a72, does NOT
convert: it sits 13,138 B into the bogus extent, is not
in the thunk's reachable set, and its "covering" was a
census-extent artefact. It is classed (c) with that
evidence recorded. This is the uniform accounting rule
of §2: byte-range containment inside an unproven extent
converts nothing; only proof coverage converts.

## 5. What would decide the (c) rows

Nothing in GY's evidence changes GX's named remedy:
the fragment class is a census-extent artefact, and the
rows leave only by (i) a slice-aware compare (a
programme decision — standing position since FW is that
no exit-state forgiveness is added, since it would
weaken every proof in the programme), (ii) maintainer
dissolution of rows shown to be non-entries (the
class-(a) route, extended by decision), or (iii) a
stronger extent oracle than gen_band reachable sets +
Ghidra bodies for the tiled region. GY takes none of
these unilaterally.

## 6. Gates (Ship-It)

- (a) Promotion headers vs raw chain output: the 1 unit
  promotion checked in full (comparable-case count and
  block coverage in the staged header match
  `gy-run.json`'s raw entry; the payload `formed` block
  equals the raw entry; the raw entry meets the formed
  bar). PASS (gate output: `gy-gates-out.json`; the
  gate's first run flagged both figures — a regex defect
  in the gate tool against the comment-wrapped header
  lines, the GD §gates pattern; the header was verified
  correct by direct read, the regex fixed, re-run
  green).
- (b) Counts re-derived: payload 359 rows = 358
  population rows (all covered) + the 1 promoted unit
  head; class counts (a) 3 / (b) 16 / (c) 339 /
  promotion 1 re-derived from the payload; every (b)
  unit found in `gy-run.json`; every (a) row verified
  inside its named container's adjudicated span. PASS.
- (c) Staged sources syntax-checked: the 1 staged
  source passes `arm-none-eabi-gcc -fsyntax-only`. PASS.
- (d) Name scrub: GY product files scanned — 0 hits.
  PASS.
- (e) Confinement with sources staged:
  `build_segment.py --model 865 --baseline custom` →
  `"confinement_pass": true` (with the staged source in
  `src/app/`). Standing caveat: the payload is not
  integrated into the ledger, so the staged source is
   inert for the build until the parent integrates
  adjudication-gy.json; the post-integration rebuild is
  the parent's check.

Programme position on the parent's integration: +1
C-semantic promotion (7,188 → 7,189 in C of 11,232
active census, 64.0%), 3 dissolution candidates marked
for the maintainer's decision, 355 population rows
re-classed with GY evidence, 0 rows dissolved by GY.

## 7. Files

- `decomp/cwork/adjudication-gy.json` — all 359 rows.
- `decomp/cwork/population-gy.json`,
  `containment-gy.json`, `gy-units.json`,
  `parents-gy.json`, `assign-gy.json` — derivation and
  parent evidence.
- Stage raws: `gy-run.json`, `gy-probe/` (per-unit
  fp_probe results).
- Tools: `tools/gy_population.py`, `gy_contain.py`,
  `gy_units.py`, `gy_parents.py`, `gy_assign.py`,
  `gy_run.py`, `gy_assemble.py`, `gy_gates.py`.
- 1 staged source under `decomp/src/app/0828/`.

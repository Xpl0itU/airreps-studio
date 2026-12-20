# RESULTS — Task FR: S865 full-census programme, band 2

Date: 2026-12-20. Tree: fork-rewrite (branch main). Ledgers
untouched — verdicts in `adjudication-fr.json` (705 rows);
promoted sources staged under `src/app/<band>/` in FG2 layout
with FG2-form proof headers.

## 1. Band-2 closing state

Work list: **705 census rows** = 598 (population-fq-band2) +
95 merged extent heads + 12 flows-into-next rows; 12 further
swallowed entries ride inside the 598 as census rows in their
own right. Probed population: 681 rows.

| outcome | rows |
|---|---|
| PROMOTE C-semantic | 381 |
| PROMOTE C-byte | 4 |
| STAY asm | 320 |
| **total** | **705** |

Band-2 conversion: 385/705 rows (54.6%); 385/681 probed rows
(56.5%). Every C-semantic winner received its coverage
adjudication in the same pass — probe → verify (128-case
extended differential + block coverage) → directed steering
for coverage-partials. No coverage-pending backlog remains.

**S865 position after this tranche merges: 1,381 + 385 =
1,766 in C of the 11,650 census (15.2%)**, up from 11.9%
after FQ. (999-subset position unchanged by this tranche:
845 in C / 154 asm.)

## 2. Extent adjudication (the 202 overlaps-next rows)

`tools/fr_extent.py` (gen_band recursive-descent reachable set
as span evidence) adjudicated all 202 rows whose census extent
overlaps the next entry:

- **95 merged** — the body flows into the next entry and
  closes within the two-entry span: probed as one unit at the
  adjudicated span, size correction declared (84 payload rows
  carry a declared `size_correction`).
- **95 swallowed** — entries inside a merged head's unit; 12
  are band-2 census rows (payload verdict: unit — converts
  with the head), 83 belong to other bands' populations (no FR
  payload row).
- **12 flows-into-next** — the reachable set does not close
  within the two-entry span (payload verdict: unit —
  multi-entry adjudication is band-X work).

Honest yield note: the merged units are the band's hardest
bodies — only **6 of 95 merged heads promoted**; 87 were
already probe stays and 2 more fell at verify. Extent
adjudication's product here is correct bounding and declared
corrections, not conversion count.

Special case: head `0x0834f0bc` swallows `0x0834f108`, which
FQ promoted in band 1. Disassembly shows the stub is both the
head's shared return-0 exit and an independent alternate
entry (the EW alternate-entry class); both conversions
legitimately coexist, and the head proceeded at its merged
span (it stays asm at FR: no-comparable-cases).

## 3. Conviction: the clobbered-register compare class (D1)

The first-pass probe left 128 records whose pipeline FAIL
named a first differing register in {r1, r2, r3, r12}.
Diagnosis: `pipeline.py:semantic_check` compares all 13
registers, but r1/r2/r3/r12 are AAPCS call-clobbered — their
post-return values are not part of the function's contract,
and the acceptance compare (verify_band) never gated on them.
The pipeline FAIL was a harness artefact for this class.

Fix (in `ae2_probe.py`, after FQ's pool-relocation block): on
a pipeline FAIL whose first differing register is
clobbered-class, the faithful VMA runner decides, detail
annotated. A 16-record VMA sample first showed the verdict is
decisive either way (13 PASS, 2 genuine r0 FAILs the VMA case
families expose, 1 inconclusive). Re-probe of all 128:
**115 C-semantic winners (89.8%), 13 stay asm** on
VMA-decisive grounds. No candidate changed; one compare was
wrong.

## 4. FP records

Five FP_HARD winners. `0x0825db34` (float table lookup) and
`0x0825db68` (FMA matrix kernel) refused automated generation
outright; both promoted through FQ's hand route (natural C,
fp_probe, verify-confirmed). `0x0825db00` and `0x0825dbdc` are
Sim bit-pattern renders whose compiled candidates contain no
VFP arithmetic, so verify_dn's hard-float mechanism check
voids their build option and verify_band dies on them
uncaught (it killed verify shard A twice before diagnosis).
They were adjudicated by `tools/fr_fp_adjudicate.py` —
verify_band's own standard (128 seeded cases, s0 observed
bit-exact, block coverage) minus the void build check, the
deviation named in their raw entries: `0x0825db00`
**promoted** (blocks 1/1), `0x0825dbdc` stays
coverage-partial (3/5, steering found no completing case).

## 5. Stay classes (320, all class-diagnosed)

| class | rows | disposition |
|---|---|---|
| coverage-partial (extended PASS, steering exhausted) | 113 | named ceiling; reaching conditions outside the register-value steering grid |
| divergence (incl. the records the faithful VMA runner decided FAIL after an inconclusive pipeline model) | 90 | unconvicted per record; probe figures in the payload |
| no-comparable-cases (formed-input ceiling) | 45 | band-4 work, as in FQ |
| unit rows (12 swallowed + 12 flows-into-next) | 24 | §2 |
| non-function (coprocessor/NEON/secure-state shapes, 1 undecodable span) | 17 | band-X dissolution candidates, refusal evidence per record |
| extended FAIL/INCONCLUSIVE at verify | 9 | unconvicted |
| no-candidate (named generator ceilings: load-into-r15, sp-delta, usat/vhadd/revsh shapes, predicated sp) | 7 | hand-candidate route remains open |
| candidate-invalid (4) / candidate-nontermination (11) | 15 | unconvicted |

Decode census over the stays: 290/291 stay spans build clean
CFGs — the stays are real functions with hard contracts, not
census noise; only `0x0831d11e` is undecodable.

## 6. External generation: not used (0 calls)

Same outcome as FQ, different reason worth stating plainly:
generation never bound in band 2 either. The three big
classes were a harness compare defect (§3: 115 winners from
one fix), extent shapes (§2: adjudication, not candidates),
and coverage/formed-input ceilings (§5) — none of which an
external candidate can fix. Local yield: 115 D1 winners + 95
merged adjudications + 42 steering confirmations; external
yield: 0 calls made, 0 candidates used. The route stays
available for the first band where per-record candidate
search is the binding constraint.

## 7. Ship-It gates (§gates)

The maintainer's Ship-It Stack checklist, run over this
tranche's own deliverables before writing this file
(`tools/fr_gates.py`, output `fr-gates-out.json`):

- **(a) Header proof vs raw chain output — PASS.** 128
  promotions checked: every promotion that used a new FR
  mechanism (90: D1-class winners, the FP hand pair, the FP
  manual adjudication, merged extent heads) plus a
  deterministic sample of 38 of the rest (≥10% of 385).
  Build strings, coverage numbers and payload verify blocks
  match the raw verify/steer entries in all 128; 0 problems.
- **(b) Counts re-derived from raw files — PASS.**
  Promotions/stays recomputed independently from the raw
  probe + verify + steer files: 385 promotions, row-by-row
  agreement with `adjudication-fr.json` (705 rows), 0
  mismatches.
- **(c) Staged sources syntax-checked as a set — PASS.** All
  385 staged sources pass `arm-none-eabi-gcc -fsyntax-only`
  (hard-float flag for fp_hard entries); 0 failures. (Each
  was also checked at staging time by the assembler.)
- **(d) Name-scrub — PASS.** 429 FR product files scanned
  (payload, staged sources, all FR cwork files, this file):
  the maintainer's personal name occurs 0 times.
- **(e) Segment build confinement — PASS, with the
  integration caveat named.** `tools/build_segment.py
  --model 865 --baseline custom` runs clean with the FR
  sources staged in the tree: `confinement_pass: true`, all
  8,012 diff bytes inside the standing change set, zero diff
  ranges outside it. The build's promoted set is
  ledger-driven and FR does not touch the ledgers, so the
  385 new sources are inert for the segment build until the
  parent integrates `adjudication-fr.json` into the ledger —
  the post-integration rebuild is the parent's check, as with
  FQ.

One gate-adjacent defect found and fixed during the pass:
75 merged-head stay verdicts initially carried extent context
with no class diagnosis (the assembler's note fallback); the
notes were rebuilt so every stay verdict states its class,
with the extent pointer appended. Re-assembly + full gate
re-run after the fix: all green.

## 8. Band 3 population (stood up)

`population-fr-band3.json`, same mechanical rule (unattempted,
leaf, no calls): strict ≥128 B non-overlapping rule gives
**123 rows**; the overlaps-next annex adds **827 rows**
(stratum total 950, matching FP §2.1 exactly). Band 3 proper
is small because FP's stratum is mostly extent-tangled — the
annex is where band 3's mass is, and it will need FR's extent
adjudication first, as band 2 did.

## 9. Checkpointing note

The runtime reaped FR's background processes repeatedly
across the probe, verify and steering phases. Per-record
checkpointing absorbed every reap: no verdict was lost, and
each phase resumed from its checkpoints on relaunch (verify
shard A additionally died twice on the §4 code defect before
diagnosis — a tooling crash, not a reap).

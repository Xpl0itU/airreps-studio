# RESULTS-LN — full re-run of the KZ-poisoned derivation population on the fixed derive

Task LN re-derived and re-adjudicated every still-asm standing whose
standing derivation Task KZ's tier-1 census had shown to be poisoned by
the `ft_formed` derive literal-provenance bug (fixed by Task KZ), on the
fixed chain, daemon route only. KZ's tier-2 sample estimate (≈75
conversions across the population, small n) is retired by the measured
counts in §3.

## §1 Population and census reconciliation

KZ's published reach population was 643 still-asm standings carrying the
generic joint_diag string "a further condition on the path is not
modelled", of which its tier-1 census found 440 derivations poisoned and
203 byte-identical. KZ's 440 list was never saved as a file, so LN
rebuilt the population from the recorded rule and re-ran the tier-1
census itself:

- LN's scan is broader by construction: a full walk of every
  `cwork/*.json` file containing the diag string, collecting every
  address carrying it in any `joint_diag` at any depth, filtered to
  current-ledger asm rows → **652 still-asm diag-carrying standings**
  (KZ counted 643 under a narrower top-level-entry rule; the same
  counting-rule difference KZ itself recorded against KS's figures).
- Tier-1 census re-run (pre-fix `ft_formed` from git HEAD vs the fixed
  working tree, GI_EXT on, canonical comparison of return provenance and
  every compare site's operand provenance): **453 poisoned / 199
  byte-identical / 0 errors** over the 652. The 199 identical-derivation
  records were left entirely alone, per the brief. Census of record:
  `ln-tier1-census.json`.
- Validation against every KZ-published checkpoint: all 28 tier-2 sample
  addresses are in the population and all 28 are poisoned; the index
  case 0x08346a0c is poisoned; the KZ pilot record 0x081cc3c4 is
  correctly absent (pilot population, not reach population).
- **Run population = 452** (`population-ln.json`): the 453 poisoned
  minus one documented exclusion. **0x0824b9d8** is a GZ oracle unit head
  (ledger row heads unit 0x0824b9d8+1692); Task GC produced no candidate
  for the span ("no candidate generated (both backends unsupported)"),
  so there is nothing to re-adjudicate on the formed chain at that row,
  and its tier-1 poison flag (measured against ledger size 210 B, not
  the 1,692 B unit span) is not meaningful standalone. Excluded, not
  skipped.
- Standing-entry resolution for the 452: route A (standing entry in the
  ledger-cited tranche's adjudication payload, with probe_source and
  formed figures) 442; route B (formed figures matching the ledger
  reason's "NN comparable, blocks X/Y") 6; route C (diag-carrying entry
  with probe_source and formed figures) 3; manual 1 — 0x0826adee, whose
  GX entry is wrapped under an `adjudications` key with no formed
  fields; its full standing formed entry was taken from
  `cwork/gx-formed-2.json` (comparable 8, blocks 7/8, uncovered
  [0x0826ae20]) and its prior from the FR entry.

Denominator reconciliation: KZ 440 (over 643) vs LN 453 measured
poisoned (over 652) = +13 from the broader scan; 453 − 1 excluded unit
head = **452 re-adjudicated**.

## §2 Configuration

Uniform GU config for every record, as KZ's sample used, via
`tools/gu_run.py` driving `gi_formed.adjudicate_sized` on the ae2run
daemon: FW build fixes (`BUILD_EXTRA_FLAGS`
`-fno-isolate-erroneous-paths-dereference`,
`-fno-delete-null-pointer-checks`), `PREFIX_MOD4_2`, `VMA_LINK`,
`FRAME_RELATIVIZE=True`, `ENTRY_APSR=0`, `JOINT_STEERING=True`,
`JOINT_MAX_DEPTH=12`, `JOINT_BUDGET=48`, GI_EXT on (CLI default). No
record's standing recipe demanded a different config: of the 452
standing formed entries, 228 record the exact GU-shaped config and 223
record no config (older tranches); there is no evidence of any different
recipe anywhere in the population. KZ's stated confound is carried
unchanged: where a standing was produced under a non-GU config that was
never recorded, a figure change may partly reflect configuration rather
than the derivation fix. No Python adjudication anywhere in the run
(maintainer directive 2026-12-25); the tier-1 census is a static
derivation measurement, not an adjudication.

## §3 Final counts (452 re-adjudicated)

| class | count |
|---|---|
| converted (PROMOTE C-semantic) | **81** |
| improved (more blocks covered, still partial) | 79 |
| frontier-moved (same covered count, different uncovered set) | 4 |
| unchanged, figures refreshed | 176 |
| unchanged, fully identical (no payload row) | 90 |
| coverage-worse (corrected figure below the poisoned standing figure) | 22 |
| FAIL (daemon convicts the re-run candidate) | 0 |
| no-comparable | 0 |
| **total** | **452** |

By standing uncovered-block stratum:

| stratum | converted | improved | frontier | refreshed | identical | worse |
|---|---|---|---|---|---|
| 1 uncovered (108) | 41 | 0 | 0 | 36 | 24 | 7 |
| 2 uncovered (48) | 10 | 4 | 1 | 20 | 12 | 1 |
| 3–5 uncovered (114) | 17 | 23 | 1 | 45 | 23 | 2 |
| ≥6 uncovered (182) | 13 | 52 | 2 | 75 | 31 | 12 |

**The KZ estimate is retired**: KZ's stratified point estimate was ≈75
conversions over its 440; the measured count is **81 conversions** over
LN's 452 (72 carried by this payload, 9 already carried by KZ's own
payload rows — §4). KZ's sample found 0 regressions in 28; the full run
finds **22 coverage-worse records** and reports them plainly: in each,
the standing figure of record was itself produced on the poisoned
derivation, and the corrected fixed-chain figure is lower (worst cases:
0x08264350 19/20 → 4/20; 0x0821c5f0 36/47 → 15/47; 0x082890a4 16/17 →
5/17). Every one is a STAY asm restatement with corrected figures in the
payload; no standing changes form, and nothing was forced. The full
coverage-worse list with old → new figures is derivable from
`adjudication-ln.json` (`ln_class` = `coverage-worse`, 22 rows).

**KZ cross-check**: 21 records in the run population are also covered by
Task KZ's payload (its 10 reach PROMOTEs and 11 reach-sample restated
rows in this population). All 21 reproduced KZ's recorded outcomes
exactly on LN's independent full re-run — verdict, comparable count,
coverage and joint_diag all equal; **0 mismatches**. (KZ's remaining 2
payload rows are pilot-population records outside the reach set.)

Smoke controls before the main run reproduced KZ exactly: 0x0827f430 →
coverage-partial, 93 comparable, 11/12, joint 5; 0x08346a0c →
C-semantic, 56 comparable, 7/7, joint 3 (`ln-smoke-raw.json`).

## §4 Payload

`adjudication-ln.json`: **341 rows** — every record whose standing or
figures change, minus the 21 KZ-covered records whose outcomes KZ's
payload already carries identically (§3). 72 PROMOTE + 269 STAY.

The 81 conversions: 0x081d4da8 0x081e172c 0x081e8474 0x081fe3ec
0x081fee80 0x082044cc 0x08209208 0x08209de0 0x0820c12c 0x0820c1c4
0x0820c27c 0x0820efa0 0x0820fcd0 0x082107fc 0x082122d0 0x082123c4
0x082190b4 0x0821af70 0x08222044 0x08222658 0x08222cfc 0x08228da4
0x08229874 0x0822a2e4 0x0823d728 0x0823ee88 0x0823ef48 0x08241aa0
0x0824554c 0x0824b8a4 0x0824e2d8 0x0824f188 0x08251f6c 0x08253b68
0x08255f08 0x0825650c 0x0825a30c 0x0825ec68 0x0825f7c0 0x0825f810
0x0825f85c 0x0825f8a8 0x0825f8f8 0x08265438 0x08265c18 0x08265c78
0x08265dbc 0x0826aa5c 0x0826f0c4 0x082705bc 0x08271504 0x082722b4
0x08272514 0x08277764 0x08277acc 0x08277bf4 0x08279f18 0x0827a0c8
0x0827d408 0x0828d0dc 0x0828f420 0x0828fe54 0x082a2b40 0x082aa2c8
0x082aa648 0x082b7bd0 0x082b82dc 0x082bea9c 0x082c3cec 0x082cb00c
0x082cbbd8 0x0833c630 0x0833da56 0x0833db58 0x0833df68 0x083451e8
0x083460a8 0x08346a0c 0x0834e588 0x0835e328 0x08364988. Of these, the 9
already carried by KZ's payload (no LN row, per the dedup rule):
0x08209de0 0x0820c1c4 0x0822a2e4 0x0823d728 0x08277764 0x0827a0c8
0x082a2b40 0x083451e8 0x08346a0c.

Raw tally source: `ln-formed-raw-0.json` … `ln-formed-raw-3.json`
(113 records each, 452 total), checkpointed per record and committed
per shard.

## §gates

- **Name scrub: 0.** The maintainer's personal name (pattern read from
  the scrub file, never printed) occurs 0 times across
  `adjudication-ln.json`, this file, `population-ln.json`,
  `ln-tier1-census.json`, `ln-smoke-raw.json` and all four
  `ln-formed-raw-*.json`.
- **Ledger untouched.** No LN commit modifies `decomp/ledger.json`; the
  payload is delivered for parent integration.
- **Adjudication discipline.** Every verdict came from the ae2run
  daemon chain via `gu_run`/`gi_formed`; no Python fallback exists in
  the run path and none was used.
- **Counts re-derived** from the checkpointed raw files, which are the
  record of truth; the class counts above sum to the 452 denominator.
- **Incidents.** The host rebooted three times during the run and the
  shard loop was OOM-killed three times under cross-tranche contention
  (box load repeatedly 20–37); each time the run resumed from the
  per-record checkpoints with no record adjudicated twice into the
  tally and none lost — shard checkpoints were committed at 109/112,
  57/113, 105/113, 81/113 and 82/113 on the way. Each restart cost one
  daemon cold re-admission (≈10 min; the first record after each
  admission absorbed it, e.g. 676.9 s). Two records returned transient
  `compilation terminated` ERRORs under load ~30 (0x0820bd90,
  0x0820c27c); both were deleted from the raw file and re-run to real
  verdicts (coverage-partial 6/7; C-semantic 8/8), so zero ERRORs
  remain. Slow tail: 0x08353e8c 1,604.9 s and 0x082745ac 1,333.4 s are
  the two longest single records.

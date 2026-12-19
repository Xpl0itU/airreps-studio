# RESULTS-FP — S865 (Pro 3 V7 TB) full-census enrolment

Task FP, 2026-12-19. The maintainer's decision of 2026-12-19 ("Fully
focus on v7 TB and abandon the other models for now, allocate all
resources towards it") expands the S865 conversion programme from
the 999-function subset to the whole census. S705/S605 are parked;
Task FO was stopped mid-flight — its unintegrated tree state
(untracked `adjudication-fo.json` + `dispositions-s605.json`,
in-tree edits to `tools/verify_band.py` / `tools/ae2_probe.py`) was
left exactly as it lies and is NOT integrated here. The ladder as
found in the tree was used as-is; nothing in FO's state obstructed
this task. Ledgers untouched — verdicts land in
`adjudication-fp.json` for the parent's record-diff merge.

Denominators, per the maintainer's correction: S865 census =
**11,650** functions (`ledger.json` rows = `census-s865.json`
functions). Before FP: 1,037 rows carried a `c_conversion` entry
(880 in C — 286 C-byte + 589 C-semantic + 5 C-semantic
out-of-census — and 157 asm), i.e. 845/999 of the old programme
subset, **7.6 % of census in C**. Unattempted: **10,613 rows**.

## 1. Census classification of the 10,613 unattempted rows

Method: `ledger.json` joined with `census-s865.json` (literal-pool
and pointer-ref fields), extent compared against the next census
entry by address. Reproduction: the classifier is summarised in §5;
the band-1 population file carries the per-row fields for its
stratum.

### 1.1 Size band

| band | rows |
|---|---|
| degenerate (<4 B) | 134 |
| 4–31 B | 2,533 |
| 32–127 B | 4,641 |
| 128–511 B | 2,623 |
| 512–1,023 B | 265 |
| ≥1,024 B | 417 |

### 1.2 Self-contained vs callee-dependent

Self-contained = `leaf==True` and `calls==[]` (the census's own
fields; the two agree everywhere: leaf-with-calls = 0 rows).

| class | rows |
|---|---|
| self-contained (leaf, no calls) | 2,444 |
| callee-dependent (calls ≥ 1) | 7,236 |
| non-leaf, no recorded calls (indirect/computed control flow) | 933 |

Self-contained by band: 4–31 B 609; 32–127 B 765; 128–511 B 656;
512–1,023 B 131; ≥1,024 B 163; degenerate 120.
Callee-dependent by band: 4–31 B 1,245; 32–127 B 3,773;
128–511 B 1,875; 512–1,023 B 133; ≥1,024 B 209; degenerate 1.

### 1.3 Extent quality (the span-check lessons, applied)

Extent = census `size`, tested against the gap to the next census
entry. Classes:

| extent class | rows | meaning for the route |
|---|---|---|
| exact-to-next-entry | 1,505 | partition-exact span; no action |
| gap-after-extent | 7,319 | bytes sit between extent end and next entry — possible under-extension (TBH/cold-block truncation class of EQ/ES/FH); every record gets the span-check + CFG-closure extension at generation time |
| overlaps-next-entry | 1,441 | extent runs into the next entry — shared/alternate-entry spans (the EW fragment class) or over-extension; adjudicate as units/fragments, not blind singles |
| implausible-extent (≥4,096 B) | 213 | data-region entries whose "extent" spans kilobytes (max 1,292,554 B); not functions at face value — re-census/re-extent before any conversion attempt |
| degenerate-extent (<4 B) | 134 | no convertible extent (the FE fragment-row class) |
| last-entry (no next) | 1 | — |

Interleaved literal pool inside the extent: 8,328 rows have one,
2,285 do not (pool bytes are inside the span and handled by the
established span rules).

### 1.4 Confidence (census tiers)

| confidence | rows | note |
|---|---|---|
| confirmed | 1,241 | root / vector / direct call target |
| probable | 8,255 | pointer-target roots — the census's own calibration (Ghidra sample) warns this class inflates the count: addresses referenced as data that are not distinct function entries |
| heuristic | 1,117 | prologue-scan only; bounded false-positive rate from data decoding as `push{…,lr}` |

The census's calibrated estimate of true functions is ~7,000
(range 5,500–9,000) against 11,650 raw rows. The programme plans
against the raw rows (each gets an adjudication, even if the
adjudication is "not a function"), but the projection in §4
carries this caveat: a material share of the probable/heuristic
tail will resolve as fragments, alternate entries, or
non-functions — as the 999 programme's own fragment classes did
(52 of its 999 rows closed as no-extent fragments).

### 1.5 Boot region — excluded, counted separately

Boot-region membership among the 10,613: **0 rows**. The main
census is the application segment only (VMA 0x081CA000–0x08366BD8;
raw offset ≥ 0xA8000, entirely above flash phys 0x14000). The boot
region (flash phys [0, 0x14000)) lives in its own ledger
(`ledger-bootregion.json`): **150 functions — 53 in C (9 C-byte +
44 C-semantic), 97 asm** — on its own byte-matched track with its
own dump-read restriction. It is not enrolled here and no FP tool
read the boot dump.

### 1.6 Other route-changing classes

- **12 rows** carry tier `decompiled-to-C` but no `c_conversion`
  entry (0x081d6d98, 0x081e46cc, 0x0820bc84, 0x0821643c,
  0x08245650, 0x08283a08, 0x082ba7fc, 0x082c5a2c, 0x082eb220,
  0x08313788, 0x083138f8, 0x0832954e): a decompilation exists
  somewhere in the tree's history but was never adjudicated into
  the ledger. First action of their band: locate the source,
  re-gate it; do not regenerate blind.
- **VFP-effect risk**: records whose whole effect lands in VFP
  registers are refused by the runner (EK's artefact-refusal
  class). On S865 the FP tier (FH/FI) observes FP bit patterns;
  records that are pure VFP moves remain a named refusal class
  until observed — the band-1 sample's 0x081cc090-adjacent shapes
  are watched for it.
- **TBH/TBB dispatchers**: extent truncation hides case targets
  outside the span (0x081cc090 is the type specimen — it sits in
  band 1 and its CFG build fails on exactly this). Route: span
  extension to the next entry at generation (built into
  `fp_probe.py`), then the chain.

## 2. Programme plan for the full census

### 2.1 Band structure (mirrors what already worked)

| band | population | rows | route |
|---|---|---|---|
| 1 | self-contained, 4–31 B, extent sound | **574** | local generation (gen_band sim/nat) → ae2 ladder → verify_band coverage (§3) |
| 2 | self-contained, 32–127 B | 765 | same ladder; VMA mode for the non-trivial shapes (the AR band-2 pattern) |
| 3 | self-contained, ≥128 B | 950 | same ladder + steering for coverage classes |
| 4 | callee-dependent, 4–127 B | 5,018 | gen_band/verify_ej chain (the 999 programme's machinery, incl. callee abstraction) |
| 5 | callee-dependent, ≥128 B | 2,218 | verify_ej chain + formed steering; the hard stratum |
| 6 | non-leaf/no-calls (indirect flow) | 933 | case-by-case: computed-jump resolution first |
| X | degenerate + implausible extents | 347 | re-census/re-extent tranche before any conversion; expected to dissolve largely into fragments/non-functions |
| — | overlaps-next (cross-cutting) | 1,441 | unit/fragment adjudication inside whichever band reaches them first |

Bands run in order; within a band, ascending size. Every band
inherits the standing gates: full coverage + zero failures, or an
established named gate (dead-arm, FAULT_EQ) verbatim in the proof
header. Extent handling (span-check, CFG-closure extension,
size corrections declared in the payload) is per-record at
generation time, as FH/FJ practised.

### 2.2 Generation route — and a rules change that closes the old one

The S705/S605 batches (EF/EH) generated candidates with external
models. **That route is closed for this programme.** The global
delegation rules (2026-12-19, §1 privacy gate) bar the firmware
corpus *and anything derived from it* — disassembly included —
from every external model, free or paid. Candidate generation is
therefore **local only**:

- `gen_band.py` (sim + nat backends) — the programme's own
  mechanical translator, proven over the 999. This is the bulk
  route for bands 1–5.
- Muse hand-generation for shapes the backends refuse (the
  999 programme's residual class), gated by the same runners.
- External delegation remains available only for work that never
  touches firmware-derived material (none is needed by this
  programme's critical path, so the plan books zero external
  calls; the free-first/paid-fallback ladder in the delegation
  rules simply does not engage).

### 2.3 Measured rates used for the projection (sources, no invention)

| rate | value | source |
|---|---|---|
| Band-1 local probe (generate + 4-compiler byte ladder + 32-case semantic) | ~25 s/record sequential (~2 shards effective in the sample run) | §3 run log |
| Band-1 coverage adjudication (verify_band, C-semantic winners) | ~75 s/record at 2 shards (RAM-bound) | FP sample run |
| Shallow-batch gating at parallel-shard scale | ~2,100 records per tranche (EK: 2,115 gated; EO: 2,148 gated) | RESULTS-EK / RESULTS-EO |
| Candidate generation, external route (now closed) | 4,263 candidates in ~172 sessions | Task EH via RESULTS-EK |
| Hard-stratum hand tranches (999 programme) | ~5–45 promotions per tranche-day; FH refreshed 121 records in one tranche | RESULTS-FH / FA / FJ / FL / FM |
| Steering-synthesis automation share | ~62 % of hand-steering on fresh records; residuals are hand work | ED, per MEMORY |

Box constraint carried from the acceleration package: ~1.5 shared
CPU cores; parallel shards buy ~1.3–1.5×, RAM binds first.

## 3. Band 1: population + pipeline proof (sample of 300)

Population file: `decomp/cwork/population-fp-band1.json` — 574
rows (rule: unattempted; leaf; no calls; 4 ≤ size < 32; extent
does not overlap the next entry). Confidence split: confirmed
103, probable 412, heuristic 59. Literal pool inside extent: 522.

Driver: `decomp/cwork/tools/fp_probe.py` (new, minimal: gen_band
generation + ae2_probe ladder + verify_band-format merged output,
checkpointed per record; includes the TBH span-extension retry).
Coverage adjudication: `verify_band.py` unchanged, dispositions
file pointed at an empty FP file so no 999-programme dispositions
leak in.

### 3.1 Sample run (first 300 of 574, address order, 2 shards)

Probe (fp_probe: generation + byte ladder + 32-case semantic),
300/300 records checkpointed (one service restart and one
shard crash — a `gen_band` Nat-backend `TypeError` on one shape,
driver hardened to treat a backend crash as no-candidate-from-
that-backend — cost zero verdicts; every record resumed from
checkpoint):

| probe tier | count |
|---|---|
| C-byte | 0 |
| C-semantic | 241 (80.3 %) |
| asm (no passing candidate) | 59 (19.7 %) |

Zero C-byte is itself calibration: the local sim/nat candidates
for this stratum essentially never byte-match (the S705 batch's
744 C-byte came from natural-C candidates; the local backends
produce simulation-shaped C). A byte-tier improvement would need
a natural-C generator for the shallow stratum — noted, not built
(semantic tier is the programme's accepted standard).

Coverage adjudication (verify_band, 128 cases + block coverage)
reached 43 of the 241 semantic winners inside the FP window
(~75 s/record at 2 shards, RAM-bound); the two checkpoint files
(`adjudication-fp-raw-a.json`, `-b.json`) persist and the next
band-1 tranche resumes from them — the remaining 198 winners are
payload stays classed *coverage adjudication pending*, NOT
promotions.

| adjudicated (43) | count |
|---|---|
| confirmed C-semantic (full coverage) | **40** |
| downgraded: coverage-incomplete | 2 (0x081cc090 at 11/12 — the TBH specimen's last block is a dispatch arm the case set doesn't exercise; 0x081cfd7c at 8/9) |
| downgraded: extended differential FAIL | 1 (0x081ccc78 — 32-case probe PASS, 128-case extended FAIL; a genuine divergence the short probe missed, unconvicted) |

**Promotions in the FP payload: 40** (all C-semantic, staged in
the FG2 layout under `src/app/<band>/app_fn_<addr>.c` with
FG2-form proof headers, 40/40 `arm-none-eabi-gcc -fsyntax-only`
clean). S865 in C after the parent merges: 880 → **920 of
11,650 census (7.9 %)**, band-1 slice 40/574 adjudicated so far.

Probe-asm stays (59), classified from the probe detail:

| class | count | note |
|---|---|---|
| semantic FAIL, r0-address class | 31 | candidate returns an address-like r0 (0x1423…/0x0830…/0x0424… windows) the original does not — returns-value/register-model class; regeneration target |
| semantic FAIL, non-return register | 20 | r1/r2/r4 divergence with r0 agreeing — the EK candidate-wrong pattern |
| semantic FAIL, memory-write | 1 | win-class divergence, unconvicted |
| INCONCLUSIVE | 3 | original faults/no-return on synthetic inputs (2); candidate invalid-instruction (1) |
| no candidate generated | 4 | CFG build refused both backends |

### 3.2 Band-1 projection from the sample

At the measured rates (probe ~25 s/record sequential, ~2 shards
effective; verify ~75 s per semantic winner): probing the
remaining 274 band-1 records ≈ 2 h wall; adjudicating all
semantic winners ≈ 8–9 h wall at 2 shards. Expected yield if the
pending winners confirm at the adjudicated rate (40/43 = 93 %):
band 1 lands ≈ **425–430 promotions of 574 (74 %)**, ≈ 113
probe-asm stays (regeneration classes above), ≈ 30
coverage/extended downgrades. One band-1 tranche of the EK size
(2,115 records gated in ~a day at shard scale) covers band 1
entirely with margin.

## 4. Honest full-census projection

Method: populations from §1 × the measured rates of §2.3 and
§3.2; tranche = one EK/999-programme-sized work unit (~a day of
shard-scale gating or one hard-stratum hand tranche). Ranges,
not points — the hard strata have never run at better than
45 promotions/tranche.

| band | rows | expected promotions | tranches |
|---|---|---|---|
| 1 (self-contained 4–31 B) | 574 | ~425 (74 %, sample-measured) | 1 |
| 2 (self-contained 32–127 B) | 765 | ~450–550 (band-2 history: the AR ladder confirmed most sim winners; coverage classes larger) | 2–3 |
| 3 (self-contained ≥128 B) | 950 | ~450–600 | 3–4 |
| 4 (callee-dependent 4–127 B) | 5,018 | ~2,500–3,500 (verify_ej chain + steering; the 999's classes at census scale) | 12–25 |
| 5 (callee-dependent ≥128 B) | 2,218 | ~800–1,300 | 8–15 |
| 6 (indirect flow) | 933 | unknown until computed-jump resolution is attempted per record | 4–8 |
| X (degenerate/implausible extents) | 347 | mostly dissolutions (fragments/non-functions), few conversions | 1–2 |
| overlaps-next (cross-cutting, inside the bands above) | 1,441 | unit/fragment adjudications, counted inside their bands | — |

**Total: roughly 30–55 tranches — at the demonstrated cadence
(≈35 tranches landed 2026-12-13→19, machinery now built) about
4–8 weeks of continuous work — to adjudicate all 10,613 rows.**
Expected end state is NOT 11,650 functions in C: the census's
own calibration (§1.4) puts true functions at ~7,000, so an
estimated 3,500–4,500 rows will close as fragments, alternate
entries, or non-functions with adjudications on record, and the
plausible conversion total is **~5,000–6,400 functions in C**
plus the 880 already converted. The hard ceilings that will
survive longest are the ones the 999 programme already named:
recursion through stack-passed arguments (0x082eddb8 class),
computed-jump-only functions (band 6), and any record whose only
blocker is an unmodelled environment behaviour. Those get named
per record as the bands reach them — the programme's standing
rule is that a ceiling is stated, never argued away.

## 5. Reproduction notes

- Classifier: ledger.json × census-s865.json join on address;
  extent class from the address-sorted neighbour gap; band-1 rule
  as in `population-fp-band1.json`'s `rule` field.
- Sample pipeline: `fp_probe.py --population
  cwork/population-fp-band1.json --out cwork/results-fp-band1.json
  --limit 300` (venv python, `/usr/lib/llvm-23/bin` on PATH for
  clang-sys's `llvm-nm`), then `verify_band.py --merged
  cwork/results-fp-band1.json --out cwork/adjudication-fp-raw.json
  --dispositions cwork/dispositions-fp.json` (nonexistent → empty).
- FO obstruction: none to the pipeline; FO's payload is not
  integrated and its two in-tree tool edits were used as found.

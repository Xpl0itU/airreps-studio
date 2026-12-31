# RESULTS-OW-CENSUS — Route C blocker census, phase 1 (blocker (a): asm-only residue)

Scope: read-only accounting over `decomp/ledger.json` + `decomp/census-s865.json`
in ow-wt (branch `ow-rebuild` @ `f17cbfc17`). No ledger standings changed, no
package built. Method: Python stdlib `json` aggregation (census accounting /
data processing, not adjudication — no candidate was judged). Scripts:
`~/workspace/airreps/ow-scratch/census/census.py`, `census2.py`, `census3.py`.
Machine-readable tables beside this file (see §7).

OA's Route C verdict (`git show oa:decomp/cwork/RESULTS-OA.md` §0d, read for
this leg): a true from-scratch relink is blocked by (a) thousands of census
records still assembly-only and (b) computed references not statically
enumerable. This leg refreshes (a) only. Blocker (a) stands, quantified below:
**3,782 asm-only records, 741,492 bytes not covered by any C span.**

## 1. Totals — headline verified exactly

Ledger schema (inspected first): one entry per census address; the conversion
standing is `c_conversion.form`; dissolution is also encoded there. Census
`functions` list and ledger address sets are identical (11,650 each, full
overlap, verified by integer address).

| Quantity | Count | Definition used |
|---|---|---|
| Census total | 11,650 | entries in `ledger.json` = entries in `census-s865.json` |
| Dissolved | 422 | `c_conversion.form` starts with `dissolved` (372 "data region" + 47 "unit member" + 2 "GE candidate" + 1 "data read as code") |
| **Active census** | **11,228** | 11,650 − 422 |
| **In C** | **7,441** | `form == "C-semantic"` (7,424) + `form == "C-byte"` (17), active only |
| In C, out-of-census-labelled | 5 | `form == "C-semantic (out-of-census)"` — converted, but NOT in the headline count |
| **Asm-only residue** | **3,782** | `form == "asm"`, active only |

Reconciliation vs the standing headline (7,441 in C of 11,228 active):
**exact match, zero delta.** The only definitional subtlety: the headline
excludes the 5 out-of-census-labelled C conversions; counting them, C-converted
rows are 7,446 and 7,441 + 5 + 3,782 = 11,228 still closes. Note the ledger's
separate `dissolved` key exists on only 374 entries; the `form` field (422)
is the authoritative dissolution encoding.

Bytes (span = ledger `size`):

- Sum of active spans: 2,330,886 B — over-counts: contained records
  (fragments/unit members inside head spans) double-count, and a few census
  extents are anomalous (largest asm span 272,110 B at `0x083199aa`,
  no-candidate; largest C span 179,262 B at `0x082de47c`). Do not use sums.
- Union of active spans: **1,455,938 B of the 1,691,648 B segment (86.1%)**;
  235,710 segment bytes sit under no active record at all.
- Union of C spans: 714,446 B. Union of asm spans: 983,074 B.
- **Asm bytes not covered by any C span: 741,492 B (43.8% of the segment)** —
  the true unconverted byte residue for a from-scratch rebuild.

Residue confidence (census `confidence` on asm records): probable 3,124,
heuristic 393, confirmed 265. 82.6% of the residue is probable-tier census
entries — the residue is dominated by low-confidence entries, not by
hand-verified functions.

## 2. Asm-only residue profile

Region granularity: the ledger/census carry **no bank/cluster/subsystem
field** (inspected: keys are address, c_conversion, caller_count, calls,
confidence, evidence, leaf, name, size, tier + sparse extras). Grouping below
therefore uses address-derived regions: (i) the two coarse zones the app map
supports, (ii) 32 KiB banks (the `decomp/src/unassigned/cluster_<bank>.S`
granularity). Full per-bank tables: `ow-banks.csv` (32 KiB), `ow-banks-8k.csv`.

Coarse zones (app map: scatter-load sources + vector table occupy
`0x083394E0–0x08367000`; everything below is the code zone):

| Zone | Active | Asm-only | Asm span-sum bytes |
|---|---|---|---|
| `0x081CA000–0x083394DF` (code) | 9,819 | 3,390 | 1,308,424 |
| `0x083394E0–0x08367000` (scatter-src/data/vectors) | 1,409 | 392 | 218,866 |

Worst 32 KiB banks by asm count: `0x08310000` 384 asm of 407 active (5.7% C),
`0x08328000` 240 of 249 (3.6% C), `0x08308000` 207 of 594 (65.2% C),
`0x082A0000` 118 of 289, `0x082A8000` 118 of 232. Bank `0x08330000` is 0% C
(33 of 33 asm). Bank `0x08318000` shows 276,444 asm span-bytes — an artefact
of the single 272,110 B extent at `0x083199aa`, not real density. Best bank:
`0x08360000`, 87.0% C (the only bank above 85% at 32 KiB granularity; **no
32 KiB bank reaches 90% C**).

Size distribution, asm-only spans (n=3,782): min 0 (2 records), median 130 B,
p90 488 B, max 272,110 B; span-sum 1,527,290 B (see double-count caveat, §1).

| Bucket | Records |
|---|---|
| ≤16 B | 257 |
| 17–32 B | 223 |
| 33–64 B | 478 |
| 65–128 B | 927 |
| 129–256 B | 888 |
| 257–1024 B | 875 |
| >1024 B | 134 |

## 3. Blocker classes — from `c_conversion.reason`

Every asm record carries a free-text adjudication reason; there is **no
structured status/reason field**. Classes below are a keyword classification
of the reason text after its `STAY asm:` class token (classifier in
`census3.py`; per-record class in `ow-asm-residue.csv`). Classes sum to the
residue total exactly; the only gap is 3 named unclassified records.

| Class | Records | Meaning |
|---|---|---|
| coverage-partial | 1,939 | candidate exists, passes compared cases, but block coverage incomplete (only 202 reasons carry an explicit `blocks x/y`; the rest state it in prose) |
| unit-member-head-asm | 547 | row inside a multi-entry unit whose head stays asm; converts only with the head |
| no-comparable-cases | 469 | formed/seeded harness produced no case the original completes (incl. formed-input/global-state contract shapes) |
| fragment-of-unit | 329 | fragment row; no standalone extent, belongs to an enclosing unit |
| no-candidate | 117 | generator produced no candidate for the span |
| unit-head-asm | 64 | head of a multi-entry unit, unit stays asm |
| candidate-nontermination | 51 | candidate does not return / wild branch on seeded cases |
| divergence-convicted | 41 | candidate proven divergent |
| no-standalone-extent | 35 | mid-body/shredded rows, no C-convertible extent exists |
| non-function-dissolution-candidate | 28 | bytes decode as data; census false positive, dissolution owed |
| demoted-recert-fail | 26 | previously C, demoted on recipe re-certification (candidate FAILS) |
| extended-inconclusive | 26 | probe passes, extended differential does not confirm |
| thin-comparable-below-bar | 24 | comparable cases exist but below the promotion bar |
| unit-member-head-converted | 21 | member row whose head unit already promoted C-semantic — bytes already converted with the head; row is bookkeeping residue |
| candidate-invalid | 13 | |
| divergence-unconvicted | 11 | |
| probe-timeout | 10 | |
| extent-undecodable | 10 | span does not build as a function at census extent |
| probe-stay | 6 | |
| generator-unsupported | 4 | generator refuses the instruction shape (e.g. `mov into sp`, IT block) |
| tooling-error-rerun-owed | 3 | emulator error inside adjudication; re-run owed |
| tooling-limit-timeout | 3 | formed run did not terminate within wall-clock limit |
| no-byte-identical-build | 1 | `0x08305330` |
| callee-blocked | 1 | only 1 reason names a callee block explicitly |
| unclassified | 3 | `0x082ecf3c`, `0x082eedec`, `0x08350bb4` — all Task FM records quoting FL-era figures/steering state in prose with no class token |

Named absences: **never-attempted = 0** (no asm record lacks a reason; every
residue record has at least one adjudication attempt behind it).
**Symbolic-pointer class = 0** (no asm reason mentions "symbolic"; that class
lives in OA's placement eligibility, not in conversion standings).

## 4. Contiguity analysis

Granularity: primary = raw consecutive-record runs over all 11,228 active
records sorted by address (a run breaks at any asm record, regardless of
address gaps or span overlap). Secondary = 8 KiB banks (32 KiB is too coarse:
no bank reaches 90% C).

Pure in-C runs: **1,501 runs** for 7,446 C rows — the converted set is heavily
fragmented. Ten largest by address span (`ow-top-pure-runs.json`):

| Start–end | Records | Span B |
|---|---|---|
| 0x082F59D4–0x082F77E2 | 4 | 7,694 |
| 0x082F2D80–0x082F4946 | 9 | 7,110 |
| 0x082FDAB0–0x082FF52C | 3 | 6,780 |
| 0x08308A5C–0x0830A40A | 364 | 6,574 |
| 0x082DB0B4–0x082DC8BE | 16 | 6,154 |
| 0x082694A4–0x0826A7C2 | 1 | 4,894 |
| 0x0821CD68–0x0821E07E | 9 | 4,886 |
| 0x08270930–0x08271AE4 | 34 | 4,532 |
| 0x08283C54–0x08284DD6 | 14 | 4,482 |
| 0x08299468–0x0829A388 | 11 | 3,872 |

Largest by record count (`ow-top-pure-runs-by-records.json`): the
0x08308A5C run (364 records), 0x08365F74–0x08366BE2 (171),
0x0833FB2C–0x083401FA (106), 0x08282C98–0x082839FC (53),
0x0835E4E0–0x0835ECBC (42). No pure run exceeds 7,694 B of span — **0.45% of
the segment**. That is the Route C problem in one number: there is no
converted region large enough to anchor a relayout.

Almost-converted regions (8 KiB banks, ≥90% in C by records, asm > 0):
**7 banks, 47 keystone records total** (`ow-almost-banks.csv`,
`ow-keystones.json`). One further bank, `0x08366000`, is already 100% C
(163 records).

| Bank | %C | Keystones (addr, size, class) |
|---|---|---|
| 0x08308000 | 97.8 | 0x083080CA 160 coverage-partial; 0x08308220 490 coverage-partial; 0x083084D4 248 no-candidate; 0x0830869E 74 coverage-partial; 0x083086FC 22 no-comparable; 0x083087C4 172 coverage-partial; 0x08308874 470 no-comparable |
| 0x08202000 | 95.9 | 0x082022BC 914 generator-unsupported; 0x08203194 360 coverage-partial; 0x08203998 154 coverage-partial |
| 0x08282000 | 93.8 | 0x08282810 116 tooling-limit-timeout; 0x08282A38 192 coverage-partial; 0x08282BF4 144 coverage-partial; 0x08283A08 260 coverage-partial; 0x08283BAC 150 thin-comparable |
| 0x0820C000 | 92.5 | 0x0820C0CC 58 coverage-partial; 0x0820C808 62 coverage-partial; 0x0820CA18 314 no-comparable; 0x0820CDBC 3,828 coverage-partial |
| 0x082DC000 | 90.9 | 0x082DC8E0 1,080 coverage-partial; 0x082DCE6C 658 coverage-partial; 0x082DDAF8 142 coverage-partial |
| 0x08296000 | 90.4 | 12 records: 9 coverage-partial, 2 demoted-recert-fail (0x08296654 40 B, 0x08296680 52 B), 1 probe-stay (0x0829693C 128 B), 1 no-comparable (0x08297B3C 78 B) — full list in `ow-keystones.json` |
| 0x081FC000 | 90.2 | 13 records: 11 coverage-partial, 1 no-comparable (0x081FC8D0 304 B), 1 tooling-error-rerun-owed (0x081FD8D8 104 B) — full list in `ow-keystones.json` |

Coverage-partial is 36 of the 47 keystones.

Keystone leverage (single asm record bridging two C runs; converting it
merges both runs): **919 such records** (`ow-keystone-leverage.json`, top 50).
Top by merged span: `0x082F2278` (2,822 B → 11,466 B merged),
`0x082E8C90` (9,116 B → 9,240 B), `0x082FF52C` (1,576 B → 8,788 B),
`0x082F4948` (198 B → 8,296 B), `0x082F74FA` (744 B → 7,800 B),
`0x082DC8E0` (1,080 B → 7,566 B), `0x082DAD6C` (840 B → 7,430 B),
`0x081FFF24` (1,082 B → 7,078 B), `0x08201284` (410 B → 6,792 B),
`0x0821E084` (46 B → 6,626 B).

## 5. Conversion order recommendation (from the numbers above)

1. **Coverage-partial steering first — it is the programme, not a class.**
   1,939 records (51.3% of residue) already have candidates that pass every
   compared case; only block coverage is short. Any improvement in steering /
   case generation converts these in bulk and hits 36 of the 47
   almost-bank keystones at the same time.
2. **Finish the 7 almost-banks (47 records).** Cheapest whole-region wins:
   0x082DC000 (3 records) and 0x08202000 (3) first, then 0x08308000 (7 —
   also extends the largest by-count pure run at 0x08308A5C). Result: 8 of
   206 8-KiB banks fully C (with 0x08366000), the first complete regions a
   relayout experiment can stand on.
3. **Keystone singles by leverage** (`ow-keystone-leverage.json` order).
   919 single records each merge two C runs; the top 15 each create a
   ≥5,804 B continuous converted span. Small ones first within equal
   leverage (e.g. 0x0821E084, 46 B → 6,626 B; 0x082F4948, 198 B → 8,296 B).
4. **Unit heads before members.** 547 member rows + 329 fragments + 64 heads
   = 940 rows move only via their heads; per-head conversion clears whole
   clusters at once. Separately, the 21 unit-member-head-converted rows are
   already covered by converted heads — a ledger-bookkeeping decision
   (reclassify/dissolve), not conversion work.
5. **Shrink the census honestly.** 28 non-function + 10 extent-undecodable
   rows are dissolution candidates; 3,124 of the residue is probable-tier
   and 393 heuristic — a confidence audit of the near-zero banks
   (0x08310000: 384 asm; 0x08328000: 240; 0x08330000: 33 at 0% C) decides
   how much of the "residue" is real functions at all before conversion
   effort is spent there. The anomalous extents (272,110 B at 0x083199aa;
   153,646 B at 0x082E405C) need extent repair first — they corrupt every
   byte-level figure downstream.
6. **Bulk regions last.** The 0x08310000 / 0x08328000 / 0x08330000 mass
   (~657 asm records at <6% C) is where a relayout will eventually need
   coverage, but per-record yield there is the worst in the segment until
   items 1 and 5 land.

## 6. Caveats

- Span bytes overlap by construction (contained fragments/members); only the
  union figures in §1 are byte-exact.
- Blocker classes are keyword-derived from prose reasons written by ~40
  different tasks over 2026-12-13…31; boundary cases exist (e.g. reasons
  carrying both unit and coverage language are classed unit-first). The
  per-record table preserves the full reason text for re-audit.
- Contiguity is over census records, not bytes: two adjacent C records may
  still have unrecorded bytes between their spans (235,710 segment bytes are
  under no active record).

## 7. Artefacts

- `ow-census-summary.json` — totals, blocker counts, size stats, unions, top runs
- `ow-asm-residue.csv` — all 3,782 asm records: address, size, blocker class, confidence, name, full reason
- `ow-blocker-classes.csv` — per-class records / total bytes / median / max size
- `ow-banks.csv` / `ow-banks-8k.csv` — per-bank active / in-C / asm / bytes / %C at 32 KiB / 8 KiB
- `ow-almost-banks.csv` + `ow-keystones.json` — the 7 almost-banks and their keystone records
- `ow-keystone-leverage.json` — top 50 bridge records by merged span
- `ow-top-pure-runs.json` / `ow-top-pure-runs-by-records.json` — largest pure C runs by span / by records

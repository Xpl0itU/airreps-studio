# RESULTS — Task FT: S865 full-census programme, formed-input population

Date: 2026-12-20. Tree: fork-rewrite (branch main). Ledgers
untouched — verdicts in `adjudication-ft.json` (121 rows);
promoted sources staged under `src/app/<band>/` in FG2
layout with FG2-form proof headers stating the formed-input
provenance. The maintainer's personal name appears nowhere
in this task's products.

## 1. Closing state

The formed-input population (FS §5: the no-comparable-cases
stays of bands 1–3 — FQ 42 + FR 45 + FS 34) is adjudicated
end to end with formed-input case generation on the
ae2_probe VMA runner: structure derivation → formed cases
→ differential + block coverage → steering, same pass.

| outcome | rows |
|---|---|
| PROMOTE C-semantic (formed-input) | 12 |
| STAY asm — formed-input divergence | 84 |
| STAY asm — formed-input no-comparable | 19 |
| STAY asm — formed-input coverage-partial | 4 |
| STAY asm — formed-input thin | 2 |
| **total** | **121** |

**S865 position after the parent merges this payload:
1,803 + 12 = 1,815 in C of the 11,650 census (15.6%).**

The headline is not the 12 promotions — it is that the
population's defining property changed: 102 of the 121
records now produce comparable cases (the flat corpora
produced zero for all 121). 84 of those comparable records
DIVERGE (§3), which is a different and better problem than
the one this tranche was handed.

## 2. The mechanism (tools/ft_formed.py)

Per record, the input structure is derived from the
function's own instruction stream by a static provenance
sweep (capstone, linear over the span):

- **Pointer arguments (r0–r3):** loads/stores through an
  arg-derived base define buffer fields (offset, width);
  a loaded field later used as a base is a pointer field,
  a loaded field used in a compare is a scalar
  (count/length) field; register-indexed accesses mark
  the buffer dynamic.
- **Globals:** loads through literal-pool constants
  define global input fields (the firmware's state
  structs). Scalar globals are seeded by absolute pokes
  (the runner's STD_POKES channel, applied identically
  to both sides); pointer globals are poked at formed
  scratch buffers.
- **Flash tables:** dereferences of pool constants that
  point into the image need no seeding (the runner maps
  the real image); scalar arguments that are only
  compared are swept over small values plus the words of
  the function's own flash tables.

Case seeding is self-consistent: pointer fields point at
formed sub-buffers (depth-2 closure — a sub-buffer's
pointer fields point at its own base), scalar fields take
small profile values (0/1/2/4/8/field-index), counts match
the extents the function actually touches. Gate discipline
unchanged: a case where the ORIGINAL faults or never
returns is malformed and discarded, never counted; a
candidate that does not return where the original
completed is retried at cap 300,000 (the standing chain's
INCONCLUSIVE shape) before it can fail a record. Promotion
needs ≥4 comparable formed cases, zero failures, and full
block coverage after steering (per-field value sweeps,
pointer NULL toggles, global-scalar poke sweeps — every
added case must also compare identical). Promotions carry
6–35 comparable cases each.

Development incidents, all caught before the full run or
at the gates: the pool-address computation initially
dropped the displacement (every pool const was wrong —
smoke records exposed it); the coverage span-growth ladder
had to extend to 4096 for tbb/tbh records whose tables sit
past the census extent (0x08359f4c: adjudicated span 154 B,
dispatch targets ~0x940 B past it — an extent-truncation
record; it closes coverage-partial 3/6 in-span); gate (a)
caught the staging step writing band directories from the
wrong address shift (12 sources re-staged into the FG2
layout, gate re-run green). A service restart killed all
three run shards once mid-run; per-record checkpointing
absorbed it, shards relaunched from checkpoints, no
verdict lost.

## 3. The divergence class (84) — surfaced, not convicted

Formed cases complete on the originals and the candidates
diverge. Sub-patterns (first-failure detail):

| sub-pattern | rows |
|---|---|
| candidate faults UC_ERR_INSN_INVALID where the original completed | 38 |
| register/memory state differs on a completing case | 41 |
| candidate does not return at cap 300,000 | 5 |

Split by source band: FQ 32 / FR 25 / FS 24 (+3 of the
span-growth re-runs) — no single band's candidate
generation is implicated. 26 of the 84 sit inside the FS
§2 data-region address range [0x08313424, 0x083394e0),
but three of the promotions (0x083177a8, 0x083179da,
0x0831802e) sit in the same range and are bands 1–2
records with full-coverage proofs, so the range alone
does not acquit or convict any record: the region's
band-3 annex rows were census noise, its bands 1–2 rows
include real functions. Per the programme's discipline
these 84 are recorded as unconvicted divergences with
their formed-case evidence in the raw files — they are
the natural conviction queue for the next tranche
(minimise one invalid-instruction case first: the
candidate executing an invalid instruction where the
original completes smells like a candidate-side
dispatch/extraction shape, e.g. tbb/tbh in the compiled
candidate, not 38 independent candidate defects).

## 4. Stays by shape (25 non-divergence)

- **No-comparable (19)** — the seeder's named ceilings:
  dynamic-offset array walks (8: register-indexed
  accesses whose formed extents the profiles do not
  satisfy), sentinel/length relations the profile set
  does not draw (7), global-state contracts whose fields
  must satisfy relations the profiles do not draw (2),
  no pointer/global structure derived at all (2:
  scalar/state-machine shapes the seeder cannot prime).
  No record carried a function-pointer field or a
  depth-≥3 chain as its first blocker — those ceilings
  exist in the classifier but did not occur.
- **Coverage-partial (4)** — formed PASS, zero failures,
  blocks unexercised after steering: 0x082357f0 (6/7),
  0x082f3290 (8/10), 0x08356838 (9/17), 0x08359f4c (3/6,
  the extent-truncation record of §2).
- **Thin (2)** — exactly 1 comparable formed case each
  (0x082d16cc, 0x08343eb4), zero failures: below FT's
  4-case promotion bar, recorded as stays rather than
  promotions on a single case.

## 5. External generation route — statement

Used nowhere (0 calls). Generation never bound: every
record already had a candidate from its band's probe
(the sim source of record in each payload entry); the
binding constraints were input formation (closed locally
by the seeder) and the divergence class of §3, which no
candidate search can fix while the divergence is
unconvicted. The route remains available.

## §gates — Ship-It gate outcomes (tools/ft_gates.py)

- **(a) Header-vs-raw — PASS.** All 12 promotions (100%;
  every promotion is new-mechanism): staged headers'
  comparable-case counts and coverage figures match the
  raw ft_formed entries; payload verify blocks equal the
  raw entries field for field; no promotion carries a
  fail detail or partial coverage. 0 problems. (The first
  gate run caught the staging-directory defect of §2;
  fixed and re-run green.)
- **(b) Counts re-derived — PASS.** Promotions/stays
  recomputed from the five raw shard files and compared
  against `adjudication-ft.json`: 121 rows, 12
  promotions, exact agreement.
- **(c) Staged-source syntax — PASS.** All 12 staged
  sources pass `arm-none-eabi-gcc -fsyntax-only` as a
  set; 0 failures.
- **(d) Name-scrub — PASS.** 25 FT product files scanned
  (payload, raw shards, logs, tools, staged sources):
  the maintainer's personal name occurs 0 times.
- **(e) Segment build confinement — PASS, with the
  integration caveat named.** `tools/build_segment.py
  --model 865 --baseline custom` runs clean with the FT
  sources staged: `confinement_pass: true`, all 8,012
  diff bytes inside the standing change set. The build's
  promoted set is ledger-driven and FT does not touch
  the ledgers, so the 12 new sources are inert for the
  segment build until the parent integrates
  `adjudication-ft.json` — the post-integration rebuild
  is the parent's check, as with FQ/FR/FS.

Deliverables: `adjudication-ft.json` (121 verdicts;
promotions carry `source`), raw chain files
`adjudication-ft-raw-{0,1,2,3,4}.json` (raw-3/4 are the
span-growth re-runs of the six records whose block graph
needed growth past 512), shard lists `ft-shard{0,1,2}.json`,
run logs `ft-run-{0,1,2}.log`, tools `ft_formed.py` (the
seeder + adjudicator), `ft_assemble.py`, `ft_gates.py`
(gate output `ft-gates-out.json`). Payload + this file
mirrored to the old work copy's `decomp/cwork/`.

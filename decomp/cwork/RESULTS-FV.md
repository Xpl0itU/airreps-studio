# RESULTS-FV — Task FV: S865 full-census programme, band 4 first pass (Ghidra-confirmed subset, dual candidate sources)

Band 4's first pass over the 3,048 rows FU's Ghidra pilot
confirmed as functions at the census entry (of the 5,018-row
band-4 stratum; the 1,253 inside-larger rows and 717 not-seen
rows are later tranches, the 121 formed-input rows are FT's).
Every row was adjudicated with TWO candidate sources —
gen_band and Ghidra decompiled C through the FU adapter —
through the standard chain (probe → 128-case verify + block
coverage → directed steering, same pass). Ledgers untouched;
verdicts in `adjudication-fv.json`.

## 1. Closing state

- **3,048 rows: 354 PROMOTE C-semantic (11.6%), 2,694 STAY
  asm.** No C-byte promotions.
- **S865 census: 1,803 → 2,157 of 11,278 active rows (19.1%)**
  once the parent integrates `adjudication-fv.json` (FV does
  not touch the ledgers).
- Promotions by winning source: **gen_band 351, ghidra 3**
  (0x082197b8, 0x08285538, 0x082b2a48).

Pipeline accounting (all counts re-derived from the raw
chain files by gate (b), §gates):

| stage | rows |
|---|---|
| work list (Ghidra-confirmed band 4) | 3,048 |
| Ghidra export produced C | 3,048 |
| adapter: candidates built | 2,985 |
| adapter: refused (thunk deflection) | 63 |
| probe winners, either source (32 cases) | 487 |
| — both sources won | 80 |
| — gen_band only | 383 |
| — ghidra only | 24 |
| verify confirmed (128 cases, full coverage) | 350 |
| verify coverage-partial → steered | 95 |
| steering confirmed | 4 |
| verify extended downgrades | 42 (41 INCONCLUSIVE, 1 FAIL) |
| **promotions** | **354** |

## 2. Dual-source yield (the deliverable accounting)

Per-source probe outcomes over the same 3,048 rows (32
seeded cases, ae2 ladder):

| class | gen_band | ghidra |
|---|---|---|
| C-semantic winner | 463 | 104 |
| no-comparable (original faults / never returns) | 2,349 | 2,150 |
| compile-fail | 4 | 451 |
| divergence-FAIL | 113 | 74 |
| nontermination / inconclusive | 112 | 201 |
| no candidate | 7 | 66 |

- The Ghidra route's unique probe yield: 24 winners gen_band
  missed. Of those, **3 survived the full gate**; 18 fell at
  the 128-case extended differential as INCONCLUSIVE (the
  candidate did not return on a case the original completes
  — concentrated in the 0x081cc–0x081e2 neighbourhood, a
  tail-call/fall-through shape the decompiler's body does
  not reproduce a return path for), 3 stayed coverage-partial
  after steering.
- Where both sources won (80 rows), gen_band took the
  tie-break per the driver rule; those rows are not evidence
  either way about the Ghidra candidate's quality.
- Adapter limits, measured: 451 of 2,985 Ghidra candidates
  (15%) did not compile — decompiler constructs outside the
  adapter's mechanical rules (DAT_ width/pointer shapes,
  pcode intrinsics beyond CONCAT/CARRY4, unaff shapes). The
  adapter was NOT extended mid-tranche; those rows fell back
  to gen_band alone, and the compile-fail class is recorded
  per record in the probe file.
- Of 2,554 stays both sources attempted, the two sources
  failed in the same verdict class on 2,135 (84%) and
  differently on 419 — the dominant shared class is
  no-comparable (§3), i.e. an input-generation limit, not a
  candidate-source limit. Each stay's payload verdict carries
  the same/different note.

## 3. Stay classes (2,694, payload-derived)

| count | class |
|---|---|
| 2,552 | no-comparable-cases — the original faults / does not return on flat synthetic inputs (the formed-input class; FT's population mechanism is the named route) |
| 91 | coverage-partial after steering (extended PASS, named uncovered arms) |
| 42 | extended downgrade (41 INCONCLUSIVE, 1 FAIL at 128 cases) |
| 3 | divergence (VMA-decisive FAIL at probe) |
| 3 | candidate-invalid |
| 3 | probe-timeout (0x08279d20, 0x0827a4ec, 0x0827a574 — double-timeout evidence, 600 s + 1,500 s; cap-bound, unconvicted) |

The band-4 stratum's shape is the headline: this is the
callee-dependent stratum, and 84% of its rows dereference
their pointer arguments into state the flat seeded case
generator never forms. Candidate generation — from either
source — is not the binding constraint here; formed inputs
are. That is the same conclusion FS §5 drew for its 121-row
queue, now measured at stratum scale.

## 4. Ghidra export + adapter (work item 1)

- One `analyzeHeadless -process -noanalysis -postScript
  FuDecompile` pass over FU's saved project exported all
  3,048 functions: 46 s wall, 27.3 s total decompile time
  (median ~9 ms/function at this size stratum), zero
  decompile failures.
- `tools/fv_adapt.py` implements FU's adapter spec (FUN_ →
  census symbol / ext_ callees, undefinedN typedefs inlined)
  plus the extensions the full-export survey forced, all
  mechanical and recorded in the tool's header: DAT_ pool
  words as memory reads (with *DAT_ dereferenced through
  the word), PTR_ items as addresses, CONCATmn/CARRY4
  macros, unaff_ entry-state variables as zero-initialised
  locals, K&R unprototyped ext_ declarations so Ghidra's
  varying call-site arity compiles.
- Refusals (63): Ghidra's function at the census entry is a
  thunk whose decompiled body belongs to another function
  (thunk_FUN_<other>) — the adapter refuses rather than
  probe the wrong body.

## 5. Incidents

- The runtime restarted repeatedly during the tranche
  (killing the probe drive, the downstream chain, the
  verify shards and the steering driver at least five times
  in total). Every stage is checkpointed per record; each
  restart cost a relaunch and **zero records** — final
  counts re-derive exactly (gate (b)).
- The 3 probe-timeout records (§3) are the FS 0x082e8bb6
  pattern: cap-bound execution inside the probe, not
  candidate size; each carries the explicit timeout entry.
- FT ran in parallel throughout, as briefed; FV touched no
  FT files and no ledgers.

## §gates — Ship-It gate outcomes (tools/fv_gates.py, output fv/fv-gates-out.json)

- **(a) Header-vs-raw — PASS.** 38 promotions checked: ALL
  3 ghidra-won promotions (the new adapter mechanism) plus
  every fp_hard promotion (none this tranche) plus a
  deterministic sample of 35 of the rest (≥10% of 354).
  Every staged header's build string and coverage numbers
  match the raw verify/steer entry; every payload verify
  block equals its raw entry. 0 problems.
- **(b) Counts re-derived — PASS.** Promotions/stays
  recomputed from the raw probe + verify + steer files and
  compared against `adjudication-fv.json` row by row:
  3,048 rows, 354 promotions, 0 mismatches; won_by tallies
  recomputed from the raw probe file agree (gen_band 351,
  ghidra 3), 0 won_by mismatches.
- **(c) Staged-source syntax — PASS.** All 354 staged
  sources pass `arm-none-eabi-gcc -fsyntax-only` as a set;
  0 failures.
- **(d) Name-scrub — PASS.** 371 FV product files scanned
  (payload, RESULTS, staged sources, FV cwork files and
  tools): the maintainer's personal name occurs 0 times.
- **(e) Segment build confinement — PASS, with the
  integration caveat named.** `tools/build_segment.py
  --model 865 --baseline custom` runs clean with the FV
  sources staged in the tree: `confinement_pass: true`,
  all 8,012 diff bytes inside the standing change set,
  zero diff ranges outside it. The build's promoted set is
  ledger-driven and FV does not touch the ledgers, so the
  354 new sources are inert for the segment build until
  the parent integrates `adjudication-fv.json` — the
  post-integration rebuild is the parent's check, as with
  FQ, FR and FS.

Deliverables: `adjudication-fv.json` (3,048 verdicts;
promotions carry `source` and `won_by`, staged per the FG2
layout under `src/app/<band>/` with FG2-form proof headers
naming the winning source), `population-fv-band4.json`,
`fv/results-fv-probe.json` (per-record dual-source probe
records), `fv/ghidra-manifest.json` + `fv/ghidra/` (adapted
candidates), `fv/cand/` (gen_band candidates),
`adjudication-fv-raw{,-a,-b,-c}.json` (verify_band),
`adjudication-fv-steer.json` (fq_steer), and tools
fv_adapt.py / fv_probe.py / fv_drive.py / fv_steer_run.py /
fv_assemble.py / fv_gates.py / fv_chain.sh in cwork/tools/.
Mirrored to the work tree's decomp/cwork/.

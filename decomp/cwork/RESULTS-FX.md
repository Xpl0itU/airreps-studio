# RESULTS-FX — Task FX: formed-input at stratum scale (the 2,552 no-comparable band-4 rows)

Date: 2026-12-21. Tree: fork-rewrite (branch main). Ledgers
untouched — verdicts in `adjudication-fx.json` (2,552 rows);
promoted sources staged under `src/app/<band>/` in FG2
layout with FG2-form proof headers noting the formed-input
provenance. The maintainer's personal name appears nowhere
in this task's products.

Population: the 2,552 band-4 rows whose Task FV verdict is
no-comparable (the original faults / never returns on the
flat synthetic inputs of FV's dual-source probe — FV's
§3 class, counted there as 2,552). Every row already had
the gen_band candidate of record from FV's probe; the
missing piece was input formation. Method: Task FT's
formed-input seeder (`tools/ft_formed.py`) over the whole
population, candidates built with the Task FW fixes
ENABLED (GCC udf-trap suppression flags, 2-mod-4
literal-pool prefix surgery, VMA link build), FT's gate
discipline unchanged (original-faulting formed cases
discarded as malformed; promotion needs ≥4 comparable
cases + zero failures + full block coverage after
steering, same pass). New tools: `fx_classify.py` (static
pre-classification), `fx_run.py` (sharded checkpointed
runner), `fx_diag.py` (FW fragment diagnostics for fail
records), `fx_cov.py` (static reachability split for
coverage-partials), `fx_assemble.py`, `fx_gates.py`.

## 1. Closing state

| outcome | rows |
|---|---|
| PROMOTE C-semantic (formed-input) | 1,414 |
| STAY asm — formed-input coverage-partial | 963 |
| STAY asm — formed-input divergence | 84 |
| STAY asm — formed-input no-comparable | 54 |
| STAY asm — formed-input thin | 25 |
| STAY asm — tooling error | 5 |
| STAY asm — candidate-build ceiling (unbound helper symbol) | 4 |
| STAY asm — candidate-invalid | 2 |
| STAY asm — probe-timeout | 1 |
| **total** | **2,552** |

- **1,414 promotions (55.4%)**, all C-semantic, no C-byte.
  Comparable formed cases across the promotions: 81,592
  (median 35, min 7, max 103 per record). Across all
  adjudicated records: 153,031 comparable cases.
- **S865 position after the parent integrates FV then
  this payload: 2,157 + 1,414 = 3,571 in C of the 11,278
  active census (31.7%)** (FV's 354 promotions take the
  census to 2,157 per RESULTS-FV; this population is
  disjoint from them — it is FV's stay set).
- The population's defining property inverted: at FV,
  zero of these 2,552 rows produced a comparable case on
  flat inputs; under formed inputs 2,418 of the 2,540
  adjudicated records produce at least one, and 2,377
  produce ≥4 with zero failures (the 1,414 promotions +
  963 coverage-partials). Input formation, not candidate
  generation, was the binding constraint — at stratum
  scale, as FV §3 predicted.

## 2. Early class diagnosis (fx_classify, before the run)

The static classifier ran over all 2,552 records first
(ft_formed.derive + span exit shape; ~6 s total) and
predicted the zero-comparable ceiling shape per record:

| predicted shape | rows | actual zero-comparable |
|---|---|---|
| no-structure (no arg accesses, no globals) | 1,019 | 4 |
| global-relation (globals only) | 809 | 32 |
| sentinel/length-relation | 607 | 8 |
| dynamic-offset-walk | 90 | 0 |
| fnptr-field | 12 | 8 |
| depth ≥ 3 | 15 | 2 |

The predictions were the classifier's pessimistic bound
(the shape that would bind IF the seeder produced no
completing case); the seeder's scalar-arg sweeps and
profile variants formed cases for nearly all of them —
709 of the 1,019 "no-structure" rows promoted outright.
The shapes that actually held as ceilings are the ones
in §3. Fragment-risk flags (no restoring return + writes
r4–r11): 368 records predicted; the fail population did
NOT concentrate there (4 of 84), and §4 shows why that
matters.

## 3. Stay classes

**Coverage-partial (963) — the dominant stay, and a
steering-vocabulary ceiling.** Every one is a formed
differential PASS: ≥4 comparable cases (median 79), zero
failures, blocks unexercised after steering (2,065
uncovered blocks; median 1 per record, 548 records miss
exactly one block). Two candidate explanations were
measured and killed before naming the ceiling:
`tools/fx_cov.py` shows 2,054 of the 2,065 uncovered
blocks are reachable in-span (957 of 963 records have all
uncovered blocks reachable) — not dead code; and only 55
of 2,065 directly follow a call instruction — not a
callee-fallthrough shape. What remains is measured too:
for 514 of the 963 records the steering sweep had NO
tries to make (steering_tries = 0 — the derived structure
has no scalar arg-field or scalar global for the sweep
to vary, so after the base profiles and scalar-arg
sweeps the one-change-at-a-time vocabulary is empty);
the other 449 exhausted ≤49 tries each. The uncovered
arms are gated on input/state combinations outside that
vocabulary (joint field values, or state the profiles
never draw). Per-record verdicts carry the fx_cov
reachability counts.

**Divergence (84) — a return-value class, and NOT the
FW fragment shape.** All 84 carry FW diagnostics
(`fx_diag.py`: all-zero formed case on both sides under
the fixed build + span shape). The fragment exit-state
shape accounts for ZERO of them (82 diags with
abiexit = false, SP equal; only 4 of 84 were even
classifier fragment-risk — this population is
Ghidra-confirmed whole functions, not the fragment-laden
bands 1–3 stays FW worked). The measured shape: **68 of
84 differ only in r0** on the diagnostic case (memory,
SP and callee-saved registers all equal), and 75 of 84
first-failures read "r0 differs". The candidate computes
everything observably identical except the return value.
Recorded unconvicted, per record, with the diag in the
payload (`fx.diag`) — the natural next conviction queue:
one r0-path shape, minimised first, as FT §3 queued its
class for FW. The remaining 16: 8 diverge only on later
cases (diag case agrees), 6 carry a memory diff on the
diag case, 1 candidate nonreturn, 1 mixed.

**No-comparable (54) — the seeder's named ceilings,
as predicted.** Global-relation contracts 32 (formed
global pokes produced no completing case — global fields
whose values must satisfy relations the profile set does
not draw), fnptr-field 8 (of the classifier's 12 — a
loaded field used as a branch/call target; the seeder
does not fabricate code pointers), sentinel/length
relations 8, no-structure 4, depth ≥ 3 chains 2. Every
verdict names its shape.

**Thin (25)** — 1–3 comparable formed cases, zero
failures: below the 4-case promotion bar, recorded as
stays rather than promotions on thin evidence.

**Tooling / build errors (12).**
- Candidate-build ceiling (4): the candidate references a
  compiler-runtime helper the VMA link build does not
  bind (`__aeabi_f2uiz` ×3, `SignedDoesSaturate` ×1; only
  ext_<addr> callees and the record's own func_ self-call
  are bound). No candidate bytes, no adjudication — a
  named tooling ceiling, not a candidate defect.
- Candidate-invalid (2): 0x08242830, 0x0824701c — FV's two
  candidate-invalid rows; their sources do not compile
  under the fixed build either.
- Tooling error (5): 2 × UcError UC_ERR_WRITE_UNMAPPED
  raised inside the adjudication path (deterministic on
  re-run — both were re-run once and reproduced), 3 ×
  ValueError in the chain's hex parsing
  (`int()` on a '0x-0000…' literal). Unconvicted, re-run
  owed.
- Probe-timeout (1): 0x082ed764 — see §5.

## 4. What the FW fixes did at scale

The three fixes were on for every candidate build in
this tranche. No promotion or stay in the population
shows the udf-trap, pool-misalignment or dropped-
relocation signatures (zero candidate invalid-instruction
faults attributable to a trap; the divergence class of
§3 was explicitly tested against the fragment/build
shapes and matched none). The fixes' cost is one link
step per candidate; their yield here is that 2,552
candidates built and ran with none of FT's three failure
signatures recurring.

## 5. Incidents

- **Runtime restarts killed the shard processes four
  times** (at 281, 740, 1,228 and 1,517 records
  checkpointed) and shard 2 died once more on its own.
  Per-record checkpointing absorbed every kill: each
  relaunch resumed from the raw files, **zero records
  lost** — final counts re-derive exactly (gate (b)).
- **0x082ed764 hung the adjudicator**: shard 2 burned
  ~1,500 s of CPU on it with no completion and no
  checkpoint. The process was killed and the record run
  standalone under a 1,500 s timeout — also no
  completion. That is the double-timeout evidence FV's
  probe-timeout class carries; the record's verdict is
  probe-timeout (cap-bound execution inside the
  adjudication, not candidate size), unconvicted.
- Total elapsed ≈ 14 h including the restarts; the
  population's median record adjudicates in seconds, the
  tail is records whose formed cases run at the raised
  300,000 cap.

## 6. External generation route — statement

Used nowhere (0 calls). Every record already had FV's
candidate of record; the binding constraints were input
formation (closed locally by the seeder), steering
vocabulary (§3) and the r0 divergence class (§3) — none
of which candidate search can fix. The route remains
available.

## §gates — Ship-It gate outcomes (tools/fx_gates.py, output fx-gates-out.json)

- **(a) Header-vs-raw — PASS.** 142 of 1,414 promotions
  checked (≥10% deterministic sample; the
  edge-provenance set among promotions is empty — none of
  the 3 ghidra-won population rows and neither
  candidate-invalid row promoted, so there were no
  first-use or edge-provenance promotions to check at
  100%: the formed-input mechanism and the FW build
  fixes were both exercised in FT/FW). Every staged
  header's comparable-case count and coverage figures
  match the raw entry; every payload verify block equals
  its raw entry. 0 problems.
- **(b) Counts re-derived — PASS.** Promotions/stays
  recomputed from the three raw shard files and compared
  against `adjudication-fx.json` row by row: 2,552 rows,
  1,414 promotions, exact agreement.
- **(c) Staged-source syntax — PASS.** All 1,414 staged
  sources pass `arm-none-eabi-gcc -fsyntax-only` as a
  set; 0 failures.
- **(d) Name-scrub — PASS.** 1,435 FX product files
  scanned (payload, raw shards, classify/cov/gates JSON,
  logs, tools, RESULTS-FX, staged sources): the
  maintainer's personal name occurs 0 times.
- **(e) Segment build confinement — PASS, with the
  integration caveat named.** `tools/build_segment.py
  --model 865 --baseline custom` runs clean with the FX
  sources staged in the tree: `confinement_pass: true`,
  all 8,012 diff bytes inside the standing change set,
  zero diff ranges outside it. The build's promoted set
  is ledger-driven and FX does not touch the ledgers, so
  the 1,414 new sources are inert for the segment build
  until the parent integrates `adjudication-fx.json` —
  the post-integration rebuild is the parent's check, as
  with FQ, FR, FS, FT, FV and FW.

Deliverables: `adjudication-fx.json` (2,552 verdicts;
promotions carry `source`, stays carry the named ceiling
/ shape and, for fails, the `fx.diag` + `fx.span`
diagnostics), raw shard files
`adjudication-fx-raw-{0,1,2}.json`, `fx-classify.json`
(pre-run classification of all 2,552), `fx-cov.json`
(coverage-partial reachability split), `fx-gates-out.json`,
run logs `logs/fx-run-{0,1,2}.log` + diag/retry/timeout
logs, and tools fx_classify.py / fx_run.py / fx_diag.py /
fx_cov.py / fx_assemble.py / fx_gates.py in cwork/tools/.
Payload + this file mirrored to the old work copy's
`decomp/cwork/`.

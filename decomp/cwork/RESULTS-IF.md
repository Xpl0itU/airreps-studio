# RESULTS-IF — fw-opt pass 2: IC's largest growers

Phase 4 size pass over the five largest build-byte growers
of RESULTS-IC §4, run under RESULTS-IB's design and the
§4 keep rule as IE applied it: a variant is kept only when
the daemon verdict holds at the same tier with ≥ standing
comparable/coverage figures AND build bytes strictly
decrease. All adjudication ran through fw-opt on the
ae2run daemon; every completed fw-opt run reported
`tree_restored: true`, and `git status` over `decomp/src/`
is empty — no shipped source moved.

**Outcome: 0 keeps of 5 records.** The decomposition
(§1) shows the growth is not render scaffolding: for the
three HM-era records it is the function's own TBH case
bodies beyond a truncating ledger span; for 0x082f6a50 it
is whole-render overhead over a genuinely large span; for
0x082115cc it is span bookkeeping on a hand-written
conversion. Every config variant grew every runnable
record (§4). The span-true lever does not exist in the
chain (§3). Payload `adjudication-if.json` is therefore
intentionally empty.

One source finding, flagged here because it blocks a
whole compiler family on one record: the shipped source
of 0x08359f4c calls its own entry as `func_08359f4c(...)`
at lines 231, 820, 1242, 1553 while its entry is
`fn_08359f4c` — an implicit declaration that gcc13
accepts with a warning and gcc15 rejects as an error.
Under the recorded gcc13@-Os config the symbol is
undefined at the section build and the chain models the
recursive calls as external; the standing proof is
unaffected under its recorded config. Renaming it would
change candidate semantics (true recursion instead of a
modelled external call) — a re-adjudication matter for a
future tranche, not a size-pass edit. Not fixed here.

## §1 Decomposition — what the build bytes are

Per record: render blocks (labels in the shipped source)
split at the adjudicated span, source lines attributed to
the most recent label, and the poison-probe compile (§3)
as the byte-level split.

| address | span | build | blocks in-span | blocks out-of-span | source lines in / out / prelude | poison-stripped build | proof-unexercised bytes |
|---|---|---|---|---|---|---|---|
| 0x08359f4c | 154 | 3,760 | 6 | 150 | 103 / 1,517 / 111 | 224 | 3,536 (94.0%) |
| 0x08256620 | 76 | 1,512 | 5 | 66 | 54 / 552 / 106 | 120 | 1,392 (92.0%) |
| 0x0825cb80 | 70 | 856 | 8 | 45 | 66 / 351 / 93 | 160 | 696 (81.3%) |
| 0x082f6a50 | 3,474 | 5,076 | 21 | 0 | — (1,492 lines, all in-span) | n/a | 0 |
| 0x082115cc | 160 | 2,428 (section) | — | — | 588 lines, hand-written | n/a | n/a |

- The three HM-era records are TBH/TBB dispatchers. The
  in-span blocks are exactly the blocks their proofs
  cover (6/6, 5/5, 8/8 per the HM headers, reproduced in
  §2). The out-of-span blocks are the dispatch's case
  bodies: live code of the function, beyond the ledger
  span. The chain's own generator extended the extent to
  reach them (gen sizes 2,606 / 886 / 520 when
  `fp_probe.gen_candidates` regenerates these records —
  `extent_extended: True` via the TBH span lesson).
- 0x082f6a50: the FS extent adjudication closed the span
  over the whole body (3,474 B, 21 blocks, all in-span).
  Δ +1,602 is the register-machine render's overhead
  (compiled 1.46× the stock body): per-instruction flag
  models and frame scaffolding spread over all 21
  blocks, no localised excess.
- 0x082115cc: hand-written (Task DO), not a render. Its
  own header records the proof span: 2,368 B, 152 blocks,
  coverage 152/152, against the ledger extent of 160 B
  ("the ledger extent of 160 bytes truncates the
  dispatcher"). The segment-placed section is 2,428 B —
  the proven body + 60 B of section overhead. The
  +2,268 "growth" is the difference between the ledger's
  truncated span and the proven body: a span-of-record
  artefact of the same class IC §3 named for the
  segment-placed growers.

## §2 Baselines and the recipe guard

fw-opt baselines under the recorded config gcc13@-Os
(jobs `fw-opt-if-base.json` / `fw-opt-if-base2.json`):

| address | ledger standing | fw-opt baseline | guard |
|---|---|---|---|
| 0x08359f4c | C-semantic, 36 cmp, 6/6 (HM) | C-semantic, 36 cmp, 0 f, 6/6, 3,760 B | reproduces exactly |
| 0x08256620 | C-semantic, 99 cmp, 5/5 (HM) | C-semantic, 99 cmp, 0 f, 5/5, 1,512 B | reproduces exactly |
| 0x0825cb80 | C-semantic, 103 cmp, 8/8 (HM) | C-semantic, 103 cmp, 0 f, 8/8, 856 B | reproduces exactly |
| 0x082f6a50 | C-semantic, 21/21 (FS: 32 seeded probe + 128 extended PASS) | coverage-partial, 57 cmp, 0 f, 16/21, 5,076 B | **below standing — no keep certifiable** |
| 0x082115cc | C-semantic, 152/152 (DO, verify_do) | driver abort | **not runnable in fw-opt** |

- 0x082f6a50 is the IE §3 recipe-sensitivity class
  (0x081cee50's pattern): fw-opt's standing recipe
  (hm_run formed chain) measures below the FS-era
  standing (verify_ej std chain + extended corpus). Per
  the guard, no keep can be certified for this record —
  its §4 sweep figures are recipe-relative observations
  only, and its standing is untouched.
- 0x082115cc aborts the fw-opt driver: the chain derives
  the entry symbol `fn_082115cc`, the source's entry is
  `hf_event_dispatch__082115cc`, and the VMA link fails
  with "section .text.fn_082115cc empty after VMA link".
  This is IB §6's descriptive-symbol refusal class
  surfacing as a driver failure (the run's partial table
  is `fw-opt-if-base-table.json`, `complete: false`).
  No fw-opt lever exists for this record.

## §3 The span-true step — refused by the generator, measured by poison, not taken

The brief's first lever was a span-true render at the
adjudicated span. Two findings close it:

1. **The chain cannot produce it.** `gen_band.Func` at
   each ledger span refuses, verbatim:
   - 0x08359f4c: "tbb/tbh case target 0x0835a3fe out of span"
   - 0x08256620: "tbb/tbh case target 0x0825666c out of span"
   - 0x0825cb80: "tbb/tbh case target 0x0825cbce out of span"

   This is the tranche-2 TBH span lesson, implemented in
   the generator: a render truncated at a span that cuts
   a TBH dispatch would execute into its own table data.
   The chain's answer to these records is the extended
   extent — which is what the shipped sources are.
2. **The proof never exercises the out-of-span bodies —
   measured, not assumed.** Poison probe
   (`fw-opt-if-poison.json`; variant sources in
   `cwork/if-variants/`): every out-of-span block body
   replaced by `return 0xDEADBEEFu;` immediately after
   its label. All three records held verdict, comparable
   and coverage **exactly** (36/6/6, 99/5/5, 103/8/8)
   while compiling to 224 / 120 / 160 B. No comparable
   case dispatches out of span on either side of the
   differential (a single such dispatch would have
   returned the poison value or changed a case's
   status; comparable counts are unchanged).

A hand-built span-stub (the poison shape with a clean
return) would therefore pass the §4 figures test. It was
**not taken**, for reasons the decomposition makes
concrete: the stub is not a render the chain produces
(the generator refuses it by design); the blocks it
deletes are the function's own case bodies — dead only
relative to the standing corpus, live in the function on
any input the corpus doesn't draw — and the shipped
sources are currently the only C renderings of those
bodies anywhere. The growth being "fixed" is a property
of the ledger span (it truncates the dispatcher, as
0x082115cc's header states for its own record), not of
the sources. Replacing faithful full-body conversions
with span-stubs to shrink a size table would trade the
artefact the programme ships for a number IC itself
flagged as artefact-laden for this class. The parent can
direct the stub keeps with this evidence on the table;
the mechanical figures for them are the poison row of
§1 (Δ −3,536 / −1,392 / −696 B).

No other hand variant was attempted: for 0x082f6a50 the
excess is the render style distributed over 21 blocks
(a hand variant is a re-conversion, and §2's guard
independently blocks certification); for 0x082115cc the
source is already hand-written and fw-opt cannot run
it; for the HM three, see above.

## §4 Config sweep — every variant grew

Variant bytes under fw-opt (each run's figures held
exactly at its baseline; only bytes moved). Recorded
config for all: gcc13@-Os. llvm-et@-Os not run: IE §1
established it aborts under the standing recipe for
every record (clang rejects the GCC-only
`-fno-isolate-erroneous-paths-dereference`); recorded
once there, not repeated per row.

| address | baseline gcc13@-Os | gcc15@-Os | gcc13@-O2 | gcc15@-O2 | decision |
|---|---|---|---|---|---|
| 0x08359f4c | 3,760 | not applicable¹ | 3,888 discard | not applicable¹ | DISCARD — no keep |
| 0x08256620 | 1,512 | 1,540 discard | 1,596 discard | 1,632 discard | DISCARD — no keep |
| 0x0825cb80 | 856 | 876 discard | 904 discard | 916 discard | DISCARD — no keep |
| 0x082f6a50 | 5,076² | 5,432 discard² | 5,136 discard² | 5,368 discard² | DISCARD — no keep (guard, §2) |
| 0x082115cc | — | — | — | — | NO LEVER (§2) |

¹ gcc15 rejects the shipped source outright (the
misnamed self-call above): the fw-opt gcc15 runs aborted
at this record with the driver's truncated RuntimeError;
the root cause was verified by direct compile
(`arm-none-eabi-gcc 15.2.1 -Os … error: implicit
declaration of function 'func_08359f4c'`). The other
three sources compile clean under gcc15 (0 errors).
² Recipe-relative figures (fw-opt baseline is
coverage-partial 57 cmp, 16/21); shown for completeness,
not certifiable against the standing.

Raw tables: `fw-opt-if-base-table.json`,
`fw-opt-if-base2-table.json`,
`fw-opt-if-poison-table.json`,
`fw-opt-if-gcc13-O2-table.json`,
`fw-opt-if-gcc15-Osb-table.json`,
`fw-opt-if-gcc15-O2b-table.json` (+ `.md` twins; the
aborted first attempts are `fw-opt-if-base-table.json`'s
partial run and `fw-opt-if-gcc15-Os/O2-table.json`).
Jobs: `fw-opt-if-*.json`. Generation check:
`cwork/tools/if_gen.py` (+ `cwork/if-gen/`).

## §5 Gates (Ship-It)

- (a) Figures vs raw output: every figure above is
  re-derived from the fw-opt table JSONs named in §4;
  the completed runs report `complete: true` and
  `tree_restored: true`; the aborted runs are marked
  partial in their own tables and are cited only for
  the failure they document.
- (b) Counts re-derived: 5 records attempted; 3 baselines
  reproduce standings exactly, 1 recipe-guarded, 1
  driver-refused; 12 config-variant runs over the
  runnable records, all discards; 3 poison runs, all
  figure-exact; keeps 0; payload entries 0.
- (c) Staged sources syntax-checked as a set: vacuous —
  no keeps, nothing staged. Verified instead: the three
  poison variant sources are the files fw-opt measured
  (its own variant path), and `git status` over
  `decomp/src/` is empty after all runs (discards and
  probes restored byte-verified by fw-opt's
  `tree_restored` check).
- (d) Name scrub: 0 matches for the maintainer's
  personal name across all IF artefacts.
- (e) Confinement: `build_segment.py --model 865
  --baseline custom` with nothing staged reports
  `confinement_pass: true`; built sha256 equals the
  standing build of record (3996c307…, RESULTS-IC/IE) —
  the segment build is unmoved, as expected when no
  source changes.

Skipped, per ponytail: the llvm-et sweep (class closed
by IE §1), a hand re-conversion of 0x082f6a50 (out of
proportion to a size pass and guard-blocked anyway),
and any fix to 0x08359f4c's misnamed self-call (changes
candidate semantics; belongs to a re-adjudication
tranche). Risk the reader must know: the three HM-era
standings are span-bounded claims whose candidates
over-deliver the full body — if a future extent
adjudication ever raises these spans to the descent
extent, coverage denominators become 156 / 71 / 53 and
all three verdicts fall to coverage-partial on the
standing corpora. That is a property of the spans of
record, surfaced here, not created by this pass.

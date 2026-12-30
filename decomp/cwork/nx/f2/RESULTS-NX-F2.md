# RESULTS-NX-F2 — adversarial differential fuzzing, non-placed pool records 171–515 (Scope B shard F2)

TEST ONLY — nothing was fixed. Every divergence below was
reproduced, determinism-checked (two re-runs) and minimised
before counting as a finding.

## Findings first

**1 DIVERGENT record: 0x0822f010** (size 90 B, Rust port
`src/rust/fn_0822f010.rs`, symbol `fn_0822f010`) — 6
deterministic, minimised divergent cases out of 100 mutated
cases (97 comparable). Shape in every case: **C passes
against stock; the Rust port does not return — the daemon
reports `fault: Invalid instruction (UC_ERR_INSN_INVALID)`
on the Rust leg.** Minimised cases
(`minimized/0822f010-FINDING-0..5.json`):

| # | seed (corpus-b case) | mutation | minimised form |
|---|---|---|---|
| 0 | b5 = b-arg0-8 (r0=8) | M1 reg-boundary | r1=0x00010000 (mutation required) |
| 1 | b7 = b-arg0-20 (r0=20) | M1 reg-boundary | r1=0x00010000 (mutation required) |
| 2 | b56 = b-arg1-2147483647 (r1=0x7fffffff) | M2 | seed alone diverges, unmutated |
| 3 | b44 = b-arg1-3764500 (r1=0x397284) | M8 | seed alone diverges, unmutated |
| 4 | b56 = b-arg1-2147483647 | M6 | seed alone diverges, unmutated |
| 5 | b43 = b-arg1-536917 (r1=0x83155) | M8 | seed alone diverges, unmutated |

Reading: the Rust port of 0x0822f010 faults (invalid
instruction / no return) for a band of r1 argument values
that the C candidate and stock handle — r1 = 0x83155,
0x397284, 0x7fffffff from the unmutated corpus-(b) arg
sweep, and r1 = 0x00010000 when combined with small r0
values (8, 20). Four of six minimise to the bare corpus-(b)
seed, i.e. the divergence is reachable without any
mutation; the fuzzer additionally found the r1=0x10000
combination the directed sweep did not present. This is a
Rust-vs-C divergence by the fn_diff definition (exactly
one candidate passes against stock); no claim is made
about which side matches stock beyond that — the C leg
passes, the Rust leg faults.

Independently reproduced: a second full run of the record
(`results-repro56.csv`) returned the identical result —
100 cases, 97 comparable, 6 divergent, same seeds.

**FLAKY: none.** Every divergence observed passed the
two-re-run determinism check.

**UNTESTABLE: 1 record — 0x0828f1a8** (size 80 B): no C
counterpart in the tree or in git history
(`fn_diff_test.resolve_record` / `recover_c_source`), so
no C-vs-Rust pair exists. Recorded unexercised, not
passed.

## Totals

- Population covered: **342 / 342 records** (derivation
  below), each at the achieved budget.
- Mutated cases run: **34,100**; comparable (at least one
  leg pass/fail-decidable against stock): **33,284**.
- Verdicts: **340 IDENTICAL, 1 DIVERGENT, 1 UNTESTABLE.**
- Divergent cases: **6**, all on 0x0822f010, all
  deterministic + minimised = 6 findings.
- **Divergences per million comparable cases: 180.27**
  (6 / 33,284 × 10⁶).
- Joint failures (both candidates fail vs stock —
  agreement, not a Rust-vs-C divergence): 58 cases.
- Fuzz coverage is NOT gate coverage: these numbers say
  nothing about block coverage; they are a divergence
  hunt over already-gated records, per the task.

Per-record detail: `results.csv` (merged, deduplicated,
population order); raw chunk CSVs `results-main.csv`,
`results-mopup.csv`, calibration `results-calib.csv`,
repro `results-repro56.csv`.

## Population derivation (exact)

- Ledger rows in `decomp/ledger.json` whose
  `c_conversion.source` ends in `.rs`: **665**.
- Minus the 150 addresses in
  `decomp/cwork/ns/placed-addrs.txt`: 515.
- Minus the handover cluster {0x082954dc, 0x08295d64,
  0x0827cbd8} (all three were in the pool): **512**
  non-placed, non-cluster records.
- Sorted ascending, items 171–512 (1-indexed) are this
  shard's: **342 records, from 0x08201074 through
  0x08365380** (`population.json`; full 512 in
  `pool512.json`). No tail remains: 170 (F1) + 342 = 512.

## Engine, daemon, cross-validation

- Engine: `decomp/cwork/tools/fn_diff_test.py` (LZ) —
  its `compile_candidates`, `boundary_cases`,
  `run_pair` (= `ft_formed.run_case`, daemon-adjudicated)
  and `case_outcome` are reused unchanged; this shard's
  driver (`fuzz_driver.py`) only generates mutated inputs
  and orchestrates. No adjudication in Python.
- Daemon: the NX x86-64-v2 build at
  `~/workspace/airreps/nx-wt/decomp/tools/ae2run/target-v2/release/ae2run`
  (md5 51ad2e046334ba7131a94dbae42a9a86, stamp hostsig
  c9b9d56074ffdc1d). Verified before any verdict:
  `ae2run_host.hostsig()` on this host computes the same
  c9b9d56074ffdc1d, and the host carries all required
  flags (pni, ssse3, sse4_1, sse4_2, popcnt). Pinned via
  `AE2RUN_BIN`. No iv4-wt binary was used.
- Cross-validation on that daemon, before fuzzing:
  - `fn_diff_test 0x0834615c --corpora a` → **IDENTICAL,
    corpus (a) 35 comparable, 0 divergent** — matches.
  - MZ counting control 0x081d1738 via `iu_driver`
    (IU_COUNT=1): **C leg 38 cases / Σc_insns 38; RS leg
    38 cases / Σc_insns 114** — matches the expected
    C 38 / RS 114 exactly.

## Driver design (for coordinator reconciliation with F1)

Seeds per record: (i) the six formed profiles of
`ft_formed.PROFILES` materialised via `ft.build_case`
(the gate corpus's own formed profiles); (ii) the
corpus-(b) directed boundary cases from
`fn_diff_test.boundary_cases` (scalar-field bounds,
nulled pointer fields, arg-register sweeps, stack
gradients), materialised as in `fn_diff_test.exec_cases`.
One mutation per generated case, chosen by a deterministic
RNG seeded `addr ^ 0x4E58` (per-record streams are
exactly reproducible):

- M1 reg-boundary: one register (r0–r3 weighted, r4–r12
  occasionally) := a boundary word (0,1,2,3,0x7f,0x80,
  0xff,0x100,0x7fff,0x8000,0xffff,0x10000,0x7fffffff,
  0x80000000,0xfffffffe,0xffffffff, SCRATCH, SCRATCH+1,
  SCRATCH+0x8000, FLASH, STACK_ENTRY_SP, base+1/+2/+3).
- M2 reg-bitflip: one register XOR 1<<b (b in 0..31) or
  32-bit byte-swap.
- M3 scalar-boundary: one scalar field overridden via
  `scalar_overrides` to a width-masked boundary value
  (0,1,2,max,max−1,sign-bit,0x55/0xaa patterns).
- M4 null-ptr: one pointer field nulled via
  `null_fields`.
- M5 ptr-override: one pointer field's home overwritten
  via `pointer_overrides` with 0, SCRATCH, SCRATCH+1,
  SCRATCH+0x7ffc, FLASH, 0xffffffff, or another arg base.
- M6 image-byteflip: one scratch-image byte set to
  0x00/0xff/0xaa/0x55/random inside an arg/sub/global
  buffer window.
- M7 image-fill: a 4/16/64/256-byte span inside a buffer
  window filled 0x00/0xff/0xaa/positional.
- M8 image-wordswap: two aligned 4-byte image words
  swapped.
- M9 image-word: a boundary word written at a derived
  field offset in an arg/sub buffer.
- M10 stack-poke: one boundary word, or a 16-word run of
  boundary/random words, poked in the stack window
  (STACK_ENTRY_SP ± 2048).
- M11 nested: one nested-load field overridden via
  `nested_overrides` to a boundary value (only where the
  derived structure has nested loads).

Both legs of a case run under the SAME case id (the
daemon seeds RAM fills from it). Divergence = exactly
one candidate passes against stock. Divergent cases are
re-run twice (determinism), then minimised: (a) drop the
mutation — if the seed alone diverges, that is the
minimised form; (b) simplify a register mutation toward
1, then 0. Seed materialisations are cached per record
and copied per case (fast path); override-carrying
mutations rebuild via `ft.build_case`.

## Calibration and achieved budget

- Calibration (first 10 records × 100 mutated cases, no
  contention): 9.8–20.6 s/record, mean ≈ 13.5 s/record;
  100/100 cases comparable on all 10; 0 divergences
  (`results-calib.csv`).
- The 200-case target was started, then scaled
  **uniformly to 100 mutated cases/record** and the run
  restarted, because under multi-shard contention the
  measured 200-case pace was ≈ 60 s/record (13 records in
  the first stretch), a ≈ 5.7 h projection for 342
  records on the shared 1.5-CPU box (load average peaked
  ≈ 8.8). Achieved budget: **100 mutated cases/record for
  every one of the 342 records** — no per-record
  variation. (A partial 200-case pass over the first 13
  records exists in `main-budget200-partial.log`; it
  found no divergences and is not counted in the totals.)

## Run incidents (for the coordinator)

- Two runtime restarts killed runner shells mid-chunk;
  chunk CSV rows are flushed per record, and a finisher
  pass (`finish.sh`, missing-index rounds) plus a final
  gap audit closed the population: final merged
  `results.csv` covers 342/342 with no gaps. Two records
  (0x082433ca, 0x082434b8) were written twice by
  overlapping runners during a restart window — both
  copies IDENTICAL with identical counts; deduplicated
  in `results.csv`.
- One driver crash found and fixed mid-run: M11 was
  offered when nested entries existed but none were
  loads, and `rng.choice([])` killed a chunk at record
  index 95; the affected indices (95–104, plus 18–19 lost
  to the first restart) were re-run by the finisher with
  the fixed driver. A per-record exception guard was
  also added so a driver error records UNTESTABLE with
  the reason instead of killing a chunk.
- Finding-file naming bug found and fixed before the
  repro run: the first 0x0822f010 finding files overwrote
  each other (one filename per record); the record was
  re-run end-to-end (identical result) to regenerate all
  six minimised-case JSONs under distinct names.
- Nothing was fixed in any candidate, stock extraction,
  or the engine. TEST ONLY.

Skipped / not checked: corpus (c) trace-harvest seeds
were not used (no harvest file was part of this shard's
inputs; seeds are the formed profiles + corpus (b), as
specified). Hardware behaviour is out of scope — all
verdicts are daemon/emulator verdicts.

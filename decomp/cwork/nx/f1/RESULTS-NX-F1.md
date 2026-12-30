# RESULTS-NX-F1 — adversarial differential fuzzing (Task NX-F1)

Scope: Scope A(2) + Scope B of Task NX (the maintainer's
exhaustive-audit order, 2026-12-30). TEST ONLY — nothing was
fixed; the driver and all artefacts live in this directory on
branch `nx-f1`.

## Findings

**No Rust-vs-C divergence was found.** Across both populations:

- 76,750 mutated cases run; 75,374 comparable.
- Deterministic, minimised RS-vs-C divergences: **0**
  (0.0 divergences per million comparable cases).
- Flaky divergences (failed the determinism re-run): **0**.
- Unexercised / UNTESTABLE records: **0** of 320.

Joint-fail observations (not RS-vs-C divergences): on 203
comparable mutated cases, BOTH candidates failed against
stock in agreement — 0x082c0948 (28 cases), 0x082f3108 (90),
0x083652c8 (85), all in the placed population. Both legs agree
on every one of these cases, so no port divergence is
indicated; they are mutated states (stack-gradient / scalar
extremes) where the formed pair model itself does not admit
either candidate against stock. Recorded here per the task's
stock-vs-both instruction; the per-record counts are in
`results.csv` (`joint_fail` column).

## Engine and cross-validation (before any fuzz verdict)

- Daemon: the NX x86-64-v2 build at
  `nx-wt/decomp/tools/ae2run/target-v2/release/ae2run`
  (md5 `51ad2e046334ba7131a94dbae42a9a86`, stamp hostsig
  `c9b9d56074ffdc1d`, built 2026-12-30T05:36:20Z), pinned via
  `AE2RUN_BIN` + `AE2RUN_HOST_OFF=1` on every run. No iv4-wt
  pinned binary was used.
- Control 1: `fn_diff_test 0x0834615c`, corpus (a) →
  IDENTICAL, 35 comparable. Matches the required reading.
- Control 2 (MZ counting): 0x081d1738 with `count: true`
  jobs → C leg 38 in-span instructions summed over its 38
  corpus-(a) cases, RS leg 114. Matches the required
  C 38 / RS 114.
- Adjudication stayed in the daemon on every case
  (`ft_formed.run_case`); the driver never adjudicates in
  Python. Both legs of a case share one daemon case id (the
  LZ §6 lesson: the daemon seeds RAM fills from the case id).

## Driver

`nx_fuzz.py` builds on `fn_diff_test`'s execution path.
Seeds per record: its corpus-(b) boundary pack (scalar-field
boundary values, nulled pointer fields, argument-register
sweeps, stack-window gradients — derived from the same formed
profile as the gate corpus). Mutations, all inside the formed
profile's legal space: scalar bit flips, byte swaps, random
and boundary values, length extremes (0 / 0x10000 / 0x7FFFFFFF
/ 0xFFFFFFFF), pointer-field nulling/un-nulling, register
value mutation, poke-range truncation and poke byte flips,
positional image fill. Each case runs the unmutated seed pass
first, then mutated variants under a per-record deterministic
RNG. A divergence counted only after a determinism re-run,
then minimisation (dropping mutated fields toward the seed
while the divergence persists); minimised cases would have
been written to `findings/` — none occurred, the directory
is empty. Fuzz coverage is reported as divergence hunting
only, never as gate coverage (per MW's rejection of fuzzing
as a coverage tool).

## Calibration and achieved budgets

Calibration (10 placed records × 100 mutated cases):
1,000 cases in 93.6 s wall including candidate compiles
(per record 4.2–32.8 s; the 1,000-case single-record probe
that followed measured 91.6 s/record). At the deep target of
1,000 cases/record the placed population alone projected to
≈3.8 h on this host (1.5 shared CPUs, sibling NX shards
running, repeated OOM kills of long-lived workers at the
6 GB shared limit — runs were chunked and resumed from the
append-only CSVs; no completed record was ever re-run or
lost).

Achieved budgets, stated per the task's scale-uniformly rule
(the per-record `cases_run` column in `results.csv` is the
record of truth):

- Placed (deep): target 1,000 → achieved 250 for 131
  records, 500 for 18 records (run before the scale-down),
  1,000 for 1 record (0x081cb26c, the probe). Total placed:
  42,750 cases, 41,704 comparable.
- Non-placed pool (standard): target 200 → achieved 200
  for all 170 records. Total pool: 34,000 cases, 33,670
  comparable.

## Populations

- Placed: all 150 addresses in `decomp/cwork/ns/placed-addrs.txt`.
- Pool: ledger rows whose `c_conversion.source` ends in
  `.rs` (665), minus the placed 150, minus the handover
  cluster {0x082954dc, 0x08295d64, 0x0827cbd8} (another
  shard's), first 170 in address order (0x081d1738 …
  0x082006a4). All 320 assigned records were exercised;
  none was UNTESTABLE.

## Artefacts

- `results.csv` — one row per record: record, population,
  seeds, cases_run, comparable, divergences, joint_fail,
  flaky, findings_ref, untestable_reason, secs (merged from
  the two worker CSVs `results-a.csv` / `results-b.csv`,
  kept alongside).
- `calibration.csv` — the 10 × 100 calibration rows.
- `findings/` — empty (no minimised divergence occurred).
- `nx_fuzz.py` — the mutation driver.

Environment note: mid-run the exec environment gained
`PYTHONNOUSERSITE=1`, which hid the user-site capstone the
chain imports; runs after that point set
`PYTHONPATH=/home/hatch/.local/lib/python3.12/site-packages`
explicitly. Daemon, corpora and adjudication were unaffected
(the cross-validation controls were re-confirmed by the
identical comparable counts in the resumed runs).

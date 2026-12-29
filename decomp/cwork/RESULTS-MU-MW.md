# RESULTS-MU-MW — Z3 corpus-growth pass over MU's coverage-partial remainder (Task MU-MW, 2026-12-29)

PARTIAL — in progress. Worktree: mu-mw-wt, branch mu-mw2, base
origin/main 8f5ca774b (MU headline 7,398 in C of 11,228).

## Population (derived, re-derived from the raws)

From decomp/cwork/mu/mu-formed-raw-{a,b}.json (734 records):
673 coverage-partial verdicts — 466 at 1 uncovered block, 186 at
2, 21 at ≥3 (out of scope). Every one of the 652 at 1–2 uncovered
still carries a live ledger c_conversion of form "asm" with a
coverage-partial reason (checked address-by-address, 0 mismatches).
Written as decomp/cwork/mu/mu-mw-population.json (652 records,
per-record uncovered-block lists, population-mu order preserved).

MW spike overlap, measured from mw1/results-merged.json against
the derived population: 18 of the 20 spike records are in the
population (12 scored in MW1, 6 not); the brief's "16 spike
records / 14 scored" does not match this derivation — the two
spike records NOT in the remainder are 0x0822ec34 and 0x0827f430
(both resolved by MU's sweep). The measured figures govern.

## Stage tallies

(appended per stage; raw outcomes in decomp/cwork/mu/mu-mw-raw.json)

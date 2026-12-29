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

## Stage 0 — MW spike seed replay (18 records in population)

Daemon: in-worktree v2 build, md5 51ad2e046334ba7131a94dbae42a9a86
(= MU's v2 figure); gv_admit ADMITTED (parity 8/8, fail probe
36/0). LN cross-validation digit-exact on this build:
0x081d1260 coverage-partial 120 comparable 10/25; 0x081e4e34
coverage-partial 113 comparable 4/8; 0x081ea6ec coverage-partial
108 comparable 14/16 (mu/mumw-xval.json).

Replay via mw1_solve (its own SPECS), 0x082eb220 first:
- 0x082eb220: seed sat, replay **fail** ("r0 differs"),
  target_hit=true — FAIL conviction, as expected (RESULTS-MU §4).
- 12 records scored again (all MW1 hits reproduced):
  0x081dea30, 0x081ea4a8, 0x081fce0c, 0x08214604, 0x0821c144,
  0x0821c55c, 0x0827b7fc, 0x08282bac, 0x0829bd40, 0x082fd7cc,
  0x08348960, 0x083531d0 — 20 blocks newly exercised.
- Non-scores (5): 0x08347db0 (table base outside gate segment
  image — named class), 0x081e39c4 (modelled equality, no witness
  in flash tables — named class), 0x082e1c4c (seed pass, no hit —
  incomplete path model, named class), 0x081edfc0 and 0x08229fe0
  (seed pass, no hit — path model incomplete).

Enlarged-corpus re-adjudication of the 12 scored (full formed
gate via gu_run, mu/mumw-s0-gate.json, + seed cases): every gate
run clean (fail_detail null, comparable > 0), gate-uncovered set
exactly the seed-hit set in all 12, so union coverage is FULL in
all 12: **12 promotions to C-semantic** (integration at the end
of the pass). Comparable figures are the gate's own; the added
seed cases are the explained comparable delta if integrated
figures are restated with them.

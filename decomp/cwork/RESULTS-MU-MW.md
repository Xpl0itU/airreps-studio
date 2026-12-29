# RESULTS-MU-MW — Z3 corpus-growth pass over MU's coverage-partial remainder (Task MU-MW, 2026-12-29)

COMPLETE. Worktree: mu-mw-wt, branch mu-mw2, base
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

## Stage 1 — 466 records at 1 uncovered block

Generic form of the mw1 pattern (tools/mumw_solve.py):
automatic path-condition construction — capstone disassembly,
CFG paths entry→target (gen_band), Thumb-subset symbolic
execution, Z3 over the free entry-state channels (RAM/scratch/
stack loads, callee returns, argument registers in mode A).
Seeds replayed through the daemon only (mw1_solve._replay).
Two solver bugs found and fixed by replay evidence during the
smoke batches (branch/cbz constraints are path-direction
sensitive; stack tracking must follow push/sub-sp) — the first
60-record batch was re-run after each fix, raw file holds only
final-model outcomes.

Attempted 466/466. Scored 28 (28 blocks newly exercised).
FAIL conviction 1: 0x081d5fac (seed hits 0x081d6132, replay
fail "r0 differs"). Non-score classes (attempts): symbolic
pointer in the modelled path 231, sat-seed-pass-no-hit 57,
unsat 57, sat-other 26, no CFG path 21, unmodelled instruction
17, minor classes ≤8 each. No cap-hits (worst record < 0.1
wall-min solver-side; cap was 2 CPU-min).

## Stage 2 — 186 records at 2 uncovered blocks

Attempted 186/186 (180 generic + 6 Stage-0 records). Scored 14
records / 17 blocks: 3 records hit both blocks, 11 hit one.
FAIL convictions 4: 0x081d37ec, 0x081d3850, 0x081f1c20,
0x08237d64. Non-score classes (attempts): symbolic pointer
187, unsat 63, sat-seed-pass-no-hit 31, no CFG path 12,
unmodelled instruction 12, sat-other 9, minor ≤8 each.

## Re-adjudication and integration

Every record whose seed cases completed its coverage was
re-adjudicated on the full formed gate with the enlarged
corpus (gu_run; mu/mumw-s0-gate.json, mu/mumw-s12-gate.json,
mu/mumw-s2p-gate.json): in all 43 cases the gate was clean
(fail_detail null, comparable > 0) and the gate-uncovered set
was exactly the seed-hit set, so union coverage is FULL.
The 11 Stage-2 partial scorers were likewise re-run; 10 are
restated "improved" (enlarged coverage +1 block), and
0x081f1c20 is a FAIL conviction (its second seed hits and
diverges), which governs over the improvement.

Payload (decomp/cwork/adjudication-mu-mw.json, built by
tools/mumw_assemble.py): 59 rows — 43 converted (C-semantic),
6 fail, 10 improved. Comparable figures for converted/
improved rows are gate comparable + the added seed cases
(the increase over the standing is exactly those cases).
Staged sources: 43/43 present in decomp/src/app/<band>/,
syntax-checked at staging (arm-none-eabi-gcc -fsyntax-only),
candidate sha256 verified against mu/borrowed-candidates.json
for all 43.

Merge (tools/mumw_merge.py, mu_merge guard discipline):
"headline before: 7398 in C, 3825 asm / headline after:
7441 in C, 3782 asm / rows applied: 59" — payload rows all
form "asm" pre-merge, record-diff exactly the 59 payload
rows, c_conversion only, serialization round-trip passed.

Confinement: build_segment.py --model 865 --baseline custom
→ diff_bytes_inside_change_set 8012, diff_ranges_outside
[], confinement_pass true; built sha256
3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148
— the standing figure, unmoved. Name scrub over payload,
staged sources, mu/ artefacts and this file: 0 hits.

**Headline: 7,398 → 7,441 in C of 11,228.**

FAIL convictions (6, defect looks owed, not promotion
candidates): 0x082eb220 (Stage 0), 0x081d5fac (Stage 1),
0x081d37ec, 0x081d3850, 0x081f1c20, 0x08237d64 (Stage 2).

Resume point: none outstanding for the 1–2 class — all 652
records attempted, outcomes in mu/mu-mw-raw.json. The
dominant non-score class is symbolic-pointer paths (418
attempts across stages): a table/index-aware model
extension is the named follow-on, not attempted here.
The ≥3-uncovered 21 and 0x0833d920 (ERROR-hang singleton)
were out of scope and untouched.

## Landing

origin/main moved during the run (NC3 close, b3e4f0c0b;
headline still 7,398, zero overlap with the 59 payload
rows — checked address-by-address). Rebased onto it;
record-diff re-verified exactly the 59 payload rows and
confinement re-run PASS (8,012 inside / 0 outside, sha
3996c307…) before push. Pushed: b3e4f0c0b..f5f6dcc57.
Landing verified by content: git show
origin/main:decomp/ledger.json recounts 7,441 in C,
3,782 asm, of 11,650 rows.

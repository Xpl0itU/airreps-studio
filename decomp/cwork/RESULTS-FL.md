# RESULTS-FL — S865 tail: the coverage grind over the convicted-and-clean population

Task FL, 2026-12-19. Verdicts: `adjudication-fl.json` (24 records: 5 promotions,
19 stays). Ledgers untouched. All chain figures are fresh Task FL runs of the
full verify_ej chain unless a loss is stated. S865 stands at **844 in C / 155 asm**
once the parent merges the five promotions (839 + 5).

## 1. Promotions (5) — full coverage + zero failures

| record | was | now | how |
|---|---|---|---|
| 0x0829faa4 | 47/55 (FJ) | **55/55** | five hand-formed cases (`verify_ej._cases_0829faa4_fl`): three callee-result arms + the r8 release cluster via the 0x142423d1 flag byte and the 0x0829fc6c gate chain. std PASS 127, gen 147+96 (case 97 under FJ's GEN_DROP), bespoke 5. |
| 0x082dbc14 | 51/77 (FJ) | **77/77** | steering_synth cases (`synth-fl/0x082dbc14.json`) + hand-formed variants: second ext_08309530 return, loop-2 mismatch formation, and the two owner-cell assert arms on the 0x082dbf8c entry branch. std PASS 80 (SAVED_SLOT std), gen 116+57, bespoke 7. One synth case (target 0x082dc1a8) dropped: exit-r0 divergence from an absolute stack-seed poke landing in different logical frame slots in the compiled candidate — frame-layout-sensitive seed class, named ceiling; the block is covered by the walk cases. |
| 0x08213c24 | 38/74 (FJ) | **74/74** | steering_synth (entry region) + 11 hand-formed cases (`_cases_08213c24_fl`) for the 0x08213da2 alternate flow and the type-0x40 tail. std PASS 128, gen 148+96, bespoke 20. |
| 0x0826e178 | 9/12 (FI2, completion class) | **12/12** | ENV_MODEL entry in verify_dz (ext_082757a0 enumeration returns 2 entries; ext_0826dfa0 closing status returns 0) + 3 bespoke cases carrying their own call models (count-0 arm, −0x23 sentinel arm, 0xFF23 overflow arm). std PASS 128 with the model active, gen 111+64, bespoke 3. |
| 0x08300e80 | 20/22 (FI2) | **22/22** | steering_synth cases; the record had no bespoke builder registered, so FL registered one (see §4). std PASS 128, gen 148+96, bespoke 2. |

Staged sources (FG2 layout, FG2-form headers, gcc syntax-checked):
`decomp/src/app/0829/app_fn_0829faa4.c`, `decomp/src/app/082d/app_fn_082dbc14.c`,
`decomp/src/app/0821/app_fn_08213c24.c`, `decomp/src/app/0826/app_fn_0826e178.c`,
`decomp/src/app/0830/app_fn_08300e80.c`.

## 2. Queue 1 remainder (FJ's four)

- **0x082ecf3c — STAY 78/89.** Fresh chain reproduces FJ's figures exactly
  (std PASS 101 at declared STD_CAPS 3,000,000; gen 128+82; zero failures).
  The 11 blocks sit behind the entry stack-argument gate ([sp+0x8c] == 2)
  composed with a byte-table condition, plus the per-element loop cluster
  behind a double dereference — formed entry-stack steering is the ceiling.
  Two earlier FL runs were lost (a `--mine` run killed at ~20 min — mining
  inherits the 6,000,000 directed cap, do not re-run with `--mine`; a plain
  run interrupted by a runtime restart). The completed run took ~64 min.

## 3. Queue 2 remainder (completion class)

- **0x082686a4 — STAY 104/111** (was 103/111). std INCONCLUSIVE: the original
  completes on 0/128 seeded cases (the status-poll loop over the seeded
  global word). The one synth case fails on demand-paged writes
  (pages 0x28332000/0x28333000) — unresolved, not convicted. Completion
  ceiling: a status-cell ENV_MODEL/abs_writes formation for the poll loop.
- **0x082dfdf4 — STAY 53/73.** std INCONCLUSIVE (0 comparable). FL analysis:
  the walk loop's callback arms call through stock table words at
  pool-literal addresses ([r8]/[sb]); the both-null arm 0x082dfe74 and the
  teardown tail (0x082dff74.., behind [r5+0x154] flag bits) need the stock
  callback-table state reproduced — the seeded corpora never supply it.

## 4. The builder-registration gap (FL tooling finding)

The FI2 bulk records had **no bespoke builder registered** in verify_ej, so
their synth corpora (synth-ei/eg/ep) never joined their chains — several
FI2 figures were std+gen only. FL registered plain builders for 19 records
(verify_ej FL section) plus 0x082dbc14, and re-ran them. Effect: coverage
moved on 9 records (notably 0x082e6e60 2/17 → 16/17, 0x082c5dec 24/43 →
34/43, 0x082429cc 7/34 → 14/34, 0x08302c6c 23/38 → 28/38) — and four records
surfaced bespoke divergences that the unregistered state had hidden (§5).

## 5. Unresolved divergences (none convicted; all block their record)

The programme's finding of record stands — no candidate defect is convicted
here either. Four records carry a bespoke failure on a steering_synth case,
each reproduced and none explained yet:

- 0x082ee690 (37/42): all 3 synth cases — candidate does not return where
  the original completes; reproduced at caps 300k / 3M / 20M (not a cap
  artefact). Standing hypothesis class: call-sequence sensitivity of the
  formed cases.
- 0x082e6e60 (16/17): case 3 — memory writes differ (scratch window).
- 0x08302c6c (28/38): case 0 — exit r0 differs (orig 0x14247960 RAM pointer
  vs cand 0x30000104 scratch pointer).
- 0x082429cc (14/34): case 0 — memory writes differ (win_14000000).
- 0x082686a4 (§3): demand-paged write divergence.

Separately, **0x0826e2f8's std corpus went INCONCLUSIVE** (candidate fault
UC_ERR_MAP at std case 9) where FH/FI2 recorded std PASS on the same
corpus; coverage improved 36/41 → 38/41 with bespoke clean. The FL run
executed under heavy parallel load; a solo quiet-box std re-run is owed to
distinguish a render regression (the candidate is regenerated from
gen_band on every run) from an environment artefact. Not convicted either
way. And **0x082f2278** (113/118) keeps FI2's candidate non-return class
(std case 14 + its synth case).

These six records are the natural next tranche's conviction queue: each
needs a solo, traced, single-case diagnosis before any verdict harder than
"unresolved".

## 6. Remaining bulk stays (fresh figures, chains clean unless §5)

0x081ddda8 22/23 (sole block 0x081de018: frame-buffer byte pair computed by
the 0x081dde30 bitstream walk; synth combination search hit its cap) ·
0x081dd0dc 21/26 (synth unsolved ×5: seeded memory at non-constant
addresses) · 0x082e31bc 31/37 · 0x08243740 6/17 (FP formation) · 0x08246a90
20/33 (FP formation) · 0x08350bb4 51/66 (steering_synth SEGFAULTED on this
record — tool crash, no cases; a synth-tool defect, not a record property) ·
0x082c61cc 28/42 · 0x08228fa4 60/80 · 0x082eedec 25/44.

Two entries (0x08246a90, 0x082e6e60) lost their raw chain JSON to a runtime
restart; their payload figures are recovered verbatim from the run log and
say so in their verdicts.

**Not attempted** (queue did not clear): the FH-carryover coverage-partial
set beyond the FI2 17, and the FH frame-relativization partials
(0x0821ac20, 0x082411a4, 0x08266c34, 0x081f1460, 0x083011c0). Their FH
figures stand.

## 7. Queue 4 — 0x082eddb8: execute-the-original self-call model assessed, NOT built

The queue did not clear, so per the brief this is an assessment only; no
model was built and the record was not re-run (FJ's 51/60 stands).

Assessment: the model fails the mechanism-cleanliness test. Every standing
harness model (ENV_MODEL, INDIRECT_CALL, FAULT_EQ, SAVED_SLOT, GEN_DROP)
models the *environment* or the *comparison* — never the unit under test's
own internal call contract. The recursion in 0x082eddb8 carries three
stack-passed arguments; the generated candidate's 4-register signature
cannot produce them. Running the original body for nested frames would
therefore require the harness to *fabricate the nested frame's stack
arguments* — supplying the very values the candidate failed to produce —
and the nested behaviour would be the original's by construction. The gate
would certify the outer frame only, under inputs the candidate never made.
That is not a callee model; it patches the contract being tested.

The honest route stays a generator change: render self-calls through a
stack-argument trampoline matching the original's frame contract (a
gen_band change, beyond steering scope), or a sim-backend recursion
trampoline that executes the *candidate's own* nested frame with its stack
arguments materialised from the candidate's own call site — which the
current render does not emit. Ceiling named; record stays asm at 51/60.

## 8. Tool changes (in place, no new runner)

- verify_ej.py: SYNTH_DIRS += synth-fl; HAND builders
  `_cases_0829faa4_fl`, `_cases_0826e178_fl`, `_cases_08213c24_fl`
  (+ `_builder_fl` chaining helper); builder registrations for
  0x082dbc14 and the 19 bulk records (§4).
- verify_dz.py: ENV_MODEL entry for 0x0826e178 only (per-record declared,
  evidence in the staged header).
- New corpora: `decomp/cwork/synth-fl/*.json` (14 files).
- No ledger writes. No new harness model was needed beyond the one
  ENV_MODEL entry.

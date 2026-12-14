# C-conversion programme — Tranche 3 results (Task CO, 2026-12-14)

The 128–511 byte band of the 999 byte-identical promoted functions:
84 targets (47 at 128–255 B, 37 at 256–511 B), none previously
attempted. Tooling: `cwork/tools/gen_band.py` (generator),
`ae2_probe.py` (ladder), `verify_band.py` (adjudication),
`steer_recovery.py` + `steer_driver.py` (Task CA coverage recovery),
`stage_band.py` (landing, generalised to parameterised bands).
Machine records: `cwork/results-band3.json`,
`cwork/adjudication-band3.json`, `cwork/adjudication-steer-band3.json`,
`cwork/baseline-uncovered-band3.json`, `cwork/dispositions-band3.json`;
staged list `cwork/staged-band3.json`; candidates under
`cwork/band3/`.

## Tranche census and outcome

- Candidates generated: **84 SIM, 0 NAT, 0 skipped** — every target
  generated after the extensions below (initial pass: 61 SIM,
  23 skipped).
- Ladder outcome: **0 C-byte, 77 C-semantic, 7 asm** (4 frame-address
  r0 divergences, 3 differential-INCONCLUSIVE).
- Adjudication (128-case re-run + original basic-block coverage,
  incl. the 4 frame-address rechecks): 5 confirmed C-semantic,
  71 downgraded on coverage, 5 extended-differential FAIL (all five
  the frame-address class; the fifth, 0x0828db40, only diverges past
  the ladder's 32 cases).
- Steer recovery over the 76 downgrades + 3 INCONCLUSIVE:
  **29 recovered C-semantic** (incl. 2 of the 3 INCONCLUSIVE,
  0x08213b1c and 0x08296330, whose loops run over callee-filled
  stack arrays and only complete under steered counts; and 2
  frame-address cases at constant delta 0x420), 49 coverage
  incomplete, 1 steered differential FAIL (0x08296290, below).
- **Final: 34 C-semantic, 0 C-byte, 50 asm** — 84 ledger records
  (`by: "Task CO"`), 34 source files landed in `decomp/src/`
  (all `unassigned/`; spot-compiled clean with GCC 13.2.1 `-Os`).

Asm breakdown (50): 49 coverage-incomplete (semantic PASS on every
compared case, ≥1 basic block unexercised after steering; uncovered
blocks and gating named in each record — median 4 blocks short,
7 functions a single block short, worst 0x082745ac at 40/43), and
1 steered differential FAIL: 0x08296290, where the callee-filled
stack buffer overlaps the saved-register area, so the original
accumulates its own saved registers under the callee abstraction
while the candidate reads its zeroed frame — a model artifact, not
a translation error; the candidate source is faithful and the
function stays asm on proof grounds.

The coverage yield is the story of this band: plain adjudication
confirmed only 5/81 (vs 94/153 in tranche 2), and steering recovered
29/79 (vs 33/45 in Task CA). At 128–511 B the functions carry
11–64 basic blocks gated on combinations of callee returns and
seeded-memory content (gating census over baseline-uncovered
blocks: callee return 867, memory content 747, argument provenance
~720, constant-folded condition 134); the directed-spec machinery
reaches a shrinking fraction. Every asm record here is a proof
shortfall, not a known mistranslation: no genuine differential FAIL
survives diagnosis.

## Programme totals against the 999

| | Tranche 2 + CA close | after Tranche 3 |
|---|---|---|
| C-byte | 150 | 150 |
| C-semantic | 154 | **188** |
| proven asm | 23 | **73** |
| unattempted | 672 | **588** |

Count basis: the 999 are ledger records with tier
`byte-identical-recompiled`; counts above are their `c_conversion`
forms. (The brief's "158 C-semantic / 668 unattempted" counted 4
C-semantic records that sit outside the 999; total C-semantic
records are now 192.) Remaining unattempted: 367 under 32 B,
221 at ≥512 B. The asm population is now 51 in this band (50 new +
1 pre-existing), 20 at 32–127 B, 2 under 32 B — overwhelmingly
coverage-gated semantic PASSes, the natural population for a
valid-object seed family or stronger directed search.

## Per-compiler byte rates

Byte-identical rate: **0/84 for every compiler at every opt level**
(GCC 13.2.1, GCC 15.2.1, system clang, LLVM-ET 19.1.5; `-Os/-O2/
-O1/-O0`, no compile errors) — the same collapse tranche 2 found at
32–127 B (0/160), against 88.2/87.6/83.4/83.4 % in the ≤24 B
tranche. Call-bearing functions do not byte-match free compilers on
this corpus at any size above the leaf band; the semantic tier
carries the programme. Winning semantic build was gcc13@-Os
throughout (ladder order, as before).

## Generator extensions (gen_band.py)

- **Wide branches**: `beq.w` etc. were neither followed by the CFG
  decoder nor rendered as branches (`is_branch` now strips `.w`).
- **Full IT forms**: complete 15-mnemonic set (`itete`, `iteet`,
  `itet`, …) in CFG IT reconstruction and both backends.
- **ALU**: `orn`, `udiv`, `sdiv` (divide-by-zero yields 0;
  `INT_MIN / -1` wraps), `mls`.
- **TBB/TBH jump tables** (11 sites): PC-relative base only; table
  length from the guarding `cmp`/`bhi|bhs` pair; case targets
  validated in-span and outside the table; SIM renders a `switch`
  whose default is unreachable under the guard.
- **VFP save slots**: `vpush`/`vpop` of d-registers and core↔s
  `vmov` modelled on frame + s-register locals (0x08274a30 uses d8
  as a save slot across calls; it stays asm on coverage).
- **Cold-block extent extension**: 7 functions' ledger extents end
  at the main body's `pop pc` while switch-case/conditional cold
  blocks live past the span. The generator retries with CFG closure
  bounded by the next ledger function and records `ledger_size` +
  `extent_extended` (largest: 0x082db0b4, 320 B ledger → 1106 B
  proof span). Converting the truncated span would have abstracted
  the cold paths away on both sides of the differential.
- **Frame zeroing**: the SIM frame array is zero-initialised
  (volatile byte loop; a `{0}` initialiser synthesises an unbindable
  `memset`). Functions reading back callee-filled stack buffers
  otherwise read uninitialised candidate frame bytes where the
  original reads the harness's zero stack (0x08295c10).
- **Volatile memory accesses**: SIM loads/stores render `volatile`.
  The original's different-sized accesses through runtime pointers
  may alias (0x0827a5f0: a `uint32_t` store overwrites a `uint16_t`
  later re-read); strict aliasing let GCC reorder the candidate's
  load ahead of the store. Volatile keeps instruction order and
  models MMIO correctly. Frame-slot accesses stay non-volatile.
- **Tail calls**: a branch out of span to a target the function also
  calls via `bl` renders `return ext_T(r0..r3)`, not plain
  `return r0` (5 sites in 4 functions). The old rendering passed
  identity-stub differentials and was exposed by steering
  (0x0827caa4, 0x0827e8c8 returned 0 where the original returns the
  steered log-call value). Branches to non-callee targets keep the
  shared-continuation abstraction.

## Runner defects fixed

- **Demand-page presence** (`ae2_probe.py`, `steer_recovery.py`): a
  demand-mapped page whose content is still the seeded bytes was
  only read, never written; its presence in the compared memory
  dict is not observable state. GCC legitimately sinks/elides a
  dead load the original performs (0x081ff3cc's count byte), so
  page-presence alone failed the differential. Read-only demand
  pages are now omitted; written pages still compare byte-for-byte.
- Tooling generalisation with tranche-2 defaults preserved:
  `gen_band.py` output root/size band, `merge_band.py` manifest
  paths, `verify_band.py` dispositions path, `steer_recovery.py` /
  `steer_driver.py` merged/baseline paths, `stage_band.py`
  parameterised band landing (steer verdicts, extent notes,
  symbol renaming). Tranche-2 candidates re-rendered byte-identical
  under the pre-CO generator changes; the frame-zeroing, volatile,
  and tail-call changes alter candidate text by design and were
  reprobed across the whole band before adjudication.

## Outlook

588 unattempted remain: the <32 B residue (367, mostly non-leaf
small functions the AE2 leaf tranche skipped) and ≥512 B (221).
Coverage, not translation, is now the binding constraint — the
73-function asm population is almost entirely semantic-PASS
coverage shortfalls. The highest-leverage next machinery is a
valid-object seed family (structured argument/memory seeds) or
combination-aware directed search, either of which also serves the
≥512 B band; running that band with current machinery would
predictably convert a minority and record the rest as coverage asm.

# RESULTS-EZ — S865 coverage-partial hand-steering, queue head (Tasks EZ + EZ2, 2026-12-18)

Scope: the head of RESULTS-EY.md §3's corrected ordering (smallest true
uncovered first). Task EZ (integrated at fork e8b4736d) took the first two
records; Task EZ2 finished the next five. All verdicts are per-record in
`adjudication-ez.json` (EZ) and `adjudication-ez2.json` (EZ2); all steering
lives in `verify_ej.py` in place (HAND registrations), no new runner.
Promotions are staged in `decomp/src/unassigned/` with EJ-style proof
headers. Every figure below is a fresh full-chain run from this task
(std seeded differential + generic corpora + bespoke), zero failures on
every record.

## 1. Promotions (4)

| Record | Before | After | Chain (std / gen / gen2 / bespoke) |
|---|---|---|---|
| 0x08306904 (EZ) | 30/39 | **39/39** | PASS / 148 / 96 / 5 |
| 0x082f59d4 (EZ2) | 60/70 | **70/70** | PASS / 61 / 19 / 5 |
| 0x082c648c (EZ2) | 55/66 | **66/66** | PASS / 148 / 96 / 16 |
| 0x08364ea8 (EZ2) | 18/32 | **32/32** | PASS / 148 / 96 / 3 |

- 0x08306904: residuals sat behind sscanf (ext_08306388) out-parameter
  formation; closed by frame-poke formation of the consumed-length word
  and validation halfwords in the function's own frame slots.
- 0x082f59d4: its CQ base case covers 41/70 alone. Four hand clones of
  that base (EY corpus-clone pattern, base seed kept) steer the field
  count/flag fields of the second object and the field-getter's return
  sequence by occurrence: a short-table variant, a long-entry variant
  with a mid-sequence large return, a reject-exit variant, and a
  Duff-switch exit variant.
- 0x082c648c: the 11 residuals are arms of a TBH opcode dispatcher the
  CQ corpus (opcodes 1/2/3/4) never dispatched. Eight hand clones of CQ
  base case 0 poke only the message opcode byte (5, 18, 7, 13, 13, 13,
  16, 17) plus, where an arm gates on it, one state byte of the r4
  struct; opcode 17 also models ext_082c8fdc to return 0.
- 0x08364ea8: a global-state config builder over the SYSRAM struct base
  0x04025b98 whose gating state the seeded corpora never form. Three
  hand cases (the 0x082d9840 SYSRAM-poke pattern) form the state struct
  and the second struct in scratch: one sets the state byte whose bit 0
  the entry bmi tests (via lsls #0x1f — a first formation using bit 7
  was diverted by a seeded byte and never reached the target arm),
  models ext_0834aa1a to 0, and sets the 0xff/0xaa halfword pair; the
  others zero the [ST+0xe5] byte for the alternate arm and form the
  pointer table at [base+0x230] with flag bit set, then clear.

## 2. Stays with closed or named ceilings (3)

- **0x082b613c (EZ): 81/87, closed.** Up from EY's 78/87 by two hand
  cases. The remaining 6 blocks are proven unreachable by a
  state-transition invariant recorded in `adjudication-ez.json`
  (the phase field is a phase-1 output, not an input). Promotion would
  need them reproduced as unreachable C — a maintainer decision, same
  class as 0x082eea78.
- **0x082f5fc4 (EZ2): 29/31, closed.** Fresh baseline 17/31 reproduced;
  the whole [r1+0x1c] == 2 region was dark because the generic corpora
  never form that entry arm. Two hand cases (count 6 via [r1+0x40] == 0,
  count 3 via [r1+0x40] == 1) cover 12 of the 14 residuals, including
  both loop-exit dispatch chains and the tail. The last 2 blocks are
  unreachable under the function's own entry-state space: the loop
  count is stored only as 3 or 6, so the first-body exit fallthrough
  (needs count 1) and the residue-3 dispatch arm (needs
  (count-1)&3 == 3; the residues are 1 and 2) can never execute. Same
  invariant class and same maintainer decision as 0x082b613c.
- **0x0820a9b4 (EZ2): 51/54, ceiling named.** Fresh baseline 35/54
  reproduced (EX figure). Six hand clones of CQ base case 7 steer the
  table byte and the [r4+1]/[r4+3] fields of the 0x3000c000 object plus
  entry r7, covering the whole 0x0820aaa6 dispatch and the 0x0820ac5c
  arm family (16 blocks). Remaining 3: block 0x0820ac84 is unreachable
  by an entry-state invariant (it needs r7 != 0 at 0x0820ac82, but that
  block requires [r4+3] == 2 while the only r7 != 0 entry requires
  [r4+3] != 2 on the same unmodified byte; the other entry requires
  r7 == 0 and takes the sibling arm). Blocks 0x0820ab48/0x0820ab96 sit
  behind the indirect blx r7 callback at 0x0820ab32: the runner stubs
  direct calls only, so a formed callback cannot be modelled on the
  candidate side — two EZ2 cases forming the entry pointer as a
  stub-intercepted callee address never compared (candidate-side
  fault). Closing them needs an indirect-call model in the runner (a
  harness-class decision) or the callback's real target converted
  first.

## 3. Run notes

- Box contention: a sibling tranche was gating S605 candidates on the
  same box throughout EZ2. 0x082f59d4 produced two std-phase
  INCONCLUSIVE outcomes (candidate-fault UC_ERR_MAP, case 39) and one
  Unicorn segfault under that memory pressure, then a clean full-chain
  PASS on re-run. No verdict rests on a flaked run; this is recorded in
  the record's payload entry.
- No candidate defect was found anywhere in this task: every chased
  divergence resolved into a steering gap, a formation error of ours
  (the 0x08364ea8 bit-0/bit-7 misread), or the documented harness
  ceilings. The programme pattern holds.

## 4. Port-closing statement (updated from RESULTS-EY §4)

After EZ + EZ2: **S865 stands at 770 in C / 229 asm of 999** (EY closed
at 766/233; EZ +1, EZ2 +3). The coverage-partial class's best-known
uncovered sum moves **3,550 → 3,475** (−75 over the seven records:
−9 and −3 by EZ; −10, −11, −12, −14, −16 by EZ2).

Of the class remainder, the proven-dead population is now 13 blocks
across 4 records (0x082eea78: 4; 0x082b613c: 6; 0x082f5fc4: 2;
0x0820a9b4: 1), each closed by an entry-state invariant of the same
form: the gating value is not an input but an immediate or an
unmodifiable byte, so the arm cannot execute on any input the function
can actually receive. Two further blocks (0x0820ab48/0x0820ab96) wait
on an indirect-call harness model. These records promote only if the
maintainer accepts reproducing proven-unreachable arms as unreachable
C; otherwise they are closed stays and the effective conversion
ceiling is 999 minus the justified stays below.

What remains of the S865 asm population:
1. The coverage-partial hand-steering grind, continuing down the EY §3
   ordering: next are 0x082f1c7c (19), 0x082f6574 (19), 0x0827b32c
   (22), 0x0826d180 (24), 0x0829034c (25), 0x0829109c (27),
   0x0825d5ec (29), 0x08200390 (33 best-known), then the 41–60 band,
   the 72–95 band, and the three large remainders 0x08272e54 (132),
   0x08276204 (153), 0x082fdc7c (350, span corrected to 6320 by ES).
   0x08248a44 (35) is not steering work — it is the case-39 ceiling.
   The techniques that closed this task's records (CQ corpus clones,
   SYSRAM/global-state formation, dispatcher-arm pokes) are the
   expected shape; the per-record cost is the gate analysis, not the
   runs.
2. EW's justified stays, unchanged: caller-frame fragments ×10, three
   non-returning fatal paths, the FP-protocol signature 0x08305330,
   one async poll loop, the throughput stay 0x0827a380, and the 38
   closed data-table fragment rows.
3. The four dead-arm records above, pending the maintainer decision.

Per the per-model phase gate, S865 cleanup/readability starts when
this tail closes per record; S705/S605 conversion continues in
parallel tranches.

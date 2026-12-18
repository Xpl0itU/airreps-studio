# RESULTS-EY — S865 coverage-partial continuation (Task EY, 2026-12-18)

Headline: **4 promotions** — 0x082ec3b8 (19/19), 0x08230d84
(81/81), 0x082327bc (145/145), 0x081ffbf0 (63/63), all
C-semantic on the full `verify_ej` chain, zero failures.
S865 in-C: **762 → 766 of 999** (286 C-byte + 480
C-semantic; asm 237 → 233; unattempted 0). Class
best-known uncovered sum **3,576 → 3,550** (−26 itemised
in §3, including the −1 arithmetic correction EX flagged
for 0x082ec3b8). No candidate defect convicted; every
closure this tranche is case formation (hand cases and
corpus clones in `verify_ej.py`), no new runner, no
harness change.

## 1. Queue targets

### 0x082ec3b8 — PROMOTED (15/19 → 19/19); true uncovered settled at 4

EX flagged an arithmetic inconsistency: the EV/EW
ordering carried this record at uncovered 5 against its
own 15/19 figure. Fresh EY run before any steering:
**15/19, uncovered exactly 4** (0x082ec550, 0x082ec5fe,
0x082ec682, 0x082ec724), zero failures — the figure was
always 4; the ordering's 5 was the error.

The four blocks are the bodies of the four late loops,
gated on counts formed from the caller-frame stack
arguments and the entry struct's first word (gates read
off the listing): N2 = [r0]>>2 and B = (arg5+3)>>2, arg5
the [SP0] stack argument. Loop B's body needs B ≥ 1;
loop C's body needs 1 ≤ B < N2 (its head compares N2
against max(N2−B, B)); loops D/E need N2 ≥ 1. The seeded
corpora never form the combination (the stack arguments
are seeded independently of [r0]). Two HAND cases form
it directly ([OBJ] = 16/32, arg5 = 5/9, arg6 = 0,
arg7 = 1; stack-argument pokes split into frame pokes,
the record being FP-declared). Bespoke 2 compared, zero
failures.

### 0x08230d84 — PROMOTED (75/81 → 81/81)

The six residual blocks are the oversize-buffer tail.
steering_synth solved none (the size gate's byte at
[sp+0x20] is a callee out-parameter — provenance unk to
ObjAI). The tail path, read off the listing: a five-deep
ext_083064a6 getter chain whose first four returns must
be 0 — the fourth (site 0x08230eec) branches to the tail
when zero; a nonzero return there takes the 0x08230ef4
exit pair instead — then the fifth (site 0x08230f36)
nonzero, ext_08230c5e nonzero at 0x08230f46,
ext_081e7c14 and ext_081e7b60 both 0. The size gate at
0x08230f82 ([sp+0x40] × (byte [sp+0x20] == 1 ? 2 : 1) +
0x14 > 0x400) reads two callee out-parameters the stub
model never writes; they are formed as frame pokes
(offsets 712/744; the record is FP-declared). Two HAND
cases (ext_081e6a38 modelled 1 and 0) cover all six
blocks. Process note: the first HAND attempt modelled
the getter chain [0,0,0,1] on an inverted reading of the
fourth branch and compared clean while reaching none of
the six; an original-only probe trace convicted the
inversion before the corrected cases landed. Bespoke 30
compared, zero failures.

### 0x082327bc — PROMOTED (138/145 → 145/145)

EX's named ceiling for this record was the
callee-treatment shortfall class; with the CQ
translation fixed, what remained was two global-state
gates, closed by four HAND clones (builder fetched
under a reentrancy guard, the 0x082016fc clone
precedent):

- 0x08232ccc: block 0x08232cba branches to it when the
  state word [0x0425b380+0x21c] == 1. The only corpus
  case reaching cba (a prev-chain case, identified by
  its ext_081cb170 model) overwrites that word with a
  callee return on its path; a clone with the word
  poked to 1 reaches ccc (probe-verified).
- The tail switch at 0x08232f16 on the state word
  [0x14235518] (1 → 0x08232f30, 2 → 0x08232f4c, 0 →
  0x08232f28 through the f1e/f22 compares): reached
  from 0x08232e44 when its ext_081cb170 call returns
  nonzero, then the 0x08232f0e call must return 0. In
  the reaching CQ cases' model that is occurrence 9 →
  1 and occurrence 10 → 0; three clones poke the
  switch word to 0, 1 and 2.

Bespoke 42 compared, zero failures.

### 0x081ffbf0 — PROMOTED (55/63 → 63/63)

Two gate clusters, closed by three clones of bespoke
case 91081:

- Node-walk cluster (0x081ffe8c, 0x081ffe98,
  0x081ffe9c, loop-back 0x081ffeae): the walk compare
  at 0x081ffe88 falls to 0x081ffea4, whose
  ext_081fecdc call is unmodelled in the base case —
  the stub return took the 0x081ffe36 exit. Modelling
  it 0 loops back through eae into the byte-compare
  arms. steering_synth could not channel the walk
  edges (provenance unk at 0x081ffe76).
- State cluster (0x081ffda0, 0x081ffda6, 0x081ffdb6,
  0x081ffdb8): sb = entry r3, r5 = entry r0, r7 =
  entry r2, each written exactly once. da0/da6 need
  r0 == 0x13 and r3 == 0x03fffff1 (the literal at
  0x081ffefc, compared at 0x081ffd96), arriving via
  the 0x081ffd64 field compare. db6/db8 sit behind
  the *other* branch into the shared tail block
  0x081ffdaa — the 0x081ffed4 exit joins it directly —
  where the gate is r3 == 0x44 with r2 == 0. The two
  r3 values are mutually exclusive, hence separate
  clones.

Seed-fidelity note: the walk clone must keep the base
case number 91081. The case number is the runner's
seed, and the walk reads its list head from seeded
RAM; the first EY attempt renumbered the clone
(88401), changing the seeded environment — the clone
compared clean and reached none of the four blocks.
This is the EX seed-fidelity class on the case-number
axis: **clones of seed-dependent cases keep the base
seed**.

## 2. Stays (fresh figures, zero failures everywhere)

- **0x08306904 — 30/39.** A datetime parser
  (ext_08306388 sscanf-class calls; 0xe10/0x3c
  hour/minute arithmetic at 0x083069c2). The 9 residual
  blocks sit behind string-content + sscanf
  out-parameter formation: the 0x08306984 '-' check
  and the 0x08306a22 region gate every path (synth:
  provenance unk at both), and the
  0x08306ab0/abc/ac8 cascade validates halfword
  out-parameters ([sp+0x22] ∈ 1..12, [sp+0x24] ∈ 1..5,
  [sp+0x26] ≤ 6) the stub model never writes.
  steering_synth solved 1 of 9 (0x08306bae), but its
  case **faults the candidate** (UC_ERR_MAP where the
  original completed) and, bespoke being fail-fast,
  blocked the record's two other bespoke cases; the
  case was removed and the record re-verified clean
  at 30/39. An original-only confirming run is not
  ladder evidence — recorded here so the next tranche
  does not re-add it. Ceiling: the 0x08230d84 recipe
  (formed string + frame-poke out-parameters) once a
  base case reaching the cascade exists.
- **0x082b613c — 78/87.** Figure identical to EV.
  steering_synth solved 0 of 9: every target is gated
  by edge 0x082b6160, whose flags derive through the
  clz/lsrs chains over [r0], [r0+0x48], [r0+0x4c] at
  the entry (synth: flags set outside analysed span);
  0x082b6428 has no CFG path in the synth model. Most
  seeded inputs fault on this record (std 49 skipped;
  generic corpora 116+49 compared). Ceiling: hand
  formation of the three entry-object fields driving
  the 0x082b6160 OR-reduction to each arm (the
  0x082ec3b8 recipe).
- **0x082f59d4 — 60/70.** Figure and uncovered set
  identical to EX. The record faults on most seeded
  inputs (std 41 completed of 128; generic 61+19;
  bespoke 1). Ceiling: identify the faulting entry
  dereference and form the entry object, then
  re-baseline; no new steering attempted this tranche
  beyond the fresh verification.
- **0x082c648c — 55/66.** Figure and uncovered set
  identical to EX (bespoke 8, its CQ corpus). Ceiling:
  per-block hand steering on the CQ base cases (the
  0x082327bc clone recipe) for its 11 residual blocks;
  not attempted this tranche beyond the fresh
  verification.

## 3. Class accounting and updated remainder ordering

Class best-known uncovered sum: **3,576 → 3,550**
(0x082ec3b8 −5 as carried, of which −1 is the
arithmetic correction EX flagged and −4 the promotion;
0x08230d84 −6; 0x082327bc −7; 0x081ffbf0 −8).

Remainder by best-known uncovered, ascending (promoted
records removed; 0x082eea78's 4 are proven dead and
closed, per EX): 0x082eea78 4 (DEAD — closed),
0x08306904 9, 0x082b613c 9, 0x082f59d4 10,
0x082c648c 11, 0x082f5fc4 14, 0x08364ea8 14,
0x0820a9b4 19, 0x082f1c7c 19, 0x082f6574 19,
0x0827b32c 22, 0x0826d180 24, 0x0829034c 25,
0x0829109c 27, 0x0825d5ec 29, 0x08200390 33
(best-known; fresh 35), 0x08248a44 35 (case-39
ceiling, not steering), 0x082aaf50 41, 0x08249fe4 41,
0x0823f31c 42, 0x082341a4 43, 0x0824e6bc 43,
0x081dffe0 43, 0x08231a50 44, 0x081dfb1c 45,
0x082e0348 47, 0x0829f684 48, 0x08263ec4 49,
0x08215a38 49, 0x08270ac8 55, 0x082065c0 56,
0x0826c95c 59, 0x0826d85c 60, 0x08289610 72,
0x0823e4c0 77, 0x08273e94 80, 0x081e8c34 85,
0x082446ee 95, 0x0824ff04 95, 0x08272e54 132,
0x08276204 153, 0x082fdc7c 350 — plus the tail
records the EV/EW ordering carries beyond this list,
unchanged. Outside the 999: 0x0820cdbc at 123/232
remains the largest out-of-census unit.

Reusable machinery from this tranche: the
reentrancy-guarded corpus-clone pattern (fetch a
reaching base case through the registered builder,
modify one modelled element, keep everything else —
including, per §1, the base case's seed number when
the case's environment is seed-dependent).

## 4. What still stands between here and the S865 port closing

- 233 asm records of the 999 remain (from 237). Of
  their best-known uncovered sum (3,550), 4 blocks
  (0x082eea78) are proven dead code — the port's
  effective conversion ceiling is 995/999
  records'-worth of blocks unless the dead arms are
  reproduced as unreachable C, which is a maintainer
  decision, not a steering problem (unchanged from
  EX §5).
- The rest of the tail is the coverage-partial
  hand-steering grind (next: 0x08306904 9,
  0x082b613c 9, 0x082f59d4 10, 0x082c648c 11, …) plus
  the justified stays EW catalogued (caller-frame
  fragments ×10, 3 non-returning fatal paths, the
  FP-protocol signature 0x08305330, 1 async poll
  loop, the throughput stay 0x0827a380, and the 38
  data-table fragment rows whose population EW
  closed). Each remaining record needs its own
  formed corpus or its own dead/stay proof; EY's
  additions to the reusable machinery are the
  corpus-clone pattern and the clone-seed rule.
- When the tail closes per record, the per-model
  cleanup phase for S865 starts (fn_XXXX renaming,
  real Makefile and project structure, the (S)
  stem-swipe field-label rename), per the 2026-12-16
  per-model gate.

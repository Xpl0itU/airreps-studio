# RESULTS — Task ES (S865: convict the two open generic-corpus FAILs, then EP's 25 un-adjudicated steering records)

Verdicts: `decomp/cwork/adjudication-es.json` (27 records).
Chain: `verify_ej.py` in place (no new runner); the two
harness fixes live in the ES sections of `verify_ej.py` /
`verify_dz.py` / `verify_dp.py` and the FP declarations in
`verify_ej.py`. The ledger was not touched. No record
reached full coverage, so **no promotions** and no staged
sources. **No candidate defect was convicted anywhere in
this task: both Part 1 FAILs are harness artefacts, and
the one Part 2 replay FAIL is the Task EI frame-poke
class. Nothing already promoted is affected** (sweep
notes in §1).

## 1. The two open FAILs — both convicted as harness artefacts

### 1.1 0x082fdc7c — census-extent truncation (ledger/harness layer)

Reproduction was exact (std PASS; generic case 3: r6 orig
0x30000800 vs cand 0x30000118, r1/r2/exit-SP differ).
Frame relativization was already known not to cure it;
the trace shows why nothing at the compare layer could.

- Generic case 3 (no callee model, a0=3): the original
  completes in 25 instructions with SP unrestored
  (entry −0xD8) and r6 = the entry r2 value. It never
  returns through an epilogue: it tail-branches out of
  the adjudicated span mid-frame. Its compare chain runs
  to 0x082fe9f8 `cmp.w r1, #0x200; bne.w #0x82ff500` —
  and 0x82ff500 lies **outside** the census span
  (6268 B ends at 0x082ff4f8; a second branch targets
  0x82ff4f8 itself, the first byte past the span). The
  harness stub terminated the run at the span edge; the
  compiled candidate, whose body is the whole rendered
  function, took the in-model transfer and returned
  through its epilogue.
- The true extent was already on record: the ledger's
  own detail for this record reads "byte-identical over
  span 6320 B (census extent 6268 B)", and
  0x082fdc7c + 6320 = 0x082ff52c is exactly the next
  census record's start. The truncated 52 bytes hold the
  function's own continuation blocks. This is EQ's
  0x0824ff04 class (span truncated at a TBH dispatch),
  one size class up.
- Fix: adjudication span corrected in place —
  `vdz.SPAN["0x082fdc7c"] = 6320` (verify_ej ES section).
  **Size correction 6268 → 6320 is declared in the
  payload for the parent's ledger merge.**
- Full chain re-run at 6320, fresh: std PASS 128/128,
  generic 148 compared and generic-2 96 compared, zero
  failures. Coverage 24/374 (the block total grew
  370 → 374 with the recovered continuation; EQ's 21/370
  was a stub-termination lower bound, as flagged).
  Stays asm (coverage-partial): the remaining 350 blocks
  are the dispatcher's deep compare-chain bodies.

### 1.2 0x08248a44 — saved-register slot clobber (render/harness frame-geometry class)

Reproduction was exact (std PASS; generic case 37: r5
orig 0x82020100, a flash address, vs cand 0x30000114).

- The case: generic corpus, all-zero callee model,
  a0=0. The callee at 0x08221600 (a 4-byte thunk record)
  returns 0; the function dereferences the NULL return
  and reads a count byte from the demand-seeded page —
  36. Its record walk then writes 36 records × 11 bytes
  from a stack buffer at sp+0x54. The saved-register
  area starts at sp+0x84: 0x30 bytes of runway, four
  records' worth.
- Probe-verified byte-exact: the original's exit r5 is
  the word in its saved r5 slot (0x82020100), and the
  r6/r7/r8/fp slots hold their exit values the same
  way; the r4/sb/sl slots are pristine. The walk's
  per-record write offsets {0x54, 0x55, 0x5C, 0x5E}
  mod 11 = {7, 8, 4, 6} predict exactly which slot bytes
  are hit — and the saved LR slot (frame offset 0xA4,
  residue 10 mod 11) is unreachable by any write in the
  function, so the original always returns, with
  clobbered pops. The "flash pointer" is walk payload
  data (a record field), not a computed address.
- The compiled candidate structurally cannot reproduce
  this: its exit registers are its ABI prologue/epilogue
  values and its walk writes land in its private
  `_frame` array. The sim-backend std runner, which
  models the stack faithfully, passes 127/127 cases
  with registers identical — the C candidate is right;
  the compiled-blob directed comparison is the layer
  that cannot express a function overwriting its own
  saved registers.
- Fix at the convicted layer: a mechanism-checked
  saved-slot model, default-off and per-record declared
  (the RELATIVIZE / SP_SHIFT pattern). `verify_dz`
  gains the `SAVED_SLOT` registry and derives the
  record's entry push list in `run_unit`;
  `verify_dp._slot_explains` is consulted by
  `directed_run_cap`: a register diff is explained only
  when SP and non-stack memory agree, every differing
  compared register is in the push list, the candidate's
  exit value equals the entry value, and the original's
  exit value equals the word at that register's saved
  slot in the original's final stack image. Explained
  case indices are reported per corpus
  (`saved_slot_cases`).
- Re-run under the model: std PASS; generic cases 37
  **and 38** are both explained (38 was hidden behind
  37's abort). Case 39 (a0=2) then fails as "candidate
  fault: invalid instruction where original completed"
  — and the write-log probe convicts it as the same
  class one level deeper: in the candidate's different
  frame geometry the walk writes land at SP0−51…SP0−3,
  including its saved-LR slot (SP0−4 ← 0xc9, SP0−3 ←
  0x34; saved LR 0x70000001 becomes 0x700034c9, popped
  as PC 0x700034c8). The candidate never returns, so no
  exit state exists and no compare-layer model can
  legitimately cover it; reshaping the compiled frame
  per record is out of scope for a record that is
  coverage-partial regardless. **Case 39 is the
  record's named ceiling.** Coverage stands at 34/69;
  generic-2 and bespoke were not reached. The record's
  four callers (0x08248e0c, 0x08248e14, 0x08248e78,
  0x08248ec0) are sibling thunks in its own cluster;
  the conviction rests on the frame arithmetic, not on
  the input's realism — and the input is doubly
  synthetic (a count read through a NULL dereference
  under the all-zero callee model).
- Sweep: the model did not exist when any promoted
  record was adjudicated, is default-off, and is
  declared for exactly this record — the affected
  population is empty by construction. As a
  behaviour-neutrality check, 0x0821cd68 (EP's
  promotion) was re-run fresh under the modified chain
  and reproduces its verdict exactly (std PASS 128/128,
  generic 148, generic-2 96, bespoke 2, 38/38 blocks).

### 1.3 0x0820a9b4 (Part 2) — the EI frame-poke class, in the recovered CQ corpus

The first CQ replay case failed identically in the
current chain and in the band-era runner's own recorded
diff (r0 orig 1 vs cand 5) — two runners agreeing meant
the case, not a runner, was the layer to inspect. The
spec's 'stk' poke at SP0−0x70 forms the word at SP0,
which the original reads via `[sp, #0x70]` at
0x0820a9e0; the compiled candidate read its unformed
`_frame` slot instead and took the r6=5 early-return
arm. This is Task EI's frame-poke class verbatim. Fix:
the record joins `FP_RECORDS`, so its builder output
(including the CQ cases) gets the frame-poke
conversion. Re-run: bespoke 8/8, zero failures, coverage
7/54 → **35/54** — above the band-era CQ figure (33/54).
The other five CQ records' dumped specs all carry
stack-window pokes and received the same declaration
(§2); all replayed with zero failures. Sweep note: the
conversion is per-record declared and changes nothing
for records not in `FP_RECORDS`; the two pre-existing
members are untouched.

## 2. Part 2 — EP's 25 records, adjudicated on the full current chain

Every record: fresh baseline first (verify_ej
`--no-bespoke`; all 25 std PASS, zero failures — and
every figure reproduced EQ's sweep exactly where they
overlap), then, in true-uncovered order, steering
synthesis + mining + the recovered CQ corpus where
band-era data exists. All 25 stay asm (coverage-partial);
zero failures anywhere in the final runs. Gains came
from exactly two levers: the CQ replays (+80 blocks over
six records) and one record's never-run bespoke chain
(+24). Synthesis is confirmed exhausted on this class:
across 19 records it produced one replayable case
(0x08306904, +1 block); the residual gates are the
unknown-provenance class (deep callee-return chains and
state the synthesiser cannot model).

| record | baseline | final | lever |
|---|---|---|---|
| 0x082e10a4 | 12/15 | 12/15 | none — ceiling named in payload |
| 0x08306904 | 29/39 | 30/39 | synth 1 case |
| 0x081ffbf0 | 31/63 | **55/63** | pre-existing bespoke chain, 18 cases |
| 0x0829034c | 10/45 | **20/45** | CQ replay (3 cases, FP) |
| 0x0825d5ec | 6/46 | **17/46** | CQ replay (3 cases, FP) |
| 0x08249fe4 | 11/52 | 11/52 | none |
| 0x0823f31c | 12/54 | 12/54 | none |
| 0x082aaf50 | 11/53 | 11/53 | none |
| 0x082341a4 | 21/64 | 21/64 | none |
| 0x0824e6bc | 14/58 | 14/58 | none |
| 0x0820a9b4 | 7/54 | **35/54** | CQ replay (8 cases, FP) — §1.3 |
| 0x082e0348 | 9/56 | 9/56 | none |
| 0x08215a38 | 14/64 | 14/64 | none |
| 0x0829f684 | 11/61 | 11/61 | none |
| 0x08263ec4 | 12/64 | 12/64 | none |
| 0x082cd9a0 | 9/62 | 9/62 | none |
| 0x0826d85c | 16/76 | 16/76 | none |
| 0x082065c0 | 6/69 | **13/69** | CQ replay (3 cases, FP) |
| 0x08289610 | 18/90 | 18/90 | none (first run died with the since-vanished baseline file; re-run fresh, zero failures) |
| 0x0823e4c0 | 7/84 | 7/84 | none |
| 0x08273e94 | 11/93 | 11/93 | none |
| 0x081e8c34 | 14/99 | 14/99 | none |
| 0x082446ee | 10/107 | 10/107 | none |
| 0x08272e54 | 14/159 | **27/159** | CQ replay (4 cases, FP) |
| 0x08276204 | 11/175 | **22/175** | CQ replay (3 cases, FP) |

All six CQ replays land exactly on their band-era CQ
figures (20/45, 17/46, 13/69, 27/159, 22/175) except
0x0820a9b4, which beats its figure by 2 blocks (35 vs
33) because the current generic corpora cover two blocks
the band-era baseline did not. The cp_recovery re-runs
reproduced the stored CQ statistics exactly (e.g.
0x0820a9b4: pruned 149, conflicts 276, backjumps 276) —
the miner is deterministic on this corpus, so the
marginal band-era gains not replayed this tranche
(0x082446ee +2, 0x08263ec4 +3, 0x0829f684 +2,
0x08273e94 +2, 0x082aaf50 +1, 0x08215a38 +1,
0x0824e6bc +1 blocks) remain available via the same
dump route whenever a future tranche wants them.

## 3. Updated true-uncovered ordering for the remaining coverage-partial class

The 27 ES records, by final uncovered count (smallest
first) — the head of the remaining class:

0x082e10a4 (3), 0x081ffbf0 (8), 0x08306904 (9),
0x0820a9b4 (19), 0x0829034c (25), 0x0825d5ec (29),
0x08248a44 (35 — its ceiling is the convicted case-39
artefact, not steering), 0x08249fe4 (41), 0x0823f31c
(42), 0x082aaf50 (42), 0x082341a4 (43), 0x0824e6bc
(44), 0x082e0348 (47), 0x08215a38 (50), 0x0829f684
(50), 0x08263ec4 (52), 0x082cd9a0 (53), 0x082065c0
(56), 0x0826d85c (60), 0x08289610 (72), 0x0823e4c0
(77), 0x08273e94 (82), 0x081e8c34 (85), 0x082446ee
(97), 0x08272e54 (132), 0x08276204 (153), 0x082fdc7c
(350 of 374, at the corrected span).

Class arithmetic (EQ's 69-record downgraded class):
best-known uncovered sum moves 3,624 → **3,622**
(0x0820a9b4's +2 over its CQ figure is the only change;
the five other CQ replays confirm their figures under
the current chain, and no other ES record in the class
moved). The fresh-baseline uncovered sum (4,205) is
unchanged — ES's gains are all in the best-known
column, which is now current-chain-verified for all six
CQ records instead of band-era-only.

Remaining levers for the class, in expected-value
order: (a) the seven marginal CQ dumps listed in §2
(~12 blocks, mechanical); (b) hand-built mixed-model
cases for the named single-record ceilings
(0x082e10a4's three blocks are the cheapest closure in
the class); (c) the deep-state bodies of the big
dispatchers (0x082fdc7c, 0x08276204, 0x08272e54) need
either caller-realistic state corpora or acceptance as
justified stays.

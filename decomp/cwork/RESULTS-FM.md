# RESULTS-FM — S865: the FL conviction queue, then the coverage grind

Task FM, 2026-12-19. Solo runs throughout (several questions
are load-sensitive). Verdicts in `adjudication-fm.json`
(12 records: 1 promotion, 11 stays). Tool edits in place:
`gen_band.py`, `verify_ej.py`, `verify_dz.py`, `ae2_probe.py`.
One staged source. S865 after the parent merges this payload:
**845 in C / 154 asm** of the 999 programme subset.

Headline: FL's six open items produced the programme's first
two candidate-side convictions since FI's pair — one generator
defect (qdadd/qdsub) and one harness case-formation defect
(unconverted stack pokes in synth corpora) — plus one Unicorn
backend artefact (item 1), one SP_SHIFT case, and one designed
trap mistaken for a poll loop. No candidate defect was found
anywhere: every divergence convicted to generator, harness, or
environment layers.

## 1. Item 1 — 0x0826e2f8's owed solo re-run: BACKEND ARTEFACT

Verdict: **Unicorn backend environment artefact. Not a render
regression; not FL's parallel load either.** The record stays
asm on coverage (38/41), not on std.

- The solo quiet-box full-chain re-run reproduced FL's
  INCONCLUSIVE bit-for-bit: candidate UC_ERR_MAP at std case 9,
  std_completed 31, gen 4 / gen2 6 / bespoke 2 clean, 38/41.
- Isolated case-9 runs with md5-identical inputs (regs
  1d01ddda9b, scratch fa1835ccd1, cand 1a12404fbb, orig
  a755fbd208) fault the **original stock bytes** exactly as
  readily as the candidate: 8/8 pairs in one host-process shape,
  3/4 originals in another; single-run processes complete both
  sides 17/17. The outcome varies by host process, not by which
  side runs. `emu_start` raises UC_ERR_MAP at abstraction-return
  PCs with no failing `mem_map` in the log.
- Neither named suspect can be the cause: the record has **no
  self-call** (FJ's render change is inert for it by
  construction) and the ldm/stm snapshot predates FI2's PASS.
- Consequence for the programme: a UC_ERR_MAP INCONCLUSIVE on a
  single std case, with identical inputs, is not evidence about
  the candidate. Re-running in a fresh process is the correct
  response; bisecting the generator is not.

## 2. Item 2 — the five bespoke divergences

### 2a. 0x082ee690, 0x08302c6c, 0x082429cc — harness case-formation (ONE conviction)

All three divergences are the same defect. Minimised on
0x082ee690 case 0: write streams agree for 22 writes, then the
candidate reads formed entry-stack state from its `_frame`
defaults instead of the case's formed values (first divergent
write: 0x7a55300c orig vs 0x7a552718 cand — an address formed
from the unconverted stack poke at 0x20007f50). The synth
cases carry **absolute** stack pokes; FJ's "twins were the only
unconverted cases" sweep audited HAND builders only —
steering_synth corpora carry the same pokes and were never
converted outside FP_RECORDS.

Fix (`verify_ej._builder`): `_convert` now applies to **all**
builder cases unconditionally. The conversion is
original-invariant (directed_run_cap merges frame pokes back to
identical absolute pokes for the original) and split_pokes only
converts pokes fully inside the modelled frame.

Affected population, enumerated by running every registered
builder: 20 builders carry convertible stack pokes; 9 belong to
**promoted** records. Sweep (§6): all 9 re-ran their full
chains under the fixed builder and reproduced their standing
PASS at full coverage — no promoted proof fell.

Post-fix chains: 0x082ee690 all corpora clean (std PASS 32,
gen 132, gen2 45, bespoke 3) at 37/42; 0x08302c6c all clean
(std PASS 128, gen 148, gen2 96, bespoke 5) at 28/38;
0x082429cc all clean (std PASS 128, gen 148, gen2 96,
bespoke 2) at 14/34. All three stay asm on coverage; ceilings
in their payload verdicts.

### 2b. 0x082e6e60 — generator defect (qdadd/qdsub) → PROMOTED

FL's case-3 scratch divergence traced to one instruction:
`qdadd sl, r6, sl` at 0x082e72da (r6 = 0x8000, sl = 0) — the
original's post-asr halfword is 0, the candidate's was 1.
gen_band's Task FH render doubled the **first** source operand
(Rm); the architecture doubles the **second** (Rn):
QDADD Rd,Rm,Rn = sat(Rm + sat(2·Rn)), QDSUB = sat(Rm −
sat(2·Rn)). Proven on Unicorn with hand-assembled probes
(Rm=0x8000, Rn=0x10000 → qdadd 0x28000, qdsub 0xfffe8000;
second probe 0x20000000/0x30000000 → 0x7fffffff / 0xc0000000 —
consistent only with doubling Rn).

Fixed in `gen_band.py`. Census: **0x082e6e60 is the only S865
ledger record whose span contains qdadd/qdsub** (2× qdadd,
0× qdsub) — no promoted proof was ever exposed to the defect.
(No equivalent census was run over the S705/S605 spans; flagged
for those tranches.)

Post-fix full chain: std PASS 128, gen 148, gen2 96, bespoke
14, zero failures, **17/17 → PROMOTED** (C-semantic). Staged:
`decomp/src/app/082e/app_fn_082e6e60.c`. S865: 845 in C /
154 asm once merged.

### 2c. 0x082686a4 — SP_SHIFT class + a designed trap; STD_POKES built

Bespoke divergence convicted as the Task EG frame-displacement
class: the function forms store addresses from the absolute SP
(`add r3, sp, #0xc8` at 0x08268af6 through a pool base), so
every demand-page write landed translated by a constant
−0x428. `SP_SHIFT +0x428` declared in verify_ej; the bespoke
case compares clean.

FL's "status-poll loop over the seeded global word" is wrong.
The exit gate at 0x08269250–0x08269258 is
`ldr r2, [0x142412c0]; cmp r2, 0xDEADAAAA; bne trap` — an
initialisation-magic check; the trap block calls two callees
then spins at 0x0826934c (`b .`, the span's last halfword).
The bespoke case completes precisely because it pokes the
magic; the std corpus never does, so the original completed
0/128 and std was vacuous.

Mechanism built (established discipline: per-record,
default-off, declared): **STD_POKES** — `verify_dz.STD_POKES`
registry; `ae2_probe._run_vma` gained a `pokes` parameter
(absolute writes applied after seeding, demand-mapping on
fault, identical for both sides); declared for this record as
`{0x142412C0: 0xDEADAAAA}`. SP_SHIFT was also extended to the
std corpus (`semantic_check_vma` `cand_sp_shift`: candidate
runs with its stack base shifted, final SP normalised before
compare — the EG model, second corpus). Fresh chain: **std
PASS 128/128** with both models noted in the PASS detail,
bespoke 1 clean, gen/gen2 0 compared (their originals still
trap; directed cases carry no precondition poke). Coverage
holds 104/111: steering_synth cannot form the 7 remaining
main-loop blocks (fixed-address provenance 0xe000ed00 /
0x4024404 not steerable; 4 blocks have no CFG path from entry
in its path model). Stays asm.

## 3. Item 3 — the coverage grind

Every record below re-ran its full chain under the fixed
builder; **every corpus of every record compares clean** —
the grind's remaining problem is purely reachability.
steering_synth was run on every uncovered set (outputs in
`cwork/synth-fm/`); it solved new cases only for 0x08350bb4
(§5). Per-record ceilings (full text in the payload):

| record | blocks | ceiling (named) |
|---|---|---|
| 0x082686a4 | 104/111 | synth: fixed-address provenance + path-model gaps |
| 0x082f2278 | 114/118 | synth: guard provenance 'unk not steerable' (loop accumulators) |
| 0x082e6e60 | **17/17 PROMOTED** | — |
| 0x082c5dec | 34/43 | synth combination space exhausted |
| 0x082eedec | 25/44 | synth: entry edge itself unsteerable |
| 0x082c61cc | 28/42 | synth combination space exhausted |
| 0x08302c6c | 28/38 | synth: entry guard cluster unsatisfiable/unsteerable |
| 0x082429cc | 14/34 | callee-written out-struct field gates all 20 (below) |
| 0x082ecf3c | 78/89 | FL figures carried (below) |

0x082f2278 notes: FL's std case-14 'candidate non-return' is a
cap artefact (orig completes at 40k, cand at 300k, PASS) —
STD_CAPS 300000 declared; fresh std PASS. FL's 'synth case
non-return' does **not** reproduce in the real chain (bespoke
2/2 clean); it is an artefact of hand-rolled probe runners
whose frame-poke application differs from
verify_dp.directed_run_cap. An FM probe re-implementation
reproduced the loop; the chain runner does not.

0x082429cc notes: all 20 uncovered blocks sit behind one gate
at 0x08242a18 testing a 9-bit field of the halfword at [sp+4]
— a struct the entry callee 0x08243544 wrote through its r1
out-pointer. Callee-written memory is outside the harness
callee model (return-value only) and outside ObjAI's
provenance channels.

0x082ecf3c: FM's re-run was started and stood down after
29 minutes still inside the std corpus (3M cap × ~1.7×-slower
candidate; the same time sink FL hit). No FM tool change
touches its chain inputs (no bespoke builder; no qdadd/qdsub
in span; no FM declaration names it), so FL's complete clean
chain stands: 78/89, ceiling = formed entry-stack steering
behind the [sp+0x8c]==2 gate + byte-table condition +
double-deref loop cluster.

FH-carryover partials FL never reached (0x081ddda8,
0x081dd0dc, 0x082e31bc, 0x08243740, 0x08246a90, 0x08228fa4,
0x0820cdbc, 0x08245c34, 0x082dfdf4 and FH's
frame-relativization partials) were **not** reached in this
tranche — the conviction queue plus the listed grind consumed
the run. They carry no FM verdict; FL/FH figures stand.

## 4. Tool changes (all in place, established discipline)

- `gen_band.py` — qdadd/qdsub render: double Rn, not Rm (§2b).
- `verify_ej.py` — `_builder` converts all builder cases (§2a);
  `STD_POKES` declaration for 0x082686a4; `SP_SHIFT` declaration
  for 0x082686a4; `STD_CAPS` 300000 for 0x082f2278; `_fm_chain`
  chaining cwork/synth-fm cases for 0x08350bb4.
- `verify_dz.py` — `STD_POKES` registry; run_unit passes
  `std_pokes` and `cand_sp_shift` into the std check.
- `ae2_probe.py` — `_run_vma(pokes=…, sp_shift=…)`;
  `semantic_check_vma(std_pokes=…, cand_sp_shift=…)` with both
  models noted in the PASS detail when active. Defaults are
  inert for every undeclared record.

## 5. Item 4 — steering_synth segfault on 0x08350bb4: NOT REPRODUCED

Solo run over FL's 15-block uncovered list completed cleanly
(exit 0) and solved 2 targets (0x08350d62, 0x08350d88),
emitting 2 cases (`cwork/synth-fm/0x08350bb4.json`). No tool
defect convicted; FL's crash is consistent with its heavy
parallel load (native crash under memory pressure), not with
the record's shape or the tool's logic on these inputs. The 2
cases were chained into the bespoke corpus (`_fm_chain`) and
compare clean; the record stays 51/66 (the solved targets were
already covered by the standard corpora in the fresh run; the
fresh uncovered set sits in regions the synth's path model
cannot reach from the entry).

## 6. Sweeps

- **qdadd/qdsub census** (obligation from §2b): exactly one
  exposed record in the S865 ledger — the promoted one itself.
  No promoted proof was exposed. S705/S605 spans not censused
  (flagged for those tranches).
- **_builder conversion sweep** (obligation from §2a): the 9
  promoted records carrying converted bespoke cases —
  0x081f0f90 (74/74), 0x081ffbf0 (63/63), 0x0820087c (81/81),
  0x08213c24 (74/74), 0x0826d85c (76/76), 0x082b3600 (49/49),
  0x082cd9a0 (62/62), 0x08300e80 (22/22), 0x08306904 (39/39) —
  all re-ran full chains under the fixed builder: std PASS,
  gen/gen2/bespoke zero failures, coverage intact. **No
  promoted proof fell.**
- **SP_SHIFT std extension**: 0x082eca14 (the only other
  SP_SHIFT record) re-ran: std PASS under the extended model,
  gen/gen2 clean.

## 7. Remainder

154 asm of 999 after merge. Composition unchanged in kind:
2 justified design stays, 52 no-extent fragments, and ~100
coverage-partials whose ceilings are now dominated by three
named classes — steering combination-space exhaustion,
unsteerable provenance (loop accumulators, fixed addresses,
callee-written memory), and synth path-model reachability.
The FH-carryover partials listed in §3 remain the next grind
queue.

## 8. Operational notes

- FM's first chain runs set `DZ_OUT` where verify_ej reads
  `EJ_OUT`; their entries landed in `adjudication-ej.json`.
  The five entries were copied into `adjudication-fm.json`
  (they are the runs' real chain JSON) and
  `adjudication-ej.json` was restored from git — no EJ data
  lost, no EJ entry altered in the final tree.
- Background exec sessions on this box sync only the repo
  tree; scratch written elsewhere (home, /tmp) is lost when a
  session ends. FM scratch lives under the workspace for that
  reason; two payload entries (0x082686a4, 0x082f2278) were
  initially reconstructed from the runs' printed output and
  later replaced by the real chain JSON recovered per the
  first note.

# RESULTS-DZ — C-conversion tranche 9 (Task DZ, 2026-12-15)

Scope, in brief order: (1) root-cause the one real FAIL in the
programme (0x082b506c, Task DY's open item); (2) the
harness-completion class — originals that cannot complete under
pure callee abstraction (0x081d9428 the named member); (3) the
gen_asm_vma.py ledger-shape fix (Task DV class); (4) 40 more
coverage-partial records, smallest first, individually
re-adjudicated with seed mining. Every promotion is verified on
a fresh run; every stay carries a mechanism or a named unblock.

Yield: **2 promotions** (both from item 2's class), **2 FAILs
root-caused** (one candidate-build defect, fixed; one emulator
artefact, candidate exonerated), **1 tool fix**, **41 stay
reasons refreshed** with fresh evidence.

Totals (999-function census population): **286 C-byte + 440
C-semantic + 216 asm + 57 unattempted = 999**. Raw ledger
counting: 286 C-byte + 470 C-semantic + 4 labelled
out-of-census C-semantic + 216 asm (the ledger carries 11,650
address rows in total; the census population is the
programme's tier filter over them). Baseline at DY integration
was 286 + 438 + 218 + 57; DZ moves exactly two records.

---

## 1. Item 1 — 0x082b506c: the FAIL root-caused and fixed

**Verdict: candidate-build / harness defect. Not a generator
render bug, not a candidate-source bug, not demand-page
modelling.** The demand page faithfully reported a real
executed divergence.

Reproduction (fresh, standard case 104, span 646): both sides
write 4 bytes to demand page 0x946AF000 at the same addresses;
the original stores 0x00 at offsets 0x3D6 and 0x3D5, the
candidate stores 0x99 and 0x09; all compared registers agree
(r0 = 0x2). The original code (block at 0x082B5284) computes,
for a seeded byte b at [r4+5] = 0x9A, the value
(1 << (b−1)) & 0xFF = 0, and likewise (1 << 9) & 0xFF = 0 for
b = 0x0A at [r4+4]. The candidate stored exactly (b−1) in both
cases — i.e. **the shift was never executed; the shifted
operand passed through unchanged**.

Mechanism (trace + ELF evidence): the generated C is correct
(`r2 = sh_lsl(r2, r3)`), and the `sh_lsl` helper source is
correct — but GCC 13 at −Os emitted `sh_lsl` as a separate
section, `.text.sh_lsl.constprop.0` (ELF: `.text.func_082b506c`
at 0x082B506C, size 0x3FC = 1020 bytes; `.text.sh_lsl.constprop.0`
at **0x082B5468**, size 0x18). The harness's byte extraction
(`cprobe.vma_bytes`) extracts only `.text.<symbol>`, so the
candidate blob (1020 bytes) ends exactly where `sh_lsl`
begins; every `bl sh_lsl` targets the first byte past the
blob, and the harness's callee-abstraction hook (PC := LR,
registers unchanged) silently no-ops the shift, leaving
(byte−1) in the result register. Because `-ffunction-sections`
is global in the build flags, the same hazard applies to the
leaf extraction path (`section_bytes`).

Fix, at the level the evidence indicts (both parts landed in
`decomp/cwork/tools/`):

1. `gen_band.py` HELPERS: all five shift helpers (`sh_lsl`,
   `sh_lsr`, `sh_asr`, `sh_rrx`, `sh_ror`) are now
   `static inline __attribute__((always_inline))`, with a
   comment recording this mechanism. One definition site,
   used by gen_band.py and gen_dp.py.
2. `cprobe.py` tripwires, so the class can never again pass
   silently: `_check_vma_orphans` (readelf section scan for
   orphan PROGBITS `.text.*` sections plus a capstone
   branch-target scan of the extracted bytes) on the
   `vma_bytes` path, and `_check_obj_orphans` (nm defined
   text symbols plus a readelf relocation scan of
   `.rel.text.<symbol>`) on the `section_bytes` path. Both
   tripwires were verified firing pre-fix with exact
   messages naming the orphan section and target.

Post-fix verification (fresh): case 104 rerun — the candidate
stores 0x00/0x00, page diff empty, registers identical.

Regression sweep (DY-style, over all 754 exact-form promoted
records; candidate bytes captured pre-fix and post-fix):
**749 byte-identical** (verdicts cannot change); **3 differ**
— 0x081CA1AC, 0x081CA468, 0x0822B20C (divider-cluster /
shift-heavy, as expected) — each re-verified on a fresh full
ladder: all PASS at coverage identical to their DY figures
(40/41, 10/15, 59/59); **2 build errors in both runs,
identical** — 0x082779E0 and 0x083046E8, generator-unsupported
records whose promotions rest on hand sources containing zero
`sh_*` references, untouched by construction. Sweep clean: no
promoted record changed verdict.

The record itself, re-adjudicated fresh: standard seeded
differential **PASS** (128 cases; gen 148, gen2 96, zero
failures; seed-mined +1), block coverage 24/42 — it stays asm
as coverage-partial, its ledger reason now recording the root
cause and fix above.

## 2. Item 2 — the harness-completion class

**Class definition.** Originals that wait on memory only the
environment changes, so under callee abstraction (callees
return with registers/memory unchanged) they can never
complete, at any instruction cap. Two shapes:

- **(a) Change delivered at a callee boundary** — the
  function polls a flag that a peer clears while a
  wait/yield callee runs. Model: `call_model` side effects
  (`abs_writes`) applied at the modelled call.
- **(b) Continuous environment mutation, no callee in the
  loop** — the function spins on a free-running counter
  word. Model: `env_advance`, the watched word advances by
  a fixed step on every read.

Both models are implemented in the runners (`ae2_probe`
`_run_vma`/`semantic_check_vma`, `verify_dn.dn_run`,
`verify_dp.dn_run_cap`), are **default-off and per-record**,
are applied **identically to original and candidate**, and
are **declared in the PASS text** of every corpus that uses
them. Trust level is the programme's existing one for
declared compare rules (same standing as frame-pointer
relativization and bespoke call_models).

**0x081D9428 (span 614) — PROMOTED.** A command-code
dispatcher: each dispatch arm arms one of eight flag bytes
in the struct at 0x1420A264 (+0x108..+0x10F) and enters a
poll loop that reads its own flag and calls the wait/yield
callee 0x081D9250 every iteration; in the firmware the peer
task clears the flag while it waits. All set/poll offset
pairs are matched in the disassembly (default +0x108,
0x27 → +0x10D, 0x28 → +0x10F, 0x200/0x201 → +0x10B,
0x300-family → +0x10C, 0x600-family → +0x10A,
0x700-family → +0x109, 0xD05 → +0x10E). First gate: callee
0x081D6C00's return against K = 0x2615F selects the r6 = 1
arm set (codes 0x2202/0x2402/0x2702). The only
standard-corpus cases that completed pre-DZ were a3 == 0
early exits (1/128 — DY's figure). Model: every 0x081D9250
call clears all eight flag bytes. Adjudication (fresh):
standard PASS 128/128 with the model declared; generic
37+32 compared, zero failures (generic register patterns
mostly do not form valid dispatch states); bespoke corpus
of 40 hand-built cases (35 dispatch arms, the r6 = 0 gate
arm, the a3 == 0 exit, and a delayed-clear case — 1,000
yields before the clear — covering the poll loop's
iteration-count reporting path at sl == 1000), zero
failures; **block coverage 75/75**. Promoted to C-semantic;
the proof text in the source header declares the model.

**0x0834328E (span 16) — PROMOTED** (shape (b); this was a
justified stay since Task DM, "memory-poll loop"). A delay
loop: snapshot [r0+0x18], spin until the word has advanced
past r1. With static memory the elapsed count is
identically zero, so it never returns for any r1. Model:
the word advances by 1<<22 per read. Adjudication (fresh):
standard PASS 128/128 with the model declared; generic
148+96, zero failures; bespoke 5 cases zero failures —
including step-1 cases (advance exactly 1 per read, r1 in
{0, 1, 5, 1000}) that pin the final counter value as an
exact read-count check on the trip count; **block coverage
4/4**. Promoted to C-semantic.

**Class member named, not adjudicated: 0x08297810** (item-4
batch). The original completes **zero** cases in every
corpus (standard 0/128, generic 0+0). Mechanism: it calls a
RAM-resident function pointer (`blx`, argument 0x800) whose
return value becomes the trip count of a loop over two
further callees; under abstraction the return is unmodelled
garbage and the count is effectively unbounded. Coverage
4/49 is a consequence, not the blocker. Named unblock:
environment-model the indirect callee's return (the runners
support an `indirect` call_model key) plus a bespoke
dispatch corpus — the treatment that promoted 0x081D9428.

## 3. Item 3 — gen_asm_vma.py ledger shape

`decomp/tools/gen_asm_vma.py:540` still subscripted the
ledger with `["functions"]` (the Task DV class: the ledger
went address-keyed in Task DP). Fixed minimally: the
top-level mapping is iterated directly; rows still carry
`"tier"` (999 rows = "byte-identical-recompiled"), and a
comment cites the fix class. Smoke-verified fresh:
`priority_order()` runs and returns the 7 todo addresses
(first 0x0830E876). The census file keeps its own
`"functions"` wrapper — a different file, correctly
untouched.

## 4. Second FAIL root-caused — 0x082F50A0 (item-4 batch)

Standard corpus FAIL case 0: one written byte differs
(window 0, offset 0x9D: original 0x4B, candidate 0x00; r0
agrees, 0x135). Root cause: **a harness emulator (Unicorn)
ITSTATE artefact; the candidate and the generator are
exonerated.**

Evidence chain: (i) both sides execute the same window-0
access sequence except that byte; (ii) the candidate never
reads the source byte's address (0xCB1E1670) — its read
sequence goes 0xCB1E166F (odd byte), then 0xCB1E1671,
0xCB1E1672, …, i.e. every byte after the first is correct
and the pair-head byte is simply never loaded; (iii) a PC
hit-count over the candidate shows the pair-head load
instruction (candidate+0x9E) recording **zero executions**
while its immediate neighbours record one each; (iv) the
run's CPSR ITSTATE reads a stale 0x12 across the whole loop
head — the compiled candidate's dense IT-block sequence
(the predicated odd-byte head: `it mi` / `itt mi` around a
32-bit predicated store) leaves Unicorn's ITSTATE tracking
wrong, and the pair-head load is predicated off; (v) the
candidate's own bytes executed in isolation (fresh
emulator, clean ITSTATE, same inputs) execute the load and
copy byte-exact. Same family as Task DY's IT live-flag
finding, but located in Unicorn itself rather than in
gen_band's simulator. The record stays asm (45/47 coverage
in any case); its ledger reason names the artefact and the
unblock (a Unicorn ITSTATE fix or an emulator swap — do not
tweak the candidate).

Two batch records show the suspected same artefact on the
candidate side and are stayed with that suspicion stated,
not proven: **0x082204F0** (INCONCLUSIVE — candidate did
not return where the original completed, case 6; generic
146+56 zero failures; 33/42) and **0x0830603E**
(INCONCLUSIVE — same shape, case 30; generic 36+42 zero
failures; 53/69). Named next step for both: the PC
hit-count trace of §4's method.

The batch's other pre-DZ FAIL-class record, **0x081FFBF0**
("extended differential FAIL" in its old ledger reason),
passes fresh on every corpus (standard PASS, generic
148+96, 31/63) — the old FAIL does not reproduce; it stays
coverage-partial on fresh figures.

## 5. Item 4 — the 40-record batch

All 40 re-adjudicated individually with seed mining
(`verify_dz.py run <addr> --mine`; mining was barren on
every batch record — the gated arms need structured state,
not random walks). 37 produced full adjudications; all
corpora zero failures except as noted in §4. Every record
stays asm (coverage-partial) with its stay reason refreshed
from the recorded run; the table is generated from
`adjudication-dz.json`.

| address | span | std | gen+gen2 compared | blocks |
|---|---|---|---|---|
| 0x0824c12c | — | — | — | no adjudication entry (see below) |
| 0x08289b0c | — | — | — | no adjudication entry (see below) |
| 0x0828fb28 | — | — | — | no adjudication entry (see below) |
| 0x08210bcc | 658 | PASS | 148+96 | 33/54 |
| 0x0826bfb0 | 660 | PASS | 148+96 | 34/58 |
| 0x082df6c8 | 664 | PASS | 148+96 | 35/44 |
| 0x081ec670 | 666 | PASS | 97+56 | 12/61 |
| 0x08202988 | 666 | PASS | 148+96 | 31/44 |
| 0x082c1650 | 666 | PASS | 148+96 | 21/39 |
| 0x083540dc | 666 | PASS | 148+96 | 25/64 |
| 0x082204f0 | 668 | INCONCLUSIVE | 146+56 | 33/42 |
| 0x082eca14 | 670 | PASS | 136+84 | 16/23 |
| 0x081fab14 | 672 | PASS | 148+96 | 4/69 |
| 0x0830603e | 674 | INCONCLUSIVE | 36+42 | 53/69 |
| 0x08297810 | 678 | INCONCLUSIVE | 0+0 | 4/49 |
| 0x0823e0a8 | 680 | PASS | 148+96 | 11/45 |
| 0x082aa388 | 684 | PASS | 148+96 | 9/45 |
| 0x081e80fc | 686 | PASS | 148+96 | 9/24 |
| 0x082c61cc | 686 | PASS | 148+96 | 25/42 |
| 0x0824e3c8 | 692 | PASS | 148+96 | 14/38 |
| 0x082b7028 | 692 | PASS | 148+96 | 40/54 |
| 0x0835c668 | 692 | PASS | 148+96 | 21/52 |
| 0x082824b0 | 696 | PASS | 148+96 | 34/41 |
| 0x08290670 | 696 | PASS | 148+96 | 18/41 |
| 0x082f4b30 | 696 | PASS | 56+71 | 30/88 |
| 0x082ca640 | 698 | PASS | 148+96 | 36/55 |
| 0x08278ce0 | 712 | PASS | 77+34 | 30/40 |
| 0x083453c0 | 716 | PASS | 148+96 | 3/61 |
| 0x08306904 | 724 | PASS | 148+96 | 29/39 |
| 0x0829efb8 | 726 | PASS | 148+96 | 14/35 |
| 0x0827590c | 728 | PASS | 148+96 | 10/55 |
| 0x081f1460 | 732 | PASS | 1+few | 7/61 |
| 0x0827ad60 | 732 | PASS | 148+96 | 19/56 |
| 0x082d3ab0 | 736 | PASS | 148+96 | 28/56 |
| 0x082208f4 | 738 | PASS | 148+96 | 6/42 |
| 0x081ffbf0 | 744 | PASS | 148+96 | 31/63 |
| 0x08350bb4 | 746 | PASS | 148+96 | 51/66 |
| 0x082cfd14 | 750 | PASS | 148+96 | 24/56 |
| 0x0821cd68 | 758 | PASS | 148+96 | 36/38 |
| 0x082f50a0 | 762 | FAIL | 8+5 | 45/47 |

(Reduced generic counts — e.g. 0x081F1460, 0x082F4B30,
0x08278CE0 — are records whose originals complete few
generic register patterns; the standard corpus is the
discriminating one there. 0x082824B0's stay carries a full
gate analysis: six of its seven uncovered blocks need the
level byte at 0x142416F8 == 4 plus a coherent fake heap;
the seventh, 0x08282624, sits between complementary
bhs/blo branches on one compare and reads as a
compiler-dead assert remnant — a proven-unreachable
candidate, not formally proven this tranche.)

The three records without adjudication entries:

- **0x0824C12C and 0x0828FB28 — TBH extent class** (Task
  DN's programme finding). Candidate generation at the
  ledger span raises `gen_band.Unsupported`: a TBH case
  target lies outside the span (0x0824C12C: target
  0x0824C394 vs ledger end 0x0824C386, next record 1,326
  bytes later; 0x0828FB28: target 0x0828FDA4 equals the
  ledger end exactly, next record 148 bytes later). No
  candidate can be built at the ledger span, so no corpora
  exist; 0x0824C12C's old "extended differential FAIL"
  reason came from an older extended-span attempt and is
  not reproducible at the ledger span. Named unblock for
  both: an extent-correction adjudication (extend to the
  true function end, prove at that span, correct the
  ledger extent with the proof).
- **0x08289B0C — slow-emulation class.** Fresh standard
  seeded differential **PASS** (128 cases, run this
  tranche), superseding its pre-DZ "extended differential
  FAIL" reason, which does not reproduce at standard caps.
  The full adjudication did not complete inside the
  tranche: the standard corpus alone takes ~48 s, and two
  full runs were cut off by session time limits during
  the generic/mining phases (a third, in the parallel
  batch chain, died with the harness under load). Its
  coverage figure is therefore not asserted rather than
  guessed. Named next step: one uninterrupted solo run
  (~25 min budget).

## 6. Remainder, scoped by class

Asm population after DZ: **216** (999-population). Of
these, DZ leaves the classes:

- **Coverage-partial, corpora-clean** (the bulk; DY's 156
  minus this tranche's 40, plus refreshed figures):
  per-record bespoke steering at greater depth is the
  named step for each; several are one legible gate
  family away (0x082824B0 the analysed example).
- **Harness-completion class**: 0x08297810 named with its
  unblock (§2); the class definition now exists, so
  further members can be recognised on sight (original
  completes ~0 cases in every corpus).
- **Unicorn ITSTATE class**: 0x082F50A0 proven (§4);
  0x082204F0 and 0x0830603E suspected with a named
  confirmation method.
- **TBH extent class**: 0x0824C12C, 0x0828FB28 (§5);
  unblock is an extent-correction adjudication.
- **Slow-emulation class**: 0x08289B0C (§5).
- **Mechanism stays carried from DY**: 0x082B506C is
  resolved (§1) and now sits in the coverage-partial
  class; 0x081D9428 is promoted (§2). DY's justified
  stays (caller-frame fragments, non-returning fatal
  paths, the FP-protocol signature, the throughput stay
  0x0827A380) were not retried, per their records.
- Untouched populations (unchanged from DY): S705/S605
  tranches, the boot-region remainder, the 7 hook
  functions, the 9 Task U holds, the 3 Xtensa MagicPairing
  modules, and the out-of-census deep case 0x08252600.

Tooling landed this tranche (all in `decomp/cwork/tools/`
unless noted): the `gen_band.py` always-inline helpers and
the `cprobe.py` orphan-section tripwires (§1); the
environment models — `ae2_probe` call_model/env_advance
threading, `verify_dn`/`verify_dp` `abs_writes` support
(§2); `verify_dz.py` (the tranche runner, with the
0x081D9428 and 0x0834328E bespoke builders and the env
model registries); `stage_dz.py`; and
`decomp/tools/gen_asm_vma.py` (§3).

Staging: ledger changes are confined to `c_conversion`
(verified by record-diff against the pre-DZ ledger: 43
rows changed — 2 promotions, 41 stay reasons — and no
other field differs). New sources:
`src/unassigned/func_081d9428__081d9428.c`,
`src/unassigned/func_0834328e__0834328e.c`.

# RESULTS-FI — Tasks FI + FI2 (S865 conversion tail)

Date: 2026-12-19. Tree: fork main at f9446d10 (FI) plus FI2's
uncommitted tool edits and staged sources (integration is the
parent's record-diff merge of `adjudication-fi2.json`).

Totals: FI promoted 3 (S865 825 → 828 in C / 171 asm). FI2
promoted 6 more (→ **834 in C / 165 asm** on merge). FI2 payload:
`adjudication-fi2.json`, 35 entries — 6 promotions, 29 stays with
fresh figures. Of the 115 convertible records standing at FI2
start: 6 promoted, 29 re-adjudicated with fresh FI2 figures, 2
hangs re-tested (§6), 14 not re-run by design (§6), 64 not
reached — their RESULTS-FH verdicts stand. Convertible remainder
after FI2: **109 records**.

No candidate defect was convicted in either task. Every chased
divergence resolved into a generator defect (FI §1), a harness
model gap (FI §1, FI2 §3/§5), a cap artefact (FI2 §5), or a
frame-model class (FI2 §2/§5).

## 1. Task FI — landed work (from the promoted sources' headers)

FI's agent ended early; its landed work is in f9446d10 and its
proofs are the three staged sources' headers
(`decomp/src/app/0823/app_fn_0823be6c.c`,
`0829/app_fn_0829aa14.c`, `0826/app_fn_08260fd8.c`).

### 1.1 win_00000000 convicted — two generator defects + one harness model

The win_00000000 signature (RESULTS-FH §6: registers and SP
agree, low-RAM-window writes differ) had three different causes
on its three records:

- **0x0823be6c (PROMOTED, 20/20; std PASS, generic 148+96, zero
  failures)** — two `gen_band.py` defects, both fixed in tree:
  (1) `render_ldm_stm` addressed every element of an
  ldm/ldmdb whose base register is in the load list from the
  already-overwritten base local; the base is now snapshotted
  before the loads. (2) The standalone ror amount form
  (`ror.w rd, rm, #imm`, decoded by capstone as three operands
  with no folded shift) rendered as a plain copy, silently
  dropping the rotate; it now emits `sh_ror`. The record is a
  SHA-256 core; the dropped rotates poisoned every round.
- **0x0829aa14 (PROMOTED, 34/34; std PASS, generic 148+96, zero
  failures)** — harness entry model, not the generator. The
  entry push stores the incoming r6 at [sp−0x1c] and a frame
  table walk at 0x0829abfc reads the pushed slot's high half
  back as data, storing it to the low RAM window; the
  candidate's zero-initialised callee-saved locals read back
  0. FI built the entry-register model (`gen_band.ENTRY_REGS`,
  `ENTRY_REGS_ADDR` 0x50000000; verify_dn/verify_dp seed the
  entry-register page from regs_in[4:13] + sentinel|1,
  identically for both sides, outside every compared window)
  and declared the record for it.
- **0x082e2d50** — neither defect; FI diagnosed it as the Task
  DY frame-relativization class and declared
  `vdz.RELATIVIZE`. FI2 confirmed and promoted it (§2).

### 1.2 The FP-arithmetic tier (built by FI, completed by FI2 §3)

- `gen_band.FP_HARD` + `render_fp_arith`: FP arithmetic
  instructions (vfma/vmul/vadd/vcvt/vnmul …) render instead of
  stopping generation. `verify_dn.build_cand` gained the
  hard-float branch with `_check_fp_hard`: the option is void
  and the build raises unless the candidate contains NO
  `__aeabi_*` FP libcalls AND its disassembly contains VFP
  arithmetic instructions — the declaration is
  mechanism-checked per record, not trusted. Declared in
  verify_ej.py for all six FH iv-a records.
- Delayed-vmrs FPSCR image: FH's model made vmrs a no-op with
  vcmp writing the APSR image directly. 0x08260fd8's
  abs-normalisation loop reads every vcmp's flags one compare
  late through a delayed vmrs, so the candidate negated on the
  wrong operand's sign. The generator now keeps a separate
  FPSCR image (fpN/fpZ/fpC/fpV) written by vcmp/vcmpe and
  copied to the APSR image by vmrs at its own position.
  Census sweep (FI): the delayed-vmrs pattern occurs in
  0x08260fd8 only; no promoted record contains a vcmp.
- **0x08260fd8 (PROMOTED by FI, 54/54; std PASS, generic
  148+96, zero failures)** — the record where both items meet.

### 1.3 FI diagnoses FI2 confirmed

- 0x082e2d50 = DY relativization class → §2.
- 0x0827cd28's std INCONCLUSIVE = cap artefact (full std
  corpus passes at cap 300000; `vdz.STD_CAPS` declared) →
  FI2 §5, promoted.
- FI declared `vdz.MINE` for {0x082e2d50, 0x082e6b84,
  0x08243740, 0x08344e98} and modified ae2_probe.py, cprobe.py,
  verify_dn.py, verify_dp.py, verify_ej.py (all in f9446d10).

## 2. FI2 queue 1 — 0x082e2d50 PROMOTED (18/18)

Re-run under the fixed generator: std FAIL → PASS under the
relativization declaration. The only gated difference was one
word at [r5+4] — an sp-derived pointer stored through an
abstracted callee (orig 0x20007fb0 vs cand 0x20007b88,
constant frame delta 0x428, SP identical). Generic 148+96
zero failures. The last 3 blocks (0x082e2eca, 0x082e2ef8,
0x082e2f00) sit in the second loop behind two callee-shaped
gates: [sp+0x40] is written only by ext_0830a240 through its
r2 out-pointer (stays 0 under plain abstraction, so the bls
at 0x082e2ec0 never lands), and the 0x082e2ef8 gate compares
ext_0830a310's return against a residue bound. One formed
bespoke case (HAND, seed 75001) models both callees — a
0x1000 store through r2, and return 247, the value a trace
probe of the original under the formed case shows satisfying
the gate — over a formed entry struct (r5 = r0 + ldrh[r0],
halfword[B+0x14] = 1, byte[B−2] = 5 pinning table index 0).
Full chain: std PASS, generic 148+96, bespoke 1, zero
failures, **18/18**. Staged
`decomp/src/app/082e/app_fn_082e2d50.c`.

## 3. FI2 queue 2 — FP-arithmetic tier completed

FI's tier (§1.2) was complete as built; FI2 adjudicated the
five remaining records. All five now generate and run
end-to-end — the generation ceiling is lifted. Inertness for
non-declaring records: FP_HARD is keyed by address; neither
the render branch nor the build flag changes unless the
address is a member, and `render_fp_arith` raises for a
non-member hitting an FP arithmetic instruction; the build's
mechanism check voids the option per record if the candidate
pulls an __aeabi FP libcall or contains no VFP arithmetic.

- **0x082e6b84 (vnmul) PROMOTED, 17/17.** std PASS (56 cases),
  generic 100+42, bespoke 2, zero failures. Last block
  0x082e6c56 is the |s17| ≥ 0.5 arm of a correlation tail
  (s17 = ratio formed at 0x082e6bfe from sums over the two
  entry arrays); the bespoke cases form perfectly correlated
  pairs (ratios exactly 1 and 2). Staged
  `decomp/src/app/082e/app_fn_082e6b84.c`.
- **0x08344e98 (vcvt) PROMOTED, 22/22** — via the completion
  diagnosis in §5.2. Staged
  `decomp/src/app/0834/app_fn_08344e98.c`.
- **0x082429cc (vfma) stays, 7/34.** std PASS (128), generic
  148+96, zero failures. Ceiling: per-record steering (seed
  mining, formed FP bespoke cases) for the 27 blocks behind
  formed FP accumulation state.
- **0x08243740 (vmul) stays, 6/17.** std PASS, generic 73+62,
  zero failures; seed mining (FI-declared MINE) kept 0.
  Ceiling: formed FP steering, as above.
- **0x08246a90 (vcvt) stays, 20/33.** std PASS (128), generic
  148+96, zero failures. Ceiling: as above.

## 4. FI2 queue 3 — 0x08248a44 PROMOTED under the dead-arm gate (67/69 + 2 proven dead)

FH stood at 51/69. FI2's second campaign wave is in
verify_ej.py (`_cases_08248a44_fi2`, appended to FH's
builder): FH's formed records carried flag byte 0x77 at
record byte 7 (read at [r5+8]), starving every r7 arm. The
new cases form flag-1 records, a second getter table
(T2 = 0x14234900; getter occurrence model [T, T2]) for the
rebuild arm, and a controllable indirect-callback return.
Result: std PASS (127 completed cases, frame relativized),
generic 52+76 (45+18 cases dropped under the Task FE
GEN_DROP caller evidence), bespoke 13, zero failures,
**67/69**. One expected-dead block (0x08248d92) was in fact
covered by the new cases. The 2 remaining blocks are proven
unreachable; the gate is stated verbatim in the staged
header with UNREACHABLE ARM annotations at both labels:

- **0x08248bde** (count == 2 store): needs r4 == 2 at
  0x08248bda, but the entry sequence routes every count ≤ 2
  to the 0x08248b52 log exit (cmp r4, #2 / bls at
  0x08248a7e) whenever the getter's return is nonzero — and
  the getter returns the constant table address 0x142347f1
  (RESULTS-FE §1 caller evidence). On every formed path
  r4 ∈ {3, 4} at 0x08248bda.
- **0x08248d0c** (log exit): needs r3 == −1 at 0x08248d08,
  but r3's only writers on every path there are 0x08248d02
  (0) and 0x08248d9e/0x08248d96 (r2, the tail-scan index in
  [1, count), count a byte) — never −1.

Staged `decomp/src/app/0824/app_fn_08248a44.c`.

## 5. FI2 queue 4 — the rest of the 118

29 records re-adjudicated with fresh figures (payload);
highlights:

### 5.1 0x0827cd28 PROMOTED (14/14)
FI's cap-artefact diagnosis confirmed fresh: at the declared
cap 300000 the full std corpus passes (128 cases, 739 s
run); generic 146+71 zero failures; full coverage. Staged
`decomp/src/app/0827/app_fn_0827cd28.c`.

### 5.2 0x08344e98 — the wfi completion wall (also §3)
FH: std INCONCLUSIVE, 0 comparable. FI2 probe (direct
ae2._run_vma on std case 0): no model → "did not return";
model [0,0] → completes; [1,0] → still stalls. The function
gates twice on ext_08366a38 (args 0x17, then 0x1a); any
nonzero first answer routes every seeded input into the arm
at 0x08344ea8, which executes **wfi** — the core waits for
an interrupt the runner never raises. Declared
`ENV_MODEL["0x08344e98"] = {0x08366A38: [{"ret": 0},
{"ret": 0}]}` in verify_dz.py (the zero answer is the
environment's idle case; fixed sequence, identical both
sides): std PASS, coverage 8/22 → 18/22. Two bespoke cases
carrying the same model plus state-cell pokes (cell
addresses read off the literals at 0x0834519c/0x083451a4/
0x083451a8/0x083451e4; both cases trace-probed against the
original before registration) covered the last 4 blocks →
**22/22, PROMOTED** (§3).

### 5.3 0x08279c4c PROMOTED (4/4)
Same completion family: its only loop (0x08279c5e) exits iff
ext_08282d38 returns 0; under pure abstraction r0 keeps its
entry value (a halfword ORred with 0x14000000 — never 0), so
the original completed on 0/128 std inputs. Declared
`ENV_MODEL["0x08279c4c"] = {0x08282D38: [{"ret": 1},
{"ret": 0}]}` (nonzero once — the body executes; then 0 —
the loop exits; identical both sides). std PASS, generic
111+64 (grew from FH's 74+32 under the model), **4/4**.
Staged `decomp/src/app/0827/app_fn_08279c4c.c`.

### 5.4 0x082e1c4c — cap artefact convicted; fatal arm named (stays, 20/21)
At the default cap: INCONCLUSIVE (candidate did not return
on std case 0). At the declared raised cap
(`STD_CAPS["0x082e1c4c"] = 300000`, added beside FI's
0x0827cd28 declaration): std PASS, 128 cases; generic
148+96 zero failures. The one uncovered block (0x082e20fe)
is the fatal-assert arm: it runs only when a
double-dereferenced config word ([[r5+8]+0x14]) is 0, and
its body calls 0x08267dd4 — one of the two by-design
non-returning fatal-path stays. Exercising it requires
modelling the fatal callee as returning. Not a steering gap.

### 5.5 Twins 0x082f3308 / 0x082f359c — frame-as-data ceiling convicted (stay, 7/7 with a failing bespoke)
The last 2 blocks of each sit behind `cmp r5, #0 / bne`,
r5 = the stack-passed fifth argument ([sp, #0x80]); the
runner's entry stack is zero-seeded, so only a bespoke case
poking the entry-stack word (VMA_STACK + 0x8000) to 3
reaches the arm. There the function reads the frame buffer
the abstracted callee ext_082f2d80 was called to fill
([sp+0x10] out-buffer, read back from [sp+0x30] up) as data.
Under abstraction the callee writes nothing: the original
reads zeroed stack; the compiled candidate reads its own
frame-resident values at those offsets. Bespoke FAILS on
both twins with the identical signature (exit r0: orig
0x00000000 vs cand 0x00101048, its frame-resident pointer).
Coverage reaches 7/7 but the zero-failure gate is not met.
Ceiling: a callee writes-model for ext_082f2d80 that fills
the out-buffer identically on both sides without corrupting
the candidate's live locals — scoped, not built.

### 5.6 0x08342928 — fault stub (stays, 2/2)
The 12-byte body stores a word through a computed invalid
address (mvn r3, #0xe; str r2, [r3] → 0xfffffff1) then spins
(b .) — a deliberate crash/fault stub. It faults on both
sides at the same store on every input; no corpus case can
ever complete; a differential verdict would be vacuous.
std INCONCLUSIVE (0 comparable), generic 0+0, blocks 2/2.
Ceiling: a fault-equivalence compare model (both sides fault
at the same PC with identical state) — scoped, not built.
Kin to the two non-returning fatal-path design stays.

### 5.7 Single-case signatures — re-run, unchanged (stay)
- 0x082dbc14: std FAIL case 12 (r4), gen2 FAIL case 49 (r9,
  orig 0x31bb36c2 vs cand 0x30000124); 51/77. FI's ror/ldm
  fixes do not touch its shapes.
- 0x08213c24: std FAIL case 5 (r5); generic 148+96 clean;
  38/74.
- 0x0829faa4: std INCONCLUSIVE (candidate non-return, case
  60); gen case 97 scratch writes differ; 47/55.
- 0x082ecf3c: candidate non-return (std case 7, gen case 2);
  78/89.
- 0x082eddb8: candidate non-return (case 0); 51/60.
Ceiling for each: a minimised trace (the Task FI method) —
not done in this tranche; signatures recorded fresh in the
payload so the next tranche starts from evidence.

### 5.8 Bulk stays (fresh figures, zero failures everywhere compared)
Coverage-partial, ceiling per-record formed steering:
0x08300e80 20/22 · 0x081ddda8 20/23 · 0x081dd0dc 21/26 ·
0x0826e2f8 36/41 · 0x082e31bc 31/37 · 0x082ee690 34/42 ·
0x082e6e60 2/17 (seeded corpora exit at the entry gate) ·
0x08302c6c 23/38 · 0x08350bb4 51/66 · 0x082c61cc 25/42 ·
0x082c5dec 24/43 · 0x08228fa4 60/80 · 0x082eedec 24/44 ·
0x082f2278 112/118 (std INCONCLUSIVE, candidate non-return
class; generic 49+34 clean).
Completion class (original completes on no seeded input;
ceiling = an environment/completion model): 0x0826e178 9/12
(generic 74+32 clean) · 0x082686a4 103/111 (generic 0+0) ·
0x082dfdf4 53/73 (generic 0+1).
Seed mining was run over the batch-C list (--mine); it kept
0 cases on every record it was applied to.

## 6. Not re-run / re-tested by design

- **Hangs 0x0827a318, 0x08289b0c**: each given ONE
  hard-boxed shot (300 s) after the queue cleared; both
  killed again (rc −9) — third kill each across FH+FI2.
  FH verdict stands (realistic-state ceiling).
- **Fragment / micro-thunk class (10 records, FH figures
  stand)**: eight 1-block epilogue fragments (0x081f99ae,
  0x08217088, 0x082336dc, 0x08258f30, 0x082c076a, 0x082c0baa,
  0x08347d26, 0x08362888) + two micro thunks (0x08318dcc,
  0x08334fea). FI2 analysis from the generated candidates:
  the candidate's pop rendering is positionally correct, but
  the compiled candidate's observable exit r4–r11 are its
  AAPCS epilogue restores (entry values) while the
  original's exits are the permuted pops; the
  `_slot_explains` pardon requires SP equality and a
  derivable entry push list — the thunks' SP is off by the
  push/pop imbalance and the epilogues have no entry push,
  and std has no slot-permutation pardon; the epilogues also
  never complete in std (pop pc from unwritten stack slots).
  Ceiling (exact): exit-register permutation / pop-pc
  completion semantics — the compiled candidate's AAPCS
  epilogue cannot express a permuted-register return.
- **Generator-ceiling pair (not re-run; FI/FI2 did not touch
  those limits)**: 0x082ff52c (s16-mediated mov-sp — s-reg
  provenance ceiling), 0x082022bc (per-path frame-switch
  block at 0x08202458; its declared size correction 914→928
  stands).
- **64 records not reached** in FI2's ascending order; FH
  verdicts stand.

## 7. Tool changes (FI2, uncommitted in the working tree)

- `verify_dz.py`: ENV_MODEL entries for 0x08279c4c (§5.3)
  and 0x08344e98 (§5.2).
- `verify_ej.py`: STD_CAPS declaration for 0x082e1c4c
  (§5.4); HAND bespoke builders + BUILDERS registrations
  for 0x08248a44 (second wave, §4), 0x082e2d50 (§2),
  0x082e6b84 (§3), 0x08344e98 (§5.2), 0x082f3308/0x082f359c
  (§5.5).
- No new runner; verify_ej.py + gen_band.py reused in place,
  per the brief. Ledgers untouched.

## 8. Remainder

S865 (999 programme subset) on merge of the FI2 payload:
**834 in C (286 C-byte + 548 C-semantic) / 165 asm**.
Convertible-in-principle remainder: **109 records** — 29
with fresh FI2 stay figures and named ceilings (§3/§5), 80
carrying FH figures (64 not reached, 10 fragment/thunk, 2
generator-ceiling, 2 hangs, 0x08342928's fault-equivalence
question counted in §5.6's payload entry). The 4 justified
design stays and the 52 no-extent fragment rows are outside
the convertible population, unchanged.

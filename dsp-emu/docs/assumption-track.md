# Assumption track — register (Task DH; extended by Task DJ)

Authorised by the maintainer 2026-12-14: *"Authorise a
labelled-assumption DSP track for optimisation, verified track stays
pure."* Extended the same day: *"Extend assumption authorisation
as much as needed"*, conditioned on online research first — Task
DI (`encoding-research.md`) is that research; Task DJ applies it
(A3/A4 revised per DI, A5/A6 added for the newly-surfaced walls).

## Standing rules

1. **Default OFF.** `XtensaCore` takes an optional third constructor
   argument (`Partial<XtensaAssumptions> | boolean | null`). Absent /
   null / false → `core.assumptions === null` and the core is the
   verified core: bit-identical decodes, bit-identical execution,
   fail-loud at the same sites with the same fault records.
2. **Assumptions are labelled, never evidence.** Every assumed
   semantics below is the census's best surviving candidate, named
   with its candidate set and its evidence tilt. The word
   ASSUMPTION appears at the implementation site
   (`emulator/xtensaAssumptions.ts`, the decode/exec sites in
   `emulator/xtensa.ts`) and in every result the track produces.
3. **Assumption runs never feed the audit or D-claims.** Nothing
   measured with the switch on may be cited for
   `docs/emulator-completeness-audit.md` items (I-1, B-3, F-3, …)
   or demonstrations D1–D4. The track exists for optimisation
   benchmarking: relative before/after measurement under a fixed,
   named assumption set.
4. **Visibility.** An assumption-mode core exposes its resolved
   config (`core.assumptions`) and per-item execution counts
   (`core.assumptionExecCounts`), so any run can be checked for
   which assumptions fired and how often. Assumption-mode decodes
   use distinct mnemonics (`dens.r8`, `dens.r9`, `mactie.ldinc`,
   `tiefe.nop`, `tiehook.nop`) that the verified track never
   produces.
5. **Isolation.** All assumption semantics live in
   `emulator/xtensaAssumptions.ts`; `emulator/xtensa.ts` contains
   only the switch checks, the decode branches (unreachable when
   off) and the exec cases. The existing dsp-emu/xtensa suites are
   untouched and pass unchanged with the switch off (verified
   fresh at Task DH landing and again at Task DJ landing:
   `emulator/xtensa.test.ts` full suite 34/34, plus the purity
   pins in `emulator/xtensaAssumptions.test.ts`).

## The assumptions

### A1 — density sub-opcode r=8 (word 0x824D at XIP 0x0804A7D2, boot wall)

- **Proven (Task BG):** unary halfword-domain register operation,
  `a_t := f(a_s)`; destination a_t, source a_s, reads neither a_t's
  old value nor memory. In-flow sites: 109 (S865) / 138 (S605).
- **Candidate set:** {sext16, zext16, clamps16, clampu16} in some
  assignment with r=9.
- **Tilt:** sext16 — pair symmetry with the settled signed/unsigned
  load pairing (r=2 sign-extending / r=4 zero-extending), and the
  boot site's context: the file 0x367BC helper is a signed
  division-by-100 whose quotient r=8 post-processes.
- **Implemented default:** `densR8: "sext16"` (all four candidates
  selectable per-run).
- **Unblocks:** the DSP boot passes the wall (2 executions) — see
  distances below.

### A2 — density sub-opcode r=9 (halfword 0x927D at runtime 0x08044073, PEQ wall)

- **Proven (Task BG):** same unary class as r=8. In-flow sites:
  72 (S865) / 100 (S605). First instruction of the PEQ CCNI
  handler body; also in the registration-wrapper family.
- **Candidate set:** {sext16, zext16, clamps16, clampu16}.
- **Tilt:** zext16 — in the file 0x36998 wrappers, r=9's results
  are passed alongside an `extui`-extracted high halfword, a
  consistent UNSIGNED unpacking iff f zero-extends.
- **Implemented default:** `densR9: "zext16"`.
- **Unblocks:** the PEQ handler body executes past its first
  instruction — see distances below. (r=9 does not fire at all
  during the standalone boot.)

### A3 — maddn.s (word 0x6A7540 at XIP 0x0805D946, stream_init wall)

- **Proven (Task CC):** stock FP RRR encoding (op1=0xA, op2=6);
  public description is only a role ("the multiply-add step of
  the division and square-root sequences"); every corpus site
  (2 on S865, 3 on S605) has a dead result, so no formula is
  provable from the corpus.
- **Research (Task DI):** two public models exist. **xspe** (a
  Lisp model of the RC-2010.1 ISA) gives the only published
  per-instruction formula: `fr ← fr + fs·ft` (RNE, no FSR
  update) — the sign is carried by the sequence's operands, not
  by the instruction. **QEMU** treats maddn.s/divn.s as sequence
  NOPs (`translate_nop`): inside a complete compiler div/sqrt
  sequence the intermediate steps do not affect the final
  result, and the real arithmetic lives in the seed helpers.
  The corpus contains NO complete div/sqrt sequence (no
  div0-family seed instruction anywhere) and every censused
  maddn.s result is dead, so the QEMU-NOP model, the xspe
  formula, and all three local candidates are **indistinguishable
  on corpus data**. xspe is a third-party model, not a Cadence
  databook — its formula is the tilt leader, not a settlement.
- **Candidate set:** `plus` (xspe), `residual` (`fr − fs·ft`),
  `negsum` (`−(fr + fs·ft)`), `diff` (`fs·ft − fr`), `nop`
  (QEMU sequence model). All selectable.
- **Implemented default (Task DJ, replacing DH's "residual"):**
  `maddnS: "plus"` — `fr := fr + fs·ft`.
- **Sibling:** divn.s (op2=7) has NO credible corpus site (Task
  CC). Per DI, QEMU models it as a sequence NOP and no
  per-instruction formula is published; under the switch it
  executes as a no-op (`divnS: true`), replacing DH's invented
  division-step candidate.
- **Unblocks:** stream_init passes the word (1 execution; the
  result is dead at the site, so the formula choice cannot matter
  there) — see distances below.

### A4 — TIE MAC word 0x601514 (XIP 0x0806764A, ANC process-kernel wall)

- **Proven (Task AV):** the family (MAC16 space, op2=6 with
  op1∈{0,2}, plus sibling op2=4/op1=0; ~47 in-flow op1=0 sites) is
  unallocated in the complete stock MAC16 map (Ghidra Sleigh +
  LLVM TableGen + ISA tables) — a vendor TIE family. In every
  in-flow site the s field is a pointer register; the op appears
  as a pre-loop prime and at the loop bottom of MAC kernels — an
  LDINC-role operation. The ANC kernel's −4 pointer pre-bias
  matches LDINC's load-from-[a_s+4] shape.
- **Selector (revised by Task DJ per Task DI):** DI corroborated
  the LDINC shape from the stock op — xspe `mac16.lisp`:
  `ldinc mw, as` = `8 0 00ww s 0 4`, semantics `M[w] :=
  mem32[a_s + 4]; a_s := a_s + 4` — and the stock layout puts
  the M-register selector **w at bits[13:12]**. The
  implementation now uses that position. At the single reached
  site (0x601514: bits[13:12] = 1, t field = 1) both readings
  select M1, so they are indistinguishable there; a synthetic
  pin with r≠t (word 0x602514) separates them and pins the
  stock position. The encoding itself remains a vendor slot
  (stock LDINC lives at op2=8), so this stays an assumption.
- **Not pinned:** the sibling word 0xFE860F in the kernel body —
  that is now assumption **A5** below (it was deliberately left
  fail-loud by DH; DJ covers it under the extended
  authorisation, as the family's weakest assumption).
- **Implemented:** `macTieLdinc: true` →
  `M[bits13:12] := *(u32 *)(a_s + 4); a_s := a_s + 4`.
- **Unblocks:** the process entry executes the word once and
  advances into the kernel loop body — see distances below.

### A5 — the FE82/FE86 vendor unary-op family (Task DJ) — WEAKEST ASSUMPTION

- **Family (Task DI):** words of the form 0xFE8s0F (op0=0xF,
  r=8 and t=0 constant, s = the single register operand) occur
  across the main DSP image and DSOs 00/01/02/04/05/06. No
  public stock map assigns this space. DI's reading: one unary
  vendor op with a single register operand s.
- **Reached sites (Task DJ census, one per run path):**
  - ANC kernel: **0xFE860F** (s=6) at XIP 0x08067650, first
    instruction of the zero-overhead loop body (loop count 64,
    set up immediately before: `addi a5, a2, −4`; `movi a7, 64`;
    `movi a6, 1`; A4 prime; `loop`). Operand a6 holds the
    constant **1**.
  - Vivid module (stream_init path): **0xFE820F** (s=2) at DSO
    #00 `.text` vaddr 0x6E7B (runtime RAM 0x04698E1B). Operand
    a2 holds **2 or 13**, selected by a mode byte immediately
    before (`bnei a6, 5` / `movi.n` pair).
  At both sites the operand is a small integer — a mode/index
  value, not a pointer or data.
- **Data flow (Task DJ):**
  - *Vivid site:* the result is **not observably consumed** —
    the following instructions read the M register file
    (a MAC16 muls-group word), a9/a15/a4; a2 is never read in
    the following window. An identity reading is tolerated.
  - *Kernel site:* the result **IS observably consumed** — the
    loop body's only store (`s32i.n` at 0x08067656) takes its
    base from a6, nothing else in the body writes a6, and a6
    holds 1. Under identity the store address is 1 and the body
    faults at that store (measured, below). **A5 does not
    resolve this**: Task AV's store-addressing puzzle stands.
    Any stronger assumption would have to invent an address
    computation from a single small integer, which no evidence
    supports — so none is implemented.
- **Implemented (least-committal):** `feVendor: true` → the op
  changes **no architectural state** (identity / no-op),
  mnemonic `tiefe.nop`. It is the least semantics that lets
  both continuations run to their next independent stop, and
  it claims nothing about the kernel body past its store. This
  is the register's weakest assumption, labelled as such
  wherever its results are reported.
- **Unblocks:** the vivid path passes its wall (the following
  word was a verified-track core gap — the MAC16 muls group —
  closed in Task DK; stream_init now returns, see distances
  below); the kernel body advances three instructions to its
  store. **No audio frame runs under A5, and none is claimed.**
  The family's full site census is in
  `dsp-emu/docs/fe-family-census.md` (Task DK): exactly two
  boundary-confirmed sites — the two above — and a pattern
  proposal recorded there, not implemented.

### A6 — the trace-hook word 0x0B74A0 at RAM 0x046829E8 (Task DJ)

- **Proven (Task BZ; research Task DI):** the word sits in the
  FP-compare row's one unallocated slot (op1=0xB, op2=0; movra
  occupies op2=14 of the same row), inside the RTOS port's
  task-switch trace hook (fn at RAM 0x046829C8). No public
  documentation exists in any source DI read; consistent with
  a vendor TIE hook.
- **Data flow — re-verified by Task DJ** (the brief required a
  fresh check before assuming): destination field r=7; the
  preceding instruction is `round.s` (writes a7), the following
  is `moveqz.s` (writes f7); at the only dynamically reached
  site all FP and branch registers are zero, and neither a7
  nor f7 is ever read before the hook returns (static dump of
  the full hook body + BZ's dynamic characterisation agree).
  The s/t fields are sources by RRR format discipline — a10 is
  read as the moveqz.s condition immediately after the word,
  and a no-op leaves it exactly as the stock code expects.
- **Implemented (least-committal):** `traceHook: true` → the
  op changes **no architectural state** (no-op), mnemonic
  `tiehook.nop`. Move-class alternatives (f7 := f4, a7 := a4)
  are indistinguishable at the reached site and strictly more
  committal, so none is implemented.
- **Unblocks:** the DSP boot passes the word (5 executions —
  the hook runs on task switches) and library_load's wait no
  longer stops there — see distances below.

## Sensitivity (Task DH + DJ measurements, assumption-track data)

- **Boot is candidate-blind.** Under defaults, under each single
  r=8 candidate (zext16 / clamps16 / clampu16), under r=9 variants,
  under both-saturate, under `maddnS: "nop"` and under
  `feVendor: false`, the standalone S865 boot is IDENTICAL:
  541,424 instructions, 744,653 cycles, 32 window overflows / 25
  underflows, same stop (below). r=9, maddn.s and the FE family
  never execute in the boot; r=8's two executions are absorbed by
  the caller and the trace-hook word's five executions are no-ops
  under A6. This extends Task BG's scratch negative result to the
  saturation pair.
- **First divergence is the /100 helper.** Driven on the booted
  core (file 0x367BC), the candidates diverge exactly where Task
  BG said a settling observation would live: with a negative
  second argument the helper returns the signed values under
  sext16 (args [100, −1] → 0xFFFFFFFE; [99, 0] → 0xFFFFFFFF) and
  65535 under zext16; all other driven inputs agree
  ([250, 2] → 5, [−100, −1] → 1, [100, 1] → 0, [1000, 10] → 100).
  The assumption track exposes this divergence; it cannot settle
  it. A hardware differential on this helper remains the settling
  observation for A1.
- **A3's formula cannot move any reached number.** Every
  censused maddn.s result is dead; the stream_init distance
  (below) is identical under all five candidates by construction
  of the site. The choice matters only for a future site where
  a result is consumed — none is reached.
- **A4's selector position is indistinguishable at the reached
  site** (both readings → M1) and separated only by the
  synthetic 0x602514 pin. Any future in-loop site where r≠t
  would make benchmark numbers selector-sensitive; none is
  reached yet.
- **A5's identity reading is load-bearing in exactly one place:**
  the kernel body. Everything past the kernel's store is
  unmeasurable without inventing an address computation, so no
  kernel benchmark number beyond the store exists on this
  track. At the vivid site the reading is indistinguishable
  from any a2-writing alternative in the following window (the
  next instruction faults regardless).
- **A6's no-op is indistinguishable from every move-class
  alternative at the reached site** (all candidate destinations
  dead). It would matter only at a site where the hook's
  results are consumed — none is reached.

## Distances (Task DH + DJ measurements, assumption-track data)

All on the standalone S865 core, defaults unless stated. Verified
stops in brackets. Posture note: with A6 live the boot runs
further (541,424 insns) and performs registration work itself —
anc_init driven after this boot returns **0** (DH-era boot
state: 6), and the PEQ/stream drives below start from that
richer state.

- **DSP boot:** [verified: fault at 0x0804A7D2, 463,036 insns]
  passes r=8 (×2) and the trace-hook word (×5, A6) and runs
  **541,424 insns**, stopping in the RTOS window-overflow spill
  path at RAM **0x0469158A** — an `s32i.n` storing through a
  spill base of 0xFFFFFFF1. That is a window-state gap past the
  trace-hook gate, NOT an unidentified encoding. **The boot
  does NOT reach a steady state on the assumption track** — no
  D2-shaped claim, not even an assumption-track one. (With A6
  off, the DH-era stop returns exactly: 529,997 insns at the
  trace-hook word.)
- **PEQ handler (A2):** driven via its thunk (runtime 0x08044068)
  on the booted core with a constructed descriptor (labelled
  construction, phase 0): the r=9 word fires (×2 over the drive)
  and the handler **RETURNS after 577 instructions**. The DH-era
  stop (unaligned load of 0x80000001 at 241 instructions) was
  framework state the shorter boot had not yet built; the
  extended boot supplies it. The CCNI registrar path itself is
  exercised through the SoC suites, which run on the verified
  track and are unchanged.
- **stream_init (A3 + A5):** from the Task BZ completed-load
  state: [verified: fault at maddn.s, 78,586 insns] maddn.s
  executes (×1, result dead at the site) and the vivid module's
  FE word 0xFE820F executes (×1, A5 identity). Task DJ measured
  278,686 instructions to the very next word at RAM
  **0x04698E1E**: **0x4FFC24**, a stock MAC16 muls-group
  encoding (op2=4, op1=15) the core had never implemented — a
  verified-track core gap, NOT an assumption item. **Task DK
  closed that gap on the verified track** (MAC16 muls group
  implemented from the public tables; pins in
  `emulator/xtensa.test.ts`): stream_init now runs past
  0x04698E1E, executes one r=9 density word under A2 along the
  way, and **RETURNS (return value 1) after 278,932
  instructions**. The completion is assumption-track data: it
  rests on A3 (dead at its site), A5 (identity) and A2, and
  supports no D-claim. (library_load's drive no longer waits at
  the trace-hook word under A6; in the test recipe it ends on a
  `cust0` through a null vector, with all seven stream-table
  slots installed, as before.)
- **ANC process kernel (A4 + A5):** with the labelled constructed
  ctx of the verified pin: [verified: fault at 0x601514, 228
  insns] the MAC word executes (×1, A4), the FE word executes
  (×1, A5 identity), `mul.ad.ll` executes, and the entry runs
  **232 instructions**, stopping at the loop body's `s32i.n`
  at XIP **0x08067656** — an unaligned 4-byte store at address
  **1** (the fault record's pc reads the following instruction,
  0x08067658). This is A5's documented intolerance at this
  site: the store's base register holds the constant 1, and
  Task AV's store-addressing puzzle stands unresolved. **No
  real audio frame runs on the assumption track, and none is
  claimed.**

## A7 candidates (Task IK, 2026-12-27) — all convicted

Five candidate semantics for the FE vendor-op word that read
state beyond the operand register, each implemented once as a
default-off override in the Rust core (`FeSemantics` in
`decomp/tools/xtensa-rs/src/assumptions.rs`), each graded BEFORE
running, and each judged by falsification gates pre-stated in
the Task IK brief: (i) the process entry runs past 232
instructions and completes a full frame period; (ii) every store
of the period lands inside the audio buffer regions named from
the stream config before running; (iii) repeated frames stable;
(iv) zero-gain outputs bounded and finite. A candidate failing
any gate is convicted as written — no tuning, no partial credit.
Raw record: `dsp-emu/audio-loop/ik-a7-gates.json`; full report:
`decomp/cwork/RESULTS-IK.md`. **All results below are
assumption-track data; none feeds a D-claim.**

| Candidate | Semantics (a_s := …) | Evidence grade | Verdict |
|---|---|---|---|
| A7a TrackLoad | a_{s−1} | analogous | CONVICTED, gate (ii) |
| A7b TrackLoadPlus4 | a_{s−1} + 4 | speculative | CONVICTED, gate (ii) |
| A7c PortSweep | a_{s−3} + (63 − LCOUNT)·4 | speculative | CONVICTED, gate (ii) |
| A7d WorkWindow | 0x04563020 + (s << 8) | speculative | CONVICTED, gate (ii) |
| A7e TableLoad | mem32[a_{s−4} + (a_s << 2)] | speculative | CONVICTED, gate (i) |

A7a–A7d each complete the period (902 instructions, 128 FE
executions, 148 stores, identical across 8 periods) and keep
all 64 kernel stores (PC 0x08067658) inside the named regions —
descriptive facts, not gate credit. Each is convicted by the
same 4 post-loop framework-bookkeeping stores (PCs 0x0803F4A8,
0x0803F4AA, 0x0803F558, 0x0803F55C) to 0x04550D9C and
0x045479E4, outside the regions named before running; gates
(iii)–(iv) stand NOT_EVALUATED for them. A7e faults at 235
instructions (fault address 0x3D2AAA00) on the standard probe
input; on silence input it completes a period, so its value
path is input-dependent. Two further classes were eliminated
before running, on measurement: an SR-load semantics (no
special register holds an audio pointer at the kernel site)
and a circular-buffer semantics (AE_CBEGIN0/AE_CEND0 read 0 at
the site, and HiFi circular addressing binds AE coprocessor
loads/stores, not core `s32i.n` stores). No A7 candidate is
adopted; A5 identity remains the track's FE semantics, and the
A5 wall stands as recorded above.

**Task IL addendum (2026-12-27):** IK's gate (ii) was
mis-designed — it required every store of a completing run to
land in the audio regions, but a completing run legitimately
includes the framework's own post-loop bookkeeping writes (the
4 deciding stores are candidate-independent). Under the
corrected gate set declared in `decomp/cwork/RESULTS-IL.md`
§gates before any IL run — (ii′) admits those 4 PCs' stores to
the module-table area IK measured, (iii)/(iv) evaluated
formally — **A7a, A7b, A7c and A7d each SURVIVE all four
gates** (902 instructions, 148 stores/period, 1,184 stores
over 8 periods with 0 outside the allowed set, identical
counts/target sets per period, port captures bounded by
0.8828125 ≤ 4.0 and finite). A7e's gate (i) conviction stands,
not re-run. Survival is not adoption: A5 identity remains the
track's default FE semantics and every A7 stays a default-off
override. The per-mode signal metrics remain NOT PRODUCIBLE,
for a separate measured reason: in the constructed drive the
kernel's 64 stores carry one constant value (0x8F000000) in
every period under noise and silence alike — the kernel's
arithmetic output is input-independent in this state, no port
carries a signal-bearing processed block, and the drive holds
a single fixed (zero-gain) mode state. Raw record:
`dsp-emu/audio-loop/il-a7-gates.json`; report:
`decomp/cwork/RESULTS-IL.md`.

## A8 candidates (Task IO, 2026-12-27) — all convicted at the next word

A8 is a separate default-off override family (crate:
`A8Semantics`, decode keyed on the exact loaded word) for
the vendor-space word inside export[2]'s MAC kernel at
0x04694614 / 0x0469461F — **0xFB842F as loaded** (the
unloaded segment carries 0x00842F; the genuine load path
patches the third byte 0x00 → 0xFB, measured in RESULTS-IO;
structurally op0=0xF, op2=0xF, op1=0xB — the FE family's
sibling sub-op in the vendor row). Six candidates were
graded before running (analogous: A8a a_r := a_s, A8e
a_r := ACCLO, A8f no-op; speculative: A8b a_r := a_t, A8c
a_r := a_s + a_t, A8d a_r := mem32[a_s + (a_t << 2)]) and
run under the pre-stated IK/IL gates with a fault-site
discrimination stated before the runs. **All six cover both
word sites (2 executions/period) and are convicted at gate
(i) by the same deciding measurement: 807 instructions,
fault at 0x04694622** — the second vendor word 0x42FC24
(op0=4, op2=4, op1=2; unassigned in the documented MAC16
tables), which was outside the search's scope. Gates
(ii)–(iv) are not evaluable for any candidate. No A8
candidate is adopted; the word keeps its `ill` decode by
default, and the A8 overrides stay default-off in the
crate for any future chartered search. The call beyond
(0x04694625 → vivid base + 0x149C8) is separately blocked
by the Item 1 loader gap recorded in RESULTS-IO. Raw
record: `dsp-emu/audio-loop/io-a8-gates.json`; report:
`decomp/cwork/RESULTS-IO.md`.

## A9 candidates (Task IP, 2026-12-28) — stacked search, all convicted at gate (ii)

A9 is a second default-off override family (crate:
`A9Semantics`, decode keyed on the exact loaded word) for
the second vendor word on export[2]'s executed path,
**0x42FC24** at 0x04694622 — op0=4 (MAC16 space), op2=4,
op1=2, the documented muls.da.hh.ldinc word 0x4FFC24's
encoding with op1 in the rows' UMUL slot, which the public
tables assign only for the AA family. IP's census first
measured the wall: on export[2]'s executed path to the
Item-1 call site there are exactly **2 distinct undecodable
words (3 sites)** — 0xFB842F (A8's word, 2 sites) and
0x42FC24 — so the stacked search ran: A8's six candidates
(word 1) × A9's two (word 2) = 12 stacks, graded before
running (a9a UMUL.DA.LH.LDINC, analogous — the documented
row completed with its own kind for the op1 slot, executed
by the core's MAC16 machinery; a9b no-op, analogous —
vendor-word precedent; signed-MUL, MULS, LDINC-only and
move readings eliminated before running on the documented
slot assignments). **Every stack passes both vendor words
and reaches the Item-1 call site in all 8 periods of all
three drives (808 instructions, 130 stores, stopped at the
call), passes the output-sanity gate, and is convicted at
gate (ii)**: instruction and store counts are identical per
period, but the store target sets rotate — the staging
copy's destination block moves per period (bases
0x04563B00, then 0x04563400 + 0x100·(p−1)), a property of
the function's own buffer placement, identical across all
12 stacks and independent of both layers' choices. Gate
(iii) under the corrected fed-set construction (see
RESULTS-IP for the two fed-set defects in this runner's
first evaluation and their correction): 0 diverging
non-copy stores for ten stacks; the two A8d stacks diverge
at 7 kernel stores (a staged input word stored to the
workbuf pointer slot — bookkeeping, recorded as measured).
No stack survives, no A9 candidate is adopted, and the
per-mode metrics remain not producible: the observation
that reopens them is the Item-1 one (the companion module's
placement at vivid base + 0x149C8 by the device's
stream-open order). Raw records:
`dsp-emu/audio-loop/ip-census.json`,
`dsp-emu/audio-loop/ip-stacked-gates.json`; report:
`decomp/cwork/RESULTS-IP.md`.

## A10 — companion-call stub at export[2]'s Item-1 call site (Task IY, 2026-12-28)

A10 is a default-off, per-drive stub — not a decode/exec
semantics. It exists to answer one question the verified-track
closure (RESULTS-IQ) left measured but unexplored: IQ truncated
export[2] at its call site (0x04694625, `stop_pc`), so every
instruction of export[2] after that call has never executed in
any run. A10 lets a drive execute that remainder, under the
label, and nothing else changes.

- **Site:** the `call8` at runtime 0x04694625 inside export[2]
  (DSO #00), whose PC-relative target is vivid text base +
  0x149C8 (0x046B6968 in the genuine single-stream layout).
  RESULTS-IO Item 1 proved no legitimate load places code
  there; the target region is zero-filled in every drive.
- **Mechanism:** the core's own call-stub facility
  (`Core::register_call_stub`, `xtensa.rs` `do_call` stub
  path), registered for the decoded target only for the
  duration of the export[2] call in `iy-drive`
  (`decomp/tools/xtensa-rs/src/iy.rs`). No core code changes;
  with no stub registered the core is the standing core.
- **Stub semantics (the minimum a real callee could do):**
  return to the caller (the core's stub path sets
  pc := call site + 3); write **no memory**; change **no
  register** except the call8 return slot a10, which it
  leaves at the value the caller placed there (the stub
  returns its first argument unchanged). It clobbers a
  subset — in fact none — of the caller-saved registers a
  real callee could clobber, which the windowed ABI confines
  to the caller's a10–a15 at this site.
- **What the stub does NOT model, stated plainly:** a real
  call8/retw pair rotates the register window (spill/fill
  traffic, window over/underflow counts); the core's stub
  path does not rotate. A real companion could also return
  a computed value in a10: the post-call listing shows a10
  consumed as a **multiplicand** at 0x04694640
  (`mull a4, a10, a4`), not tested as a status — so no
  status-return variant (A10b) is registered: its chartered
  precondition (post-call code demonstrably testing the
  return slot) was checked against the disassembly and is
  **not met**. Any quantity measured downstream of
  0x04694640 is therefore stub-influenced in a10, and
  RESULTS-IY's stub-influence analysis bounds that where it
  matters.
- **Scope law:** A10 results are assumption-track data of
  the weakest kind — they describe code executing past a
  call whose callee is absent. They feed nothing on the
  verified track, no audit item, no D-claim, and no
  .CUSTOM content. The RESULTS-IQ closure stands; A10
  probes only whether the closure extends past the call.

## What this track is for

Optimisation work that needs the DSP executing *past* a wall to
measure relative cost (cycle counts, hot paths, before/after
deltas) may run with the switch on, under a named assumption set,
and report deltas as assumption-track measurements. Anything that
needs the walls *settled* still waits for the settling
observations named in `dsp-emu/docs/xtensa-execution.md`.

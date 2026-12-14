# Assumption track — register (Task DH)

Authorised by the maintainer 2026-12-14: *"Authorise a
labelled-assumption DSP track for optimisation, verified track stays
pure."*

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
   use distinct mnemonics (`dens.r8`, `dens.r9`, `mactie.ldinc`)
   that the verified track never produces.
5. **Isolation.** All assumption semantics live in
   `emulator/xtensaAssumptions.ts`; `emulator/xtensa.ts` contains
   only the switch checks, the decode branches (unreachable when
   off) and the exec cases. The existing dsp-emu/xtensa suites are
   untouched and pass unchanged with the switch off (verified
   fresh at Task DH landing: `emulator/xtensa.test.ts` full suite,
   plus the purity pins in `emulator/xtensaAssumptions.test.ts`).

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
  the division and square-root sequences"); the exact step
  arithmetic is published in no reachable reference; every corpus
  site (2 on S865, 3 on S605) has a dead result, so no formula is
  provable from the corpus.
- **Candidate set:** (a) `fr := fr − fs·ft` (Newton residual),
  (b) `fr := −(fr + fs·ft)`, (c) `fr := fs·ft − fr`.
- **Implemented default:** `maddnS: "residual"` — candidate (a):
  in the canonical reciprocal/division Newton iteration the step
  computes the residual into the accumulator register, which is
  (a) with the accumulator preloaded. All three selectable.
- **Sibling:** divn.s (op2=7) has NO credible corpus site (Task
  CC); it is implemented under the same switch with the
  division-step candidate `fr := fr·fs + ft`, labelled as part of
  this assumption family (`divnS: true`).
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
- **Not pinned:** the M-register selector reading (r&3,
  bits[15:14], bits[13:12] each fit some sites and clash with
  others; both clean kernels' `mul.ad.ll` consumes M2 while the
  loads appear to target M0/M1 under several readings), and the
  sibling word 0xFE860F in the kernel body, whose effect on the
  body's store addressing is not understood. **0xFE860F is NOT
  covered by this assumption and stays fail-loud.**
- **Implemented:** `macTieLdinc: true` →
  `M[t&3] := *(u32 *)(a_s + 4); a_s := a_s + 4` (t-field selector:
  the kernel's in-loop pair carries t=0 then t=1, consistent with
  two M-register loads per iteration).
- **Unblocks:** the process entry executes the word once and
  advances two instructions to 0xFE860F — see distances below.

## Sensitivity (Task DH measurements, assumption-track data)

- **Boot is candidate-blind.** Under defaults, under each single
  r=8 candidate (zext16 / clamps16 / clampu16), under r=9 variants
  and under both-saturate, the standalone S865 boot is IDENTICAL:
  529,997 instructions, 727,848 cycles, 24 window overflows / 23
  underflows, same stop (below). r=9 never executes in the boot;
  r=8's two executions are absorbed by the caller. This extends
  Task BG's scratch negative result to the saturation pair.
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

## Distances (Task DH measurements, assumption-track data)

All on the standalone S865 core, defaults unless stated. Verified
stops in brackets.

- **DSP boot:** [verified: fault at 0x0804A7D2, 463,036 insns]
  passes r=8 (×2) and runs **529,997 insns**, stopping at the RTOS
  trace-hook word at RAM **0x046829E8** (word 0x0B74A0) — a fifth
  unidentified encoding (vendor TIE in the FP-compare row's
  unallocated slot; Task CB characterisation), NOT one of the
  four assumed items. It stays fail-loud. **The boot does NOT
  reach a steady state on the assumption track** — no D2-shaped
  claim, not even an assumption-track one.
- **PEQ handler (A2):** driven via its thunk (runtime 0x08044068)
  on the booted core with a constructed descriptor (labelled
  construction, phase 0): the r=9 word executes (×1) and the
  handler runs **241 instructions**, stopping on an unaligned
  load of 0x80000001 at 0x08058667 — framework state the
  constructed frame does not supply. The r=9 gate is cleared;
  the remaining distance is a harness-state gap, not an
  instruction wall. The CCNI registrar path itself is exercised
  through the SoC suites, which run on the verified track and
  are unchanged.
- **stream_init (A3):** from the Task BZ completed-load state:
  [verified: fault at maddn.s, 78,586 insns] maddn.s executes
  (×1) and stream_init runs **278,600 instructions**, deep into
  the loaded vivid module, stopping at an `ill` decode at RAM
  **0x04698E1B** inside module IRAM. **stream_init does NOT
  complete** on the assumption track; the next wall is
  module-internal, not one of the four assumed items.
  (library_load's own wait still stops at the trace-hook word,
  exactly as on the verified track.)
- **ANC process kernel (A4):** with the labelled constructed ctx
  of the verified pin: [verified: fault at 0x601514, 228 insns]
  the MAC word executes (×1) and the entry runs **230
  instructions**, stopping at the sibling word **0xFE860F** at
  XIP 0x08067650 (`ill`). **No real audio frame runs on the
  assumption track** until 0xFE860F is dealt with, and none is
  claimed.

## What this track is for

Optimisation work that needs the DSP executing *past* a wall to
measure relative cost (cycle counts, hot paths, before/after
deltas) may run with the switch on, under a named assumption set,
and report deltas as assumption-track measurements. Anything that
needs the walls *settled* still waits for the settling
observations named in `dsp-emu/docs/xtensa-execution.md`.

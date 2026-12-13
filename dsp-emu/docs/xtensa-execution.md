# Route E — Xtensa execution, phase 1 + tranche 8 (fuller boot)

The interpreter lives in the integrated emulator, not in the Python
scaffold: **`emulator/xtensa.ts`** (the `dsp_emu/core.py` stub is
superseded for execution; it remains as the loader/state reference it
always was). It implements the `EmulatorCore` interface and is wired
into `DspEndpoint`/`Ab1571Soc` (emulator/dspCore.ts, emulator/soc.ts).

## Why this is possible

The census (census/CENSUS.md) proved the DSP0 firmware uses **zero
HiFi AE instructions**. The execution surface is the base Xtensa ISA:
228 mnemonics. Decode patterns and semantics follow Ghidra 11.4.2's
Xtensa Sleigh language (the semantics reference), reconciled with
Capstone 6 where Sleigh is silent.

## Tranche reconciliation

CENSUS.md §9 numbers 10 tranches; tables/tranches.tsv (generated)
splits them into 12 rows (T1–T12) with overlapping groups. The
interpreter is implemented per-mnemonic, counted once:

| TSV tranche | Content | Phase-1 status |
|---|---|---|
| T1 (40 mn) | control flow + calls | implemented |
| T2 (15) | loads/stores + L32R | implemented |
| T3 (12) | density `.n` forms + `dens?` | implemented; `dens?` decodes (length 2, architectural) and faults on execution — except the Airoha TIE sub-opcode r=4, identified as `l16ui.n` and implemented (Task AA, see below) |
| T4 (42) | integer ALU + shifts + moves | implemented |
| T5 (33) | multiply/divide + MAC16 | implemented |
| T6 (3) | zero-overhead loops | implemented (LOOP/LOOPNEZ/LOOPGTZ) |
| T7 (39) | FP coprocessor | implemented except DIVN.S/MADDN.S (decoded, fault on execution — no Sleigh semantics exist to copy) |
| T8 (34) | system (SR/TLB/cache/sync) | SR subset implemented (SAR, BR, loop SRs, ACC/M, WindowBase/Start, PS, CCOUNT, RSIL); cache/sync = documented no-ops (as in Sleigh); TLB, RER/WER, exception returns, WAITI/SYSCALL = faulting stubs |
| T9 (1) | windowed-ABI core (ENTRY) | implemented (with CALLn/CALLXn/RETW rotation) |
| T10 (12) | boolean registers | implemented |
| T11 (7) | FLIX/custom residue | faulting stubs (FLIX, CUST0, CUST1) |
| T12 (0) | ungrouped residue | — |

Fail-faithful rule throughout: an instruction that decodes but is not
implemented **faults** (`XtensaFault`, kind `unimplemented`); nothing
silently NOPs. Window overflow/underflow exceptions are not modelled
(64-entry physical register file; NUM_AREGS 32 vs 64 is not decidable
from the census).

## What executes (verified, emulator/xtensa.test.ts)

- The stock DSP **reset path**: 966 instructions from image offset 0,
  stopping at a WITLB (tranche-8 stub) at file offset 0x11A.
- The **ANC control path** end-to-end, with runtime callees stubbed at
  their exact literal-pool target values:
  - anc_init (0x51130): zeroes structs A/B/C, creates the timer,
    registers six devices (hw indices 0,1,2,3,6,7), type bytes = 6.
  - Coefficient setters w1–w4 (0x2B0D8…0x2B148): descriptor =
    0x8428F220 + idx × 0x4C; w4's guard word at 0x8428F26C gates the
    second setter in both directions.
  - OMIX switch (0x29880): event 5 × ctx->f20 = 2 selects config code
    0x2B, applied through the setter at runtime 0x0803D38C with the
    0x06007xxx config tables.
  - CCNI pool init (0x322F4): allocates the 0x600-byte pool, stores
    it at ctx+0x24.
  - anc_get_device_by_mic_enum (0x46590): executes until its error
    tail reaches a CUST0, which faults as a documented stub.
- The per-frame filtering callback behind the runtime vtable at
  0x045451F0 is still not statically enumerable; executing it needs
  the registration state a live boot would have built, which phase 1
  does not reach (the reset path stops at WITLB first).

## Tranche 8 — fuller boot (this pass)

The reset boot no longer stops at WITLB. Tranche-8 system behaviour
implemented in `emulator/xtensa.ts`, each item driven by what the
boot code actually does:

- **Region TLB (WITLB/RITLB family):** the firmware writes 8 regions
  × I/D sides. The writes are recorded (`tlbWriteLog`); translation
  is a minimal model, decided from the writes themselves: region 4
  (0x80000000) is written PTE 2 and is the cached alias of physical
  0 (the XIP view), every other region is identity. `writeTlb`
  faults on any non-identity/non-alias mapping rather than guessing
  a translation the model cannot represent — so far the firmware
  only ever writes the two representable forms (16 writes observed,
  pinned by test).
- **Window overflow/underflow exceptions** with the firmware-proven
  vector layout (overflow4/8/12 and underflow4/8/12 interleaved at
  VECBASE+0x00/0x40/0x80/0xC0/0x100/0x140, not the generic Xtensa
  layout), RFWO/RFWU/RFE/RFI/RFUE, and WindowStart maintenance.
- **WAITI** is an honest idle halt (`halted = "idle-waiti"`, level
  recorded), not a fault.
- **RER/WER** external registers: stored-and-read-back model with an
  access log. Cache/sync operations remain documented no-ops (as in
  the Sleigh model).
- **MMIO window 0xA0000000–0xB0000000**: store-and-return with a
  capped access log; the word at 0xA2130218 is a free-running timer
  (microseconds at core clock — rate MODELLED, delay-loop evidence
  in the xtensa.ts comment).

**Boot result (S865 DSP0, standalone core):** `boot()` runs the full
reset path — TLB programming, vector/data init, scatter copy — into
an RTOS steady state: a small hot-PC set (scheduler/idle polling the
timer MMIO) with a repeating period, still running at the 12M
instruction mark, **zero faults, zero window overflow/underflow
exceptions taken**. The stream-function pointer table at
0x045451F0 is populated by the boot's own data initialisation (it is
initialised image data, file 0xA7900 — see
anc-audio-interface.md §1.2). Streams are NOT created at boot:
anc_init and stream_init are never called in 10M instructions.

**Registration path (static, proven):** stream functions register in
a static table of 16-byte `{id, 0, fnA, fnB}` records (image file
~0xA4740, RAM ~0x04542030); the ANC passthrough stream is id 0x89
with init = file 0x53368 and **process = file 0x53608** (XIP
0x08067608). Details and the process entry's decoded ctx layout are
in anc-audio-interface.md §1.2.

**Live invocation:** `XtensaCore.callLive` (and
`DspEndpoint.callDspFunctionLive` / `bootXtensa`) builds a CALL8
frame on the booted core without resetting it — debugger-style; the
interrupted context is abandoned, not resumed (documented in the
method). On the booted core:

- `anc_init` (0x08065130) executes **2,883 instructions** of real
  code — through the ANC config path (0x0803F4xx) and framework
  registration calls — then a jump from the OS-glue function at
  0x0427AEC4 lands on an **undecoded instruction at 0x0427AE38**
  (bytes `90 13 EB`). Furthest point, pinned by test.
- `stream_init` (0x08067368) executes through the table slot call
  (0x08067954) and the framework string/format layer, **past** the
  density site at 0x0468CE78 that used to stop it (identified and
  implemented as `l16ui.n`, below), through the string function's
  character-class loop, and now stops deeper in the same function's
  conversion tail at the still-unidentified **r=2 sub-opcode**
  (word 0x22BD) at **0x0468CF0D**. Furthest point, pinned by test.
- The per-frame **process entry** (0x08067608), driven via
  `callLive` with a deterministically constructed ctx (labelled as
  such: buffer bases at ctx+76/80/84 pointed at scratch RAM, shared
  offset at ctx+126 = 0), now executes its first callee
  (0x04684B30), the three port getters and the copy-helper call,
  and stops at the word **0x601514 at 0x0806764A** — MAC16 op0=4
  space (op2=6, op1=0), for which neither this core nor Ghidra's
  Sleigh has a constructor (possibly a HiFi-Mini 40-bit bundle
  start; unproven). Identifying it is the process entry's next
  unblock.

**The Airoha TIE density group — sub-opcode r=4 IDENTIFIED
(Task AA):** the op0=0xD space outside the stock assignments
(r=0 MOV.N; r=15 specials) is a vendor TIE group in which the
r field is a sub-opcode and s/t are the operands (~2,395 census
occurrences corpus-wide across all sub-opcodes; absent from the
stock density table, Ghidra's Sleigh, Capstone 6 and the open
decoders consulted, and no public Airoha/Cadence documentation of
the group was found). Sub-opcode **r=4 is a narrow halfword load,
zero-extended, no offset: `a_t = *(u16 *)(a_s)`** — implemented in
the core as `l16ui.n` (decode + semantics + load cycle class).
Proof, by cross-site constraint analysis over the in-function
sites (every alternative class fails at least one site):

- The ctx-accessor at 0x04684B30 is the structural twin of the
  l32i.n (word) and l8ui (byte) variants in the same generated
  accessor family (flag-selected offset, add, load, return a2);
  its offsets (118/114) are ≡2 mod 4, excluding a word load, and
  a2 must receive loaded data for the leaf getter to do anything.
- The string function at 0x0468CE50 computes the exact address of
  a 2-byte ctype-table entry (`addx2`: base + c×2) into a6, and
  the following `bany` tests a6 against mask 0x144 — bit 8 of the
  mask excludes a byte load, and any store or register-op leaves
  an address in a6, making the class test meaningless. Only a
  16-bit load from the exact address fits.
- Operand roles are pinned by s≠t sites: at file 0x468C and file
  0x4558 the s register is the one the preceding `add.n` computed
  as the address, and t is consumed afterwards as a value (a call
  argument) — so s = base, t = destination, matching the L32I.N
  field convention. The r field cannot be an immediate: at the
  accessor and string sites the address is already exact, so any
  r-derived offset would miss the field/entry.
- Dynamic confirmation on the booted core: `callLive` on
  0x04684B30 with sentinel halfwords 0x1111 at ctx+114 and 0x2222
  at ctx+118 returns **0x1111** — the loaded value at the
  flag-selected offset, not the address — and the process entry
  now runs through this callee on a constructed ctx.
- The two anchor sites are byte-identical in the S605 DSP0 (a
  different build of the same framework), confirming a fixed
  instruction encoding, not data.

Residual ambiguity, recorded honestly: zero-extension vs the
sign-extending variant (L16SI.N) is not discriminated by any
observed site (all loaded values are flags/counts/descriptors in
the unsigned domain, and the family's byte sibling is the
unsigned l8ui); zero-extension is implemented. A site that uses
an r=4-loaded value with bit 15 set in a sign-sensitive way would
settle it. The remaining sub-opcodes stay `dens?` and keep
faulting, per the fail-loud rule:

- **r=6** — strong hypothesis: the narrow halfword **store**
  counterpart (`*(u16 *)(a_s) = a_t`). The setter sibling
  0x04684B50 (guard field at ctx+112 ≥ arg, flag-selected offset
  118/114, value preset, bool return) and a field-clearing site
  at file 0x4558 fit no load reading. Not proven; not implemented.
- **r=2** — hypothesis: another narrow load (the DSO00 case-study
  stream and a sample-loop site at file 0x1C880 fit a load with
  destination t). Now the stream_init blocker (above). Not
  proven; not implemented.
- **r=8** — hypothesis: a narrow load, possibly sign-extending
  (sites in the buffer-processing function at file 0x4370 test
  the t register signed-ly afterwards). Not proven.
- **r=9** — **open**. A read-modify-write site at file 0xF07C
  excludes every load/store reading (neither field register
  holds an address there — both are the value being updated and
  the bits being set), so r=9 is likely a register operation or
  an op whose operands are not both in the s/t fields. The
  settling observation is a hardware differential on an r=9 site
  or an r=9 site inside a fully-symbolised function.
- r ∈ {3,5,7} sites exist in the census streams but are
  dominated by literal-pool/padding noise in the samples
  reviewed; no clean in-flow site was characterised.

The per-frame process entry is therefore executable up to its
kernel-setup word (above); the audio bridge keeps failing
honestly for the firmware processor (no modelled substitute),
with the current blockers named in its error.

**Regression gates:** the stock CM4 boot trace remains bit-identical
with the DSP attached; the emulator suite passes 154/154 including
the new tranche-8 boot/callLive tests; the two phase-1 tests that
expected the WITLB stop and the WAITI fault were updated to the new
behaviour. Task AA addendum: with `l16ui.n` implemented the suite
passes in full again (the stream_init pin moved to 0x0468CF0D, one
synthetic `l16ui.n` test added); the decoder differential is
unchanged on the Ghidra stream (85,107/85,183 mnemonic agreement —
the 75 `or`-vs-`mov` labelling mismatches predate Task AA and are
unaffected by it; size agreement stays 100%) and the main-image
death sites now classify 37 as `dens?` (5 of the former 42 were
r=4 sites, now decoded as `l16ui.n`).

## Verification

- **Decoder vs census:** `tools/xtensa_decode_check.ts` —
  at the tranche-8 gate, 85,182/85,183 main-image instructions
  agreed with Ghidra's decode (100% on size; the one mismatch was
  Ghidra's `mula.da.ll.ldinc` label on a constructor whose pcode
  implements dd semantics, which is what this core executes).
  Re-run at Task AA: 85,107/85,183 mnemonic agreement, size still
  100% — the delta is a pre-existing `or`-vs-`mov` labelling class
  (75 sites, core decodes OR where Ghidra canonicalises to MOV)
  that predates Task AA and is unaffected by the `l16ui.n` change
  (verified by re-running with the change disabled: identical
  result). Audio DSOs: 99.0–99.7% per module
  (tools/xtensa_decode_check_dsos.ts; residuals are Ghidra
  force-decodes of ELF header/data bytes). All 2,587 main-image
  death sites decode without throwing; 37 classify as `dens?`
  (42 before Task AA; the 5 reclassified were r=4 sites).
- **Execution vs Ghidra P-code:** `tools/pcode-diff/` — the setters
  w1 and w4 (guard set and clear) agree on stub arguments, stub hit
  counts/order, and return-value propagation: **3/3 cases**. Note the
  harness finding: stock Ghidra 11.4.2's PcodeEmulator **cannot
  execute Xtensa ENTRY at all** (its window userops are broken under
  the new framework); the harness supplies its own port of them, and
  the legacy EmulatorHelper silently mis-executes windowed code —
  neither stock engine is a usable oracle for windowed functions.
- **SoC regression:** the stock CM4 boot trace (instructions, cycles,
  final PC) is bit-identical with the DSP core attached; the full
  emulator suite passes (143/143) and the repo suite passes except
  the two known load-flaky protocol fake-timer tests (35/35
  standalone).

## Cycle model

MODELLED per-class costs in the DSP clock domain (loads/stores 2,
multiply/MAC16 2, divide 14, ENTRY/RETW 2, FP 3, else 1) — see
emulator/docs/timing-model.md §5 for the grading. Not silicon
measurements.

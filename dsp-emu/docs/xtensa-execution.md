# Route E — Xtensa execution, phase 1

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
| T3 (12) | density `.n` forms + `dens?` | implemented; `dens?` decodes (length 2, architectural) and faults on execution |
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

## Verification

- **Decoder vs census:** `tools/xtensa_decode_check.ts` —
  85,182/85,183 main-image instructions agree with Ghidra's decode
  (100% on size; the one mismatch is Ghidra's `mula.da.ll.ldinc`
  label on a constructor whose pcode implements dd semantics, which
  is what this core executes). Audio DSOs: 99.0–99.7% per module
  (tools/xtensa_decode_check_dsos.ts; residuals are Ghidra
  force-decodes of ELF header/data bytes). All 2,587 main-image
  death sites decode without throwing; 42 classify as `dens?`.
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

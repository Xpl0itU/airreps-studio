# Fail-faithful fault model — AB1571AM emulator

The emulator must fail exactly where the hardware fails, never
silently succeed: a "successful" run that real hardware would have
crashed on is an emulator bug. This document is the failure-semantics
spec; implementation lives in cm4.ts (core) and machine.ts (SoC),
tests in cm4.test.ts.

## CPU faults

| Condition | Emulator behaviour | Evidence grade |
|---|---|---|
| Undefined / unimplemented instruction | UsageFault (exc 6) in boot mode; thrown `UndefinedInstruction` in bench/test mode | ARM TRM (public) |
| Unmapped instruction fetch | MemFault (exc 4) / thrown `BusFault("mem")` | ARM TRM |
| Unmapped data read/write | BusFault (exc 5) / thrown `BusFault("bus")` | ARM TRM (precise bus error model) |
| Execute from MMIO/unmapped (XN-equivalent) | MemFault via the fetch path | ARM TRM |
| Unaligned word/halfword access | Permitted when CCR.UNALIGN_TRP = 0 (as the real M4); UsageFault when the firmware sets UNALIGN_TRP (machine wires CCR writes to the core) | ARM TRM + firmware config (CCR is firmware-written at runtime) |
| Unaligned LDM/STM/LDRD/STRD base | UsageFault regardless of UNALIGN_TRP | ARM TRM |
| Divide by zero (SDIV/UDIV) | Result 0 when CCR.DIV_0_TRP = 0; UsageFault when set — the machine tracks the CCR value the firmware writes | ARM TRM + firmware config |
| Stack overflow into unmapped space | The push/store access itself BusFaults (no synthetic check needed — SP is just an address) | ARM TRM |
| Fault inside a configurable fault handler (exc 4–6) | Escalates to HardFault (exc 3), HFSR.FORCED set | ARM TRM |
| Fault inside HardFault | **Lockup**: core halts with `faultInfo = "LOCKUP: ..."`, matching the hardware lockup state (only reset exits it) | ARM TRM |
| BKPT | Halts as a breakpoint stop (debug semantics) | ARM TRM |

Mode split: with `faultsAsExceptions` (boot/SoC runs) faults enter the
firmware's own handlers through VTOR, and CFSR/HFSR/MMFAR/BFAR shadow
registers are updated in the PPB model. Without it (benchmarks, unit
tests) the same conditions throw, so a benchmark can never silently
report cycles for an execution the hardware would have faulted on.

Simplification, stated plainly: 16-bit LDM/STM go through the word
accessors, so an unaligned 16-bit LDM base faults only when
UNALIGN_TRP is set (the 32-bit forms always fault). One instruction
class differs from the strictest reading; it is listed here rather
than hidden.

## System-level failures

- **AIRCR SYSRESETREQ** (with the 0x05FA key): the machine sets
  `resetRequested`; the SoC/CLI reports a reset stop. A write with a
  wrong key is ignored, as on hardware.
- **Watchdog**: the service mechanism is implemented (deadline in
  cycles, pet-address set, expiry → reset request + fault event) but
  the watchdog's register base is **UNKNOWN** from firmware evidence,
  so it is never armed by default — inventing a base would be a
  fiction, and an unarmed watchdog fails open exactly as documented
  here rather than silently.
- **Peripheral misuse**: writes to read-only-ish PPB fields are
  masked to their writable bits (e.g. SysTick CTRL, AIRCR key);
  generic MMIO is store-and-return with an access log (a functional
  stub — timing-model §4 lists this as a known accuracy limit, not a
  fault source).

## Audio path

A frame that misses its deliverability deadline does not produce a
silently late result: the measurement harness (audioBridge.ts)
**drops** the frame's anti-noise (DAC underrun/repeat behaviour is
the hardware artefact class for a missed audio deadline; the exact
underrun behaviour of this codec path is UNKNOWN, so the bridge
models the drop and reports the overrun count in modelled cycles —
docs/timing-model.md §7, docs/audio-bridge.md).

## Storage / FOTA (boot path)

`Ab1571Machine.loadImage` rejects, before any execution:
- bad package header SHA-256 (thrown by the verified parser),
- non-AB157x package layout / wrong target chip,
- raw size mismatch against the package's mover layout,
- any segment whose SHA-256 does not match the package digest
  (`BootRejected`, naming the segment indices).

These mirror the rejections the Studio flasher path and the
on-device parser perform (the parser side is FIRMWARE-PROVEN via the
package format itself; the golden FOTA tests cover the parser).
Corrupting one byte inside the CM4 segment is covered by a test.

## Tests

cm4.test.ts asserts: divide-by-zero in both CCR configurations,
unmapped access raising BusFault, undefined instruction throwing in
bench mode and entering the UsageFault handler in boot mode,
corrupted-image rejection, and the SoC deadline accounting
(on-time vs overrun). Escalation and lockup are exercised by the
stock boot run (the 0x00800000 read at ~60.5M cycles escalates
exactly this way — see the Task M report).

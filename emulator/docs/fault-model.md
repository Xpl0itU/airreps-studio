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

## The boot wall was two decoder bugs, not a peripheral (Task AH)

The stock boot's long-standing stop — a read of unmapped 0x00800000
at ~60.5M cycles, escalating to lockup — was traced in Task AH and
was **not** a peripheral wall. Two fitted-decoder bugs in cm4.ts
combined to produce it:

1. **B.W T4 misdecoded as B.W T3.** The branch block discriminated
   T3 (conditional) from T4 (unconditional) on hw0[9:6] < 0xE; in T4
   those bits are imm10[9:6], so ~1,530 T4 sites in the CM4 image
   were decoded as conditional branches to the T3-form target (or
   dropped when the coincidental "condition" failed). The fatal
   instance is the memset tail-branch at 0x081DF5AA (`F087 B809`):
   decoded as B.W CS to +0x7012 it landed in the NVDM literal pool
   at 0x081E65C0, whose words execute as CBZ/CBNZ halfwords that
   skip into the middle of the register-item function at
   0x081E65E8, which calls strlen(r1) with r1 = 0 (the memset value
   argument). strlen(0) then walked the low flash alias — all 0xFF
   in this memory model — until it crossed into unmapped
   0x00800000 and BusFaulted; the firmware's own fault path then
   faulted and locked up. The architectural discriminator is
   hw1[15:12] (1111 = BL, 1011 = T4, 1010 = T3); the decode now
   uses it, and any other hw1[15:12] in that group throws
   `UndefinedInstruction` instead of falling into the DP-immediate
   decode. Pinned by a synthetic test executing the exact
   0x081DF5AA encoding under both carry states.
2. **TBB/TBH never matched.** The TBB check compared
   `(hw1 & 0xFFE0) === 0`; TBB's hw1 is `1111 0000 000x Rm`, so the
   compare value is 0xF000. Every TBB fell into the LDRD/STRD
   decode and raised a spurious "unaligned multi-word access"
   UsageFault — visible once bug 1 was fixed, at the switch
   dispatcher at RAM 0x04001CFA (flash 0x08344522). Also pinned by
   a synthetic test.

With both fixed, the boot runs fault-free through RTOS start; the
first genuine peripheral interactions it then reaches are modelled
in peripherals.ts (GPT counter 0xA2130218, engine busy bit
0xA21E0038 — see timing-model.md §4 item 6 and peripherals.ts for
the code evidence and grades).

**Current furthest point (pinned by test):** at instruction
50,725,665 (~104.7M cycles, ~503 ms modelled) the boot halts with
`BX/BLX to non-Thumb address 0xEBDF6864 at 0x04024278`. Traced
cause: a message/list path (writer STM at RAM 0x04003880, called
from the list-walk at RAM 0x04003961) initialises a record
{0x04024330, 0x040242A4, 0xC, callback 0x04003961, next} over the
RAM-segment veneer at 0x04024260 — scatter-copied there from flash
0x08366A88 and verified intact after the pre-main copy — and a
later BL through that veneer (from RAM 0x04001BF0) executes the
record as code. The record address is computed at runtime (no
initialised image word points at it, and the list context at
0x14240554 does not hold it); which runtime value produces the
colliding address — i.e. what hardware state our models still
serve differently — is the open question that gates further boot
progress. It is a wall in the open, not papered over: no model
was bent to step around it.

## Tests

cm4.test.ts asserts: divide-by-zero in both CCR configurations,
unmapped access raising BusFault, undefined instruction throwing in
bench mode and entering the UsageFault handler in boot mode,
corrupted-image rejection, the SoC deadline accounting
(on-time vs overrun), the two Task AH decoder regressions above
(synthetic), a 70M-cycle fault-free boot with the engine block in
use, and the pinned furthest point. Escalation and lockup remain
exercised by the fault-injection tests; the stock boot no longer
reaches them (see the Task AH section above).

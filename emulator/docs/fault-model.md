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
`BX/BLX to non-Thumb address 0xEBDF6864 at 0x04024278`. Task AH
traced the immediate cause to a "record"
{0x04024330, 0x040242A4, 0xC, callback 0x04003961} appearing over
the RAM-segment veneer at 0x04024260 — scatter-copied there from
flash 0x08366A88 and verified intact after the pre-main copy — and
a later BL through that veneer (from RAM 0x04001BF0) executing it
as code. Task AH2 resolved the provenance; see the next section.

## The veneer collision was a runaway fatal-assert recursion (Task AH2)

AH2 instrumented the machine with permanent watchpoint/breakpoint
tooling (`addWatch`/`addBreak` in machine.ts, with per-spec limits
and core-state predicates, covered by tests in cm4.test.ts) and
traced the collision to its first value. The answer, in order:

1. **There is no record, and no allocator is involved.** The bytes
   over the veneer are the `PUSH {r4, r5, r6, lr}` at RAM
   0x04003880 — the entry of a send function in the RAM-resident
   host-interface code — saving its caller's registers
   {0x04024330, 0x040242A4, 0xC, lr = 0x04003961}. The "STM record
   writer" at 0x040037DC is likewise a function-entry
   `STMDB sp!, {r4..r8, lr}`. Both are ordinary stack pushes.
2. **The veneer segment is correctly placed and sized.** The
   16-byte long-branch veneers at 0x04024200.. (targets include
   0x081D0EB9 at 0x04024260 and the constant-1 stub 0x081E4960 at
   0x040242A0) are intact until the stack reaches them. Nothing
   writes the segment between the pre-main scatter copy
   (~instruction 517K) and instruction ~50.44M.
3. **What moves is the main stack.** The firmware runs everything
   on MSP (PSP stays 0). The send path's entry SP descends
   linearly from 0x0402FE80 (instruction ~1.07M) to 0x04024248 —
   a total of 0xBC38 bytes — because the firmware's fatal-assert
   handler at flash 0x08267E20 (arguments: format, file, line)
   **recurses without unwinding**: it is entered exactly 343
   times, each entry exactly 140 bytes deeper than the last
   (343 levels account for 0xBB30 of the descent; the remainder is
   the final send chain). Its recoverable exit (the tail-call at
   0x08267E34) is taken zero times. The handler's dump routine
   (0x081E55F2) re-enters the handler from its own subtree before
   returning, every level.
4. **The first assert** fires at instruction 1,075,079 from the
   RAM2-resident BT host-interface module (return address
   0x14205A1D, line argument 1098; its format/file strings live in
   the 0x0600xxxx window — the BT subsystem's string space, not
   part of the FOTA image and not yet modelled). The dump routine
   then asserts again at line 501 (from 0x081D110E, inside
   0x081D10BC) and that second assert is the one that recurses.
   Both asserts pass through the firmware's log/fatal gating
   queries (0x08309770 in the CM4 domain, 0x14206940/0x14206C80
   in the RAM2 module), which in this model return the "fatal"
   branch where real hardware — with a live BT controller behind
   the interface — takes the logging path and continues.
5. **The endgame is mechanical:** at level 343 the stack reaches
   the veneer segment; the send function's PUSH at instruction
   50,725,623 overwrites the veneer at 0x04024260, and 28
   instructions later the link state machine at RAM 0x04001BF0
   calls through it and executes the saved registers as code.

So the collision is neither a memory-model sizing error nor
genuine product behaviour: on hardware the first assert would be
handled (and, if truly fatal, the handler's own tail — crash
record, a deliberate store to 0xFFFFFFF1, and a spin — would end
the boot in the open, not eat the stack). The recursion happens
because the dump path's logging reaches the same not-yet-modelled
lower BT interface that produced the first assert. Resolving the
wall therefore needs no model bending: model the lower
host/controller interface (the gating queries first) well enough
that the assert path is not taken, and the stack never descends.
That is the Step 2 work; the furthest point stays pinned here
until it moves.

## Tests

cm4.test.ts asserts: divide-by-zero in both CCR configurations,
unmapped access raising BusFault, undefined instruction throwing in
bench mode and entering the UsageFault handler in boot mode,
corrupted-image rejection, the SoC deadline accounting
(on-time vs overrun), the two Task AH decoder regressions above
(synthetic), a 70M-cycle fault-free boot with the engine block in
use, the pinned furthest point (including the Task AH2 assert
handler count of 343), and the watchpoint/breakpoint debug
tooling (scatter-copy watch hits; the first fatal-assert entry's
instruction, return address and line argument). Escalation and lockup remain
exercised by the fault-injection tests; the stock boot no longer
reaches them (see the Task AH section above).

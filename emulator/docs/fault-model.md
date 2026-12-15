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

> Task AH3 note: this section's provenance was itself an
> emulator artifact — the recursion it describes is real, but
> the assert that started it was manufactured by a decoder bug.
> See "The AH2 wall was spurious" below; this section is kept as
> the record of the AH2-era trajectory.

## The AH2 wall was spurious — seven more decoder bugs (Task AH3)

The Step 2 investigation reversed the AH2 conclusion. The first
"fatal assert" (RAM2 module, line 1098, insn 1,075,079) never
happens on a correctly-decoded core: the RAM2 registry wrapper at
0x142059FC returns through `ldr pc, [sp], #4`, and the core's
PLD early-return also fired for the imm8 pre/post-indexed family,
silently dropping that load and its writeback. Execution fell
through the epilogue into the wrapper's literal pool and a malloc
body, and re-entered the wrapper's assert path with r0 = 0. The
343-entry recursion, the stack descent and the veneer collision
were all downstream of that one dropped load. Six further latent
decoder bugs were found and fixed on the way through the boot,
each pinned by a synthetic test in cm4.test.ts:

1. PLD no-op applied to the imm8 load family (above): restricted
   to the imm12/literal family, where Rt = 1111 is a prefetch.
2. Non-S ADD/SUB flag clobber: the ADD-family helpers always write
   N/Z/C/V. A non-S `add.w` between `ands.w` and its `bne` (the
   bounded log-buffer walk at flash 0x081CE3A4) destroyed the Z
   the branch reads; the loop overran into unmapped 0x04030001.
   Non-S ADD-family ops now snapshot/restore the flags.
3. B.W discrimination on hw1[15:12] only recognised (J1,J2) ∈
   {(1,1),(0,0)}: a T3 with J1=J2=0 threw UndefinedInstruction and
   a T4 with J1=J2=0 decoded as conditional T3. Discrimination is
   now on hw1[15:14]+hw1[12]; in T3 the offset takes I1=J1, I2=J2
   directly (the NOT(J^S) rule is BL/T4-only), verified against
   GNU as/objdump (F000 80E5 → +0x1CA, F000 A8E5 → +0xC01CA).
4. The 0xF300 bitfield group was shadowed by the branch/
   DP-immediate block (hw0 mask 0xF000..0xF7FF): every
   BFI/SBFX/UBFX/SSAT/USAT with hw1[15]=0 executed as a
   DP-immediate op (`bfi` F368 6318 ran as SBC), scrambling the
   clock-config writes at RAM 0x040011D6..0x040011F2. The group
   now dispatches first (MRS/MSR/barrier encodings excluded to
   the branch block), and its internal discriminator is hw0[7:4]
   per assembler ground truth (SSAT = 0x0|type, USAT = 0x8|type,
   SBFX = 0x4, BFI/BFC = 0x6, UBFX = 0xC) — the previous
   (hw0>>6)&3 grouping conflated SBFX and BFI.
5. The VFP dispatch mask (0xFE00) excluded the whole 0xEExx
   data-processing page: VMOV/VMUL/VDIV/VCVT/VCMP/VMRS all threw
   UndefinedInstruction. Mask is now 0xFC00; VDIV (0xEEC_) and
   VCVT integer↔single (0xEEB8 / 0xEEFC / 0xEEFD) were fitted
   against assembler ground truth, VADD/VSUB corrected (one
   0xEE3_ page, hw1 bit6 selects sub), and VMOV-single's
   direction is hw0 bit4 (reading bit8 made `vmov r0, s15`
   overwrite s15 with r0).
6. In the 0xFA00 group, the shift-by-register branch (sub ∈
   {0,2,4,6}) also claimed the sign/zero extends, which encode
   Rn = 1111: `sxth.w ip, r4` (FA0F FC84) executed as
   `lsl.w ip, pc, r4`, leaving ip = the instruction's own
   address; the next table load through [r5, ip, lsl #2] read
   unmapped 0xC27FACA8. Shifts now require Rn ≠ 15, extends
   Rn = 15, and SEL is handled inside the fixed-field block.
7. VPUSH (0xED2D) matched the VLDR/VSTR mask and decoded as a
   load — no stack movement — while VPOP (0xECBD) popped for
   real: an 8-byte imbalance per call that overwrote the RAM
   float helper's saved LR with 0 and sent its epilogue
   `ldr pc, [sp], #4` to address 0. VPUSH/VPOP now match first.

With correct decoding the boot needs NO new peripheral model for
the 0xA2020000 clock block: its +0x404 lock bit (bit 7) is
software-cleared by the configuring function's own BFI writes,
and the poll at RAM 0x0400122E exits on its first pass. The block
stays store-and-return; the earlier "stuck poll" was bug 4's
scrambled values, not a hardware contract.

## Step 2a — what arms the log gates (evidence-traced)

The level table (RAM2 0x0428FCDC, s8, module×4 stride) is queried
via RAM 0x040019F8 (module > 1 → −1); the assert handler's gate
(flash 0x081E4F7A) treats an assert as recoverable iff
query(0) == 4. The table's context block (RAM2 0x0428FCC0) is
zeroed early from platform_init's log-init subtree. The setters:
flash 0x081D0528 (module 0 only, writes the level) is called from
the power-state function (0x081E1108: levels 3 and 2), from main's
tail (level 2) and from platform_init (level 1) — none of those
arms 4. The arming write (0, 4) is made by the RAM-resident host
stack's own init: sysram function 0x04000120 calls, as its fourth
step, veneer 0x4023960 → flash 0x081D0528 with (0, 4)
(observed at insn 1,237,145, lr 0x04000145, on the RAM2 stack).
The second setter (flash 0x081D053C, sets the level to 1 and
configures MMIO for module 1) is called only from the CCNI send
funnel's first-call init (flash 0x081D9326). So on hardware the
host stack arms its own log gate during its init; no NVDM load
and no controller-side write is involved.

## Step 2b — the lower interface is the RAM-resident host stack

The "lower BT host/controller interface" is not an external
transport: there is no HCI framing anywhere on this path. The
AB1571AM runs a split stack on the one CM4 — the flash-resident
application talks to a RAM-resident host stack (copied into
sysram by the movers) through:

- flash veneers into RAM functions (and sysram veneers back into
  flash helpers — the channel cluster below uses both);
- a channel/credit API: flash cluster 0x081D0B48–0x081D11xx
  (per-channel structs, a register-wait at 0x081D0BFC, credit
  getters at 0x081D0BD8) plus the RAM send state machine at
  0x04001A0C, which builds 36-byte messages and posts them per
  channel type (r0 ≤ 2);
- shared state in RAM2: the channel table at 0x1420979C
  (142-byte stride; byte 0 & 3 is the channel state, 1 = ready)
  and the log-level table above;
- configuration blocks read as data: 0xA2080000 (the table at
  +0x98 is expanded by the flash function at 0x081DEAC0) and the
  0xA2020000 clock block.

All of it already executes in the emulator; no permissive stub
was added. The firmware exercises the interface observably:
engine-block programming (0xA21E0000, ~1,000 busy-bit polls),
GPT0/GPT1/GPT2 configuration, clock configuration, and the
channel send itself.

## Step 2c — new furthest point: a genuine assert, ~600 insns early

The boot now reaches BT-stack bring-up. The flash channel-send
wrapper (0x081D10BC, entered insn 1,092,128 from a sysram-stack
task) retries the type-2 send 61 times; the channel is not ready
because the sysram host init (0x04000120, an RTOS task entry —
the trampoline at sysram 0x04000240 calls it on task start) has
not run yet. The wrapper asserts at insn 1,236,537 (line 501,
format/file in the 0x0600xxxx string window, lr 0x081D110F).
The init runs at insn 1,236,910 and arms level 4 at 1,237,145 —
~600 instructions too late — so the handler takes its fatal
path: crash record to RAM2 0x14240558, deliberate store to
0xFFFFFFF1 (cycle 2,155,763; the run's only fault event), and
the UsageFault handler parks in its RAM delay loop for the rest
of the 120M-cycle budget (54,802,457 instructions, no lockup).
After the init has run, the type-2 channel state byte reads 1
(ready), so the assert is an ordering/timing exposure, not a
missing interface behaviour: on hardware the send's waits are
real time (61 attempts × 10 ms-class waits) and the init task
completes inside them. The settling evidence for any fix is
therefore in the RTOS scheduling/timing model (task-start
ordering and wait durations), NOT in a channel stub — the
channel must not be force-readied. Phase 2 (virtual host /
connection lifecycle) has not begun: the boot has not yet
crossed BT-stack initialisation proper.

## The AH3 wall was a missing peripheral contract half (Task AH4)

AH3's verdict — an ordering/timing exposure — was the best
reading of the evidence then available, and it was wrong about
the mechanism. Task AH4 traced the send path end to end and the
wall dissolved into a peripheral-model gap of the AH class:

**Step 1 — the wait/timing characterisation.** The send wrapper
(flash 0x081D10BC) has NO delay in its retry loop. Each attempt
runs the RAM send (0x04001A0C) in full: the channel state check
passes from the start (the AH3 framing's "channel not ready"
was wrong — the state byte was never the blocker), both
register-waits succeed (the second genuinely waits out the
engine busy bit), the message posts — and the attempt then
fails at the CREDIT check (flash 0x081D08B4) and returns −4
via the cleanup path (RAM 0x04001BDC), 61 times out of 61.
Per-attempt cost: 2,364 instructions / 4,899 cycles; the 61
attempts together ≈1.44 ms of modelled time — there are no
"10 ms-class waits" (the register-wait's timeout argument is
10000 GPT-counter units, chunked by 100; see timing-model.md).
No RTOS scheduling change was needed or made: everything on
this path runs on MSP stacks (psp = 0 at every hit), no SysTick
register is ever written, and the init task was never starved
of time — the send simply could not succeed, so only the
crash ever yielded the context.

**The missing half.** The credit check for channel type 2
reads the engine block's +0x0C register: bit 8 set → −3,
bit 16 set → −2, value == 1 → 0 (credit), else −4. The only
firmware writer of +0x0C is the channel dispatcher's op 1,
which writes the command 0x00010101 once per attempt — whose
bit 8 then makes every credit check return −3 (the RAM send's
outer failure surfaces as −4). A full-boot census proves no
firmware code ever writes 1 (or anything but the command) to
+0x0C: +0x0C is a command/status pair, and the success value
is posted by the engine itself when the operation completes —
the same completion event the AH model already posted for the
+0x38 busy bit, whose status half AH's model lacked. Modelled
as such (peripherals.ts model 3): the send now succeeds on its
first attempt (wrapper returns 0 at insn 1,093,786), the
assert never fires, and the boot proceeds. This is not a
force-ready: the channel state, the credit arithmetic and all
firmware logic are untouched; the engine model gained the
second half of its own firmware-proven contract.

**Three more completion contracts of the same class** fell in
sequence as the boot advanced, each proven by a full access
census before modelling (peripherals.ts models 4–6):
the CKSYS clock-switch busy bits at 0xA2020250 (bits
0/8/16/24, set by the four sibling switch functions and polled
until hardware clears them); the subsystem block family at
0xA0040000/0xA0050000/0xA0060000 (commit helper at flash
0x081CC1CA polls status +0x28 bit 5, a register no firmware
code writes); and the upload/control block at 0xA2110000
(the boot uploads a program through its +0x330/+0x334 ports,
issues commands at +0x318, then polls status +0x9E4 bit 9 —
again read only by the poll, never written). All latencies
are MODELLED at 10 µs; no code path measures them, it only
polls for completion.

**One more decoder defect class (the tenth).** Past the
upload poll, the boot faulted on `vcvt.f32.u32 s13, s15`
(EEF8 6A67) in a percentage helper (flash 0x081E19A8). AH3's
VFP patterns were fitted to instances and embedded hw0 bit 6
— the destination register's low bit — in the matched values:
VCVT int→float matched only even destinations (0xEEB8),
float→int only odd ones (0xEEFC/0xEEFD), VDIV's base was an
odd-destination instance (0xEEC0 for base 0xEE80), and
VMUL/VADD/VCMP had the mirror-image gaps. The assembler matrix
(s0/s7/s8/s13/s14/s15/s16/s31 across the family) now grounds
the matches: the opcode comparisons mask bit 6 (and, for the
arithmetic group, the Vn nibble). Synthetic regressions pin
each previously-faulting form. The tightened VCMP match also
stops swallowing the unfitted VCVT float↔float forms
(0xEEB7/0xEEF7), which now fault honestly if reached.

**Step 2 — BT-stack initialisation is crossed.** With the
send succeeding, bring-up completes its synchronous work
(nine type-2 sends, all successful), the scheduler's
context-restore trampoline (sysram 0x04000240) runs at insn
1,428,346 in the ordinary course, the sysram host-init task
(0x04000120) starts at insn 1,428,386 on its RAM2 stack, and
it arms log level 4 at insn 1,428,696 (setter 0x081D0528 from
lr 0x04000145) — the arming AH3 saw land ~600 instructions
after a fatal assert now lands with no assert anywhere in
the run.

**New furthest point — a corpus gap, not a model defect.**
Immediately before the init slice, a bring-up routine builds
a sorted index over a resource table in flash phys
[0, 0xFF0): 85 records of 0x30 bytes terminated by a record
whose first words are the magics 0x4D4D5544 / 0x444E4559
("DUMMYEND"), scanned and indexed by the function at flash
0x081E5AD0 (descriptor in sysram 0x04024694; index array in
RAM2 at 0x1420B610). That region lies below every mover
destination (the first is 0x14000) and is contained in NO
package in the corpus — a full-corpus search for the
terminator magic finds nothing — so in the model it reads
back as erased flash and every record key is 0xFFFFFFFF.
The binary search over that index (flash 0x081E5A68, entered
insn 1,428,164 with key 3 from lr 0x081E5C03) then loses its
invariant: with every key greater than the sought key, the
high bound collapses to −1, the loop-head unsigned check
cannot exit, the midpoint diverges, and the probe load at
0x081E5A82 reads 0x1C20B608 (cycle 2,616,361) — a MemManage
fault. (The search's compare/IT machinery was verified
correct in isolation; the divergence is in the data, not the
core.) The handler's path passes through the trampoline,
gives the host-init task its slice (above), and then parks
in its RAM delay loop (pc in [0x04000A60, 0x04000A80),
ipsr 5, on the init task's stack) for the rest of the
120M-cycle budget: 54,784,592 instructions, no lockup, zero
assert entries, exactly one fault event. **Settling
evidence:** a dump of flash phys [0, 0x14000) from a real
AB1571AM device — the table at [0, 0xFF0) specifically. With
those bytes mapped at XIP 0x08000000 the index build and
search can be re-run and the boot followed past this point.
Phase 2 (virtual host / connection lifecycle) therefore
still has not begun — there is as yet no running BT stack
for a host to connect to — but the Phase 3 instrumentation
is armed and ready (emulator/phase3-instrument.ts: the three
RHOS/AWS suspects at 0x081FA390 / 0x082966B8 / 0x082954DC,
addresses re-verified against the image and decomp/names.json;
all counts are 0 today because the boot parks first).

**Addendum (boot-region dossier, 2026-12-13).** A static census
of the registry code (docs/boot-region-dossier.md) verifies the
AH4 claims above — table geometry, descriptor at 0x04024694,
search at 0x081E5A68, key 3 from the get_base wrapper, corpus
absence — with two refinements. (1) The scanning function's
entry is 0x081E5AC8; 0x081E5AD0 above is its third instruction.
"85 records" is the slot count: at most 84 data records plus
the terminator. (2) Statically, erased flash does not make the
*builder* diverge: it counts 85 pseudo-records, builds the
index, detects duplicate keys (all 0xFFFFFFFF), and returns
−5 with the built flag clear; the subsequent search for key 3
then returns −3 and reaches the get_base wrapper's assert
path. The divergent search observed in the AH4 trace therefore
reflects the model's descriptor state at that point in the
run rather than the table format. This is pinned as a
re-check item for the source-reconstruction landing: with the
reconstructed region mapped, the boot trace must show the
build returning 0 and search(3) found, and the erased-flash
run should be re-examined against the −5/−3 prediction. The
settling evidence is unchanged.

**Addendum (Task AU, 2026-12-13) — the re-check is closed,
and the furthest point has moved.** The dump was taken (the
maintainer's S865 bud, Studio dump button) and the region was
rebuilt from source (docs/boot-region-dossier.md §9); the
machine maps the build output via `setBootRegion()` (default
null = the erased behaviour pinned above, unchanged).

*Re-check resolution.* A descriptor watchpoint on the erased
run shows the descriptor at 0x04024694, at the moment
search(3) is entered (insn 1,428,164), reading: built flag
**0**, count **0x55 (85)**, index pointer **0x1420B610**,
registered-key pointer/count 0. The builder therefore DID
fail exactly as the static analysis predicted — it inserted
all 85 pseudo-records (the count field walks 0→85 across
insns ~1,069,638–1,071,633), detected the duplicate keys and
returned −5 — but the −5 path clears only the built flag and
the registered-key pointer; it leaves count=85 and a valid
index pointer behind, and the consumer path that calls
get_base(3) does not gate on the built flag (nor does the
wrapper chain check the build's return). The search then ran
over the 85-entry all-0xFFFFFFFF index and diverged to the
0x1C20B608 probe. Static prediction and dynamic trace were
both right; the divergence is a latent firmware robustness
bug that fires only when the table is absent — on hardware
the table exists, so it never fires there.

*Mapped configuration (pinned in bootregion.test.ts).* With
the source-built region mapped: build_index returns 0
(descriptor: built=1, count=11, index 0x1420B610,
registered-key array 0x083222E4, count 6); search(3) runs
twice — get_base at insn 1,421,852 (lr 0x081E5C03), get_size
at 1,421,899 (lr 0x081E5C2B) — both found, no fault; the nine
type-2 channel sends complete; **zero fault events, zero
assert entries** over the full 120M-cycle budget (verified
again over 240M cycles). The boot no longer parks in the
MemManage handler. Its new furthest point is a **status
poll**: after ~15.1M instructions the boot settles into the
sysram loop whose body at 0x04001696 reads MMIO
**0xA0070044** every iteration (sampled pc 0x0400169C,
ipsr 0 — thread mode), advancing at a steady 15,000,000
instructions per 30M cycles for the rest of the budget. The
log-level byte stays 1 and the sysram host-init task
(0x04000120) is never entered in this configuration — under
erased flash it ran only because the fault-handler path
scheduled it; with the table present, bring-up reaches this
poll first and waits on a condition the peripheral models do
not yet post. Characterising the 0xA0070044 contract (which
peripheral block 0xA0070000 is, which bit the loop tests,
what hardware event posts it) is the next fidelity item, of
the same class as the AH4 completion contracts: it must be
read off the firmware's checks before any model is written,
not guessed. The Phase-3 instrument, re-run on the mapped
configuration, reports channel_send_wrapper 9 and zero hits
on all three RHOS/AWS suspects — no connection lifecycle
exists yet for them to fire on, but the wall in front of it
is now this poll, not the registry.

**Addendum (Task AZ, 2026-12-13) — the 0xA0070044 contract is
characterised and modelled; host-init is reached; the furthest
point is now a fault-handler park.** The poll AU left behind is
the start helper (sysram 0x0400168C) of the RAM-resident BT host
stack's engine driver, running operations through the block at
0xA0070000 (data window +0x800, length +0x10, selector +0x14).
The contract, read off the code: start writes the request field
of +0x44 (bits [25:24]) and polls until the acknowledge field
(bits [28:27]) reads back equal, then polls +0x44 bit 13 and
+0x08 bit 8; stop (sysram 0x040016CC) clears +0x00 bits 28/2/4,
polls +0x00 bit 1 clear, clears bit 3, withdraws the request and
polls the acknowledge back to zero; a finalise helper (sysram
0x04001714), called after every operation, commits +0x00 bits
2+3 and polls +0x00 bit 1 set / bit 0 clear. The census behind
the model: the block base literal (0xA0070000) sits in 46
literal pools across the bootloader, the flash app, sysram and
RAM2, and every referencing function was classified — no
firmware write in any image posts the acknowledge field,
+0x44 bit 13, +0x08 bit 8 or +0x00 bit 1 (the only other +0x44
writer is a flash configuration function owning field [20:18];
the only +0x08 writers are the bootloader's, pre-app; the
bootloader's apparent +0x44 store is to 0xA0040044, a different
block). They are the block's own completion status, so
peripherals.ts model 7 posts them following the firmware-owned
state (acknowledge follows request, the done bits latch with
the first acknowledge, +0x00 bit 1 follows the commit bit),
10 µs MODELLED latency, hardware-owned positions masked out of
the stored value. In the trace the +0x44 poll exits after 261
iterations and the whole operation — start, finalise, stop —
completes **twice**.

The wall immediately behind it was the same family in another
register file: host-init's start path calls the second wait
service (sysram 0x04000988), whose delay loop (sysram
0x04000A66) spins on the **second GPT block's counter**
(0xA2130418) — unmodelled, it read back as the generic store's
0, and even the service's zero-tick delay (its argument 1 ms
converts to 32 ticks via the helper at sysram 0x040009F0,
arg × 32768/1000 — which also proves the counters' unit domain
is 32.768 kHz) requires the counter to advance once. Model 1
now covers both blocks' counters. The erased configuration's
AH4 park turns out to have been this same counter: the
MemManage handler's delay is a block-1 delay, so the erased
run's end state moved too (re-pinned in cm4.test.ts: the delay
completes and the handler reaches its WFI park).

*New furthest point (both configurations).* Bring-up now
reaches the sysram host-init task in the ordinary course — one
entry, log level armed to 4 — and performs eight registry
searches in the mapped configuration. The boot then ends at
the firmware's fault-handler park: in the mapped configuration
a fetch at **address 0x50** in the host-init start path (flash
0x081E60AD → RAM2 object constructor 0x14204978 → calloc
(RAM2 0x142047A0) → the sysram heap allocator at 0x04002514,
on its first-call path) raises a UsageFault at insn 2,592,165;
the handler dispatches host-init on a fresh stack and the
trajectory ends halted in WFI at flash 0x082676D0 in the
UsageFault context (ipsr 6) at instruction 2,602,848 (cycle
5,310,597), the run's single fault event and zero asserts. In
the erased configuration the same park is reached through the
registry MemManage fault (ipsr 5) at instruction 1,439,079.
The allocator veneer is exonerated (its live literal is the
allocator's sysram address, 0x04002515); what exactly in the
allocator's first-call path — its lock call (sysram 0x04000680)
or the heap-state initialisation — branches to 0x50 is NOT
settled: the settling observation is a single-step trace of
the ~40 instructions from calloc's entry, which needs a ring-
buffer instruction trace in the core (the breakpoint snapshots
bound the window but do not resolve the branch). This wall is
not an MMIO completion contract, so nothing was modelled for
it. The Phase-3 instrument on the mapped configuration now
reports host_init_entry 1, channel_send_wrapper 9, all three
RHOS/AWS suspects still 0 — the connection lifecycle is still
ahead, behind this park.

**Addendum (Task BI, 2026-12-13) — the 0x50 fetch is an
emulator defect (CMN misdecoded as a PC write); fixed. The
AZ addendum's open question is settled, against both of its
candidates: neither the allocator's lock call nor its
heap-state initialisation was ever reached — the branch to
0x50 happens inside calloc itself, eleven instructions after
its entry, before it ever calls the allocator.** The
settling observation AZ named now exists: `Cm4Core` grew a
ring-buffer instruction trace (`startTrace(capacity)` /
`stopTrace()` / `traceEntries()`, `emulator/cm4.ts`). Each
entry records the instruction address, its raw encoding and a
pre-execution snapshot of r0–r12, sp and lr, with `insn`
counted exactly as the machine's breakpoint hits count, so
trace entries and break hits interleave. Recording happens
before the fetch, so a faulting fetch still leaves its entry
(encoding 0). The facility is off by default (a null buffer);
when off, the only cost is one null check per instruction and
recording touches no architectural state — proven by the
pinned boot tests passing unchanged with the facility present
but off, and by a trace-on run of the mapped boot reproducing
the AZ-pinned end state exactly (halted WFI, 2,602,848
instructions, cycle 5,310,597, pc 0x082676D0, ipsr 6, the
single fault event at 0x50) before the fix below was applied.

The trace (capacity 32768, armed at boot) captures the whole
calloc window: calloc is entered at insn 2,592,154 — exactly
AZ's breakpoint bound — and the faulting fetch at address
0x50 is insn 2,592,165. The eleven instructions between are
calloc's own prologue and overflow check (RAM2 0x142047A0,
disassembly from the assembler ground truth): `stmdb
sp!,{r3-r9,lr}`; the argument shuffles; `cbz` on the count;
`umull r3, r9, r0, r1` (the size-overflow product); `cmp.w
r9, #0`; `bne` to the error return; `muls r0, r1` (r0 =
1 × 0 = 0); then at 0x142047BA **`cmn.w r0, #81`, encoding
F110 0F51**, followed by `bhi` to the error return and the
`bl malloc` the check guards. The core misdecoded the CMN:
in `dpLogic` the Rd==15 discard set — the encodings where
Rd=1111 is the flag-test form and the result must be thrown
away — named CMP (op 0xD), TST (op 0x0) and TEQ (op 0x4) but
omitted CMN (op 0x8, the test form of ADD, whose own case
comment already read "ADD / CMN"). The core therefore
computed r0 + 81 = 0x51 and wrote it to the PC; the fetch at
0x51 & ~1 = 0x50 read the masked-alias erased word and
raised the UsageFault. Classification (a), an emulator
defect — the eleventh decoder-honesty instance in this
programme's pattern, and the first in the data-processing
logic rather than in decode dispatch. The fix adds op 0x8
to the discard set; both data-processing paths (immediate
and register) funnel into `dpLogic`, so one line covers
`cmn.w r0, #81` and `cmn.w r0, r1` (EB10 0F01) alike — both
encodings assembler-verified, both pinned by synthetic
regressions in cm4.test.ts, including the calloc sequence
itself (CMN then BHI, taken and not taken). A genuine ADD
to PC is not affected: in this encoding space Rd=1111 with
op 0x8 is either CMN (S=1) or unpredictable (S=0); no
assembler emits an ADD-to-PC in the wide form.

*New furthest point (mapped configuration).* With the fix,
calloc completes: `malloc(80)` enters the sysram allocator
at 0x04002514, whose first-call path runs as coded — the
lock call (bl 0x04000680 at 0x04002522), the heap-state
initialisation writing the pool descriptors from its literal
pool, the walk at 0x04002566 — and host-init continues for
~97K instructions past the old wall. It dies on the
firmware's own fatal assert, at a wall of a different kind.
At insn 2,657,543 a host-init routine calls the read helper
at flash 0x081E8568, which reads 12 bytes at **0x087F0000 —
registry region id 7's XIP base** — into a stack buffer,
through the asserting wrapper at flash 0x081E5FBC. The
wrapper calls the flash shim at 0x081CF478, which masks the
address to physical 0x7F0000 and tail-calls (via the veneer
at 0x0830A2E0) the RAM2 bounded-read service at 0x14200C3C
with a descriptor pointer (0x142094D4), the physical address,
the buffer and the length. The service is a range check
against the descriptor: it loads the limit word at
[descriptor + 0] and returns error 2 unless `addr < limit`,
`len <= limit` and `addr + len <= limit`. **The limit word
is 0.** A watchpoint over the whole boot records the only
writes to 0x142094D4 as the image's BSS clears (value 0, at
insns 4,757 and 587,770, from the copy/zero table processor
at 0x081CA196); nothing ever writes a nonzero value, so the
check fails on its first comparison, the shim's error
mapper (flash 0x081CF230) converts error 2 to −3, and the
wrapper logs and tail-calls the assert at line 437 (its
file/message strings sit at 0x0601B169 / 0x0601B133 — the
corpus-missing BT string window again, so the assert's text
is not recoverable from the corpus). The assert handler
deliberately crashes (an unaligned store to 0xFFFFFFF1, the
run's single fault event) and the core parks in the same
handler WFI: halted at instruction **2,700,357** (cycle
5,534,365), pc 0x082676D0, ipsr 6, exactly one assert entry.
The erased configuration is unaffected (its MemManage fault
at insn 1,439,079 precedes host-init entirely; its pins are
unchanged). The Phase-3 instrument on the new boot reports
the same milestones — host_init_entry 1, channel_send_wrapper
9 — and all three suspects still 0: host-init did not
complete, so no connection lifecycle exists yet.

This wall is not a decoder defect and not an MMIO
completion contract: the emulator faithfully executed a
range check against state the firmware expects to have been
initialised. What writes the descriptor's limit on hardware
— and what it sources the value from (flash geometry, a
registry record, a constant) — is the named next question.
The candidate loci are enumerable from the corpus: the
descriptor address 0x142094D4 appears in exactly nine
literal pools in the image, eight in the flash storage
cluster around the shim (XIP 0x081CF028–0x081CF634) and one
at XIP 0x0834411C; identifying which of those functions
writes [descriptor + 0], and tracing it on the next run,
settles whether the initialiser is gated on hardware state
we do not model, lives in a boot phase the machine skips
(the first-stage handoff), or runs in a task the scheduler
has not reached. Nothing is modelled or supplied for it
here: inventing the limit would be invented state.

**Addendum (Task BK, 2026-12-13) — the descriptor's
initialiser is the flash driver's own probe, and it was
hardware-gated on the operation block's unmodelled data
path; modelled, and the furthest point has moved again.**
The nine literal pools resolve to eight cluster functions
plus one distant consumer, and the descriptor's structure
is fully mapped from the code that uses it. The
descriptor (RAM2 0x142094D4) is the flash storage driver's
device object: +0x00 is the total-size limit (read by the
get-size helper at flash 0x081CF58C, by the big read/write
entry at 0x081CF2D0's entry check, by the checked
operation at 0x081CF08C, and by the RAM2 bounded-read
service itself); +0x04 is the ops-table pointer (RAM2
0x1420964C); +0x08 is the context pointer (the device
object at RAM2 0x14209558, passed as the first argument
to every ops method); +0x0C is a second limit the ops
table's init method writes (ensure-init at flash
0x081CF068 calls ops[+0] with (ctx, descriptor + 0xC);
the checked dispatch at 0x081CF1B2 range-checks against
it); +0x80 is the initialised flag (ensure-init sets it
to 1 when the init method returns ≥ 0; every checked
operation calls ensure-init first when it reads 0). Two
neighbours belong to the same object family: the word at
descriptor − 4 holds a pointer into the matched geometry
record (+8), and the record's geometry pair list is
copied to descriptor − 0x14. Of the nine pools, exactly
one function WRITES the object: the constructor at flash
0x081CEF64 (pool 0x081CF028) stores the limit at +0
(0x081CEFD4), the ops pointer and context at +4/+8
(0x081CF010), and the flag at +0x80. The rest only read or
pass the pointer: the probe gate at 0x081CF1F4 (pool
0x081CF21C), the ops dispatcher at 0x081CF220 (pool
0x081CF22C, reads +8), the big entry 0x081CF2D0 (pool
0x081CF458, reads +0), the read shim 0x081CF478 (pool
0x081CF494), the erase entry 0x081CF498 (pool
0x081CF578), the get-size helper 0x081CF58C (pool
0x081CF5A4, reads +0), the write shim 0x081CF610 (pool
0x081CF634), and a device-state consumer at 0x08344044
(pool 0x0834411C, reads +8). The RAM2 service holds no
literal for it — it receives the pointer as an argument,
which is why the flash-side census is complete.

The writer's chain, traced live: the RAM2 storage-init
wrapper (0x14200C88) calls the probe gate through its
import stub (the gate's only caller; the gate's address
also occupies a sysram veneer slot at flash 0x0834014C,
which is the RAM2 module's route to it) at insn 1,423,691.
The gate fires because its state byte (RAM2 0x14206D5A)
reads −5 — and that byte is **scatter-loaded initialised
data, not a handoff**: the boot's only write to the state
word (0x14206D58) is the copy-table processor's at insn
573,966, value 0x00FBFFFF (the ID-state halfword −1, "not
read", and the gate byte −5, "not probed"). The
first-stage handoff (classification ii) is therefore
refuted, as is an unreached task (iii): the chain runs in
the ordinary course. The gate calls the constructor
(insn 1,423,698), whose first step reads the SPI flash's
JEDEC ID (chip-ID function at flash 0x081CEDC8, insn
1,423,704): it issues two transfers through the operation
block's engine (transfer function RAM2 0x14200F2C) —
opcode 0xAF at insn 1,423,768 (an ID pre-check, validated
against the same table, RDID on any mismatch) and opcode
0x9F (RDID) at insn 1,427,823 — and matches the three
response bytes against the firmware's own chip table at
flash 0x0830C6C0 (seven entries, stride 0xA:
Winbond/GigaDevice/Micron parts at 4, 8 and 16 MiB). On a
match the constructor copies the matched geometry
record's pair list (records of 0x28 bytes at flash
0x0830C728, indexed by chip) to the geometry cell,
computes the limit as the pairs' count×size sum (fn
0x081CEE8C), and populates the object.

In emulation the probe aborted at the match: the engine's
data window was store-and-return at word granularity, so
each response byte read back the stored command word —
the ID cell ended as 0x009F9F9F, no entry matched, the
chip index stayed −1, the constructor returned 1, and the
descriptor was never populated. Classification (i), of
the same family as the AZ completion contract but one
layer down: the completion status was modelled, the
transfer's DATA was not. Model 7 now carries the data
path (peripherals.ts): the window (+0x800) is
byte-accurate, the length registers (+0x10/+0x14) are
stored and observed, and when a start's acknowledge posts
the modelled flash's response is deposited at
+0x800+txLen, where the transfer function's copy-out
reads it. RDID answers with the modelled chip's JEDEC ID
repeated cyclically; any other opcode answers 0xFF (no
data driven). The modelled chip is the corpus device's
8 MiB part: the table's three 8 MiB entries (EF 60 17,
C8 60 17, 20 41 17) have identical geometry records and
entry data apart from the ID bytes, so every derived
state is the same for any of them; the model uses the
first (EF 60 17) and the manufacturer byte is observable
only in the ID cell, which no boot-path code consumes.
What the real chip answers opcode 0xAF is not determined
by the corpus; the firmware's designed fallback (any
mismatch → RDID) makes the choice unobservable in derived
state, and the model states it rather than guessing a
device behaviour.

*New furthest point (mapped configuration).* The probe
now completes: chip index 0, the geometry pairs
(0x800000 × 1) copied, the descriptor populated — limit
**0x800000**, ops 0x1420964C, context 0x14209558, the init
method's fields at +0xC/+0x10 reading 0x800/0x1000, the
gate's state byte back to 0, ensure-init run from the
gate's tail at insn 1,497,451. The region-7 read succeeds
(wrapper entered at insn 2,748,351; the checked operation
at 0x081CF08C also runs against region 7 at insn
2,757,016), and bring-up performs sixteen registry
searches in total (eight more than the AZ/BI trajectory —
the storage/NVDM paths use the registry too). The boot
then dies on the firmware's own fatal assert in the
**NVDM read path**: the wrapper at flash 0x081E843C
issues a 4-byte read of the "NVDM" key through the read
entry at flash 0x081E9326, whose subtree logs and asserts
at line 452 (format/file strings at 0x0601B203 /
0x0601B1CD — the corpus-missing BT string window again),
assert entered at insn 2,838,999; the handler's
deliberate crash store is the run's single fault event,
and the trajectory ends halted in WFI at flash 0x082676D0
(ipsr 6) at instruction **2,849,804** (cycle 5,844,919),
exactly one assert entry. The neighbouring validator
(flash 0x081E8474) shows what the NVDM path checks — the
"NVDM" magic, a +4 field neither 0 nor −1, byte +0xA
equal to 1, the +8 halfword against 0xFFFE — so the next
wall's settling observation is what the read entry
actually loads for that key and which check the assert
guards; it is named here, not modelled. The erased
configuration is unchanged (its pins pass unmodified:
its trajectory faults at the registry search, and its
pinned end state does not depend on the probe). The
Phase-3 instrument on the new boot reports, verbatim:
host_init_entry 1, channel_send_wrapper 9,
rhos_retry_check 0, aws_mce_role_scan 0,
aws_mce_partner_state_update 0 — host-init still does not
complete, so no connection lifecycle exists yet; the wall
in front of it is now the NVDM assert, not the storage
probe.
**Addendum (Task BM, 2026-12-13) — the BK wall was not a
read: it is the NVDM area format's checked Page Program,
and it failed because model 7's data path never mutated
the flash array. Classification (b) — a missing model of
real behaviour — with one execution-point correction to
BK's deposit that the trajectory forces.** Characterised
with the ring-buffer trace and MMIO watchpoints on the
mapped boot: host-init (caller LR 0x081E8A63) formats the
NVDM area. Its 12-byte header read at region 7's base
(via the RAM2 bounded-read service) returned all 0xFF —
the area is blank in this boot configuration, region 7
being the reserved tail of the flash (phys
[0x7F0000, 0x800000), registry id 7) — so the header
validator's struct check failed by design and init took
its format branch: the wrapper at flash 0x081E843C (the
BK addendum's "read wrapper"; the label was wrong) builds
the u32 magic 0x4D44564E ("NVDM") in a 4-byte stack buffer
and calls the entry at 0x081E9326 with (id 0, idx 0,
off 0, buf, 4). Stage 1 (0x081E6378) resolves the address
from the RAM2 region table (entry 0: base 0x87F0000,
unit 0x1000, count 0x10) to 0x87F0000; stage 2 (0x081E6004)
routes through the storage shim (0x081CF498 — the BK
addendum's "erase entry" label for this address was also
wrong; it is the shared checked-op shim) to the checked
operation at 0x081CF08C, whose range checks PASS
(descriptor limit 0x800000, flag 1; phys 0x7F0000, len 4),
dispatching to the ops table's program method
(0x142015E5). The method's SPI sequence through the
operation block is RDSR (0x05), RDSR2 (0x35), WREN (0x06),
Page Program (0x02) carrying address bytes 7F 00 00 and
the payload "NVDM", then RDSR again. Five independent
observations make it a write: the verify-by-data-polling
against the buffer's last byte; the 0x02 stream carrying
the buffer's bytes; WREN preceding it; the wrapper
pre-loading the buffer with the value written; and the
validator existing for the read side (it was never called
in this boot). The failing check is the program method's
verify poll (RAM2 0x14201294): it data-polls the last
programmed byte through the XIP window (flash byte at
0x87F0003) and requires 0x4D ('M'). In emulation it read
0xFF — model 7's data path modelled read responses only,
so the modelled Page Program never landed. Mismatch →
the poll returns −1 → the checked op's error map
(−1 → 5) → the shim's mapper → stage 2 logs and asserts
line 452 (assert entered at insn 2,838,999, exactly as
BK pinned). The backing the path expects is therefore
not the package's NVDM segment (phys 0x408000 — that is
region 1, scanned later) and not a RAM-side cache: it is
the real SPI flash array at region 7, which the format
writes precisely because it is blank; on hardware the
program lands and the poll passes.

Model 7 now carries the write side (peripherals.ts),
bound by the machine to its own XIP flash store
(OpFlashDevice: program with NOR semantics, erase to
0xFF), so a programmed byte is exactly what later XIP
reads — including the verify poll — observe. WREN/WRDI
move a write-enable latch; Page Program (latch-gated,
256-byte page wrap, latch clears on completion), Sector
Erase 0x20, Block Erase 0xD8 and Chip Erase 0xC7 apply
at the transfer's execution point. The WREN/PP half is
trajectory-observed grade; the erase opcodes are the
chip-table parts' published command set, recorded as
the weaker grade in the model comment. Effects and the
response deposit share that execution point — and it is
NOT BK's acknowledge posting. The boot's window-write
log shows both transfer-function families (RAM2
0x14200F2C; sysram 0x040017E8, the status function's
route via veneer 0x14206C30) staging every stream AFTER
its +0x44 start request and before the finalise helper's
+0x00 commit (bits 3+2): the NVDM sequence's WREN is
staged ~1,063 instructions after its start, past the
acknowledge latency, so an acknowledge-time snapshot
executes the previous exchange's stream (first BM
implementation: the latch never set and the program
stayed gated off). BK's deposit survived its own
trajectory only by accident: for the sysram transfer
function the staging word write (window+0) overwrote the
acknowledge-time deposit at window+1 with the command
word's byte 1 (0x00) — which is the value the driver's
program-status function needed. That function
(0x14201420) is now fully characterised: it reads SR1
(command byte [chipinfo+0x10] = 0x05) and SR2 (command
byte [chipinfo+0xF] = 0x35) and gates on masks read from
its chip-info struct ([ctx+0xAC]+0 = 0x01 for SR1 — the
WIP bit; +2|+3 = 0x80 for SR2 — the suspend bit),
returning −121 (retry) while either is set. With
commit-time execution the deposited byte survives
staging, so the status reads are modelled to the same
completion contract the deposit implies: RDSR answers
the modelled SR1 (WIP always 0 — a modelled transfer has
completed before any response can be observed — and WEL
following the latch; no other SR1 bit is set by any
modelled state) and RDSR2 answers 0x00 (no modelled
state sets any SR2 bit). No value beyond the two gated
bits and the latch is asserted. BK's peripherals pins
were re-pinned to the commit flow with this reason
recorded in the tests; new pins cover the write side
(latch gating, NOR semantics, page wrap, sector erase,
the RDSR/RDSR2 answers, a never-finalised transfer
executing nothing).

*New furthest point (mapped configuration).* The
program lands ('M' verified), the format completes —
48 wrapper entries and 240 storage operations in the
instrumented run — and host-init goes on to scan the
stock NVDM segment: region 1 (table entry 1: base
0x8408000 = XIP of phys 0x408000, the package's NVDM
segment; unit 0x1000, count 0x20), reading header fields
at offsets 4 and 8 of each of its 32 units. The scan's
last storage read (unit idx 0x1F, offset 8, one byte:
0xFE; entered at insn 8,358,241) succeeds; after the
scan's further processing the boot dies on the
firmware's own fatal assert at **line 501** (format/file
strings at 0x0600411D / 0x060040ED — a different source
file from the line-452 assert's strings), assert entered
at insn 9,924,870; the handler's deliberate crash store
is the run's single fault event, and the trajectory ends
halted in WFI at flash 0x082676D0 (ipsr 6) at
instruction **9,935,675** (cycle 21,668,102), exactly
one assert entry. What the scan asserts on — whether
the stock segment's last unit holds data the scan's
invariants reject (a genuine-state question about the
captured segment), a further missing model, or a real
firmware bug — is the next wall's question; it is named
here, not modelled. The erased configuration is
unchanged (its trajectory faults at the registry search,
before the storage layer runs; its pins pass
unmodified). The Phase-3 instrument on the new boot
reports, verbatim: host_init_entry 1,
channel_send_wrapper 9, rhos_retry_check 0,
aws_mce_role_scan 0, aws_mce_partner_state_update 0 —
host-init still does not complete, so no connection
lifecycle exists yet; the wall in front of it is now the
line-501 assert in the NVDM segment scan.
**Addendum (Task BL, 2026-12-13) — the S605 boot stop at
instruction 473 was an image-placement defect in the
machine, not an unimplemented instruction; fixed. No
decoder change.** The S605 custom build's boot gate (Task
BJ) stopped both S605 packages at instruction 473 on the
word 0xFFE5F03D at 0x081CA3B0, recorded as an instruction
the core does not implement. The ring-buffer trace settles
what those 473 instructions were: a data slide. From the
entry, the core executed the DSP0 image's string area as
16-bit Thumb — the halfwords spell "LC_PROCESS:0x%x",
"XtensaTools-14.08 clang version 10.0.1", ".shstrtab" and
section names, followed by zero padding — until hw0 0xFFE5
stopped it. Root cause: the machine's flash model hardcoded
IMAGE_XIP_BASE = 0x08122000, the base that lands the CM4
segment at its mover destination *for the S865/S705
layout*, whose DSP0 segment is 0xA8000 long and puts CM4 at
raw offset 0xA8000. S605's DSP0 segment is 0xBE000 long
(the package's mover table; the Task BH census), so its
CM4 segment sits at raw 0xBE000 and the entry fetch landed
0x16000 bytes early, inside the DSP0 segment. The word
itself is exonerated twice over: hw0 0xFFE5 is an
unallocated encoding in ARMv7-M (coprocessor space,
hw0[15:11] = 11111; the Cortex-M4 FPU's encodings live at
0xEE/0xEF, and the A-profile NEON reading objdump offers,
`vshr.u32`, does not exist on this core), so the decoder's
UsageFault was architecturally correct for the bytes it
was fed — and those bytes are DSP0 data, never CM4 code on
any hardware. In the real S605 CM4 image, 0x081CA3B0 holds
0xD005 (a BEQ inside the float-compare runtime helper),
byte-identical to the S865 image's word there.

The fix is in the loader contract, not the decoder:
`loadImage` derives the flash base from the loaded
package's own mover table — base = FLASH_XIP_BASE + CM4
dst − CM4 unpacked offset (segments[1], which
loadAb157xImage guarantees is the CM4 application). On
S865/S705 the derivation yields 0x08122000, the old
constant exactly: their address mapping is numerically
unchanged and every pinned boot stands (the cm4,
bootregion and peripherals suites pass untouched). On
S605 it yields 0x0810C000. `bootRawFlat` — the bench path,
defined on an S865-layout image — restores the constant
explicitly.

*New S605 furthest point (erased boot-region
configuration; no S605 capture exists).* The boot now runs
the genuine reset path — LDR.W SP at the entry, cache_setup
at 0x08264670 (the census address), the scatter copies,
pre-main, main at 0x0825FE90 — through BT-stack bring-up
(144 MMIO registers touched) to the resource-registry code,
where it ends exactly as the S865 erased configuration
ends, by the mechanism Task AU established there
(build_index over the erased table leaves count=85 and a
valid index pointer in the descriptor, and the consumer
does not gate on the built flag): the ungated search(3)
(function 0x081E5AA0) faults on its probe load at
0x081E5ABA — +0x1A into the function, the same offset as
S865's probe at 0x081E5A82 — reading 0x1C20B460, and the
MemManage handler
parks in its WFI at 0x08265AA6: halted at instruction
**1,447,659** (cycle 2,653,399), ipsr 5, one fault event.
Parity with the S865 path is the reached goal; the mapped
configuration awaits an S605 boot-region capture, the same
settling evidence S865 received from a real device. The BJ
gate re-ran on the fixed model: `--model 605 --check`
passes (the rebuild is byte-identical to the committed
package and the boot gate inside it compares custom vs
stock over the full path), and a full rebuild refreshed
the manifest — the only changed fields are the S605
bootTrace/bootTraceStock (473 / fault / 0x-10000 →
1,447,659 / wfi / 0x08265AA8, stock == custom); all three
package hashes are unchanged and auditStatus stays
verified. What the old gate had actually proven was
narrower than its wording: the two packages' DSP0 segments
are byte-identical (already a package-audit fact), since
the slide never left DSP0 bytes.
**Addendum (Task BN, 2026-12-14) — the line-501 assert is
not in the NVDM scan: the scan completes, and the assert is
a factory-config reader's verdict on a flash space the
corpus does not hold — the part's security registers.
Classification: (b) a missing model (the Read Security
Register command was unimplemented; now modelled) over
(c) unreproduced genuine state (the registers' factory
contents, which no corpus artefact contains and no
firmware path creates).** Characterised with the
ring-buffer trace, the assert-entry registers and the
operation block's window-write log on the mapped boot.

The scan, first. Host-init's per-unit walk of region 1
goes through the storage entry (0x081E9326) with (id 1,
idx, off): for each of the 32 units it reads the header
word at offset 4 and the state byte at offset 8 (the
offset-8 helper at flash 0x081E85E6). The stock segment
the machine loads — byte-identical to the package's
(loadAb157xImage verifies every segment's SHA-256) —
parses cleanly under those rules: every unit carries the
"NVDM" magic at +0 and 0 at +4; the state byte at +8 is
0xE0 for units 0..13, whose bodies hold the factory
record set (the same records decomp/tools/
nvdm_assemble.py re-serialises with verifying checksums
for the custom build), and 0xFE for units 14..31, whose
bodies are entirely erased — data units then a free
tail, a well-formed segment end by the firmware's own
rules and by our assembler's. Unit 0x1F's 0xFE is simply
the last free unit's state byte. The scan's last storage
read is that byte (entered insn 8,358,241); no storage
operation of any kind follows it, and the boot moves on
— the ~1.57M instructions BM left as "the scan's further
processing" are host-init's ordinary continuation,
dominated by the syslog port's byte-at-a-time streaming
through the subsystem mailbox (1,704 byte transfers in
132 chunks; the poll at flash 0x081CC1CA is the modelled
subsystem-ready wait inside each transfer, not a list
walk). The genuine-state hypothesis BM named for the
segment is therefore REFUTED: nothing in or after the
segment is malformed, and nothing in the scan asserts.

The assert's true site is later and elsewhere. At insn
9,777,544 host-init enters a configuration init chain
(flash 0x081D6A90) that runs some 27 sub-readers in
sequence. The third (flash 0x081D4EB0) reads storage
offset 0x33 (3 bytes) through the checked-read wrapper
(flash 0x081D4DA8) and tolerates what it gets; the fourth
— the reader at flash 0x081D1EE0 — reads offset 0x1A3
(1 byte) the same way and does not: its rule is that the
byte must not be 0xFF (0xFF = "factory never programmed
this"), and on 0xFF it logs and calls the per-site assert
stub (flash 0x081D0F54), which materialises line 501 and
the string pointers (0x0600411D / 0x060040ED — this
module's file, a different one from the line-452
assert's) for the common reporter (flash 0x08267E20;
assert entered insn 9,924,870, r2 = 501). A passing byte
is split into two nibbles the module caches (high nibble
to RAM2 0x1420994E, low nibble to its own state byte) —
a two-field factory configuration value.

The offsets are not NVDM offsets and not flash
addresses. The checked wrapper (0x081D4DA8) validates
around the raw read (0x081CF610 → dispatch 0x081CF5A8,
bounds bias 0x300 / extent 0x100 from the storage
geometry at RAM2 0x14209558), whose flag-1 backend
(RAM2 0x142011D0) issues ONE SPI exchange per byte
through the operation block: it encodes a position
(offset + 0x100) into a command word, replaces the low
byte with the chip-info record's opcode byte at +0x15,
starts the transfer (RAM2 0x14201024), writes the
command word to the window (0xA0070800), sets txLen 4 /
rxLen 2, and reads the received byte at window+5 —
behind one dummy byte. The window log shows the staged
words verbatim: 48 00 10 33 for offset 0x33,
48 00 20 A3 for offset 0x1A3. The chip-info record
(RAM2 0x1420969C) is the firmware's per-chip opcode
table — RDSR2 0x35 at +0x0F, RDSR 0x05 at +0x10 (both
as Task BM found them) — and the byte at +0x15 is 0x48:
**Read Security Register**, the W25Q64-class part's
command for its three 256-byte one-time-programmable
security registers, addressed in bits [15:12] (1..3)
with the byte offset in [7:0] and one dummy byte before
the data. The storage layer's offset space [0, 0x300)
is exactly those three pages through the +0x100 bias:
offsets [0x000, 0x100) / [0x100, 0x200) / [0x200, 0x300)
are registers 1 / 2 / 3, so offset 0x1A3 is register 2,
byte 0xA3, and offset 0x33 is register 1, byte 0x33.
The module this chain belongs to is the factory
configuration/calibration reader: its neighbours read
the same space the same way (the reader at flash
0x081D6ED4 takes offsets 0x14 and 0x19 — five bytes
each, flag bytes and packed fixed-point fields — the
shape of RF/crystal calibration records).

The model's gap and the state's absence are separate
facts. Model 7 answered opcode 0x48 like every
unmodelled opcode — 0xFF bytes, no data driven — so the
byte F received was 0xFF for the wrong reason. The
command is now modelled (peripherals.ts): the response
is the dummy byte (0xFF, undriven) followed by the
register byte from the bound device's security-register
space (OpFlashDevice.readSecurityRegister; the machine
binds a 0x300-byte store), streaming with wrap within
the register; an address naming no register drives no
data. The sibling commands are characterised but not
modelled: the chip-info record assigns Program Security
Register 0x42 at +0x14 (Erase is 0x44 in the part's
command set), and the dispatch's flag-2/flag-3 backends
(geometry +0xE0 / +0xD8) exist — but a whole-image scan
for direct calls to the dispatch finds exactly ONE
caller, the flag-1 read wrapper, so no code in this
firmware ever programs or erases the registers at
runtime. There is no first-boot provisioning path to
drive: on real hardware the module factory writes the
configuration/calibration data before this firmware
first runs, and the security registers are outside
every artefact the corpus holds (not the main array —
not XIP-visible, not in any FOTA package, not in the
boot-region capture, which reads the array only). The
modelled part therefore starts blank (all 0xFF), the
byte at register 2 offset 0xA3 is genuinely 0xFF in
emulation, and the assert is the firmware's designed
response to an unprogrammed module — not an emulator
defect in the trajectory that reaches it, and not a
firmware bug: a production bud carries the data, so
the assert is unreachable there. A diagnostic run
(scratch only, nothing landed) confirms the wall is
exactly this one byte: with a single non-0xFF byte
placed at register offset 0x1A3, F passes (entered
once, no assert), the whole init chain completes, and
the boot runs the full 120M-cycle budget with no fault
— 65,520,543 instructions, still in thread mode at the
budget's end, channel sends 11, the three Phase-3
suspects still 0 (no connection lifecycle exists yet
to move them). The invented byte's nibbles are not the
genuine configuration, so that trajectory is evidence
about the wall's composition only, not a genuine
furthest point.

*Furthest point: unchanged.* With the corpus state the
boot still parks at the line-501 assert: halted in WFI
at flash 0x082676D0 (ipsr 6) at instruction 9,935,675
(cycle 21,668,102), exactly one assert entry, one fault
event — every bootregion pin stands unmodified, and the
Phase-3 instrument reports verbatim: host_init_entry 1,
channel_send_wrapper 9, rhos_retry_check 0,
aws_mce_role_scan 0, aws_mce_partner_state_update 0.
What changed is the wall's nature: it is no longer an
uncharacterised assert but a named missing input. The
settling evidence is a capture of the real part's
security registers — 768 bytes, readable on hardware
only through the 0x48 command itself (a RACE/AT path if
the firmware exposes one, or an external SPI read of
the flash) — after which the machine's
securityRegisters store takes the bytes and this boot
proceeds on genuine state. The erased configuration is
unchanged (its trajectory faults at the registry
search, long before the storage layer runs).
**Addendum (Task BO, 2026-12-14) — no host route to
the security registers exists: the capture BN named
cannot be taken through the firmware, and the wall's
settling evidence must come from an external read of
the flash part. In its place the emulator gains an
explicitly-labelled synthetic factory-state affordance
for exploration runs.** BN's addendum left one door
open — "a RACE/AT path if the firmware exposes one".
This task walked every host-visible surface that could
plausibly reach the checked storage backend (RAM2
0x142011D0). The dispatch map, all addresses S865
stock:

*The checked space (the only path to the registers).*
The bounds-checked dispatch (flash 0x081CF5A8)
validates (offset, len) against the storage geometry
(RAM2 0x14209558: u16 +0xBC = 0x300, u16 +0xBE =
0x100 — offset must be < 0x300, offset+len <= 0x400)
and tail-calls the serial-flash ops table's read slot
(+0x28 = RAM2 0x14200FE9), passing its fifth argument
— a flag byte — through. The ops wrapper selects the
backend from the geometry's own slots by flag: **1 →
+0xDC = 0x142011D0, the Read Security Register (0x48)
reader** (opcode from the chip-info record +0x15);
2 → +0xE0 = 0x142019A8, the Program Security Register
path (opcode from chip-info +0x14 = 0x42; it
transmits caller bytes into the part — the write
direction); 3 → +0xD8 = 0x14201920, a control
sequence that consumes neither offset nor buffer.
The dispatch has **exactly one caller in the whole
image**: the raw read (flash 0x081CF610), which
hardcodes flag = 1. Its callers are the checked
wrapper (0x081D4DA8 — the calibration chain's 24
readers) and five module-internal functions; none is
a RACE or AT handler, no veneer in the flash↔RAM
glue block branches to the dispatch, the raw read or
the checked wrapper, and neither the RAM2 nor the
sysram image contains a direct branch to any of
them. Flags 2 and 3 therefore have no caller at all:
the Program path (and the part's Erase command,
0x44, which the driver never issues) is dead code
in this firmware — characterised here for the map,
never exposed or invoked by this work, which was
read-only throughout.

*The host surfaces.* RACE 0x0403 STORAGE_READ_PAGE:
the response builder (flash 0x81EE186) takes the
request's storage-type byte and calls the read gate
(0x81EDA1C) — **any type other than 0 returns error
2 without a read**; type 0 goes through the veneer
0x81E1DF6 to the main-array read (0x81CF478), which
masks the request address into flash phys and calls
the driver's main-array read. The storage type
selects nothing else; the checked dispatch is never
consulted, and no address or flag turns a 0x0403
request toward the OTP space. (Studio's dumper sends
type 0; every other type a host could send is
rejected by the gate the same way.) The sibling
storage commands ride the same gate (the program
gate 0x81EDA08 likewise accepts only type 0, into
the main-array program path 0x81CF2D0). RACE NVKEY
read (0x0A00) serves the NVDM record store on the
main array; 0x0431 hashes main-array partitions;
neither aliases the OTP space — the calibration
chain uses the checked wrapper precisely because
this data is not NVDM. The AT surface: the ATCI
table's AT+SFLASH (handler 0x0822C6C4) exposes only
an ID query (the part's JEDEC ID, three words) and a
UID query (one word, "+FAB") through the sysram
flash-controller helper; its call list contains no
storage-layer function. AT+ENVDM works the NVDM
record store, AT+EREG reads MMIO registers. No AT
command reaches the backend either.

*Consequence and affordance.* A Studio "dump
security registers" button would have nothing to
talk to: the firmware side of the route does not
exist, on any storage type, flag, or command. The
genuine 768 bytes can only be read off the physical
part (an external SPI read of the bud's flash), and
until then the wall stands in emulation exactly as
BN left it — every bootregion pin unmodified. For
post-wall exploration the machine now offers
`useSyntheticFactoryState()` (machine.ts) and the
CLI's `--synthetic-factory-state`: an invented,
deterministic fill (the ASCII string
"SYNTHETIC-FACTORY-STATE!" repeated over the 768
bytes) behind a `syntheticFactoryState` flag that
the CLI prints in its report. It is off by default,
used by no pinned test, gate, or the custom-firmware
build, and any trajectory produced under it is
exploratory, not evidence. A scratch exploration run
through the shipped affordance reproduces BN's
diagnostic result — the full 120M-cycle budget,
65,520,543 instructions, zero assert entries, zero
fault events — and is recorded as exactly that: a
scratch result about the wall's composition, not a
genuine furthest point. The genuine furthest point
remains the line-501 park at instruction 9,935,675.

## Task BP — more decoder defects behind the wall; the genuine pin moves

The post-wall survey below began as exploration and immediately
produced class-(b) evidence: four further decoder defect groups,
all on instructions the firmware executes constantly, all proven
against assembler ground truth (and, for the QADD family,
Unicorn). All four are fixed in `emulator/cm4.ts` with regression
tests in `emulator/cm4.test.ts`.

1. **Branch encodings eaten by the MOVW/MOVT and bitfield
   templates.** exec32's MOVW/MOVT dispatch matched on hw0 alone;
   a BL/B.W whose imm10 matches the MOV patterns (hw0[7:4] =
   0100/1100 with hw0[9:8] = 10) executed as a MOVW/MOVT into r15,
   whose write the step logic then discarded — the branch
   silently never happened. The discriminator is hw1[15]:
   MOVW/MOVT carry imm3 at hw1[14:12], so bit 15 is a template 0
   for them, while every B.W/BL encoding has hw1[15] = 1
   (assembler: movw F241 2534 / movt F2C1 2534 vs bl F000 F804 /
   b.w F000 B802). The F300 bitfield block (SSAT/USAT/SBFX/BFI/
   UBFX) carries the same template bit and got the same gate.
   Proof from the boot itself (ring-buffer trace): at
   instruction 9,917,376 the vfprintf core fetched `bl memchr`
   at flash 0x083082C6 (F6C2 FF6B; true target 0x081CB1A0) and
   the next executed instruction was the fall-through — memchr
   never ran (see the survey for what that did to the
   formatter).
2. **The MOVW/MOVT immediate's i bit was read from hw1[15]**
   (a template 0) instead of hw0[10], so every MOVW/MOVT whose
   imm16 has bit 11 set decoded with that bit cleared
   (assembler: movw r0,#0x800 = F640 0000; the pre-fix core
   produced 0). The DP-immediate block already read i from
   hw0[10]; the MOVW/MOVT block was the odd one out.
3. **The FA page's parallel add/subtract group was
   misdispatched.** No instruction in the core ever set APSR GE
   except the xPSR load path, and the page's sub-dispatch
   conflated the parallel group with the QADD/REV/SEL/CLZ rows:
   UADD8 executed as QDSUB, SADD16 as REVSH, SASX as SEL, and
   the SUB8/SUB16/SAX rows threw UndefinedInstruction. The
   parallel group is now implemented (rows 8/9/A/C/D/E =
   ADD8/ADD16/ASX/SUB8/SUB16/SAX; variant in hw1[6:4] = S/SQ/
   SH/U/UQ/UH; hw1[7] = 0 discriminates against QADD-32, REV,
   SEL and CLZ, which all carry hw1[7:4] in 8..B), with GE set
   per lane by the plain and halving forms and Q set by any
   clamped saturating lane. The memchr bench below is the
   in-firmware witness: its word-at-a-time path (n ≥ 16) is
   exactly the UADD8/SEL idiom.
4. **The QADD family was wrong three ways.** The op map had
   QDADD and QSUB swapped (hw1[7:4] 9 = QDADD, A = QSUB); the
   operand fields are the reverse of the page's other rows —
   the syntax's first operand sits in hw1[3:0], the second in
   hw0[3:0] (assembler: qsub r0,r1,r2 = FA82 F0A1; Unicorn:
   r1=10, r2=3 → 7, and QDADD doubles the *second* operand:
   r1=1, r2=2 → 5); and satAdd/satSub computed their bounds
   with `(1 << 31)`, which is −2³¹ in JS, inverting max/min so
   every 32-bit saturating op returned 0x7FFFFFFF regardless
   of operands. Bounds now use 2**(bits−1).

**The genuine pin moved — the swallowed branch was on the
genuine path.** The first divergent instruction is at
1,422,395: the `bls.w` at flash 0x08261BD8 in main's registry
loop (F240 8085, after `cmp r4, #15`) executed pre-fix as
MOVW r0, #0x85 on every iteration, so the loop's back-edge
never fired and the loop exited by its fall-through path
instead. With the branch honoured the trajectory is: chain
entry 9,777,843 (+299), reader-4 entry 9,882,214, assert
entry 9,925,169, fault event at cycle 21,645,207, park at
**instruction 9,936,039 (cycle 21,668,516)** — the same
line-501 assert, the same deliberate crash (exc 6 at
0xFFFFFFF1), the same WFI at 0x082676D0 in ipsr 6, 9 channel
sends, host-init count 1, log-level byte 4, registry
searches unchanged (first hits 1,421,852 / 1,421,899; the
divergence is after them). `bootregion.test.ts` is re-pinned
with this reason recorded inline. The i-bit and QADD fixes
provably do not move the genuine trajectory (bit-identical
counts before/after: no i-bit MOVW/MOVT result and no QADD-32
result feeds this trajectory's control flow before the
wall), and the erased-configuration pins in cm4.test.ts are
unchanged (that path never reaches main's loop).

**Milestone correction.** The Phase-3 instrument's
host-init entry breakpoint (0x04000120) fires exactly once
in the genuine boot, at instruction 9,925,467 with LR
0x040002B3 — *after* the assert entry: it is the fatal
handler re-dispatching host-init on a fresh stack, not a
bring-up entry. It never fires during bring-up in either
configuration, and under synthetic state (below) its count
is 0 because the handler path differs. The log-level byte's
pinned value 4 is likewise a crash-path artefact of the
same window; during bring-up it reads 1.

**Regression coverage.** cm4.test.ts gains a Task BP block:
the two far-BL template collisions (MOVT-pattern F2C0 F87E,
F300-page F300 F87E), the genuine F240 8085 taken/not-taken
(the not-taken run also proves no register is written),
genuine MOVW/MOVT/BFI/SBFX still executing, the i-bit case
(F640 0000), UADD8/USUB8/SADD8 result+GE, SEL-after-UADD8,
SADD16≠REVSH, SASX≠SEL, QADD8 saturation with Q set and GE
preserved, SHADD8, UQADD16, UHADD16 (both GE cases), and
QDADD/QSUB in Unicorn-verified operand order. A corpus test
runs the genuine memchr (flash 0x081CB1A0) over the
formatter's character table (0x0833883C): ('#',5)→base,
('X',5)→NULL, (' ',5)→base+4, (0,5)→NULL, (0,6)→base+5,
('g',16)→base+12 (the word path), (0xFF,5)→NULL — all pass
on the fixed core; the n=16 case returned base+4 pre-fix.

## Task BP survey — post-wall boot under synthetic factory state (EXPLORATORY)

Everything in this section was measured under
`useSyntheticFactoryState()` (Task BO's labelled fill). It
is exploration: none of it is evidence about genuine
hardware behaviour, and no pin is based on it.

**The pre-fix trajectory was a decoder artefact, and the
earlier scratch result is superseded.** On the pre-fix core
the synthetic boot "ran the full 120M-cycle budget" (the
Task BO addendum's scratch result) because the formatter
never returned: with the `bl memchr` swallowed (defect 1),
the vfprintf core's specifier loop read its table pointer
as a permanent "found" and walked the format pointer
byte-by-byte past the end of the "%X" string, through the
rodata and the whole XIP window — 5,179,474 bytes at ~13
instructions each — until a read from unmapped 0x08800000
raised a BusFault at cycle 140,833,302 and the handler
parked the core at instruction 77,306,442 (ipsr 5). That
walk was the emulator's defect, not firmware behaviour.

**Post-fix trajectory (the survey proper).** The wall is
reached inside the first budget step (the 500M and 2G steps
were never needed): the core parks at instruction
**9,996,503** (fault event at cycle 21,774,219). Sequence:
the pre-wall trajectory is bit-identical to the genuine
boot through the init chain (entry 9,777,843); the checked
storage readers now pass — the run's only two checked-
wrapper calls are offset 0x33 (3 bytes, instruction
9,820,799) and offset 0x1A3 (1 byte, 9,882,224 — reader 4,
the genuine wall, passes because the synthetic byte is not
0xFF). Channel sends 10 and 11 fire at 9,910,851 and
9,914,247 (both from LR 0x081D15AF, the same caller as seven
of the first nine). At 9,917,311 the format shim is called
with format "%X" and argument 0x2000 — and now completes
(memchr works; the formatted text is the hex key "2000").
Immediately after, a **verify step** (flash 0x081D4CD8,
called from 0x081D54F5 at 9,917,594) looks the key up and
asserts fatally when the lookup fails: the module assert
stub (0x081D0F54) is entered at 9,964,097 and the common
reporter at 9,985,658 — line 501 and the same module
strings (0x0600411D / 0x060040ED) as the calibration assert,
because the stub is the module's single assert site. The
handler crashes by design (exc 6 at 0xFFFFFFF1) and parks
in the same WFI at 0x082676D0, ipsr 6.

**The verify, characterised.** The verify function reads an
item through the NVDM module's by-name search (worker
0x81E7B60, "[nvdm] search_data_item_by_name"): group
"AB15", item name = the key formatted %X ("2000"), and
requires the item to exist with size 6 (its success path
then calls the sibling accessor 0x81E63E0). The item
**exists in the image**: the stock NVDM segment holds 320
AB15 records (serials 1–320, one per name), and "2000" is
serial 222, a complete 6-byte record (data
`01 FF 00 00 68 10`) at segment offset 0x9FD0. But the
search never reaches the flash layer from this call path:
it consults a RAM-side area table (context at 0x14230368;
the area count [ctx+4] = 2 is written once, at instruction
2,683,112 during NVDM init, and never changes — watchpoint-
proven), its per-area flash find (0x81E6504) is not entered
from this call, and a bench of the lookup shim at
instruction ~9.906M returns −4 (not found) for *every* key
tried — 3901, F202, F203, E10A, 2000, FC06, E1E0 — at
identical cost (14,719 instructions). No write-side shim of
this layer is called anywhere in the boot, so nothing
stages the item between init and the verify.

**Classification: not a missing model; not proven genuine
behaviour.** No modelled interface is implicated — the
failing lookup is served (and refused) entirely inside the
firmware's own RAM structures, which its own init fully
built; that rules out class (b). Two candidate mechanisms
remain, and corpus evidence cannot separate them: (i) an
earlier chain step, driven by genuine factory data, gates
or stages this verify's item — in which case the wall is a
class-(c) synthetic-state artefact in effect; (ii) the
verify expects first-boot/factory provisioning state that
an update image's NVDM does not carry — the same
missing-input family as the security registers, one layer
up. The settling observation is the same as the genuine
wall's: run this survey with a genuine security-register
capture loaded; if the verify still parks, identify the
verify caller's gating condition (the chain step at
0x081D54F5 and the search's stack-arg contract) from a
symbolised build or a hardware trace.

**The survey's four questions, answered.**
- *Does host-init complete under synthetic state?* No. It
  passes the calibration readers and parks ~82K
  instructions later on the factory-item verify. What marks
  completion (chain return / task exit / a state flag) is
  still unidentified — it lies past this wall.
- *Does the firmware reach a steady state?* Not reached:
  no RTOS idle, no timer-only activity; the trajectory ends
  in the assert handler's WFI park (ipsr 6), distinguishable
  from an idle-task WFI (thread mode, ipsr 0).
- *Phase-3 counts?* Suspects stay 0/0/0 throughout, as
  expected without a host. Channel sends reach **11**
  (9 pre-wall + the 2 above) and never move again.
- *Is there a point where the boot waits for external
  input?* Not reached. The virtual-host boundary is still
  ahead, behind both the genuine security registers and
  this verify.

## The road to a running stack (Task BP, ordered)

1. **[genuine-path] Capture the security registers.** 768
   bytes of factory state via an external SPI read of the
   physical part (Task BO proved no host route exists).
   Loaded into the machine's store, the genuine boot
   proceeds on genuine state past the line-501 wall.
2. **[FIXED by Task BR] The AB15/"2000" verify needs no
   genuine state.** Both of BP's candidate mechanisms are
   refuted (see the Task BQ section below): the refusal
   traced to two emulator defects — the CM4 flash store's
   flat image mapping (the NVDM segment was not at its
   mover destination, so NVDM init scanned erased bytes
   and the by-name directory was never built) and a
   one-byte over-deposit in the storage-read completion
   path (which corrupted the directory entry of exactly
   the last item in each unit — "2000" among them). Both
   fixes are landed (Task BR addendum below): the flash
   store is segment-accurate, the over-deposit is fixed
   at its true site (the CM4 core's hint/IT decode, not
   the peripheral model), the directory builds in full,
   and the verify passes on the image alone — confirmed
   in the synthetic-state survey, where the verify's
   success accessor runs after every verify entry. The
   security registers (item 1) remain the only
   genuine-evidence blocker, and they precede the verify
   on the genuine path regardless.
3. **[genuine-path] Capture the live NVDM area.**
   [Capture path shipped by Task BT — the dumper
   button, the device seed, and `setNvdmArea()`. Its
   premise is superseded by the Task BU addendum below:
   the post-verify wall was never the area. The write
   engine's commit failure was an emulator defect — the
   CM4 core decoded every VSTR as a VLDR, corrupting
   the append's slice-length argument — and with the
   core fixed, host-init's persistence appends verify
   and commit against the FOTA template area itself.
   The capture is therefore no longer the append's
   blocker, and BS's "(b), missing live area"
   classification is withdrawn.] The capture remains
   necessary for the genuine path, with a narrowed
   question: the synthetic trajectory's next wall is a
   line-501-triple assert from the AB15 verify at
   instruction 11,604,474, after the saves complete —
   whether the genuine area carries whatever that
   verify looks for is exactly what the capture (with
   item 1's registers, which precede it) settles.
   [Answered by Task BV: the verify is the
   state-restore loader's check for AB15 records
   "20F5" (321 B) and, next, "20F6" (161 B) — both
   absent from the template segment, both expected in
   the live area (see the Task BV addendum). The
   capture settles whether the maintainer's bud
   carries them; a booted bud's area should, since the
   loader asserts fatally on absence at every boot.]
   Sufficiency is restored in the following sense: no
   known mechanism now stands between the genuine
   inputs and the persistence stage — the append's
   geometry is area-independent and its checksums
   agree — so the genuine pair (registers + area) is
   expected to carry the genuine boot through
   host-init's saves; what it meets at the verify
   afterwards is the next dissection either way.
   0x20000 bytes at phys 0x408000 from a provisioned
   bud — main-array, so the Studio dumper's RACE 0x0403
   read takes it without the SPI session item 1 needs.
   Loaded in place of the template segment, the genuine
   boot proceeds on genuine area state.
4. **[genuine-path] Complete host-init.** The remaining
   chain steps run to the init task's end; identify the
   completion marker (chain return, task exit, or a state
   flag) as it is passed.
5. **[genuine-path] Steady state, then a virtual host.**
   Characterise the RTOS idle (task set, timer cadence),
   then Phase 2/3: a virtual host for the connection
   lifecycle, where the Phase-3 suspects' first hits become
   the double-connection reproduction evidence.
6. **[exploration-only] Past the verify, the surveyed
   walls have moved twice**: Task BS's commit-step wall
   dissolved under Task BU (an emulator VSTR defect, not
   a wall at all — item 3 above), and BS's scratch-bypass
   survey point (a MemManage read at 0x800000) is
   superseded by BU's faithful-path survey: the three
   persistence saves complete and the run ends at the
   AB15 verify's line-501 assert (instruction
   11,604,474) with the suspects still at 0. Task BV
   dissected that assert (classification (b): the
   state-restore loader's missing AB15 "20F5"/"20F6"
   records, a live-area input — see its addendum); no
   bypass was run. No deeper
   synthetic probing is planned beyond naming such
   walls: hand-staging state would manufacture the very
   thing under study. The survey method stays
   genuine-inputs-or-labelled-fill.
7. **[noted, not blocking] USAD8 (0xFB77) remains
   unimplemented** and fails loud (UndefinedInstruction);
   no observed trajectory on either core configuration
   executes it. Task CL's decoder differential extends
   this from trajectories to streams: USAD8/USADA8 appear
   nowhere in the three census visited streams, the
   boot-region stream, or the RAM boot-trace stream.

## Task BQ — the AB15/"2000" verify, dissected (2026-12-14)

Task BP left the verify with two inseparable mechanisms —
(i) genuine factory data gates/stages the item earlier in
the chain, (ii) first-boot/factory provisioning state an
update image doesn't carry — and classified it "not a
modelled-interface gap". Dissection (static disassembly of
the whole NVDM module + labelled synthetic-state runs,
including a scratch harness with a corrected flash map;
nothing below re-bases any pin) settles it differently:
**neither mechanism holds. The refusal is two stacked
emulator defects, both class (b).** BP's classification is
superseded: the failing lookup is indeed refused inside
the firmware's RAM structures, but those structures were
built from bytes the emulator's flash store misplaced —
the gap was one layer below the search.

**The machinery, mapped.** The by-name path is: verify
0x081D4CD8 → by-ID shim 0x81E6474 (formats the ID with
"%X", group "AB15") → worker 0x81E7B60
(`search_data_item_by_name`; −4 when the search core's
result word is negative) → search core 0x81E69B4 →
per-area find 0x81E672C. Two corrections to BP's record:
0x81E6504 is not a flash find — it is a parameter
validator, and it is never entered because every
boot-path caller of the core passes the flag that skips
validation; and 0x81E672C never scans flash — it walks a
**RAM directory** (600 entries × 5 bytes per area:
marker 0xFC, unit, offset-within-unit, hash byte of
group‖name) and only reads a flash item header after a
marker+hash hit. The area table (context 0x14230368,
table at 0x1420B678) is filled once by register_areas
0x81E62B0 from boot-registry records: area 0 = registry
region 7 (flash phys 0x7F0000, 0x10000 bytes — the blank
area host-init later formats), area 1 = registry region
15 (phys 0x408000, 0x20000 bytes — **the FOTA image's
NVDM segment; the AB15 records live here**). The
directory is populated by exactly one path: the per-unit
walker 0x81E7D54, called from NVDM init's post-scan pass
for each unit the scan left unclosed. The "2000" record
itself: 20-byte header at NVDM segment offset **0x9FCA**
(BP's 0x9FD0 is header+6), unit 9 of area 1, serial 222,
data `01 FF 00 00 68 10` at 0x9FE8 — one of 320 AB15
records, all state 0xFC, all names unique.

**Defect 1 — the CM4 flash store misplaces the segments.**
`machine.ts` maps the unpacked raw image linearly from
`IMAGE_XIP_BASE` (0x08122000), a base chosen so the CM4
segment lines up with its mover destination. The other
segments do not line up: the store holds the NVDM
segment at XIP 0x08367000 while the firmware addresses
it at its mover destination 0x08408000, which reads back
erased (0xFF) — as does the ROFS window (firmware
0x0846F000, store 0x08387000). (The true layout is
already documented in `cpu.ts`'s EVIDENCED_REGIONS and
is what the MemoryMap path uses; only the CM4 byte path
uses the flat approximation.) Consequence chain, all
watch-proven in the unmodified emulator: NVDM init's
unit scan reads 0xFF state bytes for all 48 units of
both areas — for area 1 it should see the stock
segment's 0xE0 (units 0–13) / 0xFE (units 14–31) states,
which is exactly what Task BN's static parse of the
segment found; BN's parse was correct, the in-emulator
scan simply never saw those bytes. Every unit takes the
repair path and is closed unpopulated; the walker never
runs (0 hits in the whole boot); both directories stay
600/600 free entries; find_in_area therefore reports
not-found for every key at identical cost — BP's bench
result, fully explained. No factory byte gates anything
in this chain and no write-side pass is missing: the
firmware-side machinery to index the item exists and
runs at every boot.

**Defect 2 — the modelled storage read over-deposits by
one byte.** In the scratch harness (segment-accurate
flash map patched in at runtime, exploration only), the
scan sees the real segment, the walker runs for area 1's
14 data units and builds all 320 entries (used count
320) — and the verify *still* fails. The 14 entries for
exactly the **last item of each unit** — "2000"
included — are built with marker byte 0xFF instead of
0xFC (their other four fields are correct), so the find
skips them. Watchpoints on the walker's stack header
copy show why: during the 0xFC case's checksum stage, a
storage-read completion (the sysram bounded-read
service) deposits **three** bytes at the 2-byte
trailing-checksum read's destination (walker sp+46):
the two checksum bytes plus the flash byte that follows
them, which lands on the header copy's byte 0 (sp+48) —
the byte the entry builder later copies verbatim as the
entry's marker. Mid-unit, that following byte is the
next item's 0xFC header byte, so the overwrite is
invisible; for the last item of a unit it is the 0xFF
padding byte, and the entry is born free. On real
hardware a 2-byte read deposits 2 bytes: the firmware's
buffer layout (the 2-byte buffer sits immediately below
the header copy) is only sound under byte-exact
deposits, and a shipping firmware whose factory-config
chain verifies "2000" at every boot could not survive
the contrary. The over-deposit is therefore the
modelled storage path's doing — its exact model site
(the operation-block completion length) is characterised
behaviourally but not yet isolated to one code site.

**Verdict and what the verify needs.** Mechanism (i):
refuted — no gating condition on factory data exists
anywhere in the search/init chain; the chain is purely
mechanical once the scan reads real bytes. Mechanism
(ii): refuted — no provisioning pass is required; with
both defects corrected, init's own scan+walk indexes the
image's items and the search finds AB15/"2000" with
size 6. **The exact genuine state the verify needs:
none beyond the loaded image.** The genuine-evidence
list does not gain an entry; the security registers
remain its only member, and on the genuine path they
still stand in front of the verify.

**Landing decision.** Neither fix is landed by this
task. The placement fix changes init's scan behaviour
across instructions ~2.7M–7.1M (the walker does real
work), and a scratch genuine-state run with the
placement correction parks at instruction 7,819,877
instead of the pinned 9,936,039 — the genuine pins move,
so per the standing rule the fixes land in a follow-up
task that owns the re-pin, with this section as its
evidence pack. The synthetic trajectory under the
scratch harness (park 7,882,022 — the same verify assert,
reached earlier because init now does real work, with
defect 2 still keeping "2000" unfindable) is exploration
only and pins nothing.

## Task BR — both BQ defects landed; the re-pin (2026-12-14)

**Defect 1 (flash placement) — fixed in machine.ts.** The
machine now records the loaded image's segment table
(`flashSegments`: mover destination, raw offset, length,
from `loadAb157xImage`'s own parse) and the flash byte
path serves each segment at its destination: NVDM reads
at its firmware address 0x08408000, ROFS at 0x0846F000,
CM4/DSP0 unchanged (their destinations coincide with the
flat map). Physical offsets no segment covers read 0xFF;
the boot-region overlay keeps its precedence; the page
overlay is keyed by physical page so a program through
any alias lands in the segment that owns the offset.
Consumers audited: `bootRawFlat` (the SIV bench) and the
benches that assign `rawImage` directly keep the flat
fallback (no segment table recorded); the DSP attach in
soc.ts slices the raw image itself and never used this
path; cli.ts and phase3-instrument.ts use `loadImage`
and get the corrected layout. With this fix alone the
genuine mapped boot halted at instruction 7,819,877 —
exactly Task BQ's scratch prediction.

**Defect 2 (over-deposit) — the site was the CM4 core,
not the peripheral model.** Isolation chain, all in the
genuine mapped boot with defect 1 fixed: the area-1
directory held exactly 14 corrupt entries (marker 0xFF,
one per data unit, each the unit's last item); the
per-unit walker (0x081E7D54) runs once per unit with a
constant stack frame; a watchpoint on the first corrupt
entry's marker byte caught a size-1 store at sysram
0x04000442 depositing the flash byte after the checksum
onto the header copy's byte 0. The sysram code there is
an optimised memcpy; its small-size tail guards the
third byte with `cmp r2,#3` + `itt eq`. Running those
verbatim bytes on the core with r2=2 reproduced the
over-copy synthetically: the flags after the compare
were correct (EQ false), but the `itt eq` (imm8 0x04)
left the core's IT state untouched — the block ran
unconditionally. **Root cause: the 0xBF hint/IT decode
in cm4.ts took the hint selector from imm8's LOW nibble
and required firstcond==0, so every IT whose firstcond
is EQ and whose mask is 1..4 was misdecoded** — mask 4
(ITT EQ) and mask 2/1 (ITTT/ITTTT EQ) were eaten as
reserved "hints" and dropped (blocks ran
unconditionally: the over-deposit), and mask 3 was
misread as hint 3 = WFI and halted the core. Model 7's
deposit was never wrong: `opComputeResponse` deposits
exactly the receive length at the window offset (pinned
by peripherals.test.ts throughout). The fix decodes the
hint space by imm8's HIGH nibble (only reached when the
low nibble is 0): imm8 0x30 is WFI, 0x10/0x20/0x40 and
the reserved selectors are NOPs, imm8 0x00 is NOP;
everything else is an IT and loads the IT state.
Pinned synthetically in cm4.test.ts with the verbatim
memcpy tail (copies exactly len bytes for len 1/2/3),
the ITE/ITTTE encodings (0xBF0C/0xBF03 — T/E arms follow
the flags), and the genuine hints (0xBF30 still halts;
YIELD/WFE/SEV stay NOPs).

**The handler's "WFI park" was this same defect.** The
halting halfword at flash 0x082676CE is 0xBF03 = ITTTE
EQ inside the assert/fault handler's crash-record
function (0x082676AC) — three conditional loads and one
conditional-not load — misread as hint 3. Every
"parked in the handler's WFI" pin since Task AZ
(0x082676D0 mapped / 0x08265AA8 S605 erased / the
MemManage counterpart in the erased S865 boot) was the
core halting on that misdecode. With the decode fixed
the handler completes its crash-record work, returns,
and the core remains in the exception context in a poll
loop at flash 0x081CBC7C — it walks a table of firmware
objects, spinning on per-object status words that
nothing updates once the scheduler is dead (not a
peripheral wait; on hardware presumably ended by
watchdog reset or a debugger — the machine's watchdog
model is off by default and its register base is
unknown). All furthest points below are therefore
budget-bound totals, not halt points.

**New genuine pins (with reasons).** Mapped S865
(bootregion.test.ts): the scan now reads the real
segment — every unit takes its data path, the walker
builds the directory in full (the test now asserts all
320 area-1 entries carry marker 0xFC, including each
unit's last item — the defect-2 proof at boot level) —
and the same line-501 security-register assert is
entered at instruction 7,809,092 (was 9,925,169; the
scan does real work instead of 48 repair passes). The
two search(3) pins moved +5 (1,421,857 / 1,421,904) on
corrected IT executions in bring-up; descriptor, probe,
sends (9), host-init count (1), level byte (4), the
single fault event (exc 6 at 0xFFFFFFF1) are unchanged.
Budget end: 66,135,342 instructions, pc 0x081CBC80,
ipsr 6, halted null. Erased S865 (cm4.test.ts): the
erased configuration DOES move — not through the flash
store (its registry fault precedes any segment read)
but through the IT fix in the handler path: 20M-cycle
window 11,204,134 instructions, halted null; 120M
furthest point 67,454,134, pc 0x081CBC80, ipsr 5, the
same single MemManage fault on 0x1C20B608. Erased S605:
67,455,108 instructions / 120,000,001 cycles, pc
0x081CBC7E (the same poll loop, adjacent instruction),
ipsr 5, fault pins unchanged.

**Synthetic-state survey (EXPLORATION, no pins).** With
both fixes and `useSyntheticFactoryState()`: the
factory-config chain's four readers pass their checked
reads; channel sends reach 11; the AB15/"2000" verify
is entered four times and **passes** — its success
accessor (0x81E63E0) runs after every entry, including
the "2000" verify (entered at instruction 9,305,137,
accessor at 9,318,099). Host-init then continues ~360K
instructions to a NEW wall: an NVDM-module assert at
line 452 (assert entry LR 0x081E85DB, strings
0x0601B1CD/0x0601B203, "NVDM" on the stack) at
instruction 9,665,632 — the checked-storage helper's
assert reached from a new call site during post-verify
host-init work; not dissected further here (the survey
method stays genuine-inputs-or-labelled-fill, and this
wall sits behind invented state by construction). The
run then ends in the same exception-context poll loop
through a 600M-cycle budget; Phase-3 suspects stay
0/0/0; no steady state is reached. One assert, one
fault event (the deliberate 0xFFFFFFF1 store).

**Addendum (Task BS, 2026-12-14) — the post-verify
wall dissected: the same line-452 assert site as Task
BM's, reached from the NVDM write engine's commit step;
classification (b), a second genuine-state need — the
live NVDM area. No code change; no genuine pin moves.**
The reporter arguments are identical to BM's instance
(file 0x0601B203, message 0x0601B1CD, line 452), and the
only call site in the image loading that triple is the
checked-op stage 2 (flash 0x081E6004) — so this is not
a second line-452 site: it is BM's assert reached from
a new caller, the call chain being the NVDM module's
by-name write entry (0x081E7454: search core first, the
write engine 0x081E6EC0 on a hit) maintaining the
"AB15" item (the engine's name argument at 0x0830EA10
reads "AB15" in the image's own rodata). Host-init's
factory-config persistence saves the item through it.
The engine appends a new record for the item into area
1 unit 13's free tail (the stock segment's last item
ends at unit offset 0x91E; the append lands at
0x91F..0x977 in five checked writes through the
validated-header writer 0x081E858C), reads it back,
checksums both forms, and — on the checksum mismatch
the synthetic run takes (source CRC 0x1E37 over the
serialised slices vs 0xB75B over the stored record,
first compare at flash 0x081E726E) — finalises the
record by programming its commit byte: the state byte
at record-header offset 9 (data offset 0x91C), value
0xF8 (a code constant: 0xF8 when the engine's flag
register is 0, else 0xFC; trace at flash 0x081E72C6).
That final 1-byte checked write (entry 0x081E9326 from
flash 0x081E85D6, hence the reporter's LR 0x081E85DB)
is the one that fails: the byte it must program was
already programmed to 0x00 earlier in the same append —
it is the high byte of the record header's length
halfword (0x0030, the config slice's length, stored at
header offset 8) covered by the append's second write
(19 bytes at data 0x914). The checked op's Page
Program leaves it 0x00 (NOR semantics), its verify
poll (RAM2 0x1420138C) reads 0x00 ≠ 0xF8, the op
returns −6 (stage 2's cbz at insn 9,633,324), stage 2
logs and tail-branches to the reporter at insn
9,665,632 — BR's pin, reproduced exactly.

**Why not (a), an emulator defect.** Every modelled
link in the chain was checked against the firmware's
own behaviour: the read-back the engine verifies
against is byte-identical to the flash store's record
(first 20 read-back bytes match exactly; the append's
writes land exactly on the erased tail — before/after
snapshots of unit 13 agree); the program semantics are
the hardware NOR rule, enforced by the firmware's own
verify poll (firmware code, running identically here
and on silicon); the failing byte's prior value was
written by the firmware itself, from a RAM structure
the firmware built. No modelled interface misbehaves;
there is nothing to fix.

**Why not (c), an artefact of the invented bytes.**
The assert's condition reads no synthetic-derived
value: the commit byte is a code constant, the byte it
must overwrite is the high byte of a fixed-format
length (0x30 — for the program to succeed that byte
would need every 0xF8 bit set, i.e. a ≥0xF800-byte
config slice inside a 0x59-byte record in a 4 KiB unit,
excluded by the code's own ranges), and both are
produced by firmware code from the loaded area's
contents. Proven by counterfactual: a synthetic run
with a completely different invented fill (different
string, different period) reproduces the trajectory
bit-for-bit — same reporter instruction (9,665,632),
same arguments, same 11 sends. The register contents
are irrelevant to this wall beyond their non-blankness,
which is precisely the genuine property.

**Classification (b): the missing input is the live
NVDM area.** Every remaining input to the failing
condition is a function of the writable NVDM area's
contents (area 1, phys 0x408000..0x428000): the write
engine's entry reads the existing item's geometry
(descriptor via 0x081E8B04, item counts via 0x081CB184
— 5 and 5 against the template) and derives the append
offset, the record layout and the commit byte's
position from them. The FOTA segment ships a template
area (unit 13's stock AB15 item ends at 0x91E, tail
erased); a provisioned bud's area holds the item in
its factory-written live form, and the engine's
append/verify/commit geometry is built around that
form. The firmware's own creation path for the state
is this same write engine, driven by the same
persistence caller — it ran here, against the
template; there is no separate default-fill or
migration for area 1 (init's scan found the template
well-formed — 14 data + 18 free units — and built the
directory without repair). The genuine-evidence list
therefore gains a second member: **a capture of the
live NVDM area (phys 0x408000, 0x20000 bytes) from a
provisioned bud** — unlike the security registers this
one is in the main array, so the Studio dumper's RACE
0x0403 read can take it in an ordinary session.
Loaded into the machine's store in place of the
template segment, it settles whether the genuine flow
carries host-init past this wall.

**Scratch survey past the wall (EXPLORATION ONLY).**
With the commit byte's target restored to erased in
scratch just before its program (no code touched; the
program then lands 0xF8 and the engine completes —
one further writer call, no second engine entry), the
synthetic boot continues ~37M instructions past the
wall with no further assert, then takes a MemManage
fault on a read at address 0x800000 (cycle 96,120,480)
and ends in the handler-context poll loop (pc
0x081CBC7E, ipsr 5) through a 600M-cycle budget.
Sends stay 11, suspects stay 0/0/0, no steady state.
The 0x800000 read — the first address past the
modelled 8 MiB part — is the next exploration wall;
it is recorded here, not dissected, and pins nothing.

**Custom-firmware gate.** `build_custom_firmware.py
--check` passes (package hashes match the committed
manifest; the in-build boot-trace gate — custom trace
identical in full to stock — passes under the new
core). The manifest's recorded traces moved with the
core and were regenerated by a full build: all three
models now record the erased CLI boot as
budget-bound at the 50M-cycle budget (S865 28,079,134
instructions, pc 0x81CBC80; S705 28,077,895, pc
0x81CBC82; S605 28,080,108, pc 0x81CBC7E — the same
poll loop in each image) with custom == stock per
model. **All three package
SHA-256s are unchanged** (S865 c02c74f3…, S705
d202a61f…, S605 3c8cc312…): the build inputs did not
move, only the emulator observing them did.

**Addendum (Task BT, 2026-12-14) — the NVDM-area
capture path is shipped and byte-faithful; the BS wall's
premise is refined: the live area is necessary, not
sufficient. No genuine pin moves.** The Studio side is
done: the Lab tab's Firmware Dumper card carries a
second dedicated button, "Dump NVDM area
(0x408000–0x428000)" (EN + ZH), beside the boot-region
button — `dumpNvdmArea()` in src/lib/dumper.ts, RACE
0x0403, storage type 0, 512 single-page requests,
read-only, saving `flash-nvdm-area_0x408000-0x428000.bin`;
the wire behaviour is pinned frame-by-frame in
dumper.test.ts (the 8-byte response header included),
and the virtual device presents a seeded NVDM segment
at 0x408000 (`VirtualTbOptions.nvdmArea`) so the dump
round-trips it verbatim. The machine side is
`setNvdmArea()` (machine.ts, the setBootRegion pattern):
exactly 0x20000 bytes mapped at phys 0x408000 in place
of the template segment, program writes still landing
in the page overlay above it, off by default and used
by no gate. The end-to-end payoff
(emulator/nvdmDump.test.ts): segment → device seed →
wire dump → setNvdmArea → synthetic-state boot is
byte-faithful — the directory builds in full from the
loaded area (320 × 0xFC), the AB15/"2000" verify
passes, the persistence write enters the write entry
and the engine once, and the run reaches the BS wall
at exactly instruction 9,665,632 (LR 0x081E85DB).
**The write does not complete — for any constructible
area.** Scratch experiments (all synthetic-state,
labelled exploration; none pinned): the once-saved
live form (the template plus the append a scratch
bypass completed, 88 bytes at unit 13's tail) moves
the append to unit 14 and walls at 9,790,741 on the
same commit program (phys 0x416015, data 0xF8, before
0x00); the twice-saved form appends into unit 15 and
walls at 9,826,627; a unit-13-erased area appends at
the fresh unit's start and walls at 9,797,562; a fully
erased area fails earlier, at the verify (LR
0x081D4D0D), the write never entered. The append unit
rotates (13 → 14 → 15) per save; the failing byte is
invariantly the new record's header +9. Root shape,
from the engine's own disassembly (0x081E70E0–0x81E7310)
and a full program log of the append: the serialised
header carries the length as a halfword at +8 (0x0030
for this item), the header write (19 bytes, +1..+19)
programs +9 to 0x00 with it, the engine then compares
the source CRC (accumulated over header +1..+19 and
the data slices as written; the 0x1E37 stored as the
record's trailer) against a one-shot CRC over the
record as read back (0xB75B) — they differ on every
append — and the mismatch path finalises by
programming +9 to 0xF8 (0xFC on the untaken arm),
which cannot land on the 0x00 the header write left.
BS's "the geometry derives from the area" is therefore
refined: unit/offset geometry provably does not
matter, and the serialised header differs between
areas only at +1 (unit) and +4/+5 (existing-item
fields) — never at +9. What remains open is why the
CRC-repair path is entered at all on a clean append:
BS verified the read-back's first 20 bytes (the
header) byte-identical to the store, but the 0x30
data bytes' fidelity through the bounded-read /
operation-block path was never isolated, and the
repair path's shape (a commit byte programmed after
the fact) is exactly a torn-write finaliser — a path
that completes only when +9 was never programmed,
i.e. not on a clean append. Settling observations:
a byte-level diff of the engine's read-back data
buffer against the flash record (isolates the
read-back suspect), or the genuine capture pair —
registers (item 1) and this area (item 3) — on the
genuine path, where the factory chain's own item may
never reach this save in this form. Item 3's capture
is shipped and remains on the genuine path; its
premise is narrowed, not closed.

**Addendum (Task BU, 2026-12-14) — the CRC-repair path
was entered on every append because the CM4 core decoded
every VSTR as a VLDR: the write engine's slice-length
argument was corrupted before the append began.
Classification (a), an emulator defect in the VFP
load/store direction bit; fixed in the core, with the
append now verifying and committing on the template
area itself. BS's (b) classification and BT's refinement
are superseded — both dissected a trajectory the defect
had already poisoned. The BT capture/load path stands
(byte-faithful, re-pinned below); the genuine NVDM
capture stays on the genuine path, no longer as the
append's blocker.** The three-way byte diff the BT
addendum named as a settling observation was taken at
the engine's first checksum compare (flash 0x081E726E),
snapshotting the source buffers, the read-back buffers
and the flash store's record at once. The read-back is
byte-faithful everywhere: the 20-byte header, the
group/name slice and the 0x30 data bytes all match the
store exactly, and the bounded-read / operation-block
path is exonerated at every length the engine uses. The
divergence is on the WRITE side, one level up: the
append's third write programmed **19 bytes** for the
group/name slice whose serialised length is 10 (header
bytes +6/+7: 5 + 5), so the data slice landed 9 bytes
late in the record while the read-back checksummer —
which derives its slice boundaries from the header —
read the data window 9 bytes early: the source checksum
(0x1E37, over header + 10 + 48) and the stored-record
checksum (0xB75B, over the shifted window) differ on
every append by construction. The 19 came from the
write's length argument itself. The engine keeps the
slice length in s17 (`vmov s17` at flash 0x081E7160,
bits = 10, proven by the source checksum's own value: a
19-byte slice yields 0x14FE, not the observed 0x1E37)
and stores it as the write's stack argument with
`vstr s17, [sp]` (flash 0x081E71F0, bytes EDCD 8A00).
The core's 0xEDxx branch read the load/store direction
from hw0 bit 8 — the P bit, which is 1 in both
directions for the immediate-offset form — so the VSTR
executed as a VLDR: it stored nothing, and it loaded
s17 with the argument slot's stale contents, the
previous write's length, 19. An image-wide encoding
census settles the bit: all 259 VLDR encodings in the
CM4 image have hw0 bit 4 = 1, all 75 VSTR encodings
have it 0, and bit 8 is 1 in every one of the 334 — the
L bit is hw0 bit 4. The same misdecode bent a second
value on the same path: the engine's `vstr s16, [sp]`
(flash 0x081E7138) loaded the name pointer's slot with
the group pointer, so the pre-fix record's name slice
read "AB15" twice; the faithful slice is group "AB15",
name "2001". And BS's commit geometry was the defect's
third shadow: the finalise program's target is computed
from the running offset minus the DECLARED lengths, so
the 9-byte overrun aimed it at header +9 (the length
halfword's high byte, 0x00 — the byte BS dissected);
with faithful lengths the same computation lands on
header +0, the record's state byte, where 0xFC
(committed, the success path's value) programs cleanly
over the 0xFE (tentative) the header write left, and
the mismatch path's 0xF8 is the invalid marker for the
same byte. The repair path is a torn-write finaliser
that genuine appends never enter; nothing about it is
unlandable once the record is where the header says it
is. **Fix:** `execVfp`'s VLDR/VSTR branch now reads the
direction from hw0 bit 4 (single and double forms
share it), with synthetic regressions in cm4.test.ts
(the engine's exact EDCD 8A00 bytes, the even-register
ED8D 8A00, the load direction, the double pair, and the
stale-slot sequence in miniature). **Boot proof
(synthetic state, labelled exploration):** all three of
host-init's persistence saves now run the write entry
and the engine (3 entries each, items "2001", "2021",
"2000"), every append's three checksums agree (source =
read-back = stored trailer), every record commits
(0xFC over 0xFE) with its predecessor marked 0xF8, and
no repair path is entered. The trajectory's first
assert is now at instruction **11,604,474**: BN's
line-501 triple (file 0x0600411D, message 0x060040ED)
entered from the AB15 verify (LR 0x081D4D0D — the same
return address BT recorded for its erased-area verify
failure), followed by the deliberate crash (UsageFault
at 0xFFFFFFF1) and the handler-context poll park (pc
0x081CBC84, ipsr 6) through a 700M-cycle budget;
Phase-3 suspects stay 0/0/0, no steady state. What input
that verify verdicts on — a further item the template
area lacks, or the next genuine-state gate — is the
next dissection, not settled here. The survey was run
twice with bit-identical results. **Pins:** the erased
and mapped boot pins do NOT move (cm4.test.ts and
bootregion.test.ts green unchanged — both trajectories
end before the persistence path); the one pin that
moves is nvdmDump.test.ts's trajectory pin, re-pinned
to the new end state (3 write entries, assert at
11,604,474, LR 0x081D4D0D) — its byte-fidelity claim is
unchanged and now covers the longer trajectory.
`build_custom_firmware.py --check` passes under the
fixed core (packages and manifest unchanged; the erased
CLI boot traces the manifest records are the
pre-persistence trajectory and do not move).

**Addendum (Task BV, 2026-12-14) — the post-saves
verify assert is dissected: it is a state-restore
loader's check for AB15 item "20F5", which the FOTA
template segment does not carry. Classification (b),
genuine state: the record lives in a provisioned bud's
live NVDM area, and the Task BT capture is the vehicle
that would carry it. No emulator defect, no synthetic
artefact; no pin moves (the trajectory is bit-identical
to BU's: reporter entered at instruction 11,604,474,
LR 0x081D4D0D, line 501; verified twice).** The verify
function itself (flash 0x081D4CD8) is a check-and-read
helper — by-ID shim (0x81E6474: formats the ID "%X"
into group "AB15", by-name search) then, iff the item
exists with exactly the caller's expected size, the
read accessor (0x81E63E0); either stage failing logs
and calls the module assert stub, whose single BL site
(0x081D4D08) is why every failure in this helper
reports the same LR. (A twin at 0x081D4D40 is
check-and-WRITE — its accessor 0x81E640C calls the
write entry — and is the saves' own shape: each
persistence save is a verify-A read followed by a
verify-B write-back of the same item.) The asserting
invocation is not the factory chain's: it comes from a
state-restore loader (flash 0x081D1D74, single caller
at 0x081D0ED2) that runs nine verify-A restores in
straight line into a RAM2 state block — items 20F1
(15 B), 20F2 (18), 20F3 (81), 20F4 (161), 20F5 (321),
20F6 (161), 2021 (85), 204A (18), 2300 (11) — and then
applies the 2300 record's flag bytes. The fifth call
(entered insn 11,534,679; caller LR 0x081D1DB9) is the
one that asserts: its shim returns **−4 (not found)**
at insn 11,551,138, so the size comparison is never
reached and no accessor runs; the log call carries
(status −4, size 0, expected 321) into the stub. The
value's origin is the by-name directory, and the
directory is provably complete and correct: an
independent parse of the pristine template segment
(320 records, every checksum valid, no duplicates)
holds 20F1–20F4 in unit 13 at exactly the loader's
expected sizes — all four are found and read in this
same run — and the post-boot directory dump shows
every stock record's entry present (entry offsets sit
12 bytes below the record's within-unit offset, the
sector-header convention the find's storage read
restores), with the three saves' entries re-pointed at
their appended unit-13 copies. **Item "20F5" is simply
absent from the template — as is "20F6", the loader's
sixth restore, which would assert next on any area
carrying F5 alone.** The remaining seven restores'
items are all present at their expected sizes.
Classification, with the alternatives excluded: (a)
an emulator defect is refuted — the failing path
(shim → worker 0x81E7B60 → core 0x81E69B4 → per-area
find 0x81E672C: marker+hash walk, header name
confirmation on a hit) is the same mundane instruction
stream that found all 22 other verified items in this
run, including F5's four siblings in the same unit,
and a defect would have to be data-dependent on the
name "20F5" alone while the static parse shows there
is nothing to find; (c) a synthetic artefact is
refuted — the synthetic fill touches only the
security-register store, while the segment and
directory are template-derived and identical on the
genuine path, and no code path in this boot writes
20F5 at all (the write entry fires exactly three
times, the three saves), so the absence predates the
boot and is a property of the update image. What
remains is (b): the loader runs on the ordinary boot
path and its verify is fatal-on-absence by
construction, so a bud that boots this firmware at
all must carry 20F5/20F6 in its persisted area — they
are provisioning/first-boot state the FOTA template
never held (their siblings sit at the tail of the
template's factory set, unit 13 serials 307–310 of
320). **The exact genuine state: AB15 records "20F5"
(321 B) and "20F6" (161 B) in the live NVDM area at
phys 0x408000. The BT capture carries them iff the
source bud's area holds them — the settling
observation is the capture itself, checkable in
seconds with the same parse used here; if a booted
bud's area somehow lacked them, the pair would join
the security registers as factory-provisioning input,
but the loader's fatal-on-absence design makes that
the unlikely branch.** No scratch bypass was run:
staging an invented F5 record would manufacture the
state under study (road item 6's standing rule), so
the forward questions stay open at this wall —
host-init completion marker still unidentified,
channel sends frozen at 22, Phase-3 suspects 0/0/0.
Pins: none move; nvdmDump.test.ts and
factoryState.test.ts green unchanged.

## Tests

cm4.test.ts asserts: divide-by-zero in both CCR configurations,
unmapped access raising BusFault, undefined instruction throwing in
bench mode and entering the UsageFault handler in boot mode,
corrupted-image rejection, the SoC deadline accounting
(on-time vs overrun), the two Task AH decoder regressions, the
seven Task AH3 decoder regressions (synthetic, above), the Task
BI CMN regressions (synthetic: CMN.W immediate F110 0F51 and
register EB10 0F01 set flags and discard the result — no PC
write — plus the calloc CMN→BHI sequence taken and not taken),
the Task
AH4 VFP destination-bit regressions (synthetic: VCVT both
directions at both destination parities, even-destination VDIV,
odd-destination VMUL/VADD, odd-destination VCMP), the Task
BU VLDR/VSTR direction regressions (synthetic: the direction
is hw0 bit 4, not the P bit — VSTR single and double store
and leave their source register, VLDR loads, and the write
engine's stale-length-slot sequence in miniature), a boot that
passes the former peripheral wall and crosses BT-stack bring-up
(no assert entry, one fault event, engine in use), the pinned
AH4 furthest point as re-pinned by Task AZ and again by
Task BR (the "WFI park" was the core's ITTTE misdecode —
see the Task BR addendum; the run is now budget-bound at
67,454,134 instructions in the handler-context poll loop
at flash 0x081CBC80, ipsr 5; the registry-search
MemManage fault on 0x1C20B608 and level byte 4 are
unchanged), the Task BR synthetic regressions (the
verbatim sysram memcpy tail copying exactly len bytes;
ITE/ITTTE EQ decoded as IT, not hints; the genuine hint
encodings unchanged), and the watchpoint/breakpoint
debug tooling (scatter-copy watch hits; the search entry's, the
trampoline's, the init entry's and the arming call's instruction,
return address and arguments, pinning the AH4 ordering).
(The AH4 furthest-point total above was re-pinned once more
by Task CH — 66,920,200 instructions, budget cutting the
poll loop at pc 0x081CBC8A — for the GPT rate correction;
see the Task CH addendum.)
peripherals.test.ts pins the four AH4 peripheral contracts
(engine +0x0C completion status, CKSYS switch bits, subsystem
ready status, upload completion status), the Task AZ operation-
block contract (model 7: +0x44 request/acknowledge, the posted
done bits, the +0x00 posted-result bit, firmware RMWs unable to
latch hardware bits, a withdrawn request never posting), the
Task BK transfer contract as re-pinned by Task BM (model
7's data path: an RDID exchange deposits the modelled
JEDEC ID behind the transmit stream only once the
finalise commit posts — the execution point both
transfer-function families' staging order proves —
unmodelled opcodes answer 0xFF, RDID repeats cyclically
over a longer receive phase, a withdrawn request deposits
nothing) and the Task BM write side (WREN-gated Page
Program with NOR semantics and 256-byte page wrap, sector
erase, the latch clearing on completion, RDSR/RDSR2
answering the modelled status registers, a
never-finalised transfer executing nothing), the Task BN
security-register read (opcode 0x48 answering the dummy
byte plus the register byte from the bound space, the
register selected in address bits [15:12], streaming with
wrap within the register, a no-register address and an
unbound space both reading as erased), and
the second GPT block's counter advancing under model 1.
Escalation and lockup remain exercised by the fault-injection
tests; the stock boot no longer reaches them.
bootregion.test.ts pins the Task AU mapped configuration as
advanced by Tasks AZ, BI, BK, BM, BN, BR and CH: setBootRegion length validation,
erased-by-default reads vs mapped registry reads (slot 3 base
0x081CA000 at phys 0x9C, terminator magic at phys 0x210), and
the boot acceptance — descriptor built=1 / count=11 /
registered keys 6, the first two search(3) hits at insns
3,386,517 and 3,386,564 (sixteen searches in total; +5 by
Task BR, then re-pinned by Task CH for the GPT rate
correction), nine channel
sends, host-init entered once with log-level byte 4, the
storage probe's completion (descriptor limit 0x800000, ops and
context populated, gate state byte 0, ID cell EF 60 17),
exactly one assert entry (the line-501 wall: Task BM
placed it in the NVDM segment scan; Task BN characterised
it as the factory-config reader's verdict on the blank
security-register space; Task BR moved its entry to
instruction 7,809,092 — the scan now reads the real
segment — and Task CH moved it to 17,253,287 for the GPT
rate correction, with the qualitative pins unchanged), all 320
area-1 directory entries carrying marker 0xFC (Task BR),
the single
fault event at address 0xFFFFFFF1 (the assert handler's
deliberate crash store), and the furthest-point pin
(budget-bound at 63,824,827 instructions in the
UsageFault-context poll loop, pc 0x081CBC86, ipsr 6 —
re-pinned by Task BR, then by Task CH for the GPT rate
correction; the former WFI park was the core's
ITTTE misdecode, see the Task BR addendum).
cm4.test.ts also pins the Task BL S605 placement and boot:
the loaded S605 image serves the Reset_Handler's first word
at 0x081CA000 and the real 0xD005 halfword at CM4+0x3B0
(not the DSP0 bytes the pre-fix base served there), the
boot reaches main (0x0825FE90) with no faults, and the
erased-configuration furthest point is pinned as
re-pinned by Task BR and then Task CH (66,921,262
instructions, cycle
120,000,002, the search probe fault on 0x1C20B460 at
0x081E5ABA, budget-bound in the handler-context poll
loop at pc 0x081CBC7E, ipsr 5 — the former WFI park was
the same ITTTE misdecode as on S865).
factoryState.test.ts pins the Task BO affordance's
mechanics only: off by default (security-register store
all 0xFF, syntheticFactoryState flag clear), the
deterministic labelled fill and flag when deliberately
enabled, and fill determinism across machines. No boot
runs under synthetic state in any test.

## Task CH — GPT counters at their proven 32.768 kHz rate; the re-pin (2026-12-14)

**The change (two sites, one formula).** The GPT counters'
unit domain was firmware-proven to be 32.768 kHz in Task AZ
(the wait services convert millisecond arguments with
arg × 32768/1000 — sysram 0x040009F0 for block 1, flash
0x08343218 for block 0), but both models ran the counters
as microseconds at the core clock (≈30.5× fast at the CM4's
208 MHz; ≈12.7× at the DSP's 416 MHz in tick-per-cycle
terms, the same 30.5× in modelled time). Task CH implements
the proven rate in both places: `Cm4Peripherals.gptCounter`
(peripherals.ts model 1, both blocks) and the Xtensa
endpoint's 0xA2130218 word (xtensa.ts) now compute
ticks = core cycles × 32768 / core clock Hz
(`GPT_RATE_HZ = 32768`). One tick is ≈6347.66 CM4 cycles.
The counters still derive from each core's own modelled
cycle count — the residual approximation is the cycle
model's (CM4: TRM-table costs; DSP: per-class estimates),
plus the two cores' bases not being cycle-synchronised
with each other; there is no longer a rate factor anywhere.
Products stay exact in double precision at any realistic
run length.

**Why now.** The approximation was safe on the boot path
(no boot wait is rate-gated — re-verified below), but it
compressed every firmware delay the wait services mediate
by 30.5×. The Phase-3 phenomenon under reproduction is
itself a ~1 s timed disconnect; drawing any timing
conclusion from a model whose delay domain is 30.5× off
would be unsound (completeness audit F-2 / gap item 4).

**The no-rate-gated-wait premise, re-verified.** A
trajectory probe (breakpoint fingerprints: pc, r0, lr of
every search / send / host-init / assert hit, fault
events, service entry counts, GPT read counts) ran the
erased S865, mapped S865 and erased S605 boots before and
after the change. The event sequences are identical —
same order, same arguments, same counts (searches 1 / 584
/ 1 total entries with the first 16 recorded in the mapped
test, sends 9, asserts 0 / 1 / 0, host-init entries 1,
shared delay-loop entries 33 / 48 / 33, register-wait
entries 34), same single fault per run, same end contexts.
Every wait still exits on its success poll: the
register-wait's 10000-unit timeout is now ≈305 ms of
modelled time (was 10 ms), still far above the modelled
10 µs completion it polls for. What moved is only where
the cycle budgets land: GPT-mediated delays now spin
~30.5× more polls per tick (GPT block-0 reads over the
full runs: erased 15,265 → 464,337; mapped 65,985 →
2,010,567), so instruction indices after the first delay
shift and the budget-bound totals fall (more cycles are
spent in delay spins, fewer remain for the end-state poll
loops). The AH4 ordering test's inter-event deltas
(search → trampoline → init → arming: +182 / +222 / +532)
are instruction-identical — no GPT wait sits between those
events; the whole shift is upstream in bring-up. On the
synthetic trajectory (nvdmDump.test.ts) the wall moved by
exactly the genuine mapped assert's delta (+9,444,195),
putting the entire delta in the shared boot prefix and
leaving the persistence tail instruction-identical.

**Re-pinned pins (before → after, all for this reason).**

| Pin | Before | After |
|---|---|---|
| Mapped: search(3) hits [0] / [1] | 1,421,857 / 1,421,904 | 3,386,517 / 3,386,564 |
| Mapped: line-501 assert entry | 7,809,092 | 17,253,287 |
| Mapped: budget-bound total / end pc | 66,135,342 / 0x081CBC80 | 63,824,827 / 0x081CBC86 |
| Erased S865: AH4 window (20M cycles) total | 11,204,134 | 10,670,200 |
| Erased S865: ordering search / tramp / init / arm | 1,428,164 / 1,428,346 / 1,428,386 / 1,428,696 | 3,392,549 / 3,392,731 / 3,392,771 / 3,393,081 |
| Erased S865: budget-bound total / end pc | 67,454,134 / 0x081CBC80 | 66,920,200 / 0x081CBC8A |
| Erased S605: budget-bound total / cycles | 67,455,108 / 120,000,001 | 66,921,262 / 120,000,002 (end pc 0x081CBC7E unchanged) |
| Synthetic (nvdmDump): verify-assert wall | 11,604,474 | 21,048,669 (loop cap raised 12M → 30M instructions) |
| DSP boot: density-word fault index | 399,892 | 463,036 (fault, window 10/8 and TLB 48 pins unchanged) |
| GPT value at 120M CM4 cycles | 576,923 (µs) | 18,904 ticks (= 120M × 32768 / 208 MHz, exact) |

**One observability side effect.** The DSP endpoint's
mmioLog caps at 4096 entries; the boot's delay polls now
log ~30× more timer reads (4,088 of the 4096 entries after
the boot alone are 0xA2130218 reads), so the log saturates
during any long DSP run. The Task BZ test now clears the
log before its stream_init drive so its AFE-read assertion
keeps its meaning; the reads themselves are unaffected
(the drive still reaches maddn.s at exactly 78,586
instructions). Whether timer reads should be logged at all
is left as a follow-up question, not changed here.

**Residual timing approximations (with bounds).** (1) The
cycle bases: CM4 cycle counts are TRM-table exact for the
modelled core (timing-model §4 items 1–5 keep their
bounds); DSP cycle costs are per-class engineering
estimates, so DSP-side GPT values are as approximate as
the DSP cycle model — relative comparisons hold, absolute
deadline claims near the margin do not. (2) The two cores'
cycle bases advance independently (the SoC pumps the DSP
in quanta), so a GPT value is exact only against its own
core's cycles; cross-core wall-clock alignment is bounded
by the pump quantum, not by the counter. (3) DVFS
operating points remain UNKNOWN (PUBLIC-DOC maxima
208/416 MHz); the counters scale with whatever clock the
machine is configured with, and a firmware clock switch
mid-run (the machine's clockHz is a live callback) moves
the tick rate with it, as on hardware.

## Task CJ — the security-register route check, extended to ULTRA; one evidence button (2026-12-14)

Task BO proved no host route to the flash part's security
registers exists on **stock**. The maintainer's buds may
run the **ULTRA** build instead, so this task re-checked
the surface on the decrypted ULTRA v1.5.0 plaintexts (all
three AB1571AM models) and re-verified BO's stock map
mechanically, before Studio's two genuine-boot evidence
legs were merged into a single button.

**ULTRA surface check (per route).** The full CM4 segment
diff, stock vs ULTRA v1.5.0, reproduces the delta
catalogue's accounted set *exactly* — S865 143 ranges /
8,010 B, S705 136 / 8,018, S605 119 / 7,011, **zero ranges
outside the accounted set** on any model. Every host-surface
function outside that set is therefore byte-identical to
stock, including: the RACE dispatcher and the 0x0403 read
gate (0x81EDA1C) + response builder (0x81EE186) — so the
dumper's wire framing is identical on ULTRA; the YFY vendor
channel (RACE 0x2100) handler; AT+SFLASH (JEDEC ID + UID
only); and the checked dispatch (0x081CF5A8), the flag=1
raw read (0x081CF610) and the checked wrapper (0x081D4DA8)
themselves. The host-surface deltas that *do* exist:

- **ATCI table** (37 records per model, parsed from both
  images; record layout {handler|1, hash, w2, name_ptr}):
  on S865/S705 exactly the two handler fields the catalogue
  lists differ — but the records at those fields resolve by
  name to **AT+EPORT** (S865 field 0x083118D0) and
  **AT+EBTAT** (0x08311950), redirected to the module stub
  `mp_atci_stub`. This corrects finding F8's prose in
  `docs/icloud-connect-analysis.md`, which named AT+ENVDM /
  AT+EVIB: those two commands keep their **stock handlers**
  in ULTRA (S865 0x0822C4D1 / 0x0822F0E1, byte-identical,
  outside the carved region). On S605 exactly one field
  differs: **AT+EVIB** (record 0x0830D8CC), whose stock
  handler occupied the cave base 0x0822FBF8 and now points
  into the module at 0x082304F9. AT+EAUDIO's handler is
  intact on all three models. None of EPORT/EBTAT/EVIB is a
  flash or register path, and none of their stock handlers
  calls the storage trio (below).
- **The MagicPairing module's added surface** (AACP
  0x0030–0x0032, L2CAP CID 0x0030): the module's
  stock-function literal directory — 18 distinct pointers
  per model (NVKEY read/write, AES, RNG, malloc, the
  AACP/AWS/BLE hook targets) — contains **no storage
  function on any model**: no pointer to the dispatch, the
  raw read, the wrapper, the read/program gates, the
  main-array read or the 0x0403 builder, and no literal
  reference into that set from inside the module region.
  Its only persistent store is the NVDM record store
  (NVKEY 0xFC20/0xFC21), which is main-array data.
- **NVDM**: exactly the catalogue's 4 records (the three
  name records + FC06). The FC06 payload is the build's
  version tag (`…ULTRA.v1.5.0`, 26 B) — the identity the
  evidence button records.

**Stock re-check (the register read specifically).** A
mechanical call scan of the stock S865 CM4 image (BL +
B.W-family + literal pointers) reproduces BO's map: the
dispatch has **no** BL/B.W/literal caller anywhere — it is
reached only from the raw read immediately below it, whose
bytes hardcode the flag (`movs r2, #1` at 0x081CF614)
before the call. The raw read's BL callers are exactly the
checked wrapper (0x081D4DB0), one storage-module internal
(~0x081CE50C) and one factory-config/host-init internal
(~0x08266A08) — no RACE or AT handler among them, and no
literal reference to it exists. The wrapper's 31 BL call
sites all sit in the 0x081Dxxxx factory/driver module
area. No host-triggerable invocation of the flag=1 read
exists, and nothing it reads is copied to any host-readable
buffer: its results flow only into the calibration chain's
RAM configuration at boot. NVDM item dumps (RACE 0x0A00)
serve the main-array record store — the calibration data
is not NVDM, which is precisely why the chain uses the
checked wrapper. AT+EREG reads MMIO registers and never
calls the trio.

**Verdict, both firmwares:** the security registers are
**not obtainable over the host link** — not on stock, not
on ULTRA v1.5.0, on any model. The genuine 768 bytes remain
external-SPI-read only, exactly as BO concluded. No
write/program route was exposed or invoked by this work;
the Program path stays dead code, characterised only.

**The button.** Studio's Firmware Dumper card now carries
one evidence action, "Dump emulator evidence (NVDM area +
security registers)" (`src/lib/dumper.ts`:
`dumpEmulatorEvidence`), superseding the Task BT NVDM-area
button (whose `dumpNvdmArea` and tests remain). One click:
records the connected firmware's reported identity (a fresh
NVKEY 0xFC06 read through the session's RaceClient, falling
back to the session's connect-time identity; the raw string
is recorded verbatim and the variant — stock / ultra /
custom / other / unknown — is classified from it by a
documented substring rule); dumps the live NVDM area via
the proven 0x0403 route; attempts the register read through
every viable route — the viable set is empty per the
verdict above, so the leg performs no sends and the
manifest records the no-route verdict precisely; and
downloads ONE bundle (ZIP, store method, written by a
minimal in-repo writer — no new dependency) containing the
NVDM area under its Task BT file name, the register bytes
if ever obtained, and `manifest.json` (timestamp, reported
identity + variant, per-leg outcome with sizes and SHA-256
for obtained data). The NVDM leg succeeds and the bundle
downloads even though the register leg has no route. On
the emulator side, `Ab1571Machine.setSecurityRegisters()`
now complements `setNvdmArea()` as the bundle's intake
(length-checked at 0x300; loading genuine bytes clears the
synthetic-state flag), so a real bundle, when one exists,
lands both legs with no transform.


## Task CL — CM4 decoder differential; the defect groups it found (2026-12-14)

Audit item 8 (I-2/V-2): the CM4 core's decode is now
checked against a reference decode (Capstone) over every
visited stream, in the Xtensa tool's mould —
`emulator/tools/cm4_decode_check.py` with the core-side
classifier `emulator/tools/cm4_classify.ts`. The core
records the mnemonic its dispatch leaf executed
(`Cm4Core.lastDecode`, read-only bookkeeping); the tool
compares name, length and accept/undefined classification
over the S865/S705/S605 census visited streams (re-derived
with the census tools' own `run_census()`, checked to
reproduce the shipped census JSON exactly), the
boot-region stream (traversal seeded from the 149 census
entries), the RAM-resident stream from the S865 mapped
boot trace (3,316 unique executed sysram/RAM2 sites), and
the exhaustive 16-bit encoding space. Size agreement is
100% everywhere; mnemonic agreement is 96.3% on the app
censuses with the residual fully accounted as labelling
differences (alias names), both-undefined encodings, and
expected-undefined families (generic coprocessor and NEON
data misdecodes, the FB dual-multiply occupants) — an
unaccounted class fails the tool. Full numbers and the
unimplemented-set census are in the audit's §3.2
resolution note.

Defects found and fixed, each with a synthetic pin in
`emulator/cm4.test.ts` (encodings are assembler ground
truth; no trajectory re-pin — the pinned boots are
unchanged):

- **ADDW executed as AND, SUBW threw.** The plain-imm12
  group was not dispatched: ADDW fell into DP
  modified-immediate (op 0000 = AND with a ThumbExpandImm
  constant), SUBW hit dpLogic's undefined row. 334 + 84
  credible S865 sites.
- **ORN dropped its Rn operand** (dpLogic op 3 was
  MVN-only); **UXTAH/UXTAB threw, SXTAH executed as
  LSL.W** (the FA page lacked the hw1[7:4] discriminator
  and the extend-add forms); **shift-by-register S forms
  threw** (the row's low bit is S).
- **Register-offset LDRSB/LDRSH executed as LDRB/LDRH**
  (the hi=9 sign-extend discrimination was imm12-only; an
  executed site sits in RAM at 0x040019FE).
- **VLDM/VSTM executed as VMOV two-register** (the whole
  EC page fell into that decode; an executed
  `vstmia r0, {s16-s31}` at RAM 0x0400029E), and the
  ED-page DB forms as VLDR/VSTR.
- **VFP gaps in coherent float code:** VMOV
  register/immediate, VABS/VNEG/VSQRT, VCMP/VCMPE with
  #0, VFMA/VFMS/VFNMA/VFNMS (semantics oracle-checked
  against Unicorn), VMLA/VMLS/VNMLA/VNMLS, VNMUL
  (executed as VMUL), VCVT fixed-point and
  float<->float, VMSR; VMRS swallowed odd-destination
  VNEG (hw0-only match).
- **USAT eaten by MSR** (the F380 page discriminates on
  hw1[15]).
- **Over-claimed encoding spaces:** generic coprocessor
  (execVfp now gates on hw1[11:9]=101), NEON FC–FF
  (load/store-single gate narrowed to F8/F9, F9 page
  restricted to the sign-extending loads), and the FB
  long-multiply rows' dual occupants (SMLALD/UMAAL now
  fail loud instead of executing as SMLAL/UMLAL).
  Reserved 16-bit encodings (REV page op2, CPS bit3,
  empty PUSH/POP/LDM/STM lists) also fail loud now; the
  exhaustive 16-bit stream proves that boundary, with
  one kept over-acceptance recorded in the tool (BLX
  with SBZ low bits).

The remaining unimplemented set — SMMLA/SMMLS,
USAD8/USADA8, SMLSLD, SMLALD, UMAAL, FB sub-opcode F,
generic coprocessor, NEON — has zero credible sites on
every stream (SMLALD's one site per census is the
data-table word the audit already classified). The
empirical record is now a proven property of the decoder
over the census streams, which is what I-2/V-2 asked for.

## Task CM — MMIO triage; lane-accuracy + shadow-aperture defects; the re-pin (2026-12-14)

The completeness audit's P-1/P-2 risk register is closed:
every reached/referenced MMIO family on both cores is
classified CONTRACT / STORE-ONLY / READ-ONLY HW STATE with
owner evidence in `docs/emulator-completeness-audit.md`
§4.2/§4.3. Contracts modelled: peripheral models 9–15
(A208 commit busy bit, A21F status/set/clear, A224 power
handshake, A00C settle status, A002 busy bit, A001/A00A
status bases + A205 identity constants, CCNI symmetry),
GPT channel counters + common status page, the DWT block,
and the DSP C-space windows (`0xC0000000`, C900/C902–C905
siblings) with fail-loud guards on the rest of C-space.

Three execution defects were found and fixed:

1. **Sub-word MMIO clobber.** Generic MMIO/PPB/cache writes
   stored the bare sub-word value at the aligned key (wiping
   sibling bytes) and sub-word reads returned the whole word
   unshifted. Reached sites (`0xA2030C50` byte toggle,
   `0xA212056A` byte strobe, GPT channel-page byte RMW,
   engine/A004 byte config) survived only because sibling
   bytes were 0 at that point. All paths are now
   lane-accurate, including modelled registers (sub-word
   writes splice and re-enter the model's contract).
2. **DWT unmapped.** `0xE0001000` BusFaulted; the audit's
   "generic PPB store" claim was wrong. The watchpoint
   setter (`0x081CECDC`, gates on CTRL>>28 NUMCOMP) and
   crash-dump path now run against a mapped DWT
   (NUMCOMP=4 MODELLED, CYCCNT counts, comparators store).
3. **DSP shadow aperture.** In the SoC the DSP core's whole
   `0xA0000000` window was a private store: CCNI doorbell/
   busy and every shared A-family diverged from the CM4
   machine, so a DSP-initiated CCNI send (DSP file `0x17840`)
   silently vanished. The aperture now routes to the
   machine's bus and the DSP doorbell is modelled (model
   15). Related: DSP `0xA2130418` read a frozen 0 (all GPT
   channel counters now run), the DSP chronological
   `mmioLog` saturated and dropped first touches (a
   non-saturating first-touch summary now sits beside it),
   and write-first C-space accesses silently allocated
   sparse pages (guards now fault both ways).

**Re-pin (explained, qualitative pins unchanged).** Model 9
posts the A208 commit busy bit (`+0x74` bit 8) for the
modelled 10 µs, so each of the 62 mapped-boot commit polls
spins instead of exiting on a stored 0 (+0x74 reads over the
run: ~197 → 1,477). Mapped S865: assert entry 17,253,287 →
17,307,263; budget-bound total 63,824,827 → 63,814,595, end
pc `0x081CBC86` → `0x081CBC84` (spins consume cycles the
handler poll loop previously used). Mapped S705 crash entry
17,240,040 → 17,294,982; total 63,824,061 → 63,813,143, end
pc `0x081CBC7E` → `0x081CBC80`. Erased totals move by
+60/+62/+60 instructions (S865/S605/S705) with end-pc phase
shifts in the same handler poll loop. Same asserts, same
single fault events, same search/send/host-init counts,
same NVDM directory — only poll-spin counts moved, exactly
as the modelled contract predicts.

## Task CR — the genuine evidence arrives: both genuine-state walls fall; the boot stops 249M instructions in, on a string scan off the end of the flash (2026-12-14)

The maintainer supplied the evidence bundle Task CJ's Lab
button exists for — from a real S865 right earbud running
V310.1.865.10.ULTRA.v1.5.0, assembled offline from one full
8 MB flash read — plus the full redacted image it was cut
from (evidence held outside the repo; full record in
`docs/evidence-arrival-report.md`). The register leg is the
honest no-host-route record (Task BO), so the register side
is Task CK's reconstruction, implemented here
(`emulator/securityReconstruction.ts`) and validated
against the real dump. All runs below boot the stock S865
image with the source-built boot region; no existing pin
moves — the template and erased trajectories are untouched
(the one machine change, a second loadable NVDM area,
defaults to the erased state every existing test boots
with).

**The inventory (parser-proven).** Exactly two NVDM areas
exist in the image: area 1 at phys 0x408000 (317 live
records, all checksums valid — the shipped bundle file)
and **area 0 at phys 0x7F0000** (137 live + 1 superseded,
all checksums valid), the runtime area this emulator
modelled as blank. BV's missing pair is there: **AB15
"20F5" (321 B, flash 0x7F5B6A) and "20F6" (161 B, flash
0x7F5CCB)**, live, genuine (not redacted), at exactly the
loader's demanded sizes. The loader's other seven items
sit in area 1. Item 2000's pass counter (byte 3) is 3 in
the genuine area 1 — CK's reconstruction precondition
holds on the real data, its 2016/2017 cross-check passes,
and the reconstructed store carries exactly 35 non-0xFF
bytes (30 byte-exact + 5 validity properties), with 0x1A3
left blank per the spec. The machine gained the intake
for area 0 (`setNvdmArea0`, phys 0x7F0000, 0x10000 bytes,
overlay semantics as area 1).

**Runs A/B — CK's arrival experiments, confirmed.** With
both genuine areas loaded and the registers blank, NVDM
init accepts both areas as formatted (**zero page
programs into area 0** — the blank-part boot formats it,
the genuine boot does not), the by-name directory builds
with area 1's 317 markers, the chain is entered, and the
register reads before the park are, in order: offset 0x08
(1 B — the runtime lazy getter at 0x08266A08, called on
the boot path before the chain; the one read CK §6 did
not enumerate, and not a chain reader), reader 3's record
at 0x33 (3 B), reader 4's byte at 0x1A3. The boot parks at
the **line-501 assert, entered at instruction 16,098,515
(LR 0x081D1F13)**, single fault event, handler poll park
(pc 0x081CBC7C, ipsr 6) — the template wall (17,307,263)
reached 1,208,748 instructions earlier, the delta being
the skipped area-0 format and the genuine area-1 scan.
With the reconstructed store loaded instead (run B) the
trajectory is **bit-identical** — same assert entry, same
totals, same read multiset — exactly CK §6's prediction:
the reconstruction sits after reader 4 in chain order, so
a full boot cannot exercise it, and the park confirms the
completion residue is one byte. The reconstruction's own
validation is the merge fixed point (harness: a copy of
the genuine area with the pass counter at 0): all six
merge readers write back; the five items 2016/2017/2018/
201C/201E rebuild byte-identically (the write layer leaves
them in place), every item's record-derived entry 0 is
byte-exact, item 2000's counter returns to 3 — and item
201D's rebuilt payload differs in exactly one derived
byte (offset 11, 0x1C → 0x1A), with base-item dependence
refuted by experiment (the template item as base drifts
identically): reader 26's interpolation for that byte
consumes a shared-struct field fed by register records
the reconstruction does not cover, so CK §6's "pure
function of (item, record)" premise is refined for this
one item. The §5 reconstruction stands.

**Run C — the chain and the loader complete.** The
reconstructed store plus offset 0x1A3 set to 0x00 — the
minimal value satisfying CK's proven ≠ 0xFF property; its
nibbles are invented, and per CK §4.2 the invented content
of the whole trajectory is that one byte's two fields and
their consumers (reader 16's gated applies, not taken at
low nibble 0; the cached field at 0x1420994E). The store
loads through `setSecurityRegisters`, so the
synthetic-factory-state flag stays false. Result: **no
assert in 600M cycles**. The chain runs in full on
genuine items (289 register-byte reads; the merge family
reads the reconstructed records at 0x131–0x153; counter 3,
so no rebuilds and no persistence saves — the genuine
area needs none). The state-restore loader (entered at
instruction 18,641,914) completes all nine verify-A
restores — 20F1 (15 B), 20F2 (18), 20F3 (81), 20F4 (161),
**20F5 (321 B, verify-A entered at instruction
18,771,317)**, 20F6 (161), 2021 (85), 204A (18), 2300
(11) — the pair found in area 0 through the per-area find.
BV's wall does not exist on genuine state. Host-init
completes; the channel-send wrapper fires 105,526 times
before the stop (9 in every parked boot); Phase-3
suspects stay 0/0/0 (no host has connected).

**The new furthest point.** At cycle **502,430,294**
(instruction **248,925,385**) the core raises a BusFault
(exception 5) on a read at **0x800000** — the first
address past the modelled 8 MiB flash — and parks in the
BusFault handler's poll loop (pc 0x081CBC7E, ipsr 5;
budget-bound total 303,738,557 instructions at 600M
cycles). The site is identified from a snapshot taken at
the raise, before the handler ran: the faulting load is
`ldrb.w r3, [r0], #1` at **0x081CB202**, the tail loop of
the memchr-shaped routine at 0x081CB1A0 (byte value
masked to 0xFF, word-at-a-time SWAR main loop), called
from **0x08305F68** (return address 0x08305F6C) inside a
record-field walker that measures a string field as
`memchr(value, 0, declared length)` — cursor-advancing
record walk at 0x08305F5A: it loads the field's value
pointer and its declared length from the record under
walk, calls memchr for a NUL (r1 = 0), and clamps the
stored length to the NUL offset when found. No NUL was
found: the scan pointer walked from the value to the end
of the flash array (r0 = 0x800001, post-incremented, at
the raise). **Classification: open.** The mechanism is
proven; the cause is not. What state the walker was
walking — which table, filled by whom, with what declared
length — is unidentified, and two live possibilities
stand: the table/length state is a product of a subsystem
the emulator models only partially (a live DSP or a
peripheral contract would fill it differently, and the
genuine bud never sends the scan there), or the genuine
firmware, fed this state, would march off the array too —
in which case what the real XIP window does at phys
0x800000 (wrap, 0xFF fill, fault) becomes the deciding
question, and no evidence in hand answers it. No scratch
bypass was run. D1 is not claimed: host-init completes
and the boot runs ~249M instructions into runtime, but
no steady state has been characterised, and the fully
genuine completing boot still waits on the one external
byte (0x1A3 exact) — run C's trajectory past reader 4 is
genuine in every input except that byte's two nibble
fields, as labelled. Pins: the new configuration's pins
live in `emulator/evidenceBoot.test.ts`; no prior pin
moves.

## Task CS — the memchr wall dissected: the flash masked alias served erased bytes; the scan was genuine, the window was not (2026-12-14)

Task CR's new furthest point — run C's BusFault at cycle
502,430,294 (instruction 248,925,385), a read at phys
0x800000 from the memchr tail loop — is dissected here from
Run C machine state, reproduced exactly before any change
(fault event identical: exc 5, addr 0x800000, same cycle).

**Provenance (measured, not inferred).** The caller chain
is the firmware's printf core: entry 0x08305D80 (worker
0x08305CA4), called from the wrapper at 0x08308404 (return
0x08308409), itself called from 0x08315DA2. The %s handler
at 0x08305F5A walks a cursor over a RAM argument array: it
loads the slot value as the string pointer and the stream
struct's field +4 (0x402FD18 + 4) as the length, calls
memchr(value, 0, length) at 0x08305F68, and clamps the
stored length to the NUL offset when one is found. At the
faulting call (entered memchr at instruction 206,983,840 —
the run's only phys-form call) the state is: slot at RAM
0x402FF60, value **0x0000012C**; length **0xFFFFFFFF** —
the formatter's precision for a spec with no precision
given (-1), not a stored length from any record; spec
character 's' (r7 = 0x73); argument index 9 (r11). Sibling
calls of the same print family at instructions 206,833,148
and 206,981,849 measure the XIP strings at 0x0830E487
("MPLOG") and 0x08329DF5 ("warning") and return normally.
The measured field is therefore a runtime logging
argument — the word 300 in a %s slot — not an NVDM record
field.

**Mechanism.** memchr (0x081CB1A0) opens with
`cmp r2, #0x10; blt` — signed — so length 0xFFFFFFFF takes
the byte-at-a-time tail loop at 0x081CB200 directly, never
the word loop. The loop scanned **0x7EFFD0 bytes** (r0
0x12C → 0x800001, post-incremented at the raise; tail-loop
state sampled at instruction 248,598,964: r0 = 0x7F00FC,
r2 = 0xFF81002F, last byte read 0xFF) at ~5 instructions
per byte, and found no 0x00 — because in the emulator's
flash byte path there was none to find: scanning the
machine's own byte view over [0x12C, 0x800000) yields one
constant run of 0xFF, segment content, NVDM areas and
boot region notwithstanding.

**Root cause — an emulator model gap.** `flashByte`,
`flashRead` and `flashWriteByte` computed the phys offset
as `addr − FLASH_XIP_BASE`, which wraps for masked-alias
addresses (addr < 0x08000000); every backing-store check
then required the XIP form, so an alias read fell through
to the erased return. The region decoder has always
routed the alias to the flash region; the backing never
served it. Task BR recorded the assumption this rested on
— "no observed trajectory reads segment content through
the alias; it keeps its historical erased read" — and
this trajectory falsifies it: the genuine firmware
addresses a string through the alias in normal runtime
logging. (The Task AH strlen(0) walk had the same
signature but a decoder-bug provenance; this one is a
genuine call on a genuine trajectory.)

**Redaction verdict: not an artefact.** The measured
value is a runtime RAM word, the length is the
formatter's own default, and no redacted record stands
anywhere in the chain (CR §4 already showed the boot path
consumes no redacted record; this call is post-host-init
logging besides). The byte the genuine layout serves at
phys 0x12C — in the source-built, capture-verified boot
region — is **0x00, the first byte**: on genuine bytes
the measure ends immediately, returning length 0. What
the real XIP window returns at phys 0x800000 itself is
**unsettled and now moot for this wall**: no evidence in
the repo describes the window past the array (the
dumper's reads are device-side storage reads, not the
core window), and with the alias serving genuine bytes
the scan never approaches it. The observation that would
settle it is a deliberate core-window read past the array
on hardware; nothing in this run needs it.

**Fix (minimal, model-side).** The three flash paths now
normalise the phys offset — XIP form subtracts
FLASH_XIP_BASE, alias form passes through — so both
address forms serve the same backing (segments, boot
region, both NVDM areas, overlay above all). Pins
(`emulator/evidenceBoot.test.ts`): alias ≡ XIP reads at
sizes 1/2/4 across segments, boot region, both areas and
a gap; a program write through one form visible in the
other; the genuine memchr called directly on
(0x12C, 0, 0xFFFFFFFF) returns 0x12C at once.

**New furthest point (run C, same configuration).** No
fault event in 600M cycles and no assert; the loader and
all nine restores are unchanged; the channel sends climb
six past the old stop and **plateau at 105,532** (frozen
from before cycle 450M through the budget end in sampled
runs), and the trajectory settles into the thread-mode
poll at 0x081CBC7E–86 (ipsr 0 — the same loop body the
fault parks used, here reached with no fault) for the
remaining ~150M cycles: budget-bound total 304,186,361
instructions, end pc 0x081CBC86. That is a characterised
quiescent state — no host has connected, so nothing
further is expected to move — but D1's steady-state
wording remains the audit's to settle, and the fully
genuine completing boot still waits on the exact 0x1A3
byte (run C's one labelled invented byte, unchanged).

## Task CU — the D3 attempt: the "quiescent poll" is a non-returning subsystem completion wait, and it stands in front of the lifecycle (2026-12-14)

Task CS characterised run C's end state as a thread-mode
poll and left its nature there. Task CU, attempting the
D3 virtual-host lifecycle from that state, dissected the
poll — and it is not an idle loop. It is the completion
wait of the subsystem-block machinery (peripherals.ts
model 5), entered exactly once and never returning:

**The wait.** The dispatcher at flash 0x081CB774 is
called 6,819 times over the boot; its completion waiter
at 0x081CBC74 is entered once, at instruction
207,570,885, with r0 = 0 (subsystem index 0), r1 =
0x0428F2D4 (the transfer buffer, in the 0x0428Fxxx
window), r2 = 0x800 (its length), r3 = 0x0830C24C (the
flash table of block bases), lr = 0x081CBCFB. The loop
body (0x081CBC7C–0x081CBC8C, single-stepped on the core's
own decoder) polls three things, with no timeout and no
yield: +0x28 bit 6 of block 0 (0xA0040000) is an abort
exit; the per-index state byte in RAM2 (0x1420904F —
reads 1; the sibling byte at 0x14209056 also reads 1)
selects the completion bit in the block's +0x20
register — state 1 wants bit 16, state 2 wants bit 31.
Model 5 posts only +0x28 bit 5, the commit-ready flag
(+0x28 reads 0x20 at quiescence, exactly as modelled);
+0x20 is STORE-ONLY — audit §4.2's row for this block
already names "handler poll loop reads +0x20/+0x28 pair"
and records +0x20 "written once (0)". The bit the wait
needs is hardware-posted by the subsystem, and no model
posts it. The boot's last runtime act is therefore a
0x800-byte subsystem-0 transfer whose completion the
emulator cannot signal.

**Why nothing else can move.** The wait runs at
BASEPRI 0x10 (PRIMASK 0). The NVIC enabled set at
quiescence is exactly {14, 17, 18, 19} — IRQ 19 is the
CCNI DSP→CM4 IRQ — all four vectors the shared sysram
trampoline 0x04000529, at priority bytes 0x70, 0xA0,
0xF0, 0x50 respectively: every one masked at BASEPRI
0x10. Sampling 100M further cycles at 1M spacing: pc
never leaves 0x081CBC7C–0x081CBC90, ipsr never nonzero,
channel sends frozen at 105,532, and watchpoints on the
AWS global (0x1424193C) and the RHOS context
(0x142318B0) record no write after instruction 20M.
The RTOS never reschedules out of the wait, so there is
no running stack for a host to connect to: the three
Phase-3 suspects (0x081FA390, 0x082966B8, 0x082954DC),
the RHOS entry points (0x081FA608, 0x081FAB14), the AWS
MCE event/state/link/message/connection procedures
(0x08295158, 0x08295798, 0x08295A78, 0x08295B50,
0x08296038, 0x08295C10) and the GAP authentication
follow-up (0x0827801C) all stay at 0 over 700M cycles.
**D3 is blocked one step before the lifecycle**: not at
pairing or authentication — the evidence's
synthetic-redacted identity material (paired-host
tables, AB15/FC20) is never reached, and no conclusion
here rests on it — but at an unmodelled subsystem
completion contract. No claim about the suspects'
behaviour, and none about the double-connection bug,
is available from this run; suspect movement remains
that task's gate.

**The blocker is a family, not a bit (counterfactual,
scratch-grade).** In an exploratory run — not a model
change — the +0x20 word was hand-posted with bit 16
after quiescence. The first wait returned; the firmware
issued a second subsystem wait (waiter count 2), and
within the next 300M cycles the run took a BusFault on
a read of the unmapped vendor-PPB address 0xE0101000
and ended in the handler (ipsr 5, end instruction
472,864,586), sends still 105,532, suspects still 0.
So behind the first wait stand at least a second wait
of the same family and one further unmodelled surface;
posting bits by hand is not a path to D3.

**Settling observation.** The subsystem family's +0x20
completion contract — which operation posts which bit,
on what subsystem event — read off the dispatcher's
callers the way model 5's +0x28 contract was read off
the commit helper, or a hardware trace of +0x20 across
a subsystem transfer. Pins: `emulator/d3Lifecycle.test.ts`
(the wait's identity and frozen surface, plus the
labelled counterfactual); no prior pin moves. This
addendum also refines Task CS's wording above: the
"thread-mode poll" is this wait — quiescent only in
the sense that the firmware, on hardware, would be
woken out of it by the subsystem it is waiting on.

## Task CW — the +0x20 completion contract derived and modelled (model 5b); both waits complete; the run ends in the firmware's deliberate fatal, one wall further (2026-12-14)

Task CU left the subsystem completion wait as the boot's
terminal state and named the settling work: derive the
+0x20 contract from the dispatcher's callers. Done —
every claim below is read off the S865 image's own code
(flash VA = 0x08122000 + file offset in the raw image);
nothing is hand-posted in the shipped model.

**Correction to the Task CU addendum.** The waiter's
state-2 completion bit is +0x20 bit **0**, not bit 31:
the poll loads +0x20 and shifts LSL #31 (instruction
0x07D2 at 0x081CBC88), which tests bit 0. State 1 shifts
LSL #15, testing bit 16, as CU recorded.

**The waiter's full contract.** Waiter 0x081CBC74(idx):
r3 = block table[idx] (table at flash 0x0830C24C =
{0xA0040000, 0xA0050000, 0xA0060000}). The loop polls
+0x28 bit 6 (LSL #25; the abort exit — nothing in any
trajectory posts it, and no model posts it) and the
per-index wait-state byte at RAM2 0x1420904F[idx]:
state 1 → +0x20 bit 16, state 2 → +0x20 bit 0. The
wait-state byte is written ONLY by the three profile
setters below, so the completion kind is chosen by
whichever profile the firmware armed last.

**What the dispatcher moves.** Dispatcher
0x081CB774(idx, value): when the gate-state byte (RAM2
0x14209056[idx]) is 1 it tail-calls commit helper
0x081CC1CA(block, value), which polls +0x28 bit 5
(model 5's contract) and writes the value to block
+0x04; wrapper 0x081CB794 commits a whole buffer
byte-by-byte through it. +0x04 is a byte-stream data
port (boot stream: 0x05, 0x5D, 0x10, 0x00, 0x41, 0x0F,
0xFF, …) — the "transfer" the completion belongs to is
the profile-guided byte stream the firmware clocks
into the block, and completion is per-profile, not
per-byte: the commit helper never touches +0x20.

**The arm encodings (the contract).** Three profile
setters, all gated on the gate byte ≠ 0, all writing
the wait-state array 0x1420904F:
- 0x081CBA94 → profile 0x081CC1E6 writes +0x24 =
  b | a<<8 and **+0x48 = c | 0x100 — bit 8 of the +0x48
  word is ORed in unconditionally** (boot value
  0x177); byte +0x18 = 3, byte +0x0E |= 1. Then
  wait-state := **1** (kind 1, completion bit 16).
- 0x081CBA58 → profile 0x081CC1D4 writes +0x48 = 0,
  **byte +0x20 = 1** (bit 0 of the control word), byte
  +0x19 = 3, byte +0x0F = 3. Then wait-state := **2**
  (kind 2, completion bit 0).
- 0x081CBAD0 → profile 0x081CC200 writes +0x24 = 0,
  +0x48 = 0, **byte +0x20 = 0**. Then wait-state := 0
  (no wait).
So the firmware arms completion in the block's own
registers: kind 1 by the bit-8 marker in the +0x48
configuration word, kind 2 by bit 0 of the +0x20
control word itself; writing byte +0x20 = 0 (profile
200) or the reset helper's zeroing word (0x081CC358)
disarms. The only other +0x20 writer in the image is
the diagnostic ack 0x081CC3B0 (byte 3 = 1). Readers:
the waiter, and diagnostic query 0x081E31F4, which
tests bits 16 OR 0 as "operation complete" and acks
via the byte-3 write — the same two bits, confirming
the pair is the block's completion status, full stop.
Start function 0x081CB884(idx, ptr, word2) requires
gate == 1, records the descriptor at RAM2 0x14208FC4
+ idx*8, sets gate := 2 and profile-state
(0x14209052[idx]) := 1, and programs the block
(+0x50/+0x51 = 1, +0x14 = 0x01010801, byte +0x0C = 1,
byte +0x0D = 3, channel bytes from tables 0x0830C238
and 0x0830C241).

**Model 5b (as shipped in peripherals.ts).** Per block:
the +0x20 word's hardware-owned bits are bits 16 and
0; the read returns (guest-stored & ~mask) | posted.
Writes to +0x48 with bit 8 set arm kind 1; a write
covering byte 0 of +0x20 treats the byte's bit 0 as
the control bit itself: byte value 1 arms kind 2,
byte value 0 disarms (profiles 1D4/200 and the reset
zeroing all land there). An armed kind's bit posts
once ≥10 µs of modelled time has passed since the
block's last span write — model 5's settle timestamp,
the same evidentiary basis as the +0x28 bit-5 rule —
and stays latched until a disarm or re-arm. The model
claims the arm/post/disarm semantics and nothing about
real hardware timing; 10 µs is the settle convention,
not a measured subsystem latency.

**The 0xE0101000 census.** Exactly one literal pool in
the S865 app image (0x081E57A8) and one referencing
instruction (0x081E56DE), inside diagnostic function
0x081E5678, which reads the words at 0xE0101000 and
0xE0101004 (and 0xA2240214) and passes each only to log
function 0x8309260 — no branch, no store, no other
consumer; no writer anywhere in the app image or the
boot-region image. Classification: READ-ONLY HW STATE
(both words). They are now routed to the PPB read path
and return 0 — the same disposition as the GPT
status-page words. (Literal pools naming 0xE0102000
exist at six sites but no PC-relative load references
any of them; not modelled, never reached.)

**The genuine boot on the model** (run-C configuration,
1,100M-cycle budget, stop at first fault; counts
identical across repeated runs). Dispatcher 6,819
calls, commit helper 1,955,967 entries, sends plateau
105,532 (reached at cycle ~430M). The waiter is
entered twice and returns both times: instruction
207,570,885 (index 0, from init 0x081E3284 via open
0x081CBCDC) and 502,390,082 (index 0 again, from the
periodic service pass at 0x081E356C). Open runs 3×,
start 2× (indices 0 and 2), init 2×; the diagnostic
function runs once (207,641,892) and reads the
0xE0101000 words without fault. Between ~208M and
~502M instructions the core rests in the sysram
timer-wait at 0x04000A66 — `ldr r2, [r0, #24]; loop:
cmp elapsed, r1; ldr r3, [r0, #24]; subs; b loop` —
spinning until a counter advances; the service pass
emerging from it at 502,390,070 is the wait returning
on the modelled clocks, not an interrupt: the shared
IRQ trampoline at 0x04000529 is entered **zero** times
in the whole run, and the channel task at 0x08232228
never runs. So: the masked permanent freeze is gone
and the boot is live, but a true RTOS idle (interrupts
taken, scheduler visibly cycling tasks) is NOT yet
demonstrated.

**The new furthest point — the firmware's deliberate
fatal.** At instruction 502,092,767 the periodic loop
at 0x081D9340 calls the state-checked transfer wrapper
0x08267E20 from 0x081D93BE with (r0 = 0x0600DB16,
r1 = 0x0600DAD5, r2 = 0x40C). The wrapper first calls
check 0x81E4F7A, which returns 0 only if the query
behind veneer 0x8309770 (target sysram 0x040019F8,
argument 0) returns exactly 4; it does not. The
wrapper then takes the firmware's fatal idiom (twin
wrapper 0x08267DD4 records type 1; a third instance of
the idiom's `mvn r3, #14` sits at 0x0834292C, outside
the CM4 app flow): mask interrupts, set the state bit
via 0x81E55F2, store the record {2, 0x0600DB16,
0x0600DAD5, 0x40C} at RAM 0x14240558, set SCB_CCR
UNALIGN_TRP (the path sets it itself, at 0xE000ED14),
and store through 0xFFFFFFF1 (= ~14). The run's only
fault follows: UsageFault, "Unaligned 32-bit write at
0xfffffff1 (UNALIGN_TRP set)", cycle 1,075,968,801 —
after which the core sits in the fatal handler's own
sysram wait (ipsr 6, pc in 0x04000A66–0x04000A76).
This is not an emulator surface: the address is
manufactured by the firmware, and the record it leaves
is the firmware's own account of why. What would
settle the wall behind it: what the sysram query at
0x040019F8 reads and which agent advances it to 4 —
on the CCNI link-state pattern (peripherals.ts model
8), a shared-RAM state word advanced by another core
is the standing hypothesis, to be proven by censusing
that sysram function and its data, or by a hardware
trace. It is characterised here, not modelled; no
state is hand-posted.

**D3 status.** The Phase-3 suspects and every
AWS/RHOS/GAP lifecycle entry remain at 0 on the full
trajectory. The lifecycle is no longer blocked by the
completion wait; it is blocked one level further on,
at the fatal path in the periodic service loop, before
any connectable idle exists. Suspect movement remains
the gate for the lifecycle task proper.

**Side effect on the Task CR pins (runs A/B).** Model
5b also moves the post-assert tail of the evidence
runs A and B: their pinned total instruction count at
the runUntil chunk boundary changes from 19,235,390
to 18,691,749 (both runs, still bit-identical to each
other). Mechanism, verified by bisecting peripherals.ts
and instrumenting the +0x20 read path: block 0 is
armed (kind 1) during the early bring-up that precedes
the calibration assert, and the assert path itself
reads +0x20 twice (cycles 34,950,683 and 34,961,881)
in the diagnostic-query pattern — under the old
STORE-ONLY read it saw 0 ("not complete"); under
model 5b the first read returns the posted bit 16,
the path re-arms the block (+0x48) and the second
read returns 0. The assert entry (instruction
16,098,515), the line-501 argument and the
security-register read sequence are unchanged; only
the handler tail after the modelled status read
moved. The two pins are re-set to the modelled value
in evidenceBoot.test.ts with this explanation.

**Side effect on cm4.test.ts (stock boots).** The
same read pair (cycles 7,585,969 / 7,597,307, first
read returning the posted bit 16) is on the stock
boots' bring-up path. One pin re-set cleanly: the
AH4 wall-crossing total (10,670,200 → 9,332,535;
its qualitative pins — one fault, no assert, engine
polling — all pass; the pin also subsumes the +60
pristine drift CR/CS flagged, noted in its comment).
The four furthest-point tests (S865 AH4, S605 BL,
S705 CI erased and mapped) are NOT re-pinned by
Task CW, deliberately: their totals move (to
58,767,918 / 58,769,816 / 58,765,790 / 56,103,860)
AND their end state changes qualitatively. In those
boots the MemManage handler's own end path polls the
same +0x20 completion; pre-5b it never completed and
the handler appeared parked in the waiter loop
(end pc 0x081CBC86/80). With the completion
modelled, the poll completes and the handler runs
its full cyclic body indefinitely — measured on the
S865 erased boot over 600M cycles: ipsr 5
throughout, the single registry fault unchanged, no
fatal-wrapper entry, and a steady period of ~100M
cycles (~49.66M instructions) cycling sysram, RAM2-
alias code (0x14201Dxx), the state-query region
(0x040019FE) and the flash service functions. The
budget-end pc in those tests is therefore a phase of
a cycle, not a park, and their names/narratives
("handler ends in its poll loop") need a dedicated
re-characterisation pass; Task CW leaves the four
tests at their Task CM pins, failing on the totals,
rather than pin a phase it has not characterised
per model. The remaining cm4 failure in the CW
verification run — the AH4 conditional-breakpoint
ordering test — is pre-existing pin drift,
bit-identical with and without model 5b (received
3,395,013 against a 3,393,081 pin on the pristine
tree too); it is the re-pin investigation Task
CR/CS already owed, and Task CW leaves it untouched.

## Task CY — the sysram state query censused: the word is the CM4 host stack's own module-state byte; its only 4-writer is the sysram host-init, which the fatal's own handler runs 2,468 instructions too late (2026-12-14)

Task CW left the deliberate fatal characterised and named
the settling work: census sysram 0x040019F8 and find which
agent advances its word to 4. Done — every claim below is
read off the S865 images' own code or traced on the
genuine boot (run-C configuration, model 5b, watchpoints
on both state words, breakpoints on both setters, the
host-init entry and the check). CW's standing hypothesis
(CCNI link state, advanced by another core) is REFUTED
for the word the fatal checks; it survives, in narrowed
form, only for the sibling word the funnel waits on.

**The query.** Sysram 0x040019F8(module): `cmp r0, #1;
itte ls; ldr r3, [pc] (= 0x0428FCDC); ldrsb r0, [r3, r0,
lsl #2]; movhi r0, #-1; bx lr` — for module 0 or 1 it
returns the SIGN-EXTENDED BYTE at 0x0428FCDC + module*4
(the low byte of that word); for any other module, −1.
The "sibling" 0x040019FE is not a function: it is the
address of that `ldrsb` instruction itself, which is why
the MemManage handler's cyclic body (Task CW) was seen
passing through it. The table's context block sits at
0x0428FCC0 (table = ctx + 0x1C); no image holds a literal
for the ctx base. A second, flash-resident copy of the
same query exists at 0x08344220 (five callers, all in
the 0x08342xxx–0x08345xxx library region); the fatal
path uses the sysram copy via veneer 0x08309770
(literal 0x040019F9). Direct sysram callers of the query:
0x040005D0, 0x04000602, 0x040006A0, 0x040006DE,
0x040031CA (the log-gate cluster). In flash, the only
callers of the module-0 check (below) are the two fatal
wrappers.

**The check.** Flash 0x081E4F7A: `r0 = 0; bl veneer
0x08309770; r0 -= 4; if (r0 != 0) r0 = -1` — returns 0
iff query(0) == 4, else −1. Wrapper 0x08267E20 (twin
0x08267DD4, record type 1) tail-calls the real transfer
function 0x0826774C when the check returns 0; on −1 it
takes the fatal idiom CW recorded. The wrappers are the
check's only callers (BL census of the app image).

**The setters (complete writer census).** Literal-pool
census for 0x0428FCDC / 0x1428FCDC over all four images
(flash app, sysram as loaded by the movers, boot region,
DSP0 S865): exactly three literal sites — flash
0x081D0538, flash 0x081D0564, sysram 0x04001A08 (the
query itself) — plus one in the boot region
(0x0800555C), whose only referencing function
(0x080053BC) READS the byte (compares == 2). The DSP0
image contains no reference to either alias of the
table base at all. The writers are two flash setters
and one zeroing:

- Setter A, 0x081D0528(module, value): if module != 0,
  returns −1 and stores nothing; else `str value,
  [0x0428FCDC]` (a word store; the query reads its low
  byte) and returns value. All call sites pass module 0:
  - 0x08261B70 with (0, 1) — main/platform init;
  - 0x081E113E with (0, 3), then 0x081E114C with (0, 2)
    — the power-state function 0x081E1108, arg == 2 path
    (3 is transient; it then calls veneer 0x08309F20 and
    re-stores its own argument, 2);
  - 0x08261B0A with (0, 2) — a shutdown/reset tail
    (calls 0x08308D10, then hangs);
  - trampoline 0x082693A4 (`movs r1, #4; movs r0, #0;
    b.w setter A`) — the ONLY writer of 4 anywhere —
    reached from sysram veneer 0x04023960, called at
    0x04000140 inside the sysram host-init (below).
- Setter B, 0x081D053C(module, x): `str.w 1,
  [table + module*4]` for ANY module (no range check),
  plus an MMIO configuration block (0xA2230000 /
  0xA2090000) when module == 1. Its only caller is the
  send funnel's first-call init at 0x081D9326, with
  module 1. (This is the function Task CG modelled as
  the CCNI channel-1 registration; both readings name
  the same store — word 1 of this table is the slot the
  funnel then waits on.)
- Zeroing: the log-init subtree clears the ctx block
  and both words early (traced: word stores of 0 at
  insns 1,065,862 / 1,065,865, pc 0x08266646).

So the encoding is an init-stage state byte per module,
not a link bitmap: module 0 takes 1 at platform init,
2 from the power-state/shutdown paths, 3 transiently
inside the power-state path, and 4 only when the host
stack's own init completes its fourth step. Value 4
means "host stack initialised" — which is exactly what
a state-checked transfer wrapper would gate on.

**Who advances module 1 (the funnel's wait).** The
periodic loop inside the send funnel (0x081D9340) polls
query(1): 2 or 3 releases the send path; otherwise,
every 1,000th iteration (and when 0x081E0CC4 returns 0),
it attempts the state-checked transfer at 0x081D93BE —
the fatal's call site. No writer of 2 or 3 to word 1
exists in the flash app, sysram, the boot region or
the DSP0 image (the literal census above, plus setter
B's single caller writing only 1). The advancing agent
for word 1 remains, as Task CG modelled it, the
DSP-side CCNI driver — framework code present in
neither image — and soc.ts `serviceCcniLinkState`
performs its observable effect (1 → 2 once the DSP is
released and booted). That mechanism is NOT what the
fatal checks: the fatal gates on word 0.

**The traced genuine boot (the deciding evidence).**
Watchpoints on 0x0428FCDC–0x0428FCE8 recorded exactly
five writes in the whole run to the fatal: the zeroing
pair (insns 1,065,862 / 1,065,865), setter A (0, 1) at
insn 1,069,757 (lr 0x08261B75, main init), setter B
word 1 = 1 at insn 208,081,045 (funnel init), and
setter A (0, 4) at insn 502,095,235 (lr 0x04000145 —
the host-init). The host-init entry 0x04000120 was
entered exactly ONCE in the run, at insn 502,094,031 —
1,264 instructions AFTER the fatal wrapper's entry
(502,092,767) and 2,468 before it armed 4 — with
ipsr 6: it ran inside the UsageFault handler the fatal
itself raised. At the check (insn 502,092,790) word 0
read 1, as it had since insn 1,069,757. The power-state
function was never entered (0 hits); SysTick was never
configured (SYST CSR and RVR read 0 at every 10M-cycle
sample; zero writes to SYST or ICSR in the whole run);
the PendSV (0x14202791), SysTick (0x14202805) and
SVCall (0x14202711) vectors were never entered; the
shared IRQ trampoline was never entered (CW's pin).

**Why host-init runs when it runs.** The sysram
host-init 0x04000120 is called from exactly one site:
0x040002AE, inside the common fault-handler prologue
at 0x04000220 — the prologue every configurable-fault
wrapper (MemManage 0x040002F6, BusFault 0x04000304,
UsageFault 0x04000312, DebugMon 0x04000320) falls
through: it masks interrupts, saves the interrupted
context through the restore block at 0x04000240
(switching to the stack slot at 0x142412A8), calls the
host-init, then dispatches the real handler body
through the pointer at literal 0x04000364
(= 0x082686A5) with r1 = the exception number. The
shared IRQ trampoline 0x04000528 does NOT pass through
this prologue (it dispatches its handler table at
0x1420905C directly), so peripheral IRQs do not arm
the word; and this firmware configures no SysTick in
this trajectory, so no tick does either. In the stock
trajectory the init got its slice at insn 1,428,386
because the DUMMYEND MemManage fault (Task AH4) entered
this prologue; the genuine trajectory, with the boot
region present and models 1–15 in place, raises NO
fault of any kind before the funnel's check — the boot
is, in this one respect, too clean: the first fault in
502M instructions is the deliberate fatal itself, and
its own handler is what finally runs the init, 2,468
instructions after the value was needed. This is the
AH3 pattern (init landing just after the assert that
needed it) recurring one level up, with the mechanism
now fully traced.

**Model decision: nothing modelled, by evidence.** The
advancing agent is CM4 firmware code that exists in
the image and executes correctly in the emulator — it
is starved, not missing: no model may honestly run it
earlier without inventing the event that schedules it.
The candidate scheduling events are each excluded or
unproven on this trajectory: SysTick (never configured
— CSR/RVR stay 0, so a tick model would be inventing
firmware behaviour), PendSV/SVCall (never pended —
zero ICSR writes), peripheral IRQs (the trampoline
does not run the init prologue, so even a perfectly
modelled GPT IRQ would not arm the word), a DSP
milestone (the DSP image holds no reference to the
table; word 0 is CM4-private state), and an earlier
fault (none occurs; modelling one would be staging
the evidence). The dependency ordering is therefore:
D1's next step is NOT this word — it is identifying
what, on real hardware, enters the fault prologue (or
otherwise starts the host-init) before the funnel's
first state-checked transfer: the settling observation
is a hardware trace of the first seconds of boot
(which exception, if any, precedes the host-init's
first entry), or a census of the RAM2 scheduler's task
table showing a second start path for 0x04000120 that
this trajectory never triggers. Until one exists, the
d3Lifecycle pins stand as-is: the fatal is the genuine
furthest point of this configuration, now with its
mechanism proven end to end. No pin moves; no model
changes; the four stale cm4 pins and the drift pin
(Task CZ's) are untouched.

**Corrections this census makes to earlier text.**
(1) peripherals.ts model 8's comment and soc.ts
`serviceCcniLinkState` described 0x0428FCDC as a
"CCNI per-channel registration/state area" whose words
the link-state query reads: the area is the two-module
state table above; only word 1 is the CCNI channel-1
slot, and word 0 is the CM4 host stack's own state,
advanced solely by CM4 code. The modelled 1 → 2
transition for word 1 is unchanged and still
evidence-shaped (no in-image writer exists). Both
comments are corrected in place. (2) The audit §5.4
wording "what backs that query is the next wall —
characterised, not modelled" is superseded by this
addendum: it is censused, and the blocker is a
scheduling-order question, not a state-word question.

## Task CZ — the second-start-path census: no path to the sysram host-init exists outside the exception prologue; the prologue's six entries are censused, and none is honestly fireable on this trajectory (2026-12-14)

Task CY named the settling observation for the
scheduling-order question: a census of the RAM2
scheduler/task structures for a second start path to
the sysram host-init 0x04000120, or a hardware trace.
The census is done — three full memory images at the
genuine trajectory's fatal point (sysram 192 KiB, RAM2
768 KiB, the raw flash image), every handler chain
disassembled from those bytes, and two full re-runs of
the run-C trajectory with targeted breakpoints and a
watchpoint. The answer is negative, and it is now
proven at the strongest level the images allow: on
this code the host-init is exclusively
exception-prologue-driven.

**The trajectory reproduced exactly.** Both census
runs end identically to CY's pins: 503,927,597
instructions, the host-init entered exactly once (insn
502,094,031, ipsr 6, lr 0x040002B3 — the return into
the prologue after its call at 0x040002AE), the veneer
and the setter-A trampoline hit once each, setter A
twice (the (0, 1) at main init and the (0, 4) inside
that late host-init), the IRQ trampoline zero times,
and the run's only fault the deliberate UsageFault at
cycle 1,075,968,801. VTOR at the fatal point reads
0x04000000.

**Pointer census — zero stored references.** Every
word in all three images, at any alignment, was
compared against every alias and Thumb form of the
four targets (host-init 0x04000120, prologue
0x04000220, veneer 0x04023960, setter trampoline
0x082693A4). Exactly two hits exist anywhere: the
veneer’s own literal at sysram 0x0402396C
(0x082693A5 — how the veneer reaches the trampoline)
and its load-image twin in flash at 0x08366194 (see
below). RAM2 holds none. A one-indirection census
(every aligned word in sysram+RAM2 dereferenced, its
target compared) adds zero. A range census (any word
pointing INTO the four bodies) finds only three
classes, all accounted for: the vector table itself,
its flash load image, and the fatal’s own stack
artefacts around 0x14241271–0x14241280 — the return
addresses 0x040002B3 (prologue, after the host-init
call), 0x04000319 (UsageFault wrapper, after the
prologue call) and 0x0400017D (host-init, after its
call at 0x04000178) left on the handler stack by the
one known execution. They are the trace of the known
path, not a table.

**Call census — one call site.** An immediate
BL/B.W decode over all three images: the host-init
has exactly one call site (0x040002AE, the prologue);
the veneer exactly one (0x04000140, inside the
host-init); the prologue exactly six (the wrappers
below); the trampoline zero immediate call sites
(it is reached only through the veneer’s literal
BLX). No scheduler, task, timer or event code
anywhere in flash, sysram or RAM2 branches to any
of the four.

**The flash "second copy" is the movers' load
image.** The apparent flash references — a vector
table at 0x08342830, an IP-veneer cluster at
0x08366188 whose caller sits at 0x08342968 — resolve
to a single fact: flash 0x08342828 is the load image
of sysram [0, 0x3000), byte-identical over all
12,288 compared bytes. The "caller" at 0x08342968
is the load-address twin of the host-init's veneer
call at sysram 0x04000140 (0x08342828 + 0x140), and
the veneer cluster is the twin of sysram
0x04023960+. It is data for the movers, never
executed in place: the trajectory's single host-init
entry is at the sysram address with its return
inside the sysram prologue.

**The RAM2 structures that do exist.** For the
record, at the fatal point: the IRQ handler table at
0x1420905C (36 slots, 8 non-null — IRQ1 0x081CC8E1,
IRQ4/IRQ6 0x081CC2AD, IRQ14 0x081CD3E5, IRQ17
0x0400087D, IRQ18 0x14200B8D, IRQ19 0x081D0075) —
none references a target or a wrapper; the RTOS
current-TCB pointer variable at 0x1420B108 (the
SVCall/PendSV literals); the prologue's restore
block pointer (literal variable 0x04000370) =
0x142405A0 and stack-slot variable (0x04000374) =
0x142412A8, content 0; the DebugMon callback
variable at 0x14230350 = 0 (no callback registered);
the NMI cause word at 0x0428FD34 = 0, written
exactly once in the whole run — value 0, at insn
1,065,871, by the log-init clearing pass
(pc 0x08266646, the same pass CY recorded zeroing
the state table). No cause is ever posted.

**Vector census — every chain disassembled.**
VTOR = 0x04000000, 36 implemented IRQs.

- Reset 0x081CA001: the boot entry itself.
- NMI 0x040002C4: calls the pre-check 0x081E5150
  (a tail branch to 0x081E0CC4, which returns
  [word @0x0428FD34 != 0]). With a cause posted it
  takes the alternate service 0x081E5154 — which
  decodes cause halfwords 0xBBFF (spin until MMIO
  0xA20900D4 reads 0x12345678), 0xA1FF, 0xA3FF and
  0xA4FF (poke word +24 of the 0xA2230000 block
  around a 5,000-unit delay) — the DSP attention
  causes — and returns WITHOUT the prologue. With
  no cause posted it calls the prologue and
  dispatches with r1 = 2: the firmware treats an
  uncaused NMI as a crash. Breakpoints on the
  wrapper, the pre-check and the alternate service
  all read 0 for the whole genuine run.
- HardFault 0x040002E8: unconditional prologue
  call, r1 = 3 — but HardFault is escalation,
  unreachable without a prior fault or a fault
  inside a handler. Zero hits in the run.
- MemManage 0x040002F6, BusFault 0x04000304,
  UsageFault 0x04000312: unconditional prologue
  calls, r1 = 4/5/6 — the configurable faults, the
  known path.
- DebugMon 0x04000320: saves the full context;
  if the callback at variable 0x14230350 is
  non-null AND returns 0 it returns without the
  prologue, otherwise (including this trajectory's
  null) it falls through to the prologue call at
  0x0400034A with r1 = 12. Entry requires a debug
  event (DEMCR MON_EN plus a breakpoint, watchpoint
  or halting-debug request). Zero hits in the run.
- SVCall 0x14202711, PendSV 0x14202791, SysTick
  0x14202805: the RAM2 RTOS handlers, disassembled
  in full — context switch and tick bookkeeping;
  every call stays inside RAM2 (0x14206CA0,
  0x14206C50, 0x14205D94, 0x142069C0, 0x142042C8,
  0x14206930, tail 0x14206880) and no literal or
  branch touches sysram. Never entered (CY).
- IRQ0–35: every vector is the shared trampoline
  0x04000529. The trampoline, disassembled from
  the dump: resolves the IRQ number via 0x04000518,
  rejects ≥ 36, loads the handler from the table at
  0x1420905C and calls it, then does BASEPRI
  bookkeeping. No prologue contact — CY's bypass,
  now byte-verified.

**Trigger test — no candidate survives.** The
brief's step (3) asked for any second path whose
trigger is a legitimate modelled event to be fired
through the model. None qualifies: an NMI *with* a
DSP cause takes the alternate service by
construction and cannot start the host-init; an
NMI *without* a cause has no modelled source (the
DSP is never released on this trajectory and the
cause word is never posted — watchpoint-proven
above), and inventing an uncaused NMI is staging a
crash, not modelling an event; DebugMon needs a
debug event nothing in a production boot raises;
HardFault needs a prior fault, and this
trajectory's first fault is the fatal itself.
Nothing was fired; no model changes; no pin moves.

**Terminal conclusion for this wall.** Host-init
on this code is exclusively exception-driven: one
call site, six wrapper entries, zero references
from any scheduler, task, timer, event or IRQ
structure in any image. A provisioned bud passes
this same funnel check on real hardware, so on
hardware some exception enters the prologue before
the funnel's first state-checked transfer (insn
502,092,767 in this trajectory). Candidates,
ranked by evidence:

1. **An early configurable fault** — the only
   candidate with trajectory evidence: in the
   erased/stock trajectory a DUMMYEND MemManage
   fault entered this prologue at insn 1,428,386
   and ran the init (Task AH4). A provisioned
   hardware boot plausibly raises an equivalent
   early MemManage/BusFault — an access pattern
   the emulator's peripheral models serve cleanly,
   so it never faults here.
2. **A supervisor NMI with no DSP cause posted**
   (brown-out / clock / watchdog class): the
   prologue branch exists for exactly the uncaused
   case; no trajectory evidence either way.
3. **DebugMon**: production boots have no
   debugger; listed for completeness, effectively
   excluded.

D1's remaining blocker is therefore a
hardware-trace item, stated plainly: capture which
exception first enters 0x04000220 (equivalently,
the host-init's first entry) during the first
seconds of a real provisioned boot. Until that
observation exists, the d3Lifecycle pins stand
as-is and the fatal remains the genuine furthest
point of this configuration — now with every
alternative start path censused out of existence
rather than merely unobserved.

## Task DA — the four stale furthest-point pins re-characterised (the handler cycles, it does not park), and the AH4 ordering drift convicted to Task CM's model 9 (2026-12-14)

Task CW left four furthest-point tests at their Task CM
pins, failing on totals, rather than pin a budget-end
phase it had not characterised per model; and it left
the AH4 conditional-breakpoint ordering test's +1,932
drift (arm pin 3,393,081, received 3,395,013) as the
re-pin investigation CR/CS already owed. Both are
settled here. Method for the four: 620M-cycle
characterisation runs per configuration (breakpoints
on the waiter entry 0x081CBC74 and the sysram state
query 0x040019FE, core sampled every 100M cycles).

**The four end states.** All four totals at the tests'
120M-cycle budget equal CW's candidate leads exactly:
S865 erased 58,767,918; S605 erased 58,769,816; S705
erased 58,765,790; S705 mapped 56,103,860. In every
configuration the end state is a steady cycle, not a
park: over the full 620M cycles the fault count stays
1 (the same single fault: the registry probe reads
0x1C20B608 / 0x1C20B460 / 0x1C20B998 in the erased
configurations, the deliberate 0xFFFFFFF1 store in
the mapped one), halted stays null, lockup stays
false, and ipsr never changes (5 in the three erased
configurations, 6 in the mapped one). The budget-end
pc is a phase of that cycle — at 120M cycles: S865
0x14201E06 (RAM2-alias code), S605 0x040019F8 (the
sysram query entry itself), S705 erased 0x08266E38,
S705 mapped 0x08266E34 (the flash handler body).
Sampled pcs across 200M–600M cycles cover sysram
(0x040005B8–0x040019FE), RAM2-alias code
(0x14201DDx–0x14201E0x) and flash service functions
(0x081CFDBA, 0x08305228, 0x08301ADA, 0x08266E3x) —
the handler's full body, as CW described for S865.
Steady-state rate, instructions per 100M cycles over
the 200M–600M samples: 49,664,743–49,664,754 in all
three erased configurations (the same handler body in
near-identical images); the mapped configuration is
exactly periodic at that sampling — pc 0x040005B8 at
every 100M-cycle sample, instruction delta 47,168,188
per 100M cycles (one window 47,168,190, sample-phase
jitter). The waiter entry 0x081CBC74 is entered
exactly once after the fault in each run (S865
3,687,359; S605 3,695,564; S705 erased 3,675,779;
S705 mapped 17,590,353): that first pass completes
under model 5b, and the cycle thereafter polls the
+0x20 completion inside the handler body rather than
re-entering the waiter prologue. The tests are
rewritten on this characterisation: totals and
budget-end pcs are pinned as the deterministic
budget-cut phase of a characterised cycle, the old
"handler ends in its poll loop" narratives are
replaced, and each test adds a +10M-cycle
continuation that samples pc every 1M cycles and
asserts the cycle is live (at least 3 distinct sample
pcs, never all inside the old waiter poll loop
0x081CBC7C–0x081CBC8C, fault count and ipsr
unchanged).

**S705 mapped: nothing else moved.** Every
qualitative pin from Tasks CI/CM survives model 5b
unchanged — 584 registry searches (first at
3,374,937, lr 0x081E5BFB; second at 3,374,984, lr
0x081E5C23), host-init entered once, level byte 4,
descriptor (built 1, count 11, index 0x1420B9A0,
keys 6), and the deliberate crash store at
17,294,982 (the Task CM pin). Only the budget total
and the end phase moved; the +0x20 read pair is not
on this image's pre-crash path.

**The drift verdict: Task CM, model 9 — a stale pin,
not a defect.** Bisection over the emulator-touching
commits: the ordering test passes at CH (04646db),
CG (67c3419) and CL (cbf1835), and first fails at CM
(0028d60) with exactly today's received value,
3,395,013 — which is why CR, CS and CW all measured
it bit-identical on their pristine trees: the cause
precedes every one of them, and it is bit-identical
with and without model 5b because it is not 5b.
Mechanism, measured by single-stepping the host-init
slice (entry 0x04000120 at instruction 3,392,771 to
the level-4 arming): the slice performs two A208
configuration commits (writes to 0xA2080048), and the
commit helper (0x081DE118, wait helper 0x081DE0A4)
polls the commit register 0xA2080074 bit 8. Before
CM the register was store-and-return, the poll read
it 6 times and exited on the stored 0, and the slice
was 310 instructions. Model 9 posts bit 8 for the
modelled 10 µs after a commit, so the poll now reads
it 48 times and the slice is 2,242 instructions:
+42 poll iterations × 46 instructions per iteration
= +1,932, exactly the drift. The search (3,392,549),
trampoline (3,392,731) and init (3,392,771) indices
are unchanged — the entire drift sits inside the
slice. Model 9 is the firmware-proven contract
(peripherals.ts §9: bit 8 is never set by a firmware
write except as a read-back of the same word, and
the mapped boot performs 62 such commit triples);
CM re-pinned the pins it observed move (the furthest
totals, the mapped crash entry +54,942) but did not
re-run this ordering test. The same cause closes the
"+60 pristine drift, cause still owed" note in the
AH4 wall-crossing test: that run totals 10,670,200
(its pre-CM pin) at CL and 10,670,260 at CM — the
bring-up window's commit polls spin there too, and
CW's re-pin of that test (9,332,535) subsumes it.
Disposition: re-pin the arm index to 3,395,013 with
the mechanism stated in the test; no code change.

## Task DB — D1's two items closed without new hardware evidence: the first exception bounded to a fault-class source outside both images, and the 0x1A3 byte proven inert (2026-12-14)

The maintainer ruled he will not obtain either of D1's
two remaining items from real hardware. Both were closed
from what already exists. All pins live in
`emulator/d1Closure.test.ts`. Work tree head at start:
0bf163a (Task CX's ad70958 landed during the task; no DB
measurement moved — the genuine trajectory reproduced
bit-identically throughout).

### WS2 — 0x1A3: verdict (ii), provably inert in the D1 configuration

CK established the byte must be ≠ 0xFF and that its
nibbles shade two RAM fields. The full consumer census:

- Reader 4 (0x081D1EE0, wrapper 0x081D4DA8) reads the
  byte once. On 0xFF it logs, calls the assert stub
  0x081D0F54 and applies two FIXED parameter values
  (param 12 ← (1, 31, 20); param 14 ← (3, 5, 0); sink
  0x081D1588). On any other value it stores the high
  nibble to RAM **0x1420994E** and the low nibble to RAM
  **0x14209954** (the state byte, latched on itself at
  entry), passes both nibbles once as arguments to the
  log call 0x8309260, applies the same two fixed values,
  and returns the state byte.
- **0x1420994E has no reader.** Literal census over the
  loaded XIP image, the sysram load image, the boot
  region and the raw DSP0 segment: the address occurs
  exactly once (reader 4's pool, 0x081D1F58). A
  base+offset census over all 281 literal bases in
  [0x14208000, 0x14209958] (48-instruction windows)
  finds the only access is reader 4's own store. No
  MOVW/MOVT encodes either field's half anywhere in the
  image. The neighbouring bases are cleared: 0x14209950
  is a word cell read [base, #0] only (log-level
  machinery); 0x14209958 is the parameter-table base,
  accessed at index*12 + {0, 4, 8} upward and at
  +0x9C…+0x150 — reaching the fields would need negative
  offsets, and none exist.
- **0x14209954's only other reader is reader 16**
  (0x081D5808, pool 0x081D5864) — and CK's gating
  description is corrected by the disassembly: reader 16
  issues its wrapper read of the security record at
  offset **0x11D** (5 bytes) FIRST, unconditionally; an
  invalid record returns it before any apply. Only if
  the record is valid does it load the state byte, and
  only the apply of param **0x102** (← record byte 4
  >> 2) is gated on state byte > 1; the applies of
  0x106 (← byte 4 & 3) and 0x116 (← byte 2) run
  whenever the record is valid. In the D1 configuration
  0x11D is blank (it is not one of the raw-record
  offsets {0x14, 0x19, 0x33, 0x1A3}; it reads back
  0xFF), so reader 16 exits before the gate is tested:
  the low nibble has no effect at all here, not even a
  read-count difference. Reader 6 (0x081D4EFC) also
  reads the 0x1A3 byte directly, log-only.

The discriminating experiment (run-C configuration,
regs[0x1A3] = v, v ∈ {0x00, 0x01, 0x02, 0x10, 0x21,
0xF1, 0xF2, 0xFE} — low nibble ∈ {0, 1, 2, 14, 15},
high ∈ {0, 1, 2, 15}, both gate-boundary pairs
0x01/0x02 and 0xF1/0xF2 included): at instruction
25,000,000 (past the chain and the loader's full reader
sweep), the field cells hold exactly (v >> 4, v & 0xF);
the security-register read sequence is identical for
every v (289 reads; 0x1A3 read at instructions
16,057,675 by reader 6 and 17,446,374 by reader 4; the
0x11D record read 10 times); and the byte-exact diff of
five windows (sysram [0x04000000, 0x04030000), both RAM
aliases [0x04200000, 0x042C0000) and [0x14200000,
0x142C0000), NVDM areas 1 and 0 via XIP) against the
0x00 run is confined to the two field cells themselves
— no log-ring byte, no parameter-table byte, no NVDM
byte differs. Long representatives 0x02 and 0xF2 run to
the fatal and reproduce the 0x00 pins exactly: sends
105,532; total 503,927,597 instructions; the deliberate
UsageFault at cycle 1,075,968,801; crash record
{2, 0x0600DB16, 0x0600DAD5, 0x40C} at 0x14240558.

**Verdict: (ii) provably inert** — for every one of the
255 non-0xFF candidates, the byte's entire observable
effect in the D1 configuration is the contents of its
own two field cells. The boundary of the proof, named
for the audit: if a register image ever presented a
*valid* 0x11D record, reader 16's gate would make the
low nibble (≤ 1 vs ≥ 2) choose whether param 0x102 is
applied from that record during the loader sweep —
readers 14/15 apply 0x102 from records 0x10D/0x11A in
the same sweep (chain order 14, 15, 16), so even there
the influence is bounded to that one apply. The high
nibble has no consumer on any configuration. The
0x1A3 := 0x00 stand-in is therefore no longer an
unknown in the run-C trajectory: any value gives the
same trajectory.

### WS1(b) — the DUMMYEND fault dissected: our corpus gap, eliminated as a candidate

The binary search at 0x081E5A68 searches a sorted index
over the boot-region table (descriptor in sysram at
0x04024694: count at +4, index base at +8 → 0x1420B610).
lo = 0, hi = count − 1; the loop test is UNSIGNED
(cmp/bhi); mid = lo + ((hi − lo) >> 1); the probe is
`ldr.w r7, [r6, r4, lsl #3]` at 0x081E5A82. Its caller
chain in both configurations is identical: build_index
(0x081E5AC8) runs at instruction 1,065,954 from the
registry init routine at 0x08261B58; that routine later
calls the lookup wrapper 0x081E5BF8 (call site
0x08261B98, key 3; not-found would funnel at line 223).

Measured probe-for-probe (watchpoint census on the
index; function-entry breakpoints are not reliable for
intra-chain entries in this core — the BL-site and
return-landing breaks plus the watch are the evidence):

- **Erased table (the AH4 configuration — no boot
  region):** build_index counts **85** (the scan is
  bounded by the table window [0, 0xFF0) = 85 × 0x30;
  no DUMMYEND is found). The search probes idx 42, 20,
  9, 4, 1, 0 — every key 0xFFFFFFFF > 3, so hi = mid − 1
  each time — then hi underflows to −1 ≡ 0xFFFFFFFF,
  the unsigned loop test passes, mid = 0x7FFFFFFF, and
  the probe address wraps to index-base − 8 =
  **0x1C20B608**: MemManage fault (exc 5) at the probe
  instruction, cycle 6,938,006 in the current model set
  (AH4 recorded cycle 2,616,361 under the model set of
  its day; call site, key, fault pc and address are
  identical). Prologue entry at instruction 3,392,719,
  host-init at 3,392,771 (ipsr 5).
- **Genuine table:** build_index counts **11** (records
  in order {0, 8, 1, 3, 4, 6, 7, 15, 9, 10, 16},
  DUMMYEND terminator at record 11, offset 0x210; the
  source-built bootregion.bin and the evidence bud's
  dump agree byte-for-byte over [0, 0x14000)). The same
  wrapper(3) call probes idx 5 (key 7) then idx 2
  (key 3 — found, record pointer 0x08000090) at
  instructions 3,386,529/3,386,541. Seven searches run
  over the whole genuine trajectory (2 × key 3, 2 ×
  key 7, 3 × a not-found key in {11..14} via the
  tolerant wrapper) — all terminate correctly.

The deciding datum is the table itself. Divergence
requires every probe down to mid 0 to find key > sought
(only then does hi underflow); the genuine table's
sorted minimum key is 0, which no unsigned sought key
is below, so the collapse is **unreachable for any
sought key on any intact table**. The fault branch is
taken only when the boot region reads back erased —
an unprogrammed or bricked part, or an emulator
configuration missing the region. The region is in no
FOTA package (it lies below the first mover destination
0x14000); AH4's configuration lacked it because the
corpus did, a gap since remedied by the maintainer's
capture. CZ's ranked candidate 1 therefore loses its
only trajectory evidence: the AH4 fault was ours, not
the firmware's. This does not prove a real boot raises
no other early fault; it eliminates this instance.

### WS1(c) — dump forensics: the firmware persists no fatal history

Over the full 8 MB evidence dump: the fatal-record
pattern {2, arg1, arg2, 0x40C} occurs **0** times;
0x0600DB16 occurs exactly once, as the in-image literal
at XIP 0x081D941C (the funnel call site); 0x0600DAD5
occurs 0 times (it is computed, arg1 − 0x41). No
"fatal"/"FATAL" strings; assert/exception/crash strings
occur only inside firmware string regions, none inside
either NVDM area. Both NVDM areas were parsed and
inventoried (area 0: 138 records, 137 live; area 1:
317, all live; every item in group AB15) — all are
configuration/calibration/state items; no item is a
log, crash record, boot counter or exception history.
The crash record at RAM 0x14240558 has exactly five
literal references in the entire image: four in the
flash fatal-wrapper cluster (0x08267E1C/70/B4,
0x08268438) and one in the RAM-resident sibling writer
at 0x083428F8 (a type-3 record {3, a0, a1, a2,
0x060C29F6}, same deliberate trap store through
0xFFFFFFF1). Both writers are RAM-only; nothing reads
the record back and nothing writes it to flash. The
bud's retained state is therefore silent about its
boot history by construction — and the state word
itself lives in RAM and is not in the dump.

### WS1(a) — the integrated run: what the DSP's presence does and does not change

The genuine configuration was run on the integrated
SoC (Ab1571Soc, DSP co-running, CCNI as modelled since
Task CG) for the first time. Two runs, because the
first exposed a modelling artefact that had to be
isolated:

**Run A — soc.boot() as shipped (ROM release + the
channel-8 DSP-up post).** The boot's first exception
arrives: IRQ 19's ISR (0x081D0074) is entered once, at
instruction 3,488,847 (ipsr 35). Its dispatcher
delivers the channel-8 message (r0 = 0x02010008) to the
registered callback at **0x081D014C — which is a fatal
stub**: it stores 1 to the flag byte at 0x14209798 and
tail-calls the fatal funnel with (0x06003314,
0x060032DC, line 82). The funnel is entered at
instruction 3,488,943 (lr 0x081D00A5); its deliberate
UsageFault then runs the common prologue (3,491,196,
ipsr 6) and host-init (3,491,248), and setter A writes
(0, 4) at 3,492,449 — the same prologue-driven pattern
as every other trajectory, triggered here by our own
modelled event. CG's reading of 0x081D014C as the
benign channel-8 callback ("sets the flag byte") read
only the stub's first half; the full six instructions
are flag + funnel. A DSP→CM4 channel-8 message is
fatal-by-design in this firmware — the evidence bud
boots with its DSP up, so the real DSP never sends
one. The post is the model's invention, and the
firmware's verdict on it is the funnel. The DSP core
in the co-run stops at instruction 462,343 on an
unidentified density encoding at 0x0804A7D2 (pc
0x0804A7D4) — a new instance of the I-1 wall: the
doorbell deliveries during bring-up route it there
693 instructions before the standalone r=8 stop.

**Run B — ROM release without the post (the honest
integrated configuration).** The trajectories are
instruction-identical to CM4-only run C through the
first completion wait (waiter entered once at
207,570,885; funnel 0x081D92F8 entered at 208,060,035).
There the co-run diverges, through the CCNI completion
path alone: the DSP endpoint's doorbell completions
retire the funnel's sends at pace (plateau reached at
~218M instructions; final count **105,543**, eleven
more than the CM4-only 105,532), and once the funnel's
registration writes link-state 1, the SoC's modelled
DSP-side writer advances word 1 to **2**. The funnel's
link wait is satisfied; it returns. The second waiter
entry (CM4-only: 502,390,082), the health check
(0x081E4F7A — never entered) and the deliberate fatal
**never happen**. The boot idles in its periodic
service-pass loop for the full 620,618,788 instructions
observed (1.3B cycles): zero fault events, zero funnel
entries, zero prologue entries, zero NMI entries,
host-init never entered, word 0 = 1 throughout. The
CM4-only run's fatal wall (Task CW) is thus itself an
artefact — of the uncompleted CCNI link, not of the
firmware.

**What the co-run does not change:** the missing event
is still missing. No prologue entry, no fault, no NMI
occurs on either integrated run before the (avoided)
health check; the one exception run A adds is the
model's own post, which the firmware treats as fatal
precisely because real hardware never raises it in
that form. CY/CZ's conclusion survives the integrated
machine: host-init is exclusively fault-prologue-driven
and does not run on any non-faulting trajectory.

### The amended, bounded form of D1's remainder

Both of D1's evidence items are now closed — 20F5/20F6
by Task CR, the 0x1A3 byte by WS2 above — and the
genuine boot's end state is characterised on the
integrated machine (run B). What remains is not
evidence and not an unknown inside the trajectory: it
is one event the modelled machine never produces. The
evidence now bounds it tightly. It must be a
**fault-class exception** (only the fault wrappers
reach the prologue — CZ's census; an IRQ would enter
through its own vector and the trampoline bypasses the
prologue by construction). It is **not** the DUMMYEND
search fault (WS1(b): unreachable on an intact table).
It is **not** a CCNI event (WS1(a): the only modelled
one is fatal-by-design). It fires during **early
bring-up** on a real bud — before the point where our
trajectories settle — from a source outside both
firmware images: a real peripheral whose model here is
store-only or absent, answering differently enough on
hardware to fault where the model does not. Naming a
specific peripheral would be guessing; the class is
what the evidence supports. D1 is **not claimed**: its
definition requires host-init to complete and the RTOS
steady state to be reached, and on every honest
trajectory host-init does not run at all. The audit's
B-1/B-2/B-5 rows are updated to this bounded form.

## Task DC — the clock/power-gating hunt: access-before-enable cleared as the first exception's mechanism; the bound tightens to value-class divergences on always-readable inputs (2026-12-14)

Task DB bounded the genuine boot's first exception to
"a fault-class source outside both images — a real
peripheral whose model here is store-only or absent,
answering differently enough on hardware to fault
where the model does not". This task tested the lead
mechanism for that class: on real silicon, accessing a
peripheral whose clock is not yet enabled commonly
raises a BusFault, while our models serve such
accesses happily. If the firmware accesses block X
before its own clock-enable write for X, that access
is a hardware-fault candidate. The mechanism is
**cleared**: the complete census below shows the
firmware's own sequencing discipline leaves no such
access on the genuine trajectory. No candidate
convicts; no model change follows. The bound tightens
to the value class (§"The tightened bound" below).

### Method — the complete bring-up census

The genuine machine (Task DB's construction: both
NVDM areas from the evidence dump, the CK
reconstruction, security register 0x1A3 = 0x00 — the
proven-inert stand-in) was run CM4-only for
215,739,236 instructions (past the first completion
waiter's entry at 207,570,885; zero faults), with
`machine.read`/`machine.write` wrapped to record the
first read and first write of every aligned word in
the MMIO apertures (0x40000000–0x60000000 less the RAM
windows, 0xA0000000–0xB0000000, 0xE0000000–0xE0200000)
and the full ordered write timelines of the clock,
power and pin blocks. CM4-only is DB's proven
substitute: the CM4-only trajectory is
instruction-identical to the integrated run B through
the first waiter. The DSP bus view shares
`machine.read`/`write`, so the census is CM4-only by
construction — the exception sought is CM4
fault-class by CZ's census, so this loses nothing.
364 distinct MMIO words are touched (165 first reads,
324 first writes). **Every one of the 364 falls
inside a family the audit's §4.2 table already
classifies** — the "absent aperture" sub-class (an
access to an address no model claims) is empty on
this trajectory.

### The clock framework, from the firmware's own code

The only clock-enable machinery the trajectory ever
exercises is CKSYS (base 0xA2020000). Two RAM2
helpers, loaded from flash twins 0x083394E0 /
0x08339574, drive it, reached through a sysram
table-driven clock framework (dispatcher at sysram
0x04001548 walking 14-byte descriptor records at RAM2
0x14202AEC; per-domain mux switch functions at sysram
0x04000D86 / 0x04000DE2 writing CKSYS +0x230 fields
[2:0] / [10:8]; a shadow-state synchroniser at sysram
0x04001248):

- **Gate operation** (RAM2 0x14200000): the argument
  byte encodes op = bits [2:0] and a domain field
  bits [5:3] ∈ {16, 24, 40} selecting domain bit
  {0, 8, 16}. Op 2 writes CKSYS +0x280 |= 0x100 and
  +0x288 |= domain bit; op 5 writes +0x280 |= 0x1 and
  +0x284 |= domain bit; op 3 touches no gate
  register.
- **Gate synchroniser** (RAM2 0x14200094): forces the
  +0x284/+0x288 domain bits from a RAM shadow byte at
  0x1420947C (still 0 at insn 3,200,000; a set shadow
  makes the call a no-op).

The complete gate-event timeline of the window is
two events: **op 2 / domain 2 at insn 3,036,597**
(+0x288: 0 → 0x00010000) and **op 2 / domain 1 at
insn 3,037,660** (+0x288 → 0x00010100), both inside
one clock-apply sequence (descriptor indices applied
at insns 2,119,161 [idx 0], ~3,036,5xx, 3,037,563
[idx 1], 3,038,603 [idx 6], 3,062,202 [idx 15]) whose
mux switches select +0x230 targets 5 (domain 0) and 4
(domain 1). +0x284 stays 0 for the entire window;
domain 0's +0x288 bit is never set. The only other
enable-shaped writes in bring-up are the chip-config
reset writes (A209, from the reset handler at insn 5,
unlock 0x1456789A) and A201 +0xA00 = 1 at insn
2,119,142, written by the same flash leaf
(0x081D6E80) that applies descriptor 0 — and no
block's first use follows it.

### The candidate list, ranked, with verdicts

Every block first touched **before** the first gate
event (insn 3,036,597) is a candidate by
construction. Ranked by earliness and centrality:

| block | first access (insn) | accessing code | verdict |
|---|---|---|---|
| A209 chip-config | 5 (writes) | reset handler 0x081CA00C | the configuring block itself; precedes all clock machinery by construction |
| E018/E019 cachectl | 26 / 34 | reset path | core-adjacent; not CKSYS-gated peripherals |
| PPB (E000EDxx) | 1,065,503 | app start | core registers; never gated |
| A203/A222 pin inputs | 1,069,900 / 1,072,630 | sysram pin helper 0x04000CEA / 0x04000CC2, inside platform init | read unconditionally, no gate call, no recovery path — see below |
| A204 | 1,074,093 (read +0x200) | flash 0x081CE2FA, platform init | same construction |
| CKSYS +0x404/+0x400/+0x224 | 1,074,140 | sysram periodic routine 0x040011D2 | CKSYS accessing itself |
| A213 GPT | 1,074,248 | sysram setup 0x04000A60 | the boot's own delay primitive — see below |
| A21E engine | 1,383,220 | RAM2 dispatcher 0x04001D9C | strongest of the class — see below |
| A201 | 2,119,142 | flash leaf 0x081D6EA2 | its only write is itself enable-shaped |

Every block first touched **after** the gate events
is preceded by the framework: A205 (3,041,131), A20B
(3,061,648), A20C (3,061,673), A004 (3,064,678 —
immediately after the gate-synchroniser's four calls
at 3,064,499–3,064,634), A211 (3,118,862, from the
power cluster at 0x081E1A40), A007 (3,388,807), the
CCNI pair (3,488,393), A208 (3,506,041), A20A
(8,275,816), A212 (10,047,815), A21F (21,020,421), and
at 207M A206, A00D, A001, A006, A223, A224 — each of
the 207M inits likewise preceded within ~1,000
instructions by its own synchroniser/dispatcher calls
(207,573,421 / 207,576,325 / 207,796,931). A002, A005,
A00A, A00C are never touched in the window.

Three verdicts carry the clearance:

1. **The firmware's sequencing discipline is
   uniform.** Where a block is a clock-framework
   client, the trajectory shows gate/synchroniser
   calls immediately before its first use — every
   time, including all three 207M subsystem inits.
   Where no gate call ever precedes a block's use in
   215M instructions (or in any mapped boot of the
   three models, per the CM census), the block is
   not a framework client on this boot path. An
   access-before-enable fault requires the firmware
   to have forgotten an enable exactly once, in
   exactly the early window, against its own uniform
   discipline elsewhere. The census gives no such
   instance.
2. **GPT excludes itself.** The setup at insn
   1,074,248 (sysram 0x04000A60: +0x208 = 0xC,
   +0x200 = 0x301) is followed 8 instructions later
   by a read of the counter +0x218 inside the boot's
   delay primitive (0x04000A66), and that primitive
   is then called throughout bring-up. A gated-off
   GPT would hang or fault the boot's first delay —
   the firmware's construction puts GPT on the
   always-on domain.
3. **The engine (A21E) is the strongest candidate
   and still does not convict.** It is a real
   functional block in heavy use from insn 1,383,220,
   ~1.65M instructions before the first gate event.
   But its entire driver path (RAM2 dispatcher
   0x04001CF4; flash cluster 0x081D08xx / 0x081D0Cxx)
   contains no clock-framework call of any kind,
   while the A004-family drivers in the same
   trajectory are gate-preceded. The difference is in
   the firmware, not in our models.

Two supporting bounds. First, the first-stage boot
region (whose execution our trajectory skips — it
starts at the app entry) itself programs CKSYS and
the pin/engine blocks (39 peripheral-base literals in
the built boot region, incl. 0xA2020000, 0xA2030000,
0xA21E0000): on hardware the app starts downstream
of that configuration, and a first stage only ever
turns things on — the skip can mask lateness, it
cannot manufacture a fault the model misses.
Second, nothing in the window touches an address
outside the §4.2 families (above), so no
"absent-block" access exists to convict either.

### The tightened bound

D1's remainder is now bounded one level tighter. The
first exception is **not** an access fault from
clock/power gating (this task: complete census, two
gate events, uniform firmware discipline) and
**not** an absent-aperture access (0 of 364 touched
words outside known families). What remains of DB's
class is the **value class**: always-readable inputs
whose hardware values the model fixes at 0, any of
which could steer early code onto a path that faults
on hardware where the model's uniform 0 does not.
Its first named members, in trajectory order:

- the **platform-init pin-input bank** (A203
  +0xB10/+0xB40/+0xB50/+0xB70/+0xB80/+0xB30, read at
  insns 1,069,900–1,074,234, and A222
  +0x310/+0x320/+0x350/+0x380, read at insns
  1,072,630–1,073,510, all by the sysram pin helper
  at 0x04000CEA) — board levels (straps, pull-ups,
  button state) the model reads as all-zero;
- **store-only status words with unproven reset
  values**, the class §4.2 already flags for A204
  +0x200 bit 0 (read at insn 1,074,093).

A value-class hunt is a different instrument than
this census (a sweep over board-state inputs, not an
ordering check) and is the next named step if D1's
remainder is pursued further. D1 is still **not
claimed**: on every honest trajectory host-init does
not run. Pins: `emulator/dcClockGate.test.ts` (the
gate timeline, the pre-gate first-access order, the
zero-wild-address invariant).

## Task DE — the value class worked bit by bit: the pin bank reclassifies to three input words, its steering is configuration-only, and A204 +0x200 is firmware-owned (2026-12-14)

Task DC bounded D1's remainder to the **value class**:
always-readable inputs whose hardware values the model
fixes at 0 — the platform-init pin-input bank (ten words
across A203/A222) and store-only status words with
unproven reset values (A204 +0x200 named). This task
censused every consumed bit of both, classified each
bit's real-world source, and swept the live surface at
its extremes. The class closes: **no consumed bit steers
bring-up toward a fault-class path, and the maximal
board-state divergence — every DIN word reading all-ones
— runs 700M cycles with no fault, no deliberate fatal,
and no host-init entry.** D1 is still not claimed; the
bound moves past the value class (§"The bound past the
value class" below).

### The pin bank reclassifies: three input words, seven config registers

All ten named words are touched by one sysram function,
the pin helper at `0x04000C48` (pin in r0, op in r1; per
bank it loads three register pointers). The op decides
which pointer is an input:

- **op 0 (read)** returns bit (pin & 31) of the bank's
  DIN register — A203 `+0xB00` (pins 0–21), `+0xB30`
  (32–53), `+0xB60` (64–93); A222 `+0x300` (128–149),
  `+0x330` (160), `+0x360` (208).
- **op 1** RMW-sets a bit in the second register
  (`+0xB20`/`+0xB50`/`+0xB80`, `+0x320`/`+0x350`/`+0x380`)
  — a config register.
- **op 2** first checks an exclusion table (halfwords at
  flash `0x0830C400`: pins **80, 81, 82, 84, 88, 92** are
  refused, terminator 215), then RMW-sets a bit in the
  third register (`+0xB10`/`+0xB40`/`+0xB70`,
  `+0x310`/`+0x340`/`+0x370`) — also config.

So of DC's ten named words, nine (`+0xB10`, `+0xB40`,
`+0xB50`, `+0xB70`, `+0xB80`, `+0x310`, `+0x320`,
`+0x350`, `+0x380`) are **firmware-owned config state**:
their "reads" are the load half of a read-modify-write
on state the firmware itself builds up from reset 0.
The model's store-only 0 is the hardware reset state;
no external source drives them. Only `+0xB30` of the
ten is an input. A write census over the first 3.2M
instructions confirms the classification: all 60 writes
to the two blocks are the helper's own RMW stores, one
`A203 +0xC50` byte write, and one `A222 +0x200` clear —
**no write anywhere in bring-up touches the per-pin
mux/pull area**, so pin electrical configuration is
entirely first-stage state (the boot region carries its
own copy of this helper, `boot_0b000.S`), upstream of
where the genuine trajectory starts.

The genuine input surface is three words: **A203
+0xB30, A203 +0xB60, A222 +0x300**. The other three DIN
words (`+0xB00`, `+0x330`, `+0x360`) are never read in a
full 320,286,604-instruction genuine run — their bits
are discarded by construction.

### What the consumed bits steer

A full-trajectory census of the helper (same run): 196
calls — 134 op 0, 28 op 1, 34 op 2. Every op 0 arrives
through one wrapper (RAM2 `0x1420039C`), which
**inverts**: it returns 1 ("active") when the pin level
is LOW or the helper errors, 0 when HIGH; pins 210–214
are virtual (a RAM byte table, same normalisation), and
pin > 215 logs and returns 0. Three consumers:

1. **Pin 54** (A203 +0xB30 bit 22), read at insns
   1,074,210 / 1,090,801 / 1,382,462 from sysram
   `0x04000A38`, immediately before each GPT setup: if
   the wrapper returns 0 (pin HIGH), the caller
   tail-calls the pinmux-apply `0x040014B4(54)`; if LOW,
   the apply is skipped. A dedicated strap read — pin 54
   has no record in the platform descriptor table.
2. **The periodic pin scan** (sysram `0x04001248`;
   first passes enter at insns 3,038,866 / 3,062,264,
   with further passes in the 207.5M–207.8M service
   window): walks
   the 31 valid 14-byte descriptor records at RAM2
   `0x14202AEC`, reads each record's pin through the
   wrapper (26 reach the helper; 5 are the virtual pins
   210–214), and classifies each active pin by a record
   byte (class = byte & 7, group = byte & 0x38) into
   eight feature flags. For every flag left unset it
   runs a fallback: the clock-field setter at RAM2
   `0x14200094` with IDs 18 / 26 / 42 / 21 / 29 / 45
   (class 2: set a bit of CKSYS `+0x288`; class 5: clear
   a bit of CKSYS `+0x284`), the A205 ack step at
   `0x1420015C`, and the A204 power step at
   `0x142003E0` with argument 5. The flags are monotone
   ORs of pin actives: a feature's fallback runs iff no
   active pin claims its class/group.
3. **Pin 70**, read once at insn 3,038,703 from sysram
   `0x04001603`: LOW (active) → the caller sets pin 70's
   own op 2 + op 1 config bits; HIGH → both are skipped.
   The bit steers only pin 70's own configuration.

Two sibling single-bit gates sit inside the fallbacks
themselves: the A204 power step is gated on
**A204 +0x100 bit 0** and the A205 ack step on
**A205 +0x04 bit 0** (both 0 in the model, so both
bodies are inert in every run here). Each body is a
bounded straight-line sequence of bit clears in its own
block — no loop, no indexed addressing, no path toward
host-init; neither can manufacture a fault-class event
whatever its gate bit's real value.

### Classification and the sweep

No evidence in hand fixes any consumed bit's real
level: the app writes no pull/mux configuration (above),
the descriptor records encode per-pin configuration but
not levels, and no NVDM item is read before the pin
reads. The sources are, by construction: pin 54 a
dedicated board strap; the scan pins board
feature-detect inputs whose active-low design exists
precisely because some are inactive on a given board;
pin 70 a self-configuration strap. As with Task DB's
0x1A3 sweep, the settling instrument for a class whose
members' real values are unobservable from here is the
sweep itself — run as a test-harness read override over
the six DIN words, **not** a model change (no individual
bit met the bar of steering plus evidenced nonzero
value, so no input surface is added to the model).

- **Baseline (all LOW):** per scan, six of the eight
  fallbacks already run — IDs 18, 21, 29, 45, the A205
  step, the A204 step. Only the setters for CKSYS
  +0x288 bits 8 and 16 (IDs 26 and 42) do not.
- **All-HIGH (every DIN word all-ones):** all eight
  fallbacks run. The delta over baseline is exactly
  **f90(26) and f90(42)** — two clock-field setter
  calls, at insns 3,040,899 / 3,040,927 and again at
  3,064,109 / 3,064,137. Pin 54's apply additionally
  runs (insns 1,074,248 / 1,090,883 / 1,382,578), and
  pin 70's config sets are skipped. Because the scan
  flags are monotone in pin actives, any intermediate
  board state exercises a subset of this fallback set;
  the two single-bit gates (54, 70) are covered by the
  extremes and by a pin-54-only run, which is likewise
  clean.
- **Full run, all-HIGH, 700M cycles:** 0 fault events,
  the deliberate fatal (`0x08267E20`) never entered,
  host-init (`0x04000120`) never entered, and the
  trajectory settles into the same periodic service-pass
  idle as the baseline.

The pin value class steers **configuration only** —
clock-field defaults, one pin's mux apply, one pin's own
config bits. No setting of it produces a fault-class
event or reaches host-init.

### A204 +0x200 is not a value-class member

The §4.2 register called +0x200 bit 0 "a candidate
hardware done flag — if hardware sets it, re-entry skips
calibration where the model re-runs it". Both halves are
refuted by the calibration's own code (RAM2
`0x142007D6`, dispatched on argument & 7 == 2):

- The entry guard reads +0x200 and shifts left 31 —
  testing **bit 0** in the sign — and returns at once if
  it is set. Bit 0 is then **set by the calibration
  itself** (`orr #1`, then `orr #0x100`) before it
  trims. It is a firmware-owned re-entry guard, and the
  model reproduces the lifecycle exactly: the pinned
  read sequence runs 0 → 1 → 0x101 → the SAR progression
  → 0x3F1F0101, and the re-entry read at insn 3,037,632
  sees bit 0 set and skips. The model does not re-run
  the calibration, and hardware does not set the flag.
- The two trim fields the platform-init reader extracts
  at insns 1,074,093 / 1,074,096 — **[29:24] (6 bits) and
  [20:16] (5 bits)** — are consumed branch-free: the
  reader (flash `0x081CE176` retry loop, 20 iterations,
  delay 20) logs them on every pass and publishes them
  to a RAM struct and a registration call
  (`0x0830A320(0, 15)`); no comparison anywhere in the
  consumer branches on their values. Their hardware
  reset values (factory trim) are not recoverable from
  evidence in hand, and do not need to be: they steer
  nothing.
- The calibration proper is two bounded SAR loops
  (6 + 5 iterations) over exactly those fields, driven
  by a timer-based measurement (`0x142002BC`: GPT counts
  scaled by 26000, compared against fixed thresholds).
  In the model the measurement keeps the SAR pinned to
  the field maxima (0x3F / 0x1F); on hardware it would
  converge elsewhere. That is a genuine value
  divergence, confined to the two fields' final values —
  which, per the consumer analysis, steer nothing.

### The bound past the value class

The value class is closed bit by bit: the pin bank's
consumed inputs (3 words, 27 pins) swept at both
extremes with configuration-only effect; A204 +0x200
firmware-owned; its sibling gates (A204 +0x100 bit 0,
A205 +0x04 bit 0) bounded sequences behind single bits.
What remains outside the class, named for the next
hunt:

- **DSP-side inputs.** This census is CM4-only. A
  fault-class event raised on the DSP from an input the
  CM4 models abstract — surfacing on the CM4 as a link
  event — is invisible to every instrument used here.
- **Store-only status words whose consumers were not
  bit-traced.** The §4.2 register's remaining
  read-before-write-as-0 rows (A208 +0x94/+0x98,
  A20A +0x414 named there) were censused as addresses by
  Task DC but their consumed bits were not traced the
  way this task traced the pin bank and A204. They are
  the same class in miniature, one level down.

D1 is still **not claimed**: on every honest trajectory,
including the maximal value-class divergence, host-init
does not run. Pins: `emulator/deValueClass.test.ts`
(the baseline and all-HIGH fallback sets with their scan
insns, the pin-54 apply insns, the 700M-cycle all-HIGH
invariants, and the A204 +0x200 calibration read
progression).

## Task DG — the last two named classes closed: the §4.2 status words are flash-driver state and a strap, and the DSP writes nothing into CM4-visible state; the hunt's final shape (2026-12-14)

Task DE's bound named exactly two remainders: the
§4.2 store-only status words whose consumed bits were
never bit-traced (A208 +0x94/+0x98, A20A +0x414), and
DSP-side inputs invisible to the CM4 census. Both are
worked here, statically (capstone over the app
segment) and dynamically (watchpoint census and
read-override sweeps on the genuine trajectory;
snapshot-diff census on the integrated SoC). Both
close negative. No model change results.

### The three words, bit-traced

The A208 cluster (flash `0x081DE0A4–0x081DF0DC`, with
its upper layer at `0x081DDxxx`) is the SPI flash
controller driver. The §4.2 register's "READ-ONLY HW
STATE" classification for +0x94/+0x98 does not
survive the trace:

- **A208 +0x94 is a firmware-programmed halfword.**
  The block init `0x081DEBAC` zeroes it; the thunk
  `0x081DE8FC` stores driver values into it (`1` from
  call site `0x081DD888`; `(status << 8) & 0xFF00`
  from `0x081DDE34`). Its consumers, all reached
  through the getter `0x081DE90C` and all inside the
  driver cluster: **bit 0** sets bit 2 of the driver
  context mode byte (ctx `0x1420A7F8` +2, at
  `0x081DDDDE`); **bit 15** is the inverted boolean
  query `0x081DD908` (callers `0x0822DC12`,
  `0x08247F08`); **bits [15:8]** feed the byte query
  `0x081DD92C` (callers `0x081E56AC`, `0x0822C342`,
  `0x082519F2`). The register dump `0x081DEDF8` reads
  it log-only. Bits [7:1] have no consumer. No
  consumed bit reaches interrupt configuration,
  exception enables, or any state outside the flash
  driver.
- **A208 +0x98 is the base of a 6-word table**
  (+0x98..+0xAC). The block init zeroes it; the
  engine `0x081DEAC0` read-modify-writes it from its
  own arguments (its branches depend on the
  arguments, never on the table's prior contents);
  the only other reader is the log-only dump. Its
  contents steer no branch.
- **A20A +0x414 is a 3-bit strap.** Exactly one
  reader exists in the image, fn `0x081DEC90`: it
  masks the word with `& 7` and merges bits [2:0]
  into bits [7:5] of the A208 channel-0 config word
  +0x50 via the setter `0x081DEC34`. No branch reads
  that field back.

Dynamic census on the genuine CM4-only trajectory
(541,469,231 insns, the Task CW/CY pins reproduced:
fatal wrapper at insn 502,092,767, host-init at
502,094,031 inside its handler, the single deliberate
fault at cycle 1,075,968,801):

- +0x94: **6 accesses**. First read insn 3,511,111
  (getter, pc `0x081DE90E`, value 0) — the reset
  value IS sampled, before any programming; first
  write insn 7,035,056 (block-init zeroing, pc
  `0x081DEC14`, value 0). Accessing pcs: `0x081DE90E`,
  `0x081DEC14`, `0x081DE8FE`, `0x081DEEDC`.
- +0x98: **16 accesses**. First write insn 7,035,050
  (pc `0x081DEBFC`, value 0); first read insn
  7,316,609 (the dump, pc `0x081DEEF6`, value 0);
  engine sites `0x081DEB08`, `0x081DEB62`,
  `0x081DEB92`.
- +0x414: **exactly 1 access** — read insn 8,275,816
  (pc `0x081DECAE`, value 0), never written. The
  +0x50 write it feeds follows at insn 8,275,841
  (pc `0x081DEC64`), value `0xD3F10000` (bits [7:5]
  = 0 with strap 0).

Sweeps (DE's discipline: a harness read override
forcing all-ones, not a model change), full
trajectory to the deliberate fatal:

- **+0x414 all-ones: bit-identical to baseline** —
  541,469,231 insns, the single fault at cycle
  1,075,968,801. The strap's only landing site is a
  config field nothing branches on.
- **+0x94 all-ones: same end state, retimed.** The
  trajectory runs 541,634,001 insns and its single
  fault — UsageFault (exc 6) at `0xFFFFFFF1`, the
  firmware's deliberate fatal — lands at cycle
  1,067,481,984 (−8,486,817 cycles). The fatal
  wrapper is entered exactly once; host-init is
  entered exactly once, strictly inside that
  handler. The forced value steers flash-driver
  configuration (the ctx mode bit and the two query
  functions), which shifts the periodic service
  passes' phase; it manufactures no fault, no new
  fault class, and no host-init outside the fatal
  handler. Forcing both words together reproduces
  the +0x94-only run exactly — +0x414 contributes
  nothing even in combination.

### The DSP-side census

Method: integrated SoC on genuine state,
`soc.boot()`, the CM4 then frozen so every observed
change is DSP-attributable; `pumpDsp` in 50-quanta
chunks to a bound of **1,020,918 DSP instructions**
(~2.2× the standalone r=8 stop at 462,343), with a
per-chunk snapshot diff of sysram
[0x04000000, 0x04030000) and RAM2
[0x04200000, 0x042C0000) (both aliases), plus the
machine MMIO first-touch log.

- The DSP neither halts nor faults in the window
  (pc `0x0427B57A` at the bound). The standalone
  r=8 stop is a property of the isolated harness
  path; the doorbell-driven SoC path censused here
  runs past it.
- **DSP-code writes into CM4-visible RAM: none.**
  The only diff in either window is
  `0x0428FCE0 = 2` (seen at both RAM2 aliases) —
  the SoC-modelled CCNI link-state advance
  (`serviceCcniLinkState`, SoC code, not DSP code),
  already modelled and already dissected by Tasks
  CW/CY/DB.
- **DSP-attributed machine-MMIO first touches:
  exactly four**, all DSP-private configuration
  space, all by DSP insn 382,754: W `0xA2030C50`,
  W `0xA2130200`, W `0xA2130208`, R `0xA2130218`.
  The Xtensa core's own MMIO first-touch map records
  zero addresses in the window. The single input
  read (A213 +0x218) is answered 0 by
  store-and-return; its consumer is DSP-internal,
  and the DSP has no write path into CM4-visible
  state in the window through which a different
  value could steer the CM4.

### The hunt's final shape

Every source class inside both firmware images and
their modelled environment is now closed:

1. In-image exception candidates — the DUMMYEND
   search fault is a corpus artefact, unreachable
   on an intact boot-region table (Task DB).
2. CCNI events — the only modelled one is
   fatal-by-design; the post is removed (Tasks
   DB/DD).
3. Clock/power gating and absent apertures — the
   complete bring-up census clears both (Task DC).
4. The value class — the pin bank's three consumed
   input words steer configuration only, and A204
   +0x200 is firmware-owned (Task DE).
5. The un-bit-traced §4.2 status words A208
   +0x94/+0x98 and A20A +0x414 — flash-driver state
   and a strap; swept, no new fault class (this
   task).
6. DSP-side inputs and DSP→CM4 writes — no
   DSP-code write into CM4-visible state; four
   DSP-private MMIO touches (this task).
7. The 0x1A3 security-register byte — provably
   inert in this configuration (Task DB).

The first exception's source therefore lies in
analogue/ASIC behaviour outside the digital model
entirely: a peripheral the models abstract
asserting a fault-class event during early
bring-up on real hardware, of a kind no register
value in either image or the modelled environment
produces. D1 is still **not claimed**: its
completion rests on accepting the modelled idle —
the integrated SoC's periodic service-pass loop
(Task DB run B: 620M instructions, no fault, no
interrupt, host-init never run) — as the steady
state under that named, bounded unknown. That
acceptance is a decision for the maintainer, not
an evidence gap this hunt can close. Pins:
`emulator/dgStatusWords.test.ts` (the access census
with its insn/pc/value pins, the three sweeps with
their trajectory pins, and the DSP census pins).

## Task DF addendum — the xtensa SoC-vs-solo trace test

The pre-existing failure of "stock CM4 boot trace identical with DSP
attached" was a wrong test premise, not a defect. It passed vacuously
until CW's model 5b let the handler reach the CCNI completion check:
the CM4's own channel-8 doorbell send (insn 6,135,539) is drained and
completed by the SoC's DSP endpoint, while solo it never retires.
Lockstep proof: 24,837 quanta bit-identical; first divergence at insn
11,815,453 on the busy-word read at 0x14201DEC (solo 0x100, SoC 0x0).
The test now asserts lockstep equality to that boundary plus each
run's own completion pins. No audit item moves: the SoC/solo
difference is contract-correct cross-core behaviour.

## D1 closure (2026-12-14)

The maintainer accepted the modelled idle (Task DB run B) as the
steady state under the named, bounded unknown recorded in audit
B-1: the first exception's source lies in analogue/ASIC behaviour
outside the digital model. D1 is claimed by acceptance (audit
B-1/B-2 PASS BY MAINTAINER ACCEPTANCE; headline 8 of 17). No
model change follows from the acceptance; the unknown is recorded,
not modelled away. B-5's remaining gap is the lifecycle work
itself, now attemptable from the accepted steady state.

## Task DX addendum — the boot-region acceptance pin was a fifth
## instance of Task CW's mechanism (2026-12-15)

The boot-region acceptance test (emulator/bootregion.test.ts,
source-built boot region on the stock S865 image) had been
failing since Task CW at its Task CM pin: furthest point
56,107,034 instructions against the pinned 63,814,595, pc no
longer 0x081CBC84. Bisect over 0028d60..833775f convicts
exactly one commit: efc2041 (Task CW, model 5b). No other
input moved — the built boot region (2026-12-14 artifact), the
stock package, the corpus raw and the emulator sources around
the pin are unchanged, and the failure reproduces identically
at 833775f.

Mechanism, measured: this is the same completion-poll
completion Task DA re-characterised for the four cm4.test.ts
boots, in a fifth configuration. The trajectory is identical
to the pinned run up to the line-501 assert (entry at
instruction 17,307,263, the Task CM value; the single fault
event — the deliberate 0xFFFFFFF1 store, exc 6, cycle
37,198,443 — unchanged). The assert's handler ends in the
waiter at 0x081CBC74, polling the subsystem block's +0x20
bit 16. The firmware arms kind 1 itself during bring-up:
watchpoints on the block record the reset helper's clears
(+0x20 = 0 at 0x081CC366, +0x48 = 0 at 0x081CC374,
instructions 3,064,684/3,064,691) and the profile setter's
arm (+0x48 = 0x177 at 0x081CC1F0, instruction 3,064,852 —
bit 8 set). Under model 5b the completion bit posts 10 µs
later and latches (readbacks of +0x20 return 0x10000 from
cycle ~10M on), so the handler's wait returns at once and
the handler cycles its full service body in the UsageFault
context (ipsr 6 throughout) until the 120M-cycle budget
ends; the service passes re-run the reset/arm cycle (next
arm at instruction 17,608,199), so the wait keeps
completing. Post-assert steady rate ~2,358,410 instructions
per 5M cycles — the handler-body rate Task DA measured on
the mapped configuration (47,168,188 per 100M cycles).
Budget-end phase: pc 0x14201DCA (RAM2-alias service code),
cycles 120,000,022. A ten-sample continuation (1M cycles
each) visits 7 distinct pcs across sysram, flash service
functions and RAM2-alias code, never the waiter loop —
the cycle is live, the single fault stands, halted stays
null.

Verdict: legitimate model change, not a defect. The pre-5b
"park" at 0x081CBC84 was the store-only +0x20 model's
artefact, the same artefact class Task CU/CW removed for
the genuine boot; the end state now matches the shape of
the accepted idle (Task DL) — a fault context running
periodic service passes. Task CW's addendum recorded the
totals moving for the four cm4 boots and Task DA
re-characterised those; this fifth pin sat in a different
file behind the skip-if-absent corpus gate and was missed
by that pass. The test is re-pinned DA-style: total +
cycles, budget-end phase pc, the posted-bit fingerprint
(+0x20 = 0x10000), the assert-entry pin (17,307,263), all
prior qualitative pins unchanged, plus the liveness
continuation. The file's other two tests (setBootRegion
validation; mapped/unmapped reads) carry no trajectory
pins and are unaffected, as are the erased-configuration
pins in cm4.test.ts (different handler path, re-pinned by
Task DA, green).

# CCNI model — the firmware's own CM4↔DSP0 interface (Task CG)

CCNI is the AB1571AM's inter-core message hardware, and it is
the interface the stock firmware actually uses between the
Cortex-M4 application and DSP0. This document is the contract
for the integrated emulator's model of it (`emulator/
peripherals.ts` model 8, `emulator/machine.ts` link binding,
`emulator/soc.ts` service points, `emulator/dspCore.ts`
DSP-side dispatch; tests in `emulator/ccni.test.ts`). It
replaces the SoC's former invented mailbox at the DSP SYSRAM
base; that mailbox survives only as the labelled-model
integration surface for the ANC lab's modelled path (see
`dspCore.ts`'s header — it is not, and never was, the
firmware's interface).

The send/dispatch machinery this model serves is specified
from the firmware in `dsp-emu/docs/dsp-control-parameters.md`
§9 (CM4 funnel, msgid map, DSP registration table); the
register-level evidence is `dsp-emu/docs/
cm4-dsp-boundary-cm4side.md` §3 (CM4 side) and
`cm4-dsp-boundary.md` §2 (DSP side). Every contract line
below names the code that proves it; anything not proven is
labelled MODELLED or stated as unmodelled.

## 1. Register contract (model 8)

Two four-word blocks: CM4 side at `0xA2200000`, DSP0 side at
`0xA2210000`.

| Register | Contract as modelled | Evidence |
|---|---|---|
| CM4 +0x00 (in-service) | Stored; a 0→1 transition retires pending/busy bits in CM4 +0x0C (model 15, Task CM; INFERRED by symmetry). | The DSP receive scan (DSP file `0x1F35C`) acks through the peer block; symmetric to the proven DSP-side handshake below. |
| CM4 +0x04 (doorbell) | A write rings every channel whose bit is 1 in the written value. Reads return 0. | The one writer, the sysram send body (flash source `0x0833B304`), ORs `1<<ch` into it after copying the channel's 2-word payload to the TX window; it never clears a bit, so the register cannot be latched state — a latched read value would re-ring every previously rung channel on each later send. Read=0 is the MODELLED reading that shape forces. |
| CM4 +0x08 | Stored. | The init chain (flash `0x081CFFCC`) writes `0xFFFFFFFF` at startup; the DSP-side dispatcher helpers also OR bits into the peer block's +0x08. No reader gates on it. |
| CM4 +0x0C (busy) | Hardware-owned: writes ignored. The model sets bit ch when channel ch is rung and clears it when the DSP side consumes the message. | The send body tests bit ch and fails the send with −3 when set; no CM4 code sets or clears it — hardware owns it. |
| DSP +0x00 (in-service) | Stored, owned by the CM4 receive dispatcher. A write whose value transitions bit ch 0→1 clears pending bit ch in DSP +0x0C. | The dispatcher (ISR at flash `0x081D0074`) sets bit ch via helper `0x081D003C` before invoking the callback and clears it via `0x081D00FC` after. The pending-clear side effect is INFERRED but code-forced: the dispatcher's channel-8 special case re-reads the pending word every loop iteration with no index guard, so the loop terminates only if setting the in-service bit retires the pending bit (the channel-8 callback itself touches no CCNI register). Empirically confirmed: the genuine boot's channel-8 delivery retires its pend through exactly this handshake (§3). |
| DSP +0x04 (doorbell) | A write posts pending bits in DSP +0x0C and pends IRQ 19; reads return 0 (model 15, Task CM). | The DSP send function (DSP file `0x17840`) tests the busy word +0x0C, stages the payload in the RX window, and read-modify-writes this doorbell — the mirror of the CM4 send body. Before Task CM the DSP core's A-aperture was a private shadow store in the SoC, so this ring silently vanished; the aperture now routes to the machine's bus (`dspCore.ts`). |
| DSP +0x08 | Stored. | Init writes `0xFFFFFFFF`; the dispatcher's ack helper (`0x081D0004`) ORs bits in. |
| DSP +0x0C (pending/busy) | Hardware-owned: set by `ccniPostFromDsp` or the DSP doorbell; read by the CM4 dispatcher every iteration and by the DSP send function as its busy check; cleared per-channel by the in-service mechanism. Firmware writes ignored (Task CM). | Dispatcher reads at flash `0x081D0074`; DSP send busy-check at DSP file `0x17840`. |

Payload windows (ordinary shared RAM, not registers): TX at
`0x0428FC5C + ch*8` and RX at `0x0428FC9C + ch*8`, two words
per channel for channels 0–7; channels 8–31 are bare events
(the send body's validator copies no payload for them — its
plain form covers channels 0–7). The per-channel
registration/state area is at `0x0428FCDC + ch*4` (§4). A
doorbell ring latches the channel's payload from the TX
window at ring time; the SoC drains the latched deliveries
at quantum boundaries (`drainCcniDoorbells`) and retires
the busy bit once the DSP endpoint has consumed the
message.

## 2. The DSP release is a ROM step

No CM4 firmware code releases DSP0: the boundary census
found no CM4-side release doorbell, and the release is a
boot-ROM/preloader step that precedes the application
(`cm4-dsp-boundary-cm4side.md` §2/§5). The SoC therefore
performs it in `Ab1571Soc.boot()`: when an image is
attached, `DspEndpoint.romRelease()` resets the attached
Xtensa core to its image base and marks it booted, and the
SoC posts the release's first CM4-visible signal — the
CCNI channel-8 DSP-up event — into the model before the
application runs. The contract-only configuration (no image
attached) keeps the old doorbell release for the synthetic
SoC contract tests in `cm4.test.ts`.

## 3. DSP→CM4 delivery: held pend + the dispatcher's handshake

A DSP post sets the pending bit and pends **IRQ 19**. The
pending indication is HELD, not an edge: the firmware's own
IRQ-register helper (flash `0x081CC4E8`) writes the NVIC
clear-pending register for the IRQ being registered, so a
one-shot pend posted before registration would be discarded
by the firmware itself. The SoC therefore reflects the
model's pending word into the NVIC at every quantum
boundary while it is non-zero (`serviceCcniPend`), and —
because the machine's step loop does not poll NVIC
exceptions (exceptions are taken inside `Cm4Core.run()`) —
enters the CCNI exception itself at a quantum boundary when
the hardware's own conditions are all met (IRQ enabled and
pending, thread mode, interrupts unmasked). From entry on,
the firmware's vector trampoline and dispatcher
(`0x081D0074`) run as real code; the dispatcher's
in-service handshake is what retires the pend. Making
`runCycles` poll every exception is the cleaner long-term
shape, but it would move every pinned boot trajectory
(SysTick/PendSV would preempt everywhere); it belongs to
the audit's D1 work, not here.

Genuine-boot behaviour under the model (mapped S865
configuration, pinned in `ccni.test.ts`): the ROM release
posts channel 8; the CCNI init chain runs (state byte
`0xFF→0`, both blocks' +0x08 = `0xFFFFFFFF`); at CM4
instruction ≈3.49M the vector trampoline is entered and
the firmware dispatcher delivers the event to the channel-8
callback (flash `0x081D014C`), which sets the flag byte at
`0x14209798`; the pending word retires to 0 through the
in-service handshake. In the erased configuration the CCNI
init is never reached before the boot's wall, so the event
sits pending, honestly undelivered — and the pinned
solo-vs-SoC CM4 trace identity is preserved
(`xtensa.test.ts`, re-pinned for `dspReleased` only).

**Genuine CM4→DSP traffic in the boot: none.** The init
writes are the only CCNI-block traffic before the boot's
genuine-state wall; the endpoint's delivery log is empty
through the whole mapped boot up to the flag point. No
funnel send occurs before the wall.

## 4. The send funnel's link-state wait (MODELLED writer)

The CM4 send funnel (flash `0x081D92F8`) registers channel
1 (registration function `0x081D053C` writes state **1**
into the channel's shared registration word at
`0x0428FCDC + 4`), then waits: the link-state query (sysram
`0x040019F8`) returns the word's low byte, and the funnel
proceeds to `ccni_send` only when it reads **2 or 3**. No
CM4 code ever writes 2 or 3 — the byte lives in the shared
window, and the DSP-side CCNI driver advances it as the
link comes up. That driver is framework code, not present
in either firmware image (the same unmodelled layer as the
receive plumbing, §5), so the SoC performs its observable
effect (`serviceCcniLinkState`): once the DSP is released
and booted and the CM4 has registered (state 1), the state
advances to 2. The transition and its values are
firmware-proven; only the writer is modelled.

The funnel's wait itself dispatches through an OS hook
pointer (at `0x1420A188 + 0xC4`) that stays null in every
observed boot state, falling back to the sysram wait
services (ms/tick delay loops over the GPT counters,
model 1) — no modelling was needed there; the funnel
completes under the model as written.

## 5. DSP-side delivery: registration-table dispatch

Channel 0 is the audio-message channel: word0 =
`msgid << 16 | param`, word1 = argument (usually a pointer
into shared sysram). The DSP firmware's dispatch is a
registration table (registrar at DSP file `0x322F4`,
builder at file `0x31408`, ~92 triples): 12-byte nodes
{+0: u16 msgid, +2: u8 class, +4: u32 handler, +8: u32
next}, list head at ctx `0x04557E90 + 0x28`. The endpoint's
`deliverCcniMessage` walks that table in DSP memory and
invokes the registered handler on the real core with the
proven argument convention (a2 = word0, a3 = word1 — the
PEQ thunk forwards a3 as the descriptor pointer; the
ANC-gain handler routes on a2's param field and carries a3
into its leaves). Other channels are consumed and logged
only: their DSP-side handling is framework-internal and
uncharacterised, and the CM4 side requires only that the
busy bit retire.

The DSP boot does not itself build the table (it faults
earlier, at the r=8 word — audit §6 item 6), and no DSP
code in the image references the CCNI payload window or
register blocks directly (a full literal scan finds only
data noise): the hardware receive lives entirely in
framework (IRAM/RAM) code. The delivery therefore enters
at the dispatch — the boundary analysis's own
recommendation for modelling the DSP side
(`cm4-dsp-boundary.md` §2.2) — and a harness that wants a
populated table builds it with the firmware's own
registrar, as the end-to-end test does.

**Sharing scope.** The DSP core's memory shares exactly
the windows the CCNI contract touches with the machine's
RAM2: the payload/registration window
(`0x0428FC00–0x0428FE00`) and the bulk staging window
(`0x04258500–0x04258D00`, the staging helper's class
offsets). The rest of the DSP's `0x04000000–0x04800000`
space stays core-local. Whole-sysram unification is
unmodelled (§7).

## 6. The end-to-end proof (pinned in `ccni.test.ts`)

One genuine message, driven exactly as the task required —
originating from firmware code executing on the CM4 core,
not from test writes to the payload window:

1. Mapped S865 boot to the channel-8 flag (as §3).
2. The DSP registrar, executed on the real core, registers
   msgid `0x0D33` → handler `0x0805D18C`, class 2 (the
   builder-proven triple; §9.5's file `0x4918C` at the
   +0x08014000 view delta).
3. The send funnel is driven on the booted CM4 core
   (debugger-style hijack: interrupts masked, sliced runs
   with SoC service between slices) with
   (id `0x0D33`, param `0x063F`, arg → a six-s16 gain block
   in the shared staging window). The funnel registers,
   waits out the link-state advance, and `ccni_send`
   succeeds: the TX window holds `{0x0D33063F, 0x04258500}`
   exactly as the firmware built it, and the channel-0
   busy bit is set.
4. The SoC drains the doorbell: the endpoint's dispatch
   finds the registration, invokes the handler on the real
   Xtensa core, and the busy bit retires. The handler
   **returns** (621 instructions in a single-step trace):
   it extracts the param fields and hands
   (6, 0x3F, gain-block pointer, length 12) to its
   framework apply function — no fixed-point rescaling in
   the handler itself. The gain block is byte-intact in
   the DSP's shared view before and after.

The PEQ message (`0x0052`) reaches the same dispatch: its
registered thunk forwards the descriptor pointer to the
RAM-resident framework handler, which executes and
returns — but the function body that follows the thunk
begins with the unidentified r=9 density word (halfword
`0x927D` at `0x08044073`), the same evidence-gated family
as the DSP boot's r=8 stop and the registrar's
sorted-insert path (audit §6 item 6). The PEQ apply
therefore cannot complete until that evidence lands; the
ANC-gain message is the one that closes end-to-end today.

## 7. What remains unmodelled

- The DSP framework receive plumbing between the CCNI
  hardware and the dispatch (the framework callback layer)
  — no corpus artefact names it; delivery enters at the
  dispatch (§5).
- The DSP-side CCNI driver that advances the channel-1
  link-state byte (§4) — its observable effect is modelled;
  the writing code is not in either image.
- DSP-side handling of channels 1–31 (consumed + logged;
  framework-internal, uncharacterised).
- Whole-shared-sysram unification beyond the two windows
  in §5.
- NVIC polling inside `runCycles` (§3): exception entry
  for CCNI happens at SoC quantum boundaries under the
  hardware's own conditions; a general poll is D1 work.
- The registrar's sorted-insert path executes the
  unidentified r=9 word (its result is dead at that site,
  the BG pattern): a first registration (empty-list path)
  runs clean, a full ~92-entry builder run on the real
  registrar would fault on the second registration. The
  table the builder would build is known from its own
  execution with the registrar stubbed; building it in
  memory is a harness choice, not a model gap.

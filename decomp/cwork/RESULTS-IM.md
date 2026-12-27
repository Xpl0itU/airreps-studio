# RESULTS-IM — Task IM: audio loop round 4 — genuine stream-open state

Everything in this file is **assumption-track data** (the
labelled A1–A6 set of `dsp-emu/docs/assumption-track.md`, plus
the A7 survivors of Tasks IK/IL). Assumption-relative
everywhere; **no number here is audit evidence and none feeds
a D-claim or the verified track.** Execution core: xtensa-rs
(Task IA), resolved fail-closed through `xtensa_rs_host.py`.
Raw record: `dsp-emu/audio-loop/im-genuine-open.json`, produced
by `dsp-emu/audio-loop/run-im.ts` driving the `im-process` mode
of xtensa-rs. Every number below was re-derived from that raw
file before writing.

**Headline: the genuine stream-open path was driven to
completion on one core and the process entry run on the state
it built. The pre-stated coupling criterion FAILS — on a
structural measurement, not on missing state: the kernel
loop's store carries the call frame's return-address register
(a0) as its value, proven by varying the harness call frame.
No drive state can make that value input-dependent. Per-mode
metrics were therefore not run (item 4 of the brief is gated
on coupling).**

## §map — the firmware's own stream-open path

DSP side, in order. Addresses are DSP file offsets / XIP
(0x08014000-based) / RAM as in the cited docs.

1. **Boot** — stops at 541,424 instructions in the RTOS
   window-spill path (assumption-track distance,
   `assumption-track.md`); streams are not created at reset
   (`anc-audio-interface.md` §1.2, PROVEN).
2. **anc_init** (XIP 0x08065130) — registers the six ANC
   devices, builds state structs A 0x04561E7C / B 0x04562E20 /
   C 0x04562B30, creates the ANC timers (§1.2, §7).
3. **Preloader preparation** (the DTM task-init cluster, §1.2
   Task BX): module-table init 0x0803FD50 parses the eleven
   embedded DSOs into the registry at RAM 0x045479EC; region
   registration 0x08059574 appends the IRAM region
   {0x04691F60, 0x046C0000} and DRAM region {0x0456E470,
   0x045C0000}. Order matters (the append needs the capacity
   the module init sets).
4. **Stream descriptor** for hw_vivid_passthru (40-byte record
   at XIP 0x080B8DA0; words dumped this round): +0x00 fnA
   wrapper 0x08059254, +0x04 fnB wrapper 0x08059294, **+0x18
   load = 0x08067AE0, +0x1C unload = 0x08067C2C** — this
   corrects the +0x14/+0x18 offsets recorded in
   `anc-audio-interface.md` §1.2 (Task BX); the load/unload
   addresses themselves are as BX recorded.
5. **Library load** (`hw_vivid_pt_library_load`, 0x08067AE0):
   creates its semaphore (state struct RAM 0x0456DC80), calls
   get_handle (RAM 0x0427F230) for the embedded ELF of DSO #00
   (XIP 0x0806E80C), then pisplit_load (0x0803FFF0) allocates
   both regions and enqueues three copy descriptors into the
   HAL work queue (object 0x04545F40, records at 0x04545F60:
   text 0x0806E90C→0x04691FA0 len 0x897C; data
   0x08077288→0x0456E4CC len 0x5778; prepared parameter block
   0x04547A5C→0x04573C44 len 0x140) and blocks on the
   semaphore. The asynchronous engine that executes the queue
   on hardware does not exist as CPU code in the image (Task
   BZ); the harness executes the firmware's own queued
   descriptors verbatim (src/dst/len read from queue memory)
   and runs the firmware's own dispatcher (RAM 0x0427C190)
   once per record. The completion fn (0x08040324) counts to
   status 7 and fires `hw_vivid_pt_load_library_callback`
   (0x080679C0), which installs export[0..6] into the table at
   RAM 0x045451F0 and gives the semaphore.
6. **fnA — stream_init** (XIP 0x08067368; the framework
   registration table at file 0xA4740 / RAM 0x04542030, record
   id 0x89 = {0x89, 0, fnA, fnB = 0x08067608}). It takes **no
   argument** and works on globals (Ghidra decompilation,
   `ghidra_out/anc_decomp/decomp_00053368.c`): slot-0 export
   call (the module's default-parameter query), the
   work-buffer claim (memset of 0x04563020 × 0x969C, guard
   word := 0x04563020 at stream-state +0x31C), the AFE
   configuration getter (0x0805D92C), and its tail call:
7. **fn 0x08067428** — the stream-state initialiser (targeted
   decode this round; literal pool references both the
   stream-state struct 0x0456C6C0 and the export table). It
   calls the CCNI ANC framework apply fn (0x0804E9BC), copies
   a 1,200-byte default block from 0x04544CC0 to 0x04282840
   and patches two of its fields (word at 0x04544CB8, byte at
   0x04561BB7), runs the AFE config getter and writes the
   stream-state struct's control area from its outputs (byte
   at +0x318, the gate byte at +0x310, words at +0x320/+0x324),
   and calls two module exports (through the parameter-struct
   pointer stored at export-table+0x31C), handing them the
   struct. stream_init then returns 1.
8. **fnB — the process entry** (XIP 0x08067608, per period):
   framework accessor (RAM 0x04684B30), the three port getters
   (RAM 0x0468B854/64/74: `*(ctx+76|80|84) + *(u16*)(ctx+126)`),
   the copy helper (RAM 0x0468F398) staging port0's 64 words
   into the stream-state struct at +0, the 64-iteration MAC
   loop (0x08067641–0x0806765E), then sections gated on
   stream-state bytes: +0x310 ≠ 0 → port1/port2 staging into
   +0x100/+0x200 and the <<1 conversion loop; +0x330 ≠ 0 →
   export[2] called with (work buffer +16, struct); the
   gain-apply call (0x0804E9BC, id 111); state-byte toggles at
   +0x318.
9. **CCNI control plane** (`dsp-control-parameters.md` §9):
   mode/gain state arrives from the CM4 over CCNI channel 0 —
   PEQ msgid 0x0052 (16-byte descriptor staged at 0x04258500),
   ANC gain msgid 0x0D33 param 0x063F (six s16), ANC config
   msgid 0x0D33 param 0xB000 (0x1E0-byte block from NVKEY
   0xE1E8) and the five 0xBC-byte item uploads. DSP-side
   handlers sit in the registration table built at file
   0x31408 (ANC gain handler runtime 0x0805D18C, §9.5). These
   are live, event-driven inputs to a running stream (§9.3),
   not steps of stream-open; and the DSP never reads NVDM
   (§4, proven negative), so NVDM-derived configuration
   reaches the DSP only through these CM4 sends. In this
   drive they are not sent: the criterion concerns the
   kernel, whose operands no CCNI message supplies (§coupling).

**Gaps, named before driving (both confirmed by the drive):**
(a) The framework task/dispatcher that walks the registration
table and calls fnB per period with a framework-built ctx was
**not located**: no literal anywhere in the image references
the table base (RAM 0x04542030) or the descriptor address
(XIP 0x080B8DA0) — a full literal scan this round found
references only inside the vivid cluster itself. The harness
therefore calls fnB directly (callLive) with the FN ctx port
fields — the framework-assigned buffer addresses, UNPINNED
(§10.2). Every other piece of state the criterion concerns
(stream-state struct, work buffer, module state, exports) is
written by firmware code in this drive, or not at all.
(b) The gate byte at stream-state +0x310 is computed by fn
0x08067428 from the AFE config getter's outputs; the AFE
register block (0xC9010000) is programmed by the CM4/codec
side on hardware and sits at its all-zero reset state in this
DSP-only harness (store-and-return, `peripheral-model.md`).
At that state the byte computes to 0 (measured, §drive), so
the entry's port1/port2 and export[2] sections stay gated
off even in the genuine state. What value CM4-programmed AFE
state would produce is outside the DSP image's evidence.

## §drive — the genuine drive record

Recipe (xtensa-rs `im-process`, variant "genuine"): the
pinned core-A sequence on ONE core — boot → anc_init →
module-table init → region registration → library_load with
the descriptor-queue completion of step 5 → stream_init —
then the process entry on that same core (FN ctx port fields;
8 periods per input; inputs white-noise and tone-1k from the
pinned corpus, plus a silence run). The A5-identity run is
the control. Outcomes:

- boot: fault, 541,424 instructions (pinned). anc_init:
  fault, 4,020 instructions, returnValue 0 (the pinned FN
  behaviour — the extended boot has already done its
  registration work; see the note in `drive.ts`).
- **stream_init: returned 1, 278,932 instructions** (the
  pinned count), work-buffer guard = 0x04563020.
- **Exports installed by the firmware's own callback:**
  [0x04692A00, 0x04693D68, 0x04694588, 0x04694210,
  0x046929F8, 0x046948A8, 0x04698B20] — Task BZ's values,
  reproduced.
- **Stream-state struct after open** (0x0456C6C0, 0x340
  bytes dumped): exactly **2 of 208 words non-zero** —
  +0x318 = 1 (fn 0x08067428's AFE-path byte) and +0x31C =
  0x04563020 (the guard). The +0x310 gate byte and the
  +0x330 export gate are 0 (gap (b) above). No coefficient
  or header value exists anywhere in the struct for the
  kernel to consume: fn 0x08067428 writes only the control
  area (+0x300…), and the struct's first 0x300 bytes are
  written by nothing in the open path — in the running
  stream they are the process entry's own staging area.
- **A5-identity control on the genuine state: fault, 232
  instructions, fault address 1** — the wall reproduces
  exactly, as the brief's criterion requires of the control.
- Under each survivor (A7a–A7d): **902 instructions, 148
  stores per period**, and the per-period store-PC histogram
  is **identical, PC for PC, to the constructed drive's**
  (kernel 0x08067658 ×64; copy helper 0x0468F3B6/BA/BE/C3
  ×16 each; 0x04681B76 ×2; 0x04680AA6 ×2; the gain-apply fn's
  stores 0x0804E9D1…0x0804E9E7 ×1 each; 0x04681B8F/91/93 ×1;
  the framework bookkeeping set 0x0803F4A8/AA, 0x0803F558/5C
  ×1 each). The genuine state changed nothing the process
  entry does in this drive: no new section executes.

## §coupling — the pre-stated criterion, measured

Criterion (brief item 3, applied as written): under at least
one surviving A7 candidate, the kernel's stored values are
input-coupled — distinct stored values that vary when the
input varies (two inputs → measurably different store
streams), with the identity control faulting at 232.

**The kernel's stores** (PC 0x08067658, 64/period, 512 per
8-period run), genuine state:

| Candidate | Input | Distinct values | Distinct addresses |
|---|---|---|---|
| A7a | white-noise | 1 (0x8F000000) | 64 |
| A7a | tone-1k | 1 (0x8F000000) | 64 |
| A7a | silence | 1 (0x8F000000) | 64 |
| A7b | white-noise | 1 (0x8F000000) | 64 |
| A7b | tone-1k | 1 (0x8F000000) | 64 |
| A7b | silence | 1 (0x8F000000) | 64 |
| A7c | white-noise | 1 (0x8F000000) | 64 |
| A7c | tone-1k | 1 (0x8F000000) | 64 |
| A7c | silence | 1 (0x8F000000) | 64 |
| A7d | white-noise | 1 (0x8F000000) | 1 |
| A7d | tone-1k | 1 (0x8F000000) | 1 |
| A7d | silence | 1 (0x8F000000) | 1 |

**Kernel store-stream divergence, white-noise vs tone-1k:
512 compared, 0 differing, no first divergence — under all
four candidates. Input coupling: NOT ACHIEVED.**

Why — measured, not inferred:

1. **The store's value register is a0, the return address.**
   Targeted decode of the loop body (this round, the verified
   core's own decoder): the store at XIP 0x08067656 is
   `s32i.n` in RRN form — value = a_t = **a0**, base = a_s =
   a6, offset = r<<2 = 0. (The field reading is corroborated
   inside the same function: the l32i.n/s32i.n pair at
   0x0806769D/0x080676A8 forms a coherent read-shift-write
   through the same fields.) a0 in the entry's window is the
   caller's return address. **Trap control:** re-running with
   the harness call frame's return trap changed from
   0x0F000000 to 0x12340000 moved every kernel store value
   from 0x8F000000 to **0x92340000** — exactly
   (trap & 0x3FFFFFFF) | 0x80000000, callLive's a8 formula —
   in both the genuine and constructed variants. The stored
   word is the call frame, bit for bit. On hardware it would
   be the framework dispatcher's return address: likewise
   constant across periods and inputs.
2. **The loop's arithmetic result is discarded.** The
   `mul.ad.ll` at 0x08067653 multiplies a12 (= 256, the
   immediate set at 0x08067634) by M2 and *replaces* the
   accumulator (mul, not mula). M2 is loaded by no LDINC in
   or before the loop (the prime loads M1 from
   stream-state +0; the in-loop LDINCs load M0/M1 from the
   advancing a5 stream) — so even the discarded product does
   not depend on the staged samples, and no instruction in
   the entry reads ACCLO/ACCHI afterwards (targeted decode
   of the full body, 0x08067608–0x080677B0).

Where input coupling **does** exist in the genuine drive
(descriptive only — it is not the criterion): the full store
stream diverges white-vs-tone at **520 of 1,184 stores** —
512 at the copy-helper PCs (the prologue staging the fed
samples into the stream-state struct: passthrough, not
processing) and 8 (one per period) at 0x0804E9D5, inside the
gain-apply fn 0x0804E9BC forwarding a staged word. The
stream-state struct after the final period differs between
inputs exactly at the staged-sample words the kernel stores
did not overwrite. Port captures are as in IL: port0 holds
the fed input unchanged (period-0 max |sample| 0.216746
white / 0.251189 tone), port1 and port2 are all-zero in
every period of every run — **no port carries a processed
output block in the genuine state either.**

## §metrics — item 4, not run

The brief gates per-mode metrics on input coupling. Coupling
was not achieved, for the structural reason above, so **no
per-mode table is produced** (ANC, transparency, Adaptive,
conversation awareness; ENC was not attempted — the uplink
stream never opens in this drive and remains walled as in
`harness.ts` ENC_WALL). Running the metric functions over
the blocks that exist would measure the harness's staging,
not any mode — the fabrication the gate discipline exists
to prevent (RESULTS-IL §metrics). The §4 listening triples
are likewise not producible: no processed output block
exists to render.

## §ship-it gates

(a) Every number above re-derived from the raw
`im-genuine-open.json` before writing — pass. (b) Counts
from the raw file: 20 `im-process` runs (5 FE settings ×
{white 8-period, tone 8-period, silence 1-period} genuine +
identity/A7a constructed 8-period + 2 trap controls) — pass.
(c) Default behaviour unchanged: the binary's `drives`
output re-verified field-identical to
`baseline-stock.json` after the stamped rebuild, and the
resolver's admission gate passed on the rebuilt binary —
pass. (d) Name scrub over all new/modified files — pass (0
matches). (e) `emulator/audioLoop.test.ts` 14/14 — pass. No
changes to the shipped CM4 tree (`decomp/src/` untouched);
nothing flashed; all runs in the emulator only.

## §closing

Proven (assumption-track measurements, reproducible from
the raw record): the firmware's own stream-open path —
descriptor load callback, PISPLIT completion through the
firmware's own descriptor queue and dispatcher, stream_init
and its state-initialising tail fn — **runs end to end in
the harness and installs the genuine state** (exports,
work-buffer guard, stream-state control bytes), and the
process entry's behaviour on that state is identical, PC for
PC and count for count, to its behaviour on FN's constructed
context. The IL reopening observation is therefore answered
and closed in its original form: genuine stream-open state
does **not** couple the kernel's stores to the input,
because those stores never carried signal data — their value
register is the call frame's return address in every state,
and the loop's MAC product is discarded. Not established:
that the 64-iteration loop is the stream's signal kernel at
all — on this evidence it writes a code address 64 times
and computes a product nothing reads, in genuine and
constructed state alike; the entry's remaining sections
(port1/port2 staging and conversion, the export[2] call) are
where its unexecuted behaviour sits, gated on state this
drive does not supply (gap (b)).

**The single observation that reopens the metrics item:**
a capture of the process entry executing under its real
framework caller — the located per-period dispatcher, or a
hardware differential — in which the value register at the
kernel store carries signal data rather than the call's
return address; or, equivalently for the address side, the
FE word's settling observation (hardware differential or
vendor TIE reference) replacing the assumed semantics. A
second, independent reopening exists for the sections
beyond the kernel loop: CM4-side AFE programming state for
the +0x310 gate byte, which would let the port1/port2 and
export[2] sections execute and be measured on their own
terms.

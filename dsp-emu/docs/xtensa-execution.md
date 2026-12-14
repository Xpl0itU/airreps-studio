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
| T3 (12) | density `.n` forms + `dens?` | implemented; `dens?` decodes (length 2, architectural) and faults on execution — except the Airoha TIE sub-opcodes identified and implemented so far: r=4 `l16ui.n` (Task AA) and r=2/r=3 `l16si.n`, r=6/r=7 `s16i.n` (Task AC, see below) |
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
reset path — TLB programming, vector/data init, scatter copy — and,
since Task BF corrected PS_WOE to ISA bit 18 (the gate defect
characterised in the Task BB section below), the firmware's window
overflow/underflow exceptions now fire (first overflow at
instruction 340,760; 10 overflows / 8 underflows over the run).
Execution is identical to the pre-fix core until that first
overflow. The deep registration chain that used to wrap the
register ring and silently corrupt itself now spills/refills
correctly, completes more of its work (the region-TLB programming
runs three more times, at instructions ~346,199 / 346,696 /
346,884 — 48 TLB writes in total), and at instruction 399,459
enters a fixed-point helper cluster (XIP 0x0804A7xx) that the
pre-fix boot never reached in 12M instructions (verified by a PC
watch over a full 12M pre-fix run: never entered). At instruction
**399,892** the boot stops, fail-loud, on the word **0x824D at
XIP 0x0804A7D2 (file 0x367D2)** — an unidentified Airoha TIE
density-group encoding (op0=0xD, sub-opcode **r=8**, s=2, t=4;
the register-operation class Task AC narrowed r=8/r=9 to),
inside a small multiply helper (entry XIP 0x0804A7BC:
entry/l32r/mul16s/addi.n/mulsh/extui/srai/add.n/<0x824D>/...,
called via callx8 at 0x0804A898). The pre-fix "RTOS steady state
at 12M, zero faults" result was an artefact of the gate defect:
the boot only settled because the chain leading here had already
destroyed its own window. The stream-function pointer table at
0x045451F0 is populated by the boot's own data initialisation (it is
initialised image data, file 0xA7900 — see
anc-audio-interface.md §1.2). Streams are NOT created at boot:
anc_init and stream_init are never called during the boot.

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

- `anc_init` (0x08065130) executes **3,717 instructions** of real
  code — through the ANC config path (0x0803F4xx), framework
  registration calls, the CCNI callback-pool path and the in-image
  RTOS list code — and faults on the 3,718th step, **inside
  anc_init itself**, at XIP 0x080651AD (`s32i.n a10, [a7, 0]` with
  a7 = 0x1BB). Task BB characterisation (superseding the
  "framework object pointer" reading recorded after Task AV):
  anc_init's own work all executes — the struct A/B/C memsets,
  and the timer-create call (literal 0x5110C -> RAM 0x042799D4)
  returns a heap handle (0x04548150) that is stored at struct
  A + 0. In the registration loop, the second call to the same
  RAM function descends eight further call8 levels; with every
  window live (WINDOWSTART = 0x5555 at that moment), a ninth
  frame (helper at RAM 0x04680A9C, called from XIP 0x0803F394)
  ENTRYs into window 56 — anc_init's own window — and its
  `movi.n` writes (a4 := 0xF at 0x04680AA2, a2 := 0 at
  0x04680AD3) land in anc_init's physical registers (measured by
  a physical-register watch over the run). No spill/refill
  restores them, for the reason in the Task BB section below:
  this core never raises window overflow/underflow exceptions
  in real firmware execution. anc_init resumes with a4 = 0xF
  instead of struct B (0x04562E20 — loaded from its literal
  pool at 0x08065143 and verified live mid-run), so the store
  goes to 0xF + 0x1AC = 0x1BB. On hardware the helper's ENTRY
  raises window-overflow-8, the firmware's own handler (vector
  at VECBASE+0x80) spills anc_init's a0–a7 to the save area
  atop the intervening frame's stack, and the underflow-8
  handler refills them before anc_init resumes — the store
  then lands at struct B + 0x1AC = 0x04562FCC as coded. The
  missing input is therefore an emulator correction (the
  PS_WOE gate, below), **not** a firmware framework object.
  Furthest point, pinned by test. The previous blocker at this
  point — the word 0xEB1390 at file 0x15F38 (RAM 0x0427AE38),
  RRR space op1=0xB/op2=0xE — is **settled and implemented**
  (Task AV): it is the vendor TIE return-address rotation insert,
  mnemonic `movra` in this core; see the dedicated section below.
  **Task BF supersedes this bullet's furthest point:** with
  PS_WOE corrected to ISA bit 18, anc_init **completes** — 7,404
  instructions (7 window overflows, 2 underflows in its subtree,
  all handled by the firmware's own handlers) and it returns 6,
  the six registered devices. Its effects land exactly as coded:
  the timer-create heap handle (0x0454E7C0) at struct A + 0, six
  successive heap handles (0x0454E800, 0x0454E840, 0x0454E880,
  0x0454E8C0, 0x0454E900, 0x0454E940) at struct B + 0x1AC, and
  the six type bytes (6) at B + 0x1C4 — the same effects the
  stubbed runFunction test pins independently. Pinned by test.
- `stream_init` (0x08067368) executes **1,711 instructions**
  (Task AC count 1,645 on the pre-fix core; Task BF recount —
  the endpoint is unchanged: the boot now completes more of its
  registration init before its own stop, and stream_init's
  subtree takes 6 window overflows on the way to the same
  fatal). Its first
  action is the stream table slot-0 call (0x08067954).
  **Task BX correction:** slot 0 is not a size query and
  0x046819F8 is not a parameter service. All seven slots
  0..6 of the table at RAM 0x045451F0 hold the **same
  not-loaded stub**: it calls the DSP **logging core**
  (log-print entry RAM 0x046819F8, core RAM 0x0427EFCC,
  module table at XIP 0x080B7960 — 16 records × 28 B;
  0x080B7A5C is the `dsp_mw` module descriptor, and slot 7,
  0x0803F820, is the printf sink) to log that the function
  point **`hw_vivid_pt_default_function_parameter`** is
  NULL (74 is the source line, 3 the log level), then calls
  the portable layer's assert reporter (XIP 0x080594E4),
  which parses the line number (75) out of its file-line
  string (`.../hw_vivid_passthru_portable.c:75 0` — the
  strtol work on this path is the reporter's line
  extraction) and calls the firmware's **fatal-error
  handler** at 0x0803E870 from 0x0805951F with the message
  `function point is NULL!!! hw_vivid_pt library not load
  or had been unload!!!`. The handler records its context
  into the fixed record at RAM 0x04547718, disables
  interrupts (RSIL), then stores through address −15 on its
  designed crash path, which is the fault the test pins.
  stream_init never reaches its own work-buffer guard
  (0x0456C6C0 + 0x31C) or its memset: slot 0 is called first
  and the fatal fires inside it.
  **Task BX — the registration path, identified and driven.**
  The vivid library is a **PISPLIT loadable module**: its
  ELF is DSO #00, embedded in the main image at file
  0x5A80C (XIP 0x0806E80C); the module carries no "vivid"
  strings (the portable layer holds them all), which is why
  the earlier string search missed it — the library's code
  and its 74-byte default parameter block are inside the
  module, produced at load time by the module's own entry
  points, so nothing needs inventing. The path: a task-init
  sequence (file 0x45324) calls the DTM_TASK init
  orchestrator (XIP 0x080410D8), which runs the preloader
  module-table init (XIP 0x0803FD50 — registry descriptor at
  RAM 0x045479EC, 11 modules) and the region registration
  (XIP 0x08059574 — IRAM {0x04691F60, 0x046C0000, mask 1},
  DRAM {0x0456E470, 0x045C0000, mask 2}); the vivid stream
  descriptor (XIP 0x080B8DA0) carries load = 0x08067AE0
  (`hw_vivid_pt_library_load`) and unload = 0x08067C2C,
  which the stream framework's open path invokes before
  dispatching the init; library_load creates a semaphore,
  calls the preloader's get_handle (RAM 0x0427F230), then
  pisplit_load (XIP 0x0803FFF0), and blocks on the
  semaphore; the preloader's completion function (XIP
  0x08040324 — Task BZ correction: the 0x080402C4 address
  cited here is a byte inside a region-iteration helper,
  fn 0x080402B4) then invokes the stored callback
  `hw_vivid_pt_load_library_callback` (XIP 0x080679C0),
  which obtains `p_export_parameters` from the loaded
  module's own entry points (handle+0x3C/+0x44) and copies
  export[0..6] into the table at 0x045451F0, replacing the
  stub. Driven from the post-anc_init state (pinned by
  test): module init returns 0 after 11,827 instructions
  (registry count 11, all records status 1); region
  registration leaves region count 2; library_load runs
  10,396 instructions genuinely — get_handle succeeds, both
  regions allocated, handle at status 5 (load in flight)
  with the callback stored — and stops where the semaphore
  wait descends into the RTOS scheduler, at the undecoded
  word at **RAM 0x046829E8** inside the kernel function at
  RAM 0x046829C8 (the same address Task BG's boot
  differential reached). At that point the module image is
  not yet copied (IRAM/DRAM load areas still empty) and the
  export table still holds the stub: the one missing input
  is the preloader's asynchronous copy/completion engine,
  which no `callLive` drive schedules. Settling
  observations: identify the word at 0x046829E8, or drive
  the DSP under a task-switching harness so the preloader
  task completes the load — either lets the callback install
  the module's own exports and stream_init proceed.
  Furthest points pinned by test.
- **Task BZ — the load completes; the async engine is a
  descriptor queue, and the 0x046829E8 word is characterised
  (not settled).** The pisplit segment workers (XIP
  0x080407C8 / 0x080409A0, called by the ELF loader
  0x080404E0 inside pisplit_load) copy nothing themselves:
  they **enqueue three copy descriptors** into a HAL work
  queue (object at RAM 0x04545F40, records at 0x04545F60,
  stride 0x20: {src, dst, len | flags<<24, completion,
  type, sub, 0, ctx}) via the enqueue fn (RAM 0x0427C334),
  which also registers the queue's dispatcher fn (RAM
  0x0427C190) with the HAL registry at 0x04545E50. The
  records for DSO #00: text 0x0806E90C -> 0x04691FA0 len
  0x897C (type 3); data 0x08077288 -> 0x0456E4CC len
  0x5778 (type 3); and a 0x140-byte prepared block
  0x04547A5C -> 0x04573C44 (type 2) — the last dst is
  exactly PH1's end (the module's parameter/default area
  the loader prepared). On hardware an asynchronous engine
  executes the descriptors (no CPU copy routine for them
  exists anywhere in the image — proven by the Task BX
  state, where the entire synchronous path leaves the
  regions zero); the **dispatcher** then invokes each
  record's completion callback (XIP 0x08040324) in turn.
  The completion counts the three per-record counters
  (ctx = handle+0x78/+0x90/+0x9C blocks); the last sets
  handle status 5 -> 7, runs the finaliser (XIP
  0x080403D4) and calls the module callback, which obtains
  the exports via get_export (XIP 0x0804019C) from the
  module's own entry (handle+0x44) and **gives
  library_load's semaphore** (RAM 0x04277A80; waiter count
  1 -> 0). **Drive (pinned by test):** from the Task BX
  fault state, the harness executes the three descriptors
  exactly as queued (the firmware's own src/dst/len, read
  from queue memory — the one step performed in the
  engine's place) and then runs the firmware's own
  dispatcher three times: one completion per dispatch, the
  callback on the third. The copies are byte-exact against
  the ELF (PH0/PH1, 0 mismatches); handle status reaches
  7; **export[0..6] = 0x04692A00, 0x04693D68, 0x04694588,
  0x04694210, 0x046929F8, 0x046948A8, 0x04698B20** (IRAM
  bias 0x04691FA0 + vaddrs A60/1DC8/25E8/2270/A58/2908/
  6B80) replace the stub. library_load's blocked frame
  cannot resume under callLive (its documented design);
  its wake-up is observable in the semaphore state.
  **stream_init from the completed load** (register state
  restored to the pre-library_load call boundary — the
  semaphore fault froze a half-completed context switch
  whose window ring holds a half-restored frame, a
  callLive abandoned-context artefact, not firmware
  state): **78,580 instructions**, 18 calls into the
  loaded module (slot 0 answered by export[0] from
  0x08067370), the parameter block at 0x04573C44 consumed,
  the work-buffer guard installed (0x0456C9DC :=
  0x04563020) — then a hardware-register configuration
  fn (XIP 0x0805D92C) reads a peripheral block at
  **0xC9010000 / 0xC9010400**, an MMIO window this core
  does not model. That read is stream_init's new furthest
  point: a peripheral-model gap, not a firmware-state
  gap. The process entry re-driven from the loaded state
  still stops fail-loud at 0x601514 (265 instructions
  with a zeroed constructed ctx) — unchanged blocker.
* **Task CB (2026-12-14): the 0xC9010000 window is
  modelled.** The block is the DSP-side audio hardware
  (AFE-class) register file: 239 L32R references / 111
  distinct registers at offsets 0x0000–0x1638 (two
  mirrored interface banks, global controls at +0x900, a
  coefficient/table area at +0x1000, an OMIX control
  group at +0x1600), zero references in all eleven DSOs,
  every write via the framework's masked-field setter
  (RAM 0x0428084C, read-modify-write), and — the contract
  point — **no completion semantics**: no user polls any
  register (the one loop containing block accesses is
  the OMIX applier's bounded table upload). The model is
  therefore store-and-return over 0xC9010000–0xC9012000,
  zero-initialised, access-logged (`installAudioMmio`),
  with no invented status bits or latency; full account
  in `dsp-emu/docs/peripheral-model.md`. stream_init now
  runs **78,586 instructions**: the getter's first two
  reads complete against the model, and the run stops at
  the word 0x6A7540 (XIP 0x0805D946), decoded as the FP
  Newton-step **maddn.s**, which the core refuses to
  guess — its result is dead at this site (never stored
  or returned), so the site cannot settle it. The
  peripheral wall is cleared; the new wall is an
  instruction-semantics wall of the same family as the
  unimplemented words before it.
  **The word at RAM 0x046829E8 (0x0B74A0):** the kernel
  function at 0x046829C8 is the RTOS port's task-switch
  trace hook — called from the context-switch path just
  after pxCurrentTCB is updated; it loads the incoming
  task's name bytes (here "DTM_TASK", from the TCB at
  +56) and calls a timestamped trace recorder (RAM
  0x046820AC; GPT-counter ring buffer, disabled in this
  state). The word sits between two stock FP encodings
  (round.s before, moveqz.s after) in the FP-compare
  row's one remaining unallocated slot (op1=0xB, op2=0;
  movra occupies op2=14 of the same row) — a **vendor
  TIE op** by the same posture as movra: Capstone 6 and
  Ghidra's Sleigh both lack the encoding, and the census
  coverage walker left the function's tail "opaque" at
  exactly this word. Fields r=7, s=4, t=10. At the only
  dynamically reached site all FP registers and branch
  registers are zero and the op's register results are
  **dead** (a7/f7 are never consumed before the hook
  returns), so no semantics can be pinned from this site;
  per the Task BG standard it is **not implemented** and
  the core keeps failing loud on it. Settling observation
  (unchanged in kind): a hardware differential — or a
  symbolised build / the vendor TIE reference — at a
  site where the op's result is observably consumed.
* **Task CC (2026-12-14): maddn.s censused corpus-wide —
  NARROWED, not settled; stays unimplemented.** The word
  0x6A7540 decodes by fields (op0=0, op1=0xA FP RRR row,
  op2=6, r=7, s=5, t=4) as `maddn.s f7, f5, f4`. Unlike
  movra and the trace-hook word above, this slot is a
  **stock** Xtensa FP coprocessor encoding (the row map is
  pinned from Tensilica-derived listings: op2 0=add.s,
  1=sub.s, 2=mul.s, 3=unassigned, 4=madd.s, 5=msub.s,
  6=maddn.s, 7=divn.s, 8–14 the conversions, 15 the unary
  group), and the public description of maddn.s is only a
  role — "the multiply-add step of the division and
  square-root sequences". The exact step arithmetic is
  published in **no** reachable reference: the 2010 ISA
  manual does not cover the step ops, the Tensilica-derived
  web listing explicitly excludes their semantics, QEMU's
  FP helpers implement madd/msub but no maddn/divn, and
  neither Capstone nor Ghidra's Sleigh defines semantics
  (CB). The firmware evidence cannot pin it either
  (`dsp-emu/tools/maddn_census.ts`, run over the merged
  census's classified streams — Ghidra class-1 on S865,
  Capstone class-3 recursive descent, plus extent-verified
  candidates — full numbers in `dsp-emu/census/CENSUS.md`):
  the step-family seeds (div0.s / recip0.s / sqrt0.s /
  rsqrt0.s / nexp01.s / mksadj.s / mkdadj.s / addexp.s)
  occur **nowhere** in either main image or any of the
  eleven DSOs, so no complete compiler division/sqrt
  sequence exists in the corpus to constrain the formula;
  and every credible maddn.s site has a **dead result** —
  on S865 exactly two extent-verified sites (the getter at
  0x0805D946, word 0x6A7540, and 0x0803E364, word
  0x6A5A30), on S605 three stream sites (0x0803FE34 and
  0x0805FCD6 are the same two words in the analogous
  functions — the getter's S605 body at 0x0805FCBC is
  byte-identical to S865's — plus 0x08022B14, word
  0x6AF740, in an integer-code neighbourhood). At every
  site all three operands are live-in (never written in
  the containing function) and the destination is never
  read. divn.s has **no** credible site at all: its 68
  Capstone-candidate decodes on S865 are dominated by
  repeated constant words (0x7A5C00 ×44, 0x7AB000 ×14; a
  raw any-alignment scan finds 535 pattern words, top
  0x7A5C00 ×207) — data-table bytes, not code. The
  getter's own arithmetic is fully reconstructed (§1.2 of
  `anc-audio-interface.md`): integer throughout except
  this word — `*(0xC9010400)` is loaded into a5 by an
  integer load, no `wfr` moves it into the FP file, f5/f4
  hold caller-leftover state, and f7 is discarded (the
  second `*out0` store re-stores the unchanged a4). The
  plausible source shape is a float expression over the
  bank-B register whose result the surrounding code no
  longer consumes, preserved by the compiler; what
  quantity it computes cannot be recovered from a dead
  result. Surviving formula candidates, from the stock
  role alone: (a) `fr := fr − fs·ft` (the Newton residual
  step), (b) `fr := −(fr + fs·ft)`, (c) `fr := fs·ft −
  fr` — with special exponent handling in the step
  neither confirmable nor excludable from public sources.
  Per the Task BG standard maddn.s is **not implemented**
  and the core keeps failing loud on it; it is also not
  no-opped, because f7 is caller-visible FP state and a
  guessed value could silently corrupt a later consumer.
  stream_init's reach is unchanged (78,586 instructions,
  stop at 0x0805D946; pinned by test). Settling
  observation: a hardware differential (or a licensed
  ISS for this configuration) executing maddn.s with
  known inputs and an observably consumed result; the
  configuration's FP databook page defining the step
  semantics; or a corpus site inside a complete
  div0-seeded sequence (none exists in these builds).
- The per-frame **process entry** (0x08067608), driven via
  `callLive` with a deterministically constructed ctx (labelled as
  such: buffer bases at ctx+76/80/84 pointed at scratch RAM, shared
  offset at ctx+126 = 0), executes **228 instructions** — its first
  callee (0x04684B30), the three port getters and the copy-helper
  call — and stops at the word **0x601514 at 0x0806764A** — MAC16
  op0=4 space (op2=6, op1=0), for which neither this core nor
  Ghidra's Sleigh has a constructor. Task AV narrowing (the
  family is **not settled**; it stays faulting): the complete
  stock MAC16 map is now pinned from three independent sources
  (Ghidra's Sleigh sources, the upstream LLVM Xtensa DSP
  TableGen, and the ISA summary tables) and the (op2=6,
  op1∈{0,2}) slots — plus the sibling (op2=4, op1=0) — are
  unallocated in all of them, so this is a vendor TIE family in
  the MAC16 encoding space, not a field-split error. It is NOT
  a FLIX/bundle head (FLIX requires op0=0xE) and NOT an AE/HiFi
  form (the census finds zero AE instructions in the image; the
  DSOs were built with XtensaTools-14.08 clang 10.0.1, so the
  dialect is the Airoha core configuration's TIE package). A
  flow-disciplined census (recursive descent over the main
  image, seeded from the Ghidra function starts — linear sweeps
  over-count because literal pools inside function extents
  decode as this family) finds ~47 in-flow sites of (op2=6,
  op1=0). In every in-sync site the s field is a pointer
  register, and the op appears as a pre-loop prime and again at
  the loop bottom of MAC kernels — an LDINC-role operation
  (load an M register from [a_s], advance a_s), with the ANC
  kernel's −4 pre-bias on the pointer matching LDINC's
  load-from-[as+4] shape; both clean kernels (the ANC process
  kernel and the dot-product kernel at file 0x1CCA0) use it as
  an in-loop pair — an op1=2 word (t=0) followed by an op1=0
  word (t=1) on the same pointer, consistent with two
  M-register loads per iteration. What is NOT pinned: the r
  field's role (each candidate M-selector reading — r&3,
  bits[15:14], bits[13:12] — fits some clean sites and clashes
  with others, and both kernels' `mul.ad.ll` consumes M2 while
  the loads appear to target M0/M1 under several readings), the
  exact increment, and one further unidentified word in the ANC
  kernel body (0xFE860F, op0=0xF) whose effect on the body's
  store addressing is not understood — under every candidate
  reading the body's `s32i.n` would store through a register
  holding the constant 1, so the kernel model is provably
  incomplete and no candidate semantics is validated.
  Settling observations: (a) a differential execution of the
  file-0x1CCA0 dot-product kernel on a reference implementation
  of the core (hardware or the Cadence ISS for this
  configuration) with known coefficient/input buffers — the
  correct candidate makes the accumulator equal the true dot
  product and leaves the pointer advanced by exactly the
  consumed byte count; (b) the core configuration's TIE
  definition from the XtensaTools-14.08 package the DSOs were
  built with. The identical kernel byte-pattern exists in the
  S605 DSP0 at file 0x5671A, so the dialect is shared across
  builds. Until one of those lands, no real audio frame can
  run and none is claimed. (Re-confirmed on the post-movra
  core by Task BB: the same constructed-ctx drive still runs
  exactly 228 instructions and faults at 0x0806764A with the
  core's fail-loud `unknown` fault; now pinned by test.)

**The window-exception gate never opens in real firmware
execution (Task BB):** the anc_init wraparound above is a
core defect, localised as follows. This core raises window
overflow/underflow exceptions only when
`(PS & (PS_WOE | PS_EXCM)) === PS_WOE`, with `PS_WOE = 0x4000`
(bit 14) in `emulator/xtensa.ts`. The firmware's running PS
is **0x00042024** — observed at the callLive hijack point,
and passed around by the firmware itself as its canonical PS
value (e.g. as an argument at XIP 0x0803F4AF). In that value,
bit 14 is clear and bit 18 (0x40000) is set. Bit 18 is the
position the Xtensa ISA assigns to PS.WOE, and it is the
reading consistent with this core's own other PS field
constants — PS_INTLEVEL 0xF, PS_EXCM 0x10, PS_UM 0x20,
PS_OWB shift 8, PS_CALLINC shift 12 all match the ISA layout
exactly; PS_WOE is the outlier. Measured consequences:
`windowOverflows` and `windowUnderflows` stay **0 across the
entire 3M-instruction boot and across both callLive drives**,
so no window is ever spilled or refilled, and any call chain
that rotates the 64-register file full-circle (anc_init's
registration subtree is nine call8 levels deep) silently
overwrites the oldest live window. A synthetic probe proves
the spill machinery itself works when the gate passes: with
bit 14 set in PS, an ENTRY into a live window raises
overflow-8 exactly as designed (PC -> VECBASE+0x80,
EXCCAUSE 0x11). The boot is unaffected only because no boot
call chain wraps the ring into a still-live window before
unwinding. **The fix is one constant (PS_WOE = 0x40000), and
it is deliberately NOT applied in Task BB:** with the gate
open, the firmware's own spill/fill handlers will fire
throughout the boot and every windowed path, which changes
execution globally — it needs its own regression pass
against the pinned boot numbers (12M instructions, TLB log,
hot-PC set) before it lands. Until then, callLive drives of
functions whose call subtrees wrap the register ring will
fault the way anc_init does, and the tests pin that
behaviour as the current furthest point.

**Resolved (Task BF):** the correction is applied —
`PS_WOE = 0x40000` in `emulator/xtensa.ts`, and the reset PS
now loads the same constant (it previously loaded the wrong
bit directly). A full audit found no sibling error: every
other PS field constant (INTLEVEL 0xF, EXCM 0x10, UM 0x20,
OWB shift 8, CALLINC shift 12) already matched the ISA, and
all consumers (ENTRY overflow gate, RETW underflow gate,
RFWO/RFWU OWB restore, RFI's wholesale EPS restore, callLive's
PS save/restore) go through those constants. The regression
pass: execution is bit-identical to the pre-fix core until
the first overflow at instruction 340,760; the boot then
proceeds into territory the pre-fix boot never reached and
stops at the unidentified density word 0x824D (r=8) at
instruction 399,892 — see the boot-result paragraph above for
the full before/after record. anc_init completes (above);
stream_init's count moved 1,645 → 1,711 with its endpoint and
missing input unchanged (above); the process entry's pin
(228 instructions, MAC word 0x601514 at 0x0806764A) is
unchanged. The pins that depended on the defect (the 3M/12M
"steady state" boot, anc_init's 0x1BB fault, the zero window
counters) were wrong because the behaviour they pinned was
the bug's, and the tests now pin the corrected execution.

**The vendor TIE return-address rotation insert — IDENTIFIED
and implemented (Task AV):** the encoding family at RRR
op1=0xB/op2=0xE with bits[15:12] = 1 (words 0xEB1ss t0; the
anc_init blocker's word was 0xEB1390) occupies the one
unallocated slot of the stock FP conditional-move/compare row
(stock moves use op2 8–D, compares op2 0–7, per Ghidra's
Sleigh sources). Semantics, proven from four independent
in-image call-site data flows in RTOS kernel code:

```
a_t := (a_t & 0x3FFFFFFF) | ((a_s & 3) << 30)
```

— insert the 2-bit window-rotation (CALLINC) field from a_s
into bits[31:30] of the return-address-like value in a_t, in
place; a_s is read-only. This is the canonical
`MAKE_RA_FOR_CALL` operation. The evidence: (1) every site is
preceded within a few instructions by an EXTUI extracting
exactly bits[31:30] (pos 30, size 2) into the s operand;
(2) the t operand is provably an a0-style return-address value
at multiple sites (e.g. `mov.n a15, a0` immediately before the
op, after which a15 flows through the call8 window to the
callee); (3) after the op, the **t** value is always the one
stored or consumed and the s value is dead (e.g. the RTOS list
function at file 0x15F00 loads a9 from `[a1+20]`, applies the
op with (s=3, t=9), and stores a9 back to `[a1+20]`); (4) all
sites are in RTOS kernel functions (RSIL critical sections,
scheduler/list code) — the exact domain of the idiom. The
rotate/shift and write-to-s readings are excluded by (2)+(3):
a rotate would destroy the address, and the stored register
is always t. In-flow sites (S865 main image): words 0xEB1270,
0xEB12F0, 0xEB1320, 0xEB1340, 0xEB1350, 0xEB1360, 0xEB1390,
0xEB1540, 0xEB1560, 0xEB1670, with s ∈ {2,3,5,6} and
t ∈ {2,4,5,6,7,9,15}. The vendor mnemonic is unknown; this
core calls it `movra`. Implementation matches only the exact
constant fields (op2=0xE, op1=0xB, bits[15:12]=1, op0=0) —
any other variant keeps faulting, per the fail-loud rule.
Synthetic tests pin the insert, the source masking, and the
unobserved-variant fault; the differential proof is anc_init
itself, which now executes through the RTOS list function
(3,717 instructions to the window-gate fault characterised
above, Task BB).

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

- **r=6** — **IDENTIFIED (Task AC): the narrow halfword store,
  no offset: `*(u16 *)(a_s) = a_t`**, implemented as `s16i.n`.
  Proof: the setter sibling 0x04684B50 computes ctx+offset in
  a_s, holds the value in a_t, presets its boolean return before
  the site, and nothing else in the function can write the
  field; the 16-bit copy loops pair it with the r=2 load (the
  loaded value flows into its t operand, s is the destination
  pointer). Dynamic confirmation on the booted core (pinned by
  test): the setter called with guard 0xFFFF and value 0x8001
  returns 1 and writes exactly ctx+114 = 0x8001, neighbours
  untouched; with guard 0x10 < value it returns 0 and writes
  nothing.
- **r=2** — **IDENTIFIED (Task AC): the sign-extending narrow
  halfword load, no offset: `a_t = *(i16 *)(a_s)`**, implemented
  as `l16si.n`. Proof: it is a halfword load (paired with the
  r=6 store in the ±2-pointer copy loops; the strtol digit loop
  computes entry addresses with `addx2`); it is not the
  zero-extending form — in the field-copy function at file
  0x36A68 an r=2 load and an r=4 load feed adjacent 32-bit stack
  slots in the same idiom, so the two encodings must differ in
  extension. Dynamic corroboration: with r=2 implemented and
  the LOOP fix below, the firmware's own strtol (0x0468CE50)
  produces exact results on the booted core across a battery
  (sign, whitespace, 0x prefix, bases 8/10/16/36, partial
  consumption), and stream_init advances past both r=2 sites.
  Residual ambiguity (mirroring r=4's): the strtol table entries
  are all < 0x8000, so extension is not discriminated there; the
  sign-extending reading rests on the pair argument above.
- **r=3 / r=7** — **IDENTIFIED (Task AC): the [+2] partners —
  `l16si.n` / `s16i.n` with a fixed +2 byte offset carried by
  the sub-opcode** (implemented via the immediate field). Proof:
  in the packed-pair deinterleave at file 0x4AD6–0x4ADC an r=2
  load and an r=3 load feed two output streams from one loop
  whose source advances 4 bytes/iteration with no other
  adjustment (r=3 must read [a_s + 2]); the interleave at file
  0x59FE8 stores its second source stream through r=7 into a
  destination advancing 4 bytes/iteration (r=7 must write
  [a_s + 2]). Dynamic confirmation (pinned by test): both
  firmware functions executed end-to-end on constructed buffers
  produce exactly the deinterleaved/interleaved halfword
  streams. r=3's extension follows its pair (r=2); no observed
  site discriminates it independently.
- **r=5** — strong hypothesis: the zero-extending [+2] load (the
  [+2] partner of r=4), completing the group's pair pattern
  (2,3 signed [+0,+2]; 4,5 unsigned [+0,+2]; 6,7 stores
  [+0,+2]). Support: at file 0xF0F3 and 0xF107 the r=5 load sits
  in a fallback chain that reads field +4 (l16ui), then the r=5
  field, then field +0 (`l16ui.n`) into the same destination —
  the [+2] reading makes the chain descend +4, +2, +0; a [+0]
  reading would duplicate the last step. NOT dynamically
  confirmed, so — per the fail-loud rule — it stays `dens?` and
  keeps faulting. Settling observation: a dynamic run of the
  containing function with a sentinel struct, or an r=5 site in
  a fully-symbolised function. It blocks no known path.
- **r=8 / r=9** — **narrowed to a unary halfword-domain
  register operation, `a_t := f(a_s)`; the exact `f` is NOT
  settled and both stay `dens?`** (Task BG, flow-disciplined
  census + cross-site constraint analysis over both DSP0
  images). In-flow site census (recursive-descent walk seeded
  from the Ghidra function list; S605 seeded by entry-pattern
  and pointer scans): S865 main image 109 r=8 / 72 r=9 sites,
  S605 main image 138 r=8 / 100 r=9 sites (S605 is a larger
  build of the same framework; its versions of the anchor
  functions below are codegen-identical, same (s,t) patterns).
  What is PROVEN for both sub-opcodes:
  - **Destination is a_t, source is a_s.** For r=9: in the
    four near-identical registration wrappers at file
    0x32834/0x32864/0x32894/0x328C4 (`entry; r=9 (s=3,t=2);
    mov.n a10, a2; callx8 …; callx8 …(…, a2); retw`) a3 is
    never read again after the site while a2 flows into both
    calls — a dest=s reading would be a dead write, which the
    vendor compiler does not emit. For r=8: the classifier
    tails at file 0xF0D0/0xF1C0 converge on `r=8 (s=3,t=2);
    retw.n` with a3 = constant 2 on every reaching path and
    a2 = the untouched struct-pointer argument — the return
    value must be f(2) in a2 (all ten corpus sites immediately
    followed by `retw.n` have t=2), and a dest=s reading would
    return the pointer and make the constant dead.
  - **Unary: neither reads a_t's old value.** At file
    0x29CE4, `r=8 (s=2, t=10)` fires with a10 never written
    since `entry` — under the windowed ABI a10..a15 are not
    live-in at function entry (arguments arrive in a2..a7),
    so any binary op reading a_t would consume an
    uninitialised register. Same shape at the r=9 site in
    the parameter wrappers (file 0x36998 cluster) and at
    file 0x2B0BC, where r=9 converts an argument into a call
    argument in a register the callee-facing setup otherwise
    leaves alone.
  - **Not a load/store through either field** (extends Task
    AC's exclusions corpus-wide): at the file 0xF07C
    read-modify-write site (r=9, s=3, t=2) both fields hold
    plain values (the field being updated and the mask/bits)
    and the updated value is stored by a separate `s16i`;
    at the wrapper and classifier sites neither field holds
    an address; at the file 0xBB88 site (Task AC) a_s ∈
    {0,1} excludes a dereference of a_s.
  - **Halfword domain, fixes small constants.** Operands at
    the analysed sites are `l16si`/`l16ui` results, packed
    halfword pairs (the file 0x36998 wrappers split a
    32-bit argument into two r=9 results passed alongside
    `extui`-extracted high halfwords), int16 arguments, and
    the int16 quotient below; f(2) = 2 at both classifier
    tails under every surviving candidate.
  Surviving candidates (none refuted by any site; none
  reaches the settlement standard — compare r=5 above,
  where pair completion alone was likewise not enough):
  the unary halfword-extension pair {sign-extend-16,
  zero-extend-16} in some assignment, and the saturation
  pair {clamp-to-int16, clamp-to-uint16}. Directional
  evidence, recorded as tilts only: r=9 → zero-extension
  (in the file 0x36998 wrapper, call 1 receives
  (f(a2), f(lo16 a3)) together with the `extui` high
  halfword of a3 — a consistent UNSIGNED unpacking of the
  argument pair iff f zero-extends); r=8 → sign-extension
  (pair symmetry with the group's settled signed/unsigned
  load pairing r=2/r=4, and the boot site's context: the
  file 0x367BC helper computes a signed division by 100 —
  `mul16s` by the arguments, `mulsh` by the literal
  0x51EB851F at file 0x367B8, `srai` 5 — and applies r=8
  to the quotient for an equality test against the signed
  second argument and to the (arg−1) fallback on the
  return path). No site discriminates wrap-vs-saturate:
  every provably consumed result is either in int16 range
  on all reaching paths or consumed in a range-insensitive
  way.
  Dynamic check (scratch implementation, reverted): with
  r=8/r=9 provisionally implemented as the extension pair
  (either assignment), the DSP boot passes the Task BF
  wall at XIP 0x0804A7D2 — the helper executes twice
  (quotient 0 / sign 0, then the discriminating input
  a_s = −1 on the fallback path) — and advances from
  instruction 399,892 to **466,853**, stopping at RAM
  0x046829E8 on a word (0x0B74A0) the core decodes as an
  unknown/stub encoding in a region whose neighbours also
  decode as data (the RAM library's jump-table cluster
  around file 0x29D90). Both assignments produce the
  IDENTICAL trajectory (same instruction count, same
  window overflow/underflow counts 24/23, same fault
  address): the −1-vs-65535 result difference is absorbed
  by the caller and never influences control flow or any
  address in the remaining ~67k instructions, so the boot
  does NOT discriminate the assignment — a recorded
  negative result, not a settlement. The shipped core is
  unchanged: r=8/r=9 still fault fail-loud and the boot
  still stops at instruction 399,892. Settling
  observation: a hardware differential on any r=8/r=9
  site whose input has bit 15 set (or exceeds int16
  range) and whose result is observably consumed — e.g.
  the file 0x367BC helper driven with a negative second
  argument, or the file 0x29CE4 site with a negative
  quotient — or the vendor TIE reference for this core
  configuration, or a symbolised build naming the
  containing functions. Cross-chip routes were checked
  and are dead ends: the AB1562 (S505) image contains
  neither the /100 magic literal nor the file 0xF07C
  helper's byte pattern (different library vintage), and
  the corpus DSO ELFs are stripped.

**Zero-overhead LOOP semantics — branch-to-LEND fix (Task AC):**
identifying r=2 was initially falsified by the strtol battery
(digit-leading strings returned 0). Single-stepping the
framework strchr (0x0468F490) showed the fault was in this
core, not in the r=2 reading: strchr exits its LOOP by
branching to LEND on a match, and the core's wrap check fired
on **any** arrival at LEND, so a match was honoured only when
it coincided with count exhaustion (the observed pattern —
'z' found in a 36-count scan, '9' in a 10-count scan, '7' in
an 8-count scan — is exactly that signature). Loop-back now
fires only when LEND is reached by sequential fall-through
from the loop body's last instruction (`loopFallNext` in
stepOne); a control transfer into LEND is the loop exit.
Proof: with the fix, the firmware's own strtol battery is
exact on every case (above), the boot still reaches its
steady state with zero faults, and the real strchr bytes are
pinned by a synthetic test. Any firmware loop with an
early-exit branch to its end was previously mis-executed the
same way; loops without one are unaffected.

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
r=4 sites, now decoded as `l16ui.n`). Task AC addendum: with
r=2/r=3/r=6/r=7 implemented and the LOOP branch-to-LEND fix in,
the xtensa suite passes 27/27 (new pins: synthetic `l16si.n` /
`s16i.n`, the real-bytes strchr loop regression, the setter /
strtol / interleave / deinterleave dynamic proofs, the
stream_init pin moved to the fatal-handler crash), the DSP boot
still reaches its steady state at 12M instructions with zero
faults and zero window exceptions, the decoder differential is
again unchanged (85,107/85,183, size 100%; DSO mismatch classes
unchanged in composition), and the main-image death sites now
classify 26 as `dens?` (11 more reclassified by the Task AC
identifications).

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
  death sites decode without throwing; 26 classify as `dens?`
  (42 before Task AA, 37 after it; the Task AC identifications
  reclassified 11 more).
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

## AB1562 application image (Task BA) — function-level execution + the region-TLB gap

The same core now also executes the AB1562 (S505) application image
at function level (`emulator/ab1562mp.test.ts`, 26 tests, against
the .190 images). The image is loaded at its runtime base
(flash 0x08015000 ↔ VMA 0x28015000); every mask-ROM/firmware callee
is intercepted by a recording stub at its exact address, so real
compiled code runs end to end. Verified executing: the five stock
L2CAP channel getters, upstream's Xtensa MagicPairing module
(all ten relay-reachable entry points), its CID 0x0001/CID 0x0030
handlers, and the two inline hook blocks driven in situ. Verdicts
live in `docs/upstream-v180-v182-inventory.md` §3.4 (Task BA
addendum).

Two findings about the platform model, recorded for the next core
pass:

- **The stock source/sink getters are not direct ROM calls.** They
  first `callx8` through a registered ops callback at
  `*(0x04506810 + 24)` (arguments: table base, 1, a per-wrapper ROM
  descriptor 0x06062A40/0x06062B00, 1, cid — no out_id), and only
  afterwards call the ROM accessor (0x0430B9A4/0x0430BA80) directly
  with (cid, out_id). The callback is registered by the BT stack at
  runtime; the package alone does not name it. The harness registers
  a stub there that answers like the corresponding ROM getter
  (selected by the descriptor argument). The module's replacement
  getters bypass this indirection entirely — one of the behavioural
  differences the dynamic pass makes visible.
- **Core gap — real region-TLB translation.** The AB1562 stage-1
  boot stub at the segment base (0x28015000) executes 403
  instructions on this core: it programs region 0 ITLB/DTLB
  (PTE 0x4, representable) and then, at PC 0x2801513B, writes
  region 1 → physical 0x0 — the mapping that places flash phys
  0x15000 at VMA 0x28015000. `XtensaSparseMemory` represents only
  identity mappings plus the region-4 cached alias, so `writeTlb`
  faults there and the boot honestly stops. Both the stock and the
  beta image stop at the identical instruction (the module does not
  perturb the stub's executed prefix). Closing this gap means
  making address translation stateful (per-core programmed region
  tables consulted by the store) — an architectural change to the
  memory model, deliberately NOT done in Task BA; the DSP0 boot
  above depends on the current canonicalisation. Until then, a
  full AB1562 boot is out of reach and function-level execution
  (which addresses the image at its post-TLB VMA directly) is the
  honest ceiling.

## Window-spill stop at 0x0469158A (Task DK) — no core defect

The assumption-track standalone boot stops at RAM 0x0469158A with a
store through spill base 0xFFFFFFF1. Root-caused instruction by
instruction; the verdict is that the core's window/exception
machinery is correct and the stop is firmware state.

- The faulting instruction is `s32i.n a5, a3, 4` with
  a3 = 0xFFFFFFF1, inside the firmware's own `xthal_window_spill`
  body (RAM 0x04691524), entered through its wrapper at 0x0468A444
  (saves PS, clears WOE, `callx0` into the body). It is not itself a
  window-overflow handler path.
- The same spill function completed **3 times** earlier in this
  boot; 32 window overflows and 25 underflows complete overall, and
  exception delivery (EPC1/EXCCAUSE, the RAM vector region, RFWU)
  works throughout. The core's shift machinery the function relies
  on (SLL/SSL/SSR funnel semantics, NSAU) was checked instruction
  by instruction against the public xspe model (`alu.lisp`) and is
  ISA-exact; the function computes WB := lowest-set-bit position
  and the normalised WINDOWSTART mask exactly as designed.
- The 4th call walks live windows {0, 14}. Group 14 is a fresh
  task's fabricated initial frame, built coherently by the RTOS's
  own task-create/switch path during this boot (restored via an
  underflow fill + RFWU; its stack save area holds a coherent saved
  PS and arena-consistent stack pointers). Its bottom frame has
  a0 = 0 — callinc 0, no successor frame. The spill walk's call8
  path derives its spill base from "the next frame's a1", read in
  the rotated view from a stale slot of a long-dead frame
  (value 0x00000001), giving base 1 − 16 = 0xFFFFFFF1 and the
  unaligned store. On hardware the same store to the same invalid
  address takes a load/store error: the state is firmware-created,
  not emulator-created.
- In the integrated SoC the DSP's trajectory diverges (CM4
  doorbell traffic) and this exact switch sequence is not reached
  in measured runs. Boot distance under the assumption track is
  unchanged: **541,424 instructions**. No core fix; no pin moves.

## Cycle model

MODELLED per-class costs in the DSP clock domain (loads/stores 2,
multiply/MAC16 2, divide 14, ENTRY/RETW 2, FP 3, else 1) — see
emulator/docs/timing-model.md §5 for the grading. Not silicon
measurements.

# ANC audio interface spec — for the DSP0 emulator track

Date: 2026-12-12. Source: static analysis of the DSP0 main image
(`dsp0_s865_V310.1.865.10.CC.bin`) only; see `anc-control-path.md` for
the decompiled control path this spec hangs off, and
`census-dsp0.json` for the function census. No personal names are used;
"the maintainer" is the project owner.

**Purpose.** Define the buffer interface the local firmware emulator
must implement so it can run: WAV in → emulated FF/FB mic inputs → real
DSP ANC code → processed output + measurements.

**Confidence discipline.** Every item is marked **[PROVEN]** (bytes/code
in the image show it, with the address of the evidence), **[INFERRED]**
(consistent with the evidence and the Airoha DSP framework's known
shape, not directly shown), or **[UNKNOWN]** (not determinable
statically; the dynamic step that would settle it is stated). **No
value in this spec is guessed.** Where the brief asked for a value the
image does not contain, this spec says so plainly — the emulator track
should treat those slots as parameters to be filled by measurement, not
as constants to hard-code from this document.

---

## 1. Entry functions

### 1.1 Control/config entries (located, decompiled)

| Role | File offset | Runtime evidence | Confidence |
|---|---|---|---|
| ANC init (state zeroing, timer creation, device registration) | `0x51130` | References `ANC_timer`, `hal_audio_anc_init`, `ANC_mic_switch_timer` strings in-body | PROVEN (role), name INFERRED |
| Adaptive-passthrough OMIX config switch (selects coefficient/config tables, programs gains) | `0x29880` | References `[ADAP_PT] … ANC_OMIX_IIR_FF_AS_OMIX_FF_R` string in-body | PROVEN |
| Full-adapt/passthrough stream **initialise** entry | `0x53368` | Names itself `stream_function_hw_vivid_passthru_initialize`; checks/allocates its work buffer | PROVEN |
| Mic-enum → device descriptor | `0x46590` | Names itself `anc_get_device_by_mic_enum` in its error path | PROVEN |
| Per-device ANC parameter setters (×4 wrappers) | `0x2B0D8`, `0x2B0FC`, `0x2B120`, `0x2B148` | Reference `hal_audio_device_set_anc` name string | PROVEN (role) |

### 1.2 Per-frame processing entry — **LOCATED (tranche 8); the vivid load is COMPLETE (Task BZ); the peripheral window is MODELLED (Task CB); execution blocked at the kernel MAC word and stream_init's maddn.s word**

The dynamic step proposed in the previous pass has now been taken —
the image boots under the Route E Xtensa core
(`dsp-emu/docs/xtensa-execution.md`, tranche 8) — and the static
registration structure was found in the image. Current state:

* **[PROVEN] Stream registration table.** The stream framework's
  registration table is static image data: 16-byte records
  `{id, 0, fnA, fnB}` at file offset ~`0xA4740` (runtime RAM base
  ~`0x04542030`). The hw_vivid_passthru stream is **id `0x89`**
  (record at file `0xA47B0`, RAM `0x045420A0`): fnA = `0x08067368`
  (the init at file `0x53368`, its only xref in the image is this
  record) and **fnB = `0x08067608` (file `0x53608`) — the per-frame
  process entry**. Neighbouring records: id `0x82` has fnA
  `0x0806E008` / fnB `0x0804A368`; ids `0x83`–`0x88` and `0x8A`–`0x8D`
  carry null callbacks.
* **[PROVEN] The `0x045451F0` table is initialised data, not a
  runtime-built vtable.** Its contents (slots 0..6 =
  `0x08067954`, slot 7 = `0x0803F820`) are the image's initialised
  data at file `0xA7900` (data-view delta file `0xA7900` ↔ RAM
  `0x045451F0`), present in RAM before instruction 200k of the boot
  because the boot's own scatter/data init copies them. The init at
  `0x53368` calls slot `+0x00` (a size query) and slot `+0x10`
  through this table base directly (the first word is the base of
  the pointer table itself, not a pointer to one).
* **[PROVEN] Process-entry shape (static decode of file `0x53608`).**
  It takes the stream context in arg0 and immediately queries the
  framework through RAM-resident helpers: `0x04684B30` (a
  flag-dependent field accessor) and the port-buffer getters at
  `0x0468B854` / `0x0468B864` / `0x0468B874`, which compute
  `*(u32*)(ctx+76|80|84) + *(u16*)(ctx+126)` — three buffer base
  pointers in the ctx plus a shared halfword offset/index at
  `ctx+126`. It references the ANC header struct `0x0456C6C0` and
  calls the buffer copy/convert helper at `0x0468F398`. Its kernel
  contains a zero-overhead LOOP of count 64 over `mul.ad.ll` MAC16
  operations with 32-bit (`s32i`) stores, plus a second loop copying
  word pairs with `<<1` shifts — **samples on this path are carried
  as 32-bit words**, and 64 is a proven inner-kernel iteration count
  (frame-size evidence, §6.2).
* **[PROVEN] Boot does not create streams.** The boot (which
  since Task BF stops at instruction 399,892 on an unidentified
  density word, xtensa-execution.md) never calls `anc_init` or
  the stream init; the work-buffer guard `*(0x0456C6C0+0x31C)`
  stays 0 and ANC struct A stays zeroed. Streams are created on
  demand (stream-open), not at reset.
* **Execution status (tranche 8, updated by Tasks AA, AC, AV,
  BB and BF):** `XtensaCore.callLive` invokes entry points on
  the booted core. `anc_init` (XIP `0x08065130`) **completes**
  (Task BF): on the pre-fix core it executed 3,717 instructions
  of real code (the `0x0427AE38` word that stopped it at ~2.9k
  is the `movra` TIE, settled and implemented by Task AV) and
  faulted inside its registration loop at XIP `0x080651AD` —
  **not** on an instruction and not on a firmware object: its
  registration call subtree rotated the windowed register file
  full-circle into anc_init's own live window and overwrote
  its a4/a2, because the core never raised the window
  overflow/underflow exceptions that would spill/refill them
  (the core's PS_WOE gate tested bit 14; the firmware's PS
  carries WOE at bit 18 — measured in full in
  xtensa-execution.md, Task BB section). With PS_WOE
  corrected to bit 18 (Task BF) the firmware's own spill/fill
  handlers preserve the registers and anc_init proceeds as
  coded: 7,404 instructions, 7 overflows / 2 underflows in its
  subtree, returns 6 (the six registered devices), with the
  timer handle and six device handles stored in structs A/B
  exactly as coded. `stream_init` (XIP `0x08067368`) executes
  **1,711 instructions** (1,645 pre-fix; the endpoint is
  unchanged): its first action, the table slot-0
  call (XIP `0x08067954`), ends in the portable layer's fatal
  path — `function point is NULL!!! hw_vivid_pt library not
  load or had been unload!!!`
  (hw_vivid_passthru_portable.c:75), via the assert reporter
  (XIP `0x080594E4`) into the firmware's fatal-error handler
  (XIP `0x0803E870`, called from 0x0805951F); stream_init never
  reaches its own work-buffer guard.
* **[PROVEN — Task BX] What slot 0 actually is (corrects the
  Task BB framing).** Slot 0 is not a parameter getter and
  `0x046819F8` is not a parameter service. All seven slots
  0..6 of the table at RAM `0x045451F0` hold the **same
  not-loaded stub** (XIP `0x08067954`): it calls the DSP
  **logging core** — log-print entry RAM `0x046819F8`, core
  RAM `0x0427EFCC`, module table at XIP `0x080B7960`
  (16 records × 28 B: FreeRtos, MPLOG, MUX_PORT_DSP, SPM,
  anc, audio_module, ccci, common, dsp_aud_msg, **dsp_mw**,
  freertos, full_adapt_anc, hal, preloader, printf,
  strm_a2dp; the record at `0x080B7A5C` is dsp_mw's module
  descriptor, and slot 7, XIP `0x0803F820`, is the printf
  sink) — logging that the function point
  `hw_vivid_pt_default_function_parameter` is NULL (74 is the
  source line, 3 the log level), then calls the assert
  reporter, which invokes the fatal handler
  **unconditionally**. So the "parameter query" is the stub
  reporting the first function point stream_init's portable
  layer requests; the answer it needs is not a registry entry
  but the **loaded library's export table**.
* **[PROVEN — Task BX] The vivid library is a PISPLIT
  loadable module, and it is in the corpus.** The portable
  layer's own strings name the mechanism
  (`hw_vivid_pt_library_load`, `pisplit_hw_vivid_pt
  preloader_pisplit_get_handle()`, `[HWVIVID PIC CALLBACK]
  export[0] = 0x%08x … export[6]`,
  `p_export_parameters is NULL, please check!!!`).
  `hw_vivid_pt_library_load` (XIP `0x08067AE0`) passes XIP
  `0x0806E80C` to the preloader's get_handle — and
  `0x0806E80C` is an **ELF header embedded in the main image**
  (file `0x5A80C`, ET_DYN, Xtensa) = **DSO #00**
  (`dsp0_elf_00_at_0x5a80c.so`, 58,404 B). The module carries
  no "vivid" strings (the portable layer holds them all),
  which is why the earlier string search missed it: the
  library's code **and its 74-byte default parameter block
  are inside DSO #00**, produced at load time by the module's
  own entry points — corpus-sourced, never to be invented.
* **[PROVEN — Task BX] The registration path, end to end.**
  (1) A task-init sequence (function at file `0x45324`) calls
  the DTM_TASK init orchestrator (XIP `0x080410D8`), which
  runs eight inits including the **preloader module-table
  init** (XIP `0x0803FD50`: sets the registry descriptor at
  RAM `0x045479EC` to 11 modules — the eleven corpus DSOs —
  parsing each embedded ELF; capacity 8) and the **region
  registration** (XIP `0x08059574`: appends the IRAM region
  {`0x04691F60`, `0x046C0000`, mask 1} and DRAM region
  {`0x0456E470`, `0x045C0000`, mask 2} from the static records
  at RAM `0x04544C70`; order matters — the append needs the
  capacity the module init sets). (2) The stream descriptor
  for the vivid stream (40-byte record at XIP `0x080B8DA0`)
  carries **load = `0x08067AE0`** and **unload =
  `0x08067C2C`** at offsets +0x14/+0x18 alongside its fnA/fnB
  (`0x08059254` / `0x08059294`); the stream framework's open
  path invokes the descriptor's load callback before
  dispatching the init. (3) `library_load` creates a
  semaphore (state struct at RAM `0x0456DC80`), calls
  get_handle (RAM `0x0427F230`: registry lookup by image
  address; stores the handle, sets record status 2, stores
  the callback at record +0x68), then `pisplit_load` (XIP
  `0x0803FFF0`: allocates both regions via the region
  allocator XIP `0x0803FE58`, prepares the load, status 5 =
  load in flight), then blocks on the semaphore. (4) The
  preloader's asynchronous copy/completion engine finishes
  the load; the completion function (XIP `0x08040324` —
  Task BZ correction: `0x080402C4` is a byte inside a
  region-iteration helper, fn `0x080402B4`) sets
  status 7 and invokes the stored callback
  **`hw_vivid_pt_load_library_callback`** (XIP `0x080679C0`),
  which obtains `p_export_parameters` by calling the loaded
  module's own entry points (recorded in the handle at
  +0x3C/+0x44 by the loader) and **copies export[0..6] into
  the table at `0x045451F0`, replacing the stub** — after
  which stream_init's slot-0 call reaches the real export.
* **[DRIVEN — Task BX] How far the genuine path runs in the
  emulator (pinned by test).** From the post-anc_init state:
  the module-table init returns 0 after 11,827 instructions
  (registry count 11, all records status 1); the region
  registration leaves region count 2 with the records above;
  `library_load` then runs 10,396 instructions genuinely —
  semaphore created, get_handle succeeds, both regions
  allocated, handle built (key `0x0806E80C`, status 5,
  callback `0x080679C0` stored, IRAM base `0x04691F60`, DRAM
  base `0x0456E470`, load counter 1) — and stops where the
  semaphore wait descends into the RTOS scheduler: the
  undecoded word at **RAM `0x046829E8`** inside the kernel
  function at RAM `0x046829C8` (the same address Task BG's
  boot differential reached). At that point the module image
  is **not yet copied** (the IRAM/DRAM load areas are still
  empty; the module entry points at handle+0x3C/+0x44 address
  zeroed RAM) and the export table still holds the stub in
  every slot. The missing input is therefore not data but
  execution: the preloader's asynchronous copy/completion
  engine (a task/DMA sequence no `callLive` drive schedules),
  whose final step is what fires the callback. No parameter
  bytes were supplied or invented at any point. Settling
  observations: identify the word at `0x046829E8` (RTOS kernel
  code; plausibly the same vendor TIE family), or drive the
  DSP under a task-switching harness so the preloader task
  runs to completion — either would let the callback install
  the module's own exports and stream_init proceed to its
  work-buffer guard. stream_init's state is otherwise
  unchanged (1,711 instructions to the same fatal), and the
  process entry's state is unchanged (228 instructions to
  the MAC word `0x601514` at `0x0806764A`, below).
* **[COMPLETED — Task BZ] The asynchronous engine is a
  descriptor queue; the load now completes in the
  emulator (pinned by test).** The pisplit segment workers
  (XIP `0x080407C8` / `0x080409A0`, called by the ELF
  loader `0x080404E0`) copy nothing themselves: they
  enqueue three copy descriptors into a HAL work queue
  (object RAM `0x04545F40`, records at `0x04545F60`,
  stride 0x20: {src, dst, len | flags<<24, completion,
  type, sub, 0, ctx}) via the enqueue fn (RAM
  `0x0427C334`), which also registers the queue's
  dispatcher fn (RAM `0x0427C190`) with the HAL registry
  at `0x04545E50`. DSO #00's records: text
  `0x0806E90C -> 0x04691FA0` len `0x897C` (type 3); data
  `0x08077288 -> 0x0456E4CC` len `0x5778` (type 3); a
  0x140-byte prepared block `0x04547A5C -> 0x04573C44`
  (type 2) whose dst is exactly PH1's end — the module's
  parameter/default area. On hardware an asynchronous
  engine executes the descriptors (no CPU copy routine
  for them exists in the image — the Task BX state, where
  the whole synchronous path leaves the regions zero, is
  the proof); the dispatcher then invokes each record's
  completion (XIP `0x08040324`) in turn; the completion
  counts the three per-record counters, the last sets
  status 5 -> 7, and the callback obtains the exports
  via get_export (XIP `0x0804019C`) from the module's own
  entry (handle+0x44) and gives library_load's semaphore
  (RAM `0x04277A80`; waiter count 1 -> 0). **Drive:** from
  the Task BX fault state the harness executes the three
  descriptors exactly as queued (the firmware's own
  src/dst/len read from queue memory — the one step
  performed in the engine's place; no bytes invented) and
  runs the firmware's own dispatcher three times (one
  completion per dispatch, callback on the third).
  Result: copies byte-exact against the ELF (0
  mismatches), status 7, **export[0..6] = `0x04692A00,
  0x04693D68, 0x04694588, 0x04694210, 0x046929F8,
  0x046948A8, 0x04698B20`** (IRAM bias + vaddrs
  A60/1DC8/25E8/2270/A58/2908/6B80). library_load's
  blocked frame cannot resume under callLive (documented
  design); its wake-up is the semaphore state above.
  **stream_init from the completed load: 78,580
  instructions** — slot 0 answered by the module's
  export[0], 18 calls into the loaded module, the
  parameter block at `0x04573C44` consumed, the
  work-buffer guard installed (`0x0456C9DC :=
  0x04563020`) — ending at a hardware-register
  configuration fn (XIP `0x0805D92C`) that reads a
  peripheral block at **`0xC9010000` / `0xC9010400`**, an
  MMIO window the Xtensa core does not model: the new
  furthest point is a peripheral-model gap, not a
  firmware-state gap. The word at `0x046829E8` is
  characterised but not settled (the RTOS task-switch
  trace hook; a vendor TIE op in the FP-compare row's
  op2=0 slot whose register results are dead at the only
  dynamically reached site — full account in
  xtensa-execution.md, Task BZ); it is not on this
  drive's path and remains unimplemented, fail-loud. The process entry's first callee
  `0x04684B30` (the r=4 getter) executes end-to-end, and the
  process entry itself, driven with a deterministically
  constructed ctx (labelled as such), runs 228 instructions
  through its getters and copy-helper call and stops at the
  word `0x601514` at XIP `0x0806764A` — a MAC-dialect TIE
  encoding shared with the S605 build, with no constructor in
  this core or in Ghidra's Sleigh (re-confirmed by Task BB on
  the post-movra core; now pinned by test). Task AV narrowed
  that dialect (vendor TIE in the MAC16 space; the s field is
  a streaming pointer and the op plays an LDINC-role in MAC
  kernels, but the M-register target and increment are
  unpinned and the kernel body contains a further unidentified
  word, 0xFE860F — see xtensa-execution.md). The
  still-unidentified encodings (r=5/r=8/r=9, the `0x601514`
  dialect) are **not guessed** — the core keeps failing loud
  on them (mnemonic `dens?` / faulting stub).
* **[MODELLED — Task CB] The peripheral window is closed;
  stream_init's stop is now the maddn.s word.** The block at
  `0xC9010000` is the DSP-side audio hardware (AFE-class)
  register file — census: 239 L32R references / 111 distinct
  registers at offsets `0x0000`–`0x1638` (two mirrored
  interface banks, global controls at +0x900, a
  coefficient/table area at +0x1000, an OMIX control group at
  +0x1600), zero references in all eleven DSOs, every write
  via the framework's masked-field setter (RAM `0x0428084C`,
  read-modify-write), and **no completion contract**: no user
  polls any register (the one loop containing block accesses
  is the OMIX applier's bounded table upload), so the model
  is store-and-return over `0xC9010000`–`0xC9012000`,
  zero-initialised, access-logged, with no invented status
  bits or latency (full account:
  `dsp-emu/docs/peripheral-model.md`). The configuration
  getter (`0x0805D92C`) is a pure reader: `*(0xC9010000) &
  0x3F` and an FP use of `*(0xC9010400)` for out0;
  `(*(0xC9010014) & 0x000F0F0F) + ((*(0xC9010900) & 0xA) <<
  23)` for out1. With the model in place stream_init runs
  **78,586 instructions**: the getter's first two reads
  complete, and the run stops at the word `0x6A7540`
  (XIP `0x0805D946`), decoded as the FP Newton-step
  **maddn.s** — unimplemented by the same discipline as the
  words in §8 item 7 (its result is dead at this site, so
  the site cannot settle it). The peripheral wall is
  cleared; what blocks stream_init's return is now an
  instruction-semantics wall, and behind it the getter's
  remaining two reads, whose contract is already fully
  read statically.
  **Task CC addendum:** the maddn.s census is complete
  (both main images, the classified census streams plus
  extent verification; `dsp-emu/tools/maddn_census.ts`,
  numbers in `dsp-emu/census/CENSUS.md`). The getter is
  byte-identical in the S605 build (at `0x0805FCBC`, the
  same word `0x6A7540` at the same offset), and its
  arithmetic is now fully reconstructed: integer
  throughout except the one FP word — `*(0xC9010400)` is
  loaded into a5 by an integer load, no `wfr` moves it
  into the FP register file, so the maddn.s reads
  caller-leftover f5/f4 and its f7 result is discarded
  (the duplicate `*out0` store re-stores the unchanged
  masked value). Every credible maddn.s site in both
  images (two on S865, three on S605) has the same shape
  — operands live-in, result dead — and no div0-seeded
  division/sqrt sequence exists anywhere in the corpus
  (main images or DSOs) to constrain the step formula.
  Verdict: **narrowed, not settled** (candidates and the
  settling observation in `dsp-emu/docs/
  xtensa-execution.md`, Task CC entry); maddn.s stays
  unimplemented and stream_init's furthest point is
  unchanged.
* **Who calls it / how often [still INFERRED]:** by framework
  construction the process entry is called once per audio frame by
  the DSP stream task; call cadence = frame cadence (§6), not yet
  observed dynamically because stream-open has not been driven.

**Emulator consequence:** the process entry's address — previously
the one missing fact — is now known, and its ctx layout is partially
decoded (above). A deterministically constructed ctx (labelled as
such) has now been driven through the entry's getters and
copy-helper call (Task AA); real frames still cannot be run through
it until (a) the kernel-setup word at `0x0806764A` is identified so
the entry's MAC kernel can execute, and (b) a real stream-open
sequence supplies the framework state the getters read — whose
first missing piece, the hw_vivid_pt library load behind
`hw_vivid_pt_default_function_parameter`, Task BX mapped and
Task BZ completed (above); stream_init now runs through the
module's parameter phase and its peripheral reads (Task CB,
modelled) to the unimplemented maddn.s word at `0x0805D946`,
which is the next gap on that path (the
constructed ctx only proves the entry's prologue path). The audio
bridge (`emulator/audioBridge.ts`) therefore still fails honestly
for the firmware processor instead of substituting the lab model.

## 2. Input buffers (FF mic / FB mic)

* **Locations: [UNKNOWN].** No static evidence in the main image pins
  the FF (feedforward, outer mic) or FB (feedback, inner mic) sample
  buffer addresses. Audio samples in this framework arrive via the DSP
  stream framework's port buffers (the init at `0x53368` asks the
  framework for a buffer-size through its vtable), i.e. the addresses
  are assigned by the framework at stream-open time, not compiled in.
* **What IS proven about the path's memory:**
  * **[PROVEN]** Full-adapt/passthrough work buffer: **38,556 bytes**
    (`0x969C`) at DSP RAM **`0x04563020`**, zeroed at init, allocated
    once (guard at `0x0456C6C0 + 0x31C`), with a required-size compare
    constant of `0x969D` against the framework-reported available size
    (evidence: decompiled `0x53368`). Whether FF/FB history (delay
    lines, filter state) lives inside this buffer is **[INFERRED]**
    (it is the only large ANC work area identified; 38,556 B is far
    larger than one frame of audio at any plausible rate/format, so it
    must hold state/history, not a single frame).
  * **[PROVEN]** ANC control state: struct A at `0x04561E7C` (796 B,
    `0x31C`), struct C at `0x04562B30` (376 B, `0x178`), struct B at
    `0x04562E20` with handle array at `+0x1AC` and type bytes at
    `+0x1C4` (evidence: decompiled `0x51130`).
* **Sample format: [PARTIALLY PROVEN, tranche 8].** The process
  entry (file `0x53608`, §1.2) moves samples as **32-bit words**
  (`s32i` stores in its MAC kernel; word-pair copies with `<<1`
  shifts) and accumulates with MAC16 (`mul.ad.ll`) operations — so
  the stream-framework buffers on this path carry 32-bit sample
  words with 16-bit multiply operands. Signedness/Q-format of the
  stored words is still **[UNKNOWN]** (needs the full kernel decode
  or a dynamic run). Framework-typical values must **not** be
  assumed for the parts still open.
* **Channel layout / interleaving: [UNKNOWN]** for samples.
  **[PROVEN]** for control: six mic/device channels exist, hardware
  indices `{0,1,2,3,6,7}`, mic enums `0–5` and `8–13` valid, `6`
  invalid (evidence: `0x51130` registration loop, `0x46590` enum
  mapping). Which two of the six are the ANC FF and FB mics is
  **[UNKNOWN]** statically.

## 3. Output buffer

* **Location/format: [UNKNOWN]** — same situation as §2: assigned by
  the stream framework at runtime; the anti-noise/passthrough-mixed
  samples are written by the unlocated process entry.
* **[PROVEN]** The output *mix* routing is configured by the OMIX
  switch at `0x29880`: it selects which IIR/FIR feedforward path drives
  the output mix (`ANC_OMIX_IIR_FF_AS_OMIX_FF_R` and sibling states) —
  i.e. "processed output" in this firmware is a *mix* whose source
  selection is a control-path decision, not a fixed wiring. The
  emulator's output tap should therefore be placed at the stream
  framework's output port of the hw_vivid_passthru stream, downstream
  of that mix.
* **Dynamic step:** same registration trap as §1.2 — the stream's
  registered port/buffer descriptors name the output buffer at
  stream-open time.

## 4. Coefficients and filter state

* **[PROVEN] Coefficients are not computed by the control path; they
  are selected.** The OMIX switch (`0x29880`) picks one of eleven
  configuration tables in the `0x06007xxx` data view —
  `0x060073E0, 0x06007470, 0x060074B0, 0x060074E0, 0x06007510,
  0x06007540, 0x06007570, 0x060075B0, 0x060075F0, 0x06007620,
  0x06007650` (spacing 0x30–0x90 B) — and passes the table plus a
  configuration code (`0x21, 0x2B, 0x97, 0x98, 0x9A`, selected by
  event ∈ {5,7} × sub-state ∈ {0,1,2}) to the setter at runtime
  `0x0803D38C` as `(table, code, 1, 1, ctx)`. Two applier callees at
  runtime `0x04681CC8` / `0x04681D50` receive `(ctx_struct_080B7AB0,
  table, 0)` before the setter runs.
* **[PROVEN] Adaptive layer exists on top of selection:** the image's
  own strings (`[ADAP_PT] g_anc_adaptive_pt_switch_omix %d,
  iir1_current_gain_value … fir1_current_gain_value …`, file `0x9F2C8`)
  show runtime *gain* values for an IIR path (`iir1`) and an FIR path
  (`fir1`) that are read/compared during OMIX switching. The variables
  are named globals (`g_anc_adaptive_pt_switch_omix`); their RAM
  addresses and the gain Q-format are **[UNKNOWN]** (no proven xref to
  the log string).
* **[PROVEN] Gain programming values in the switch tail:** setter at
  runtime `0x0428084C` is called with `(0xC0000000, 0x10000000,
  0x10000000)` and with `(…, 0x100, 0x100)`. **[INFERRED]** Q-format:
  `0x10000000` as 1.0 ⇒ Q28 for the triple; `0x100` as 1.0 ⇒ Q8 for the
  pair. Inference rests on the values alone.
* **Tap/section counts and coefficient layout: [UNKNOWN].** The
  `0x06007xxx` tables live in a data address view whose mapping back to
  file offsets is unproven, so the table bytes cannot yet be extracted
  and counted. **Dynamic/static step that resolves this:** prove the
  `0x0600xxxx` view's file mapping (the header region-descriptor table
  at file `0x48` is the starting point), then dump the eleven tables;
  their lengths (bounded by the 0x30–0x90 B spacing) bound tap counts
  directly. Until then, any FIR/biquad layout attributed to these
  tables would be a guess.
* **`hal_anc_set_fir_biquad_coef`:** the name string exists (file
  `0x9EE6D`) but no function in the main image references it under a
  proven view delta **[PROVEN as a negative]**. The setter at
  `0x0803D38C` and appliers at `0x04681CC8/0x04681D50` are the
  candidates for its implementation **[INFERRED]**.

## 5. Control inputs read by the audio path

* **[PROVEN]** OMIX switch context fields (byte offsets in its ctx):
  `+0x08`, `+0x14`, `+0x18` (passed to the lead config call), `+0x20`
  (sub-state ∈ {0,1,2} selecting table+code). The switch is invoked
  with an event code ∈ {5, 7} and an init flag; on the init-flag path
  it first pushes `(0, (u8)ctx->f20)` and `(0, ctx->f14)` through
  setters at runtime `0x08037154` / `0x0803DE6C` and enables two paths
  via `0x0803BF2C(1)`, `0x0803CF78(0, 1)`.
* **[PROVEN]** Mode/gain *changes* are applied from DSP timer context
  under a mutex: `ANC_timer`, `ANC_mic_switch_timer` (created at
  `0x51130`), ramp mutex/semaphore give helper at `0x0AAB8` (logs
  `anc_ramp_timer_mutex_give error`), and `FIRST RAMP_UP / RAMP_DOWN`
  log strings for the first step of a gain ramp. Per-frame reads of
  mode/gain by the *processing* entry are **[UNKNOWN]** (entry
  unlocated).
* **[PROVEN]** CM4→DSP control arrives over the AUDIO CCNI mailbox:
  message-callback pool of `0x600` (1536) B initialised at file
  `0x322F4` (pool pointer at ctx `+0x24`, list head at `+0x28`). The
  CCNI opcode → ANC function dispatch table is **[UNKNOWN]**.

## 6. Timing structure (for the emulator's latency model)

### 6.1 Sample rate — **[UNKNOWN] from the DSP image**

No sample-rate constant, divider, or codec-configuration string was
found in the DSP0 image: a full string scan of the image found **no**
occurrence of `48000/44100/96000/16000`, no `48k/96k`, and no
sample-rate wording outside the CM4-side corpus (the only
buffer-related string in the ANC area is `[Full Adapt ANC]Wrong buffer
size`). Two strings corroborate that rates are runtime quantities, not
constants: `clk_skew_cal_com_samples` (file `0x9F4BC`) and
`[LTCS] Change of drift,THD:0x%x SNK ASI:0x%x, sample_size:%d,
fs_src:%d, fs_snk:%d` (file `0x9F6D1`) — sample rates appear only as
`%d` variables (`fs_src`/`fs_snk`) in a clock-skew/drift log. The ANC init and switch functions contain no rate-like divider
constants either (their numeric constants are sizes `0x31C/0x178/0x24`,
timer args `4, 0x82`, and the gain/table values of §4). The sample rate
is therefore set by the **CM4/codec side**, not by DSP0 code, and must
be taken from the CM4 image or measured. **Do not hard-code a rate
from this spec.** Dynamic step: decode the CM4-side codec/ANC
configuration for the AB1571AM, or measure the mic/DAC clock on
hardware (out of scope here — nothing is run on hardware).

### 6.2 Frame/block size — **[UNKNOWN]**, one bound available

* No frame-size constant appears in any decompiled ANC function.
* **[PROVEN] bound:** the full-adapt stream's work buffer is 38,556 B
  and the framework buffer it is checked against must be ≥ 38,557 B
  (`0x53368`). Whatever the frame size is, the stream's working set is
  ~38.5 KB — orders above a single frame at any plausible rate/format,
  i.e. the buffer holds filter history/state and possibly multiple
  frames, not one frame. **[INFERRED]**
* **DMA block size: [UNKNOWN]** — no DMA descriptor, half/full-transfer
  configuration, or DMA channel setup for the ANC path was identified
  in the DSP image (audio DMA on this platform is typically programmed
  by the CM4/audio HAL side).

### 6.3 Lookahead / delay-line compensation — **[UNKNOWN]**

No delay-line length, alignment-buffer size, or FF/FB skew constant
was found in the decompiled ANC functions or the ANC strings. The
only skew-related code reached is in the hw_vivid cluster itself
(`clk_skew_protect.c` strings are referenced by the OMIX switch's
module), which concerns **clock** skew between sample-rate domains,
not FF/FB acoustic alignment. If delay compensation exists, it lives
inside the unlocated process entry or inside the `0x06007xxx` config
tables (whose layout is undecoded, §4). Dynamic step: identify the
process entry (§1.2), then read its ring/delay index arithmetic
directly.

### 6.4 Processing trigger / cadence — **partially PROVEN**

* **[PROVEN]** *Control-plane* cadence is timer-based on the DSP:
  `ANC_timer` and per-channel `ANC_mic_switch_timer` created at init
  (`0x51130`), plus two periodic services started with config words
  `0x10000` and `0x20000` and callback `0x0806500C`. Whether those
  words are periods (and in what unit) is **[UNKNOWN]** — 0x10000 /
  0x20000 as raw counts would be 65,536 / 131,072 ticks; as fixed-point
  or flag-packed fields they mean something else. The timer-create
  call for `ANC_timer` passes `(name, callback, 4, 1, 0)`; the `4` is
  **[INFERRED]** to be a period/count argument of the OS timer API,
  unit unknown.
* **[UNKNOWN]** *Audio-plane* trigger: no interrupt handler for a DMA
  half/full-transfer, codec, or audio IRQ was identified as the ANC
  frame trigger in this pass. By framework construction the stream
  process entry runs from the DSP stream task when a frame is ready
  **[INFERRED]**, which puts the processing deadline at one frame
  period after frame capture — but the frame period itself is unknown
  (§6.1/§6.2), so **no numeric deadline can be stated**.
* **[PROVEN]** CM4→DSP commands (mode changes) are asynchronous to the
  audio plane: they arrive via the CCNI mailbox (§5) and take effect
  through the timer/ramp machinery, with gain ramps (`RAMP_UP` /
  `RAMP_DOWN`) smoothing the transition — i.e. a mode change is *not*
  sample-synchronous; it is ramped over multiple timer steps. The ramp
  step count/rate is **[UNKNOWN]**.

### 6.5 End-to-end latency budget — **cannot be derived yet**

A total latency figure requires: sample rate (§6.1, unknown), frame
size (§6.2, unknown), blocks in flight between capture → process →
playback (unknown — no DMA/ring configuration found), and DAC-side
buffering (not in the DSP image at all). **This spec therefore gives
no total latency number; any number would be fabricated.** What the
emulator can already encode, with evidence:

* Processing is frame-based through a stream framework with a
  ≥ 38,557 B stream buffer **[PROVEN bound]** — the buffer is state,
  not a queue of frames, so it must **not** be converted into a latency
  by dividing by a frame size.
* Mode changes are ramped from timer context **[PROVEN]** — model
  control latency separately from audio latency.
* **Arithmetic template for when the inputs exist:**
  `latency_samples = frame_samples × (blocks_in_flight − 1) +
  lookahead_samples + dac_fifo_samples`, `latency_s = latency_samples /
  sample_rate`. Every term on the right is currently an open item
  above; the dynamic steps listed per item are the way to fill them.

### 6.6 DSP clock-rate evidence — **[UNKNOWN]**

No PLL/divider constant for the DSP core was identified in the ANC
path or the ANC strings. The `[HWSRC_CLK_SKEW] … RCDC/PCDC/ECDC (ppm)`
log strings (file `0x9F51F`, xref'd from file `0x7AA7`-area code) show
the firmware *tracks* sample-rate-converter clock skew in ppm at
runtime, but state no nominal clock. Cycles-per-frame headroom
therefore cannot be computed until §6.1/§6.2 and a core clock are
known. Dynamic step: CM4-side clock-tree configuration for DSP0, or
the AB157x power/clock driver strings in the CM4 image.

## 7. Golden references embedded in the image (usable now)

These are **[PROVEN]** constants/structures the emulator can use as
regression references today, even before the process entry is known:

| Item | Value | Evidence |
|---|---|---|
| ANC state struct A address / size | `0x04561E7C` / 796 B (`0x31C`), zeroed at init | `0x51130` |
| Struct B / C addresses | `0x04562E20` / `0x04562B30` (C size 376 B) | `0x51130` |
| Full-adapt work buffer | `0x04563020`, 38,556 B (`0x969C`), required ≥ `0x969D` | `0x53368` |
| CCNI audio callback pool | 1,536 B (`0x600`) | `0x322F4` |
| Device descriptor stride (HAL table) | 76 B (`0x4C`) | `0x2B0D8` family |
| Mic/device descriptor size (heap) | 100 B | `0x46590` |
| ANC channel count / hw indices | 6 / `{0,1,2,3,6,7}` | `0x51130` |
| Valid mic enums | `0–5`, `8–13`; `6` invalid | `0x46590` |
| OMIX config tables | 11 tables, `0x060073E0…0x06007650` (data view) | `0x29880` |
| OMIX config codes | `0x21, 0x2B, 0x97, 0x98, 0x9A` by (event, sub-state) | `0x29880` |
| OMIX gain triple / pair | `(0xC0000000, 0x10000000, 0x10000000)` / `(0x100, 0x100)` | `0x29880` |
| Timer names | `"ANC_timer"`, `"ANC_mic_switch_timer"` | `0x51130` literals |
| HAL ANC parameter set | power-detect enable, smooth flag, THD threshold, `a_gain_r/r_gain_r/a_gain_s/r_gain_s/max_gain_s` | format string at file `0x9F239` |

No fixed *audio* test vectors (no embedded WAV/PCM stimulus, no
published coefficient set) exist in the image **[PROVEN as a
negative]**: there is no static ANC coefficient table
(`dsp-firmware-map.md`), and the ROFS voice prompts are CM4-side
assets, not DSP test data. The emulator's golden audio references will
have to come from measurement or from the ANC lab's labelled models,
not from this image.

## 8. Open items and the exact step that closes each

1. **Process entry address** → **CLOSED (tranche 8)**: registration
   table record id `0x89`, process entry = file `0x53608`
   (XIP `0x08067608`); see §1.2.
2. **Sample format / rate / frame size** → **partially closed
   (tranche 8)**: the process entry's kernel stores 32-bit words and
   its inner MAC loop runs 64 iterations (§1.2); sample *rate* still
   open → CM4 codec config.
3. **`0x06007xxx` table layout (taps/sections/Q)** → prove that data
   view's file mapping from the header region table at file `0x48`,
   then dump and parse the eleven tables.
4. **FF/FB buffer addresses** → stream-open port descriptors; the
   getters' ctx layout (`ctx+76/80/84` bases, `ctx+126` shared
   offset) is decoded (§1.2), so a stream-open trace or a labelled
   constructed ctx can now supply them. Task BB refinement: the
   stream-open sequence must first clear the library-load step
   stream_init's slot 0 depends on. **Task BX resolution:** that
   step is the PISPLIT load of the hw_vivid_pt module (DSO #00,
   embedded at file `0x5A80C`) via the stream descriptor's load
   callback (`0x08067AE0`) — **CLOSED (Task BZ)**: the
   asynchronous engine is a descriptor queue (§1.2); the load
   completes in the emulator, the callback installs the
   module's exports, and stream_init runs 78,580 instructions
   through the module's parameter phase, installs its
   work-buffer guard, and stops at a hardware-register fn
   (XIP `0x0805D92C`) reading the unmodelled peripheral block
   at `0xC9010000`/`0xC9010400`. **Task CB supplied that
   model** (census + contract in
   `dsp-emu/docs/peripheral-model.md`): store-and-return
   over `0xC9010000`–`0xC9012000`, no completion semantics
   (none exists in the code). stream_init now passes the
   getter's peripheral reads and stops at the unimplemented
   maddn.s word at `0x0805D946` (item 7's family). What
   remains open for this item is unchanged in kind — the
   port-assignment code sits behind stream_init's return,
   which now waits on that instruction's settling
   observation, not on any peripheral or firmware-state
   gap.
5. **Latency terms** → DMA/ring configuration (CM4 audio HAL side)
   plus (2); then apply the §6.5 template.
6. **DSP core clock** → CM4 clock-tree configuration for DSP0.
7. **Unidentified density encodings** (tranche 8; closed for
   r=4 by Task AA, for r=2/r=3/r=6/r=7 by Task AC) → the Airoha
   TIE density group is now identified and implemented for
   r=4 (`l16ui.n` [+0]), r=2 (`l16si.n` [+0]), r=3 (`l16si.n`
   [+2]), r=6 (`s16i.n` [+0]) and r=7 (`s16i.n` [+2]), each with
   static proof plus dynamic confirmation on the booted core
   (proofs in xtensa-execution.md); Task AC also fixed the
   zero-overhead LOOP semantics (loop-back only on fall-through
   into LEND), which the density work exposed via the framework
   strchr/strtol. stream_init no longer stops on an instruction:
   it runs 1,711 instructions (1,645 on the pre-Task-BF core;
   same endpoint) and ends in the firmware's
   fatal-error handler — **Task BB named the exact missing
   input**: the registration behind
   `hw_vivid_pt_default_function_parameter` (74 bytes).
   **Task BX identified and drove that registration**: it is
   the PISPLIT load of the hw_vivid_pt module (DSO #00) via
   the stream descriptor's load callback; the synchronous path
   runs end to end in the emulator and stops only at the
   preloader's asynchronous completion, whose wait path hits
   a further unidentified word at **RAM `0x046829E8`** (kernel
   function at RAM `0x046829C8`) — a new member of this item's
   family, in RTOS kernel code rather than the DSP image
   proper; Task BG's boot differential reached the same
   address. Full account in §1.2. **Task BZ characterisation of
   the `0x046829E8` word (`0x0B74A0`):** it sits in the RTOS
   port's task-switch trace hook (fn at RAM `0x046829C8`),
   between two stock FP encodings, in the FP-compare row's one
   remaining unallocated slot (op1=0xB, op2=0 — the row where
   movra occupies op2=14): a vendor TIE op whose register
   results are dead at the only dynamically reached site (all
   FP/branch registers zero; a7/f7 never consumed), so no
   semantics is pinned and it stays unimplemented, fail-loud,
   per the Task BG standard; the load drive does not need it
   (the completion path runs through the descriptor queue's
   dispatcher, §1.2). Settling it needs a hardware differential
   or the vendor TIE reference at a site where its result is
   consumed. Still open: r=5 (strong [+2] zero-extending
   hypothesis, undynamised), r=8 (register-op class; the
   load/store reading is refuted at the strongest site), r=9
   (register-op class; load/store readings excluded), and the
   process entry's kernel word `0x601514` at `0x0806764A` — now
   narrowed to a shared cross-build MAC-dialect TIE encoding
   (not FLIX, not stock MAC16, not AE; the identical kernel
   pattern exists in the S605 DSP0). Task AV's flow-disciplined
   census and kernel analysis add: the s field is a streaming
   pointer in every in-sync site and the op plays an LDINC-role
   (pre-loop prime + in-loop op1=2/op1=0 pair on one pointer),
   but the M-register target and increment are unpinned and the
   ANC kernel body holds a further unidentified word
   (0xFE860F) that leaves the body's store addressing
   unexplained under every candidate reading — so no candidate
   semantics is validated. Settling each needs the vendor
   (TIE) documentation for this core configuration, a hardware
   differential, or a fully-symbolised in-flow site. Semantics
   deliberately not guessed; the core fails loud on them.
   Task BF addendum: r=8 is now dynamically confirmed in-flow
   — the DSP boot, with window exceptions live, reaches the
   word 0x824D (r=8, s=2, t=4) at XIP 0x0804A7D2 (file
   0x367D2) inside a fixed-point multiply helper and stops
   there (instruction 399,892); the site is a genuine in-flow
   occurrence, not a census artefact, and it is the boot's
   current furthest point.
   Task CB addendum: the FP Newton-step word `0x6A7540`
   (maddn.s) at XIP `0x0805D946`, inside the audio-register
   configuration getter, is now dynamically confirmed
   in-flow as stream_init's furthest point (78,586
   instructions from the completed load). Its result is
   dead at that site, so it joins this item's open set on
   the same terms: a site where the result is consumed, a
   hardware differential, or the vendor FP reference
   settles it; until then it is not guessed.
   Task CC addendum: the corpus-wide census (both main
   images) is done and changes nothing about the terms:
   every credible maddn.s site (S865: the getter plus
   `0x0803E364`; S605: the byte-identical getter plus
   `0x0803FE34` and `0x08022B14`) has live-in operands and
   a dead result, divn.s has no credible site (its
   candidate decodes are repeated data-table words), and
   the div0-family seed instructions occur nowhere in
   either image or the eleven DSOs — so no consumed site
   and no complete Newton sequence exists to pin the
   formula. The narrowed candidates and the named
   settling observations are recorded in
   `dsp-emu/docs/xtensa-execution.md` (Task CC entry).
8. **Undecoded instruction at `0x0427AE38`** (tranche 8; localised
   by Task AC) → **CLOSED (Task AV).** The encoding `0xEB1390`
   (RRR space, op1=0xB/op2=0xE, bits[15:12]=1) is the vendor TIE
   return-address rotation insert (`movra` in the core):
   `a_t := (a_t & 0x3FFFFFFF) | ((a_s & 3) << 30)`, proven from
   four independent RTOS call-site data flows and implemented
   with synthetic tests (xtensa-execution.md). anc_init now runs
   3,717 instructions through the list function and faults
   inside anc_init itself (XIP 0x080651AD, a store through
   a7 = 0x1BB) — **characterised by Task BB**: the base register
   is anc_init's own a4, destroyed by window wraparound in its
   registration call subtree because the emulator never raises
   the window overflow/underflow exceptions (the core's PS_WOE
   gate tests bit 14; the firmware's PS, 0x00042024, carries
   WOE at bit 18). It is an emulator defect, not firmware
   framework state; the one-constant correction (PS_WOE =
   0x40000) is recorded in xtensa-execution.md and deliberately
   deferred to its own regression pass, since it changes every
   windowed execution path including the pinned boot.
   **Correction applied (Task BF):** PS_WOE = 0x40000 (and
   the reset PS loads the same constant); anc_init now
   completes on the booted core (7,404 instructions, returns
   6, handles stored as coded — §1.2), and the boot's furthest
   point moved to the unidentified density word in item 7.
   This item's anc_init blocker is closed.

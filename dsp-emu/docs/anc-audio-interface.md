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

### 1.2 Per-frame processing entry — **[UNKNOWN]**

The per-sample/per-frame *filtering* entry of the ANC path (the
function that consumes FF/FB samples and emits anti-noise) was **not
located** in this pass. What is known:

* **[PROVEN]** The stream-framework initialise entry is `0x53368`
  (`stream_function_hw_vivid_passthru_initialize`). It obtains its
  context through a vtable pointer at DSP RAM `0x045451F0` and calls
  vtable slots `+0x00` (a buffer-size getter) and `+0x10`. In the
  Airoha DSP stream framework, a stream function registers
  init/process/deinit callbacks; the process callback is therefore
  reachable from the registration structure this init belongs to — but
  that structure is built at runtime in DSP RAM and is **not** laid out
  statically in the image in a form this pass could follow.
* **[PROVEN]** No proven-delta `L32R` xref exists in the main region to
  the strings `hal_anc_set_fir_biquad_coef` (`0x9EE6D`) or the
  `[ADAP_PT] … iir1_current_gain_value / fir1_current_gain_value` log
  (`0x9F2C8`). The adaptive filtering code that logs those gains is
  therefore also unlocated; it may live in a runtime-loaded module or
  be referenced through an address view not yet proven.
* **Who calls it / how often [UNKNOWN]:** by framework construction the
  process entry is called once per audio frame by the DSP stream task
  (`dsp_stream_task.c` path string at file `0x9E446`; its own xref'd
  function at file `0x3A72C` is a buffer-pool allocator, not the task
  loop). Call cadence = frame cadence (§6); neither is proven.
* **Dynamic step that resolves this:** run the image under an Xtensa
  instruction-set simulator with the stream framework's registration
  calls trapped (the framework functions called from `0x53368` are
  known runtime addresses — `0x0804E9BC` log, `0x0806E510` memset-class,
  `0x08067428`, and the vtable at `0x045451F0`), record the callback
  pointer registered for the hw_vivid_passthru stream, and that pointer
  *is* the process entry. Alternatively, decode the NVDM/ROFS-side
  stream-configuration tables if they enumerate stream functions by
  address.

**Emulator consequence:** the emulator can already stub the interface
at the *stream* boundary (§2–§5) and swap in the real process entry
when it is identified; it cannot yet call the real filtering code,
because the entry address is the one missing fact.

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
* **Sample format: [UNKNOWN].** Nothing in the decompiled ANC
  functions performs per-sample loads/stores (they are control code),
  so bit depth / signedness / Q-format of the *audio* samples cannot be
  read off them. Framework-typical values must **not** be assumed.
  **Dynamic step:** when the process entry is identified (§1.2), its
  load/store widths (`l16si`/`l32i`/`ee.*` HiFi ops) and any
  shift/saturation sequences settle format and scaling directly from
  the instruction stream.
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

1. **Process entry address** → trap stream-registration calls from
   `0x53368` under an Xtensa ISS and record the registered callback.
2. **Sample format / rate / frame size** → read the process entry's
   load/store widths and loop counts once (1) lands; rate additionally
   from CM4 codec config.
3. **`0x06007xxx` table layout (taps/sections/Q)** → prove that data
   view's file mapping from the header region table at file `0x48`,
   then dump and parse the eleven tables.
4. **FF/FB buffer addresses** → stream-open port descriptors, via (1).
5. **Latency terms** → DMA/ring configuration (CM4 audio HAL side)
   plus (2); then apply the §6.5 template.
6. **DSP core clock** → CM4 clock-tree configuration for DSP0.

# CM4↔DSP boundary spec — DSP side (AB1571AM DSP0 image)

Date: 2026-12-12. Source: static analysis of the DSP0 main image
(`dsp0_s865_V310.1.865.10.CC.bin`) only. This is the **DSP-side view**
for the integrated CM4+DSP emulator: every address below is quoted
exactly as the DSP code uses it (runtime address from literal pools),
with the corresponding file offset where a proven view delta exists.
A CM4-side companion spec is being produced separately; §7 lists the
shared addresses both sides must agree on. No personal names are used;
"the maintainer" is the project owner.

Confidence marks: **[PROVEN]** = shown by bytes/code in the DSP image,
with evidence address; **[INFERRED]** = consistent with all DSP-side
evidence and the platform's known shape, not directly shown;
**[UNKNOWN]** = not determinable from the DSP image, with the step
that would settle it.

## 1. Address views the DSP code uses (foundation for everything below)

**[PROVEN]** The DSP image is not referenced under one base. `L32R`
literal pools (12,492 decoded in the main region) contain runtime
addresses in several clusters, and three string-view deltas
(`runtime − file_offset`) were proven by string-start hit counts:

| View delta | String xrefs explained | Used by |
|---|---|---|
| `+0x08014000` | 108 | most main-image code (log/rodata view) |
| `+0x08010000` | 6 | hw_vivid / ADAP_PT cluster (file `0x29880` area) |
| `+0x841F0000` | 5 | `hal_audio_device_set_anc` wrappers (file `0x2B0D8` area) |

Literal-value clusters overall: `0x080xxxxx` (4,256 literals),
`0x046xxxxx` (2,143), `0x060xxxxx` (1,604), `0x045xxxxx` (1,540),
`0x042xxxxx` (1,387). Working interpretation **[INFERRED]**: `0x042…`
and `0x080…` are code views (RTOS/framework and application),
`0x045…` is the data/sysram cluster, `0x046…` is DSP IRAM/DRAM,
`0x060…` is a data view of configuration/state tables. The integrated
emulator must model these as **aliases onto shared physical memory**,
not as separate memories — the same ANC state is reached through
different views by different code (e.g. the OMIX config tables are
passed as `0x06007xxx` pointers while the strings naming them are
loaded via `0x080…`).

## 2. CCNI mailbox — DSP side

### 2.1 What is proven

* **[PROVEN]** The DSP-side audio CCNI receive path is initialised by
  the function at file `0x322F4` (evidence: its literal pool). It:
  * uses a context block at DSP RAM **`0x04557E90`** (sysram cluster);
    a 16-bit init flag at `ctx + 4` gates one-time initialisation;
  * allocates a **1,536-byte (`0x600`) message-callback memory pool**
    with the allocator at runtime `0x04279C30`, zeroes it (runtime
    `0x0806E510`), and stores it at `ctx + 0x24`; a callback list head
    lives at `ctx + 0x28`;
  * on allocation failure logs `AUDIO CCNI MSG CB malloc mem poll
    failed !!` with the enclosing-function name string
    `aud_msg_rx_register_callback` and line `0x45A` (1114) via the log
    routine at runtime `0x0803E870`;
  * **registers a receive callback** by calling runtime `0x04681D50`
    with arguments `(0x080B7A40, 0x06015050, 0)` — a callback pointer
    (as written, in the `0x080…` view), a message-descriptor/context
    pointer at `0x06015050` (data view), and 0. Notably, runtime
    `0x04681D50` is in the same `0x04681CC8/0x04681D50` IRAM cluster
    that the ANC OMIX switch uses as its config appliers
    (`anc-control-path.md` §3) — the CCNI registration and the ANC
    appliers share a framework layer **[PROVEN as addresses;
    INFERRED as "same framework"]**.
  * The DSP image also carries the TX-side failure string
    `AUDIO CCNI MSG TX CB malloc mem poll failed !!` (file `0x9DBC6`),
    so the DSP both sends and receives CCNI audio messages **[PROVEN
    as strings; the TX init function was not decompiled]**.
* **[PROVEN]** ANC-relevant commands necessarily traverse this path:
  the DSP image contains no other host-interface machinery, and the
  CM4 side owns the user-facing ANC mode setting (YFY setting id 9,
  per the Studio-side analysis).

### 2.2 What is unknown

* **Mailbox hardware addresses/registers [UNKNOWN]:** no DSP code
  decompiled in this pass touches a CCNI doorbell/interrupt register
  directly; the DSP side talks to a *framework* (`aud_msg_rx_register_callback`)
  that hides the mailbox MMIO. The emulator should therefore model
  CCNI at the framework-callback level on the DSP side (message
  delivered → registered callback at `0x080B7A40`-as-written invoked
  with the descriptor at `0x06015050`) and put the register-level
  model on the CM4 side, where the MCU code names `ccni_dsp0`
  explicitly. Dynamic step: decompile the framework functions behind
  runtime `0x04681D50` / `0x080463BC` (the latter is called by
  `0x322F4` and returns a status/list object) in the `0x046…` view.
* **Message format / IDs dispatched on [UNKNOWN]:** the dispatch
  table from CCNI message ID → DSP handler was not recovered. The
  callback registration above is for the *audio* message class as a
  whole. Dynamic step: follow the registered callback
  (`0x080B7A40` as written; its file offset depends on resolving the
  `0x080…` code view, which the `+0x08014000` string delta does *not*
  settle for code) once the load map is proven, or trap registrations
  under an ISS.
* **Doorbell/interrupt mechanism [UNKNOWN] from the DSP side:** no
  interrupt-vector or doorbell write was identified in the decompiled
  DSP functions. The image's first `0x48` bytes are the Xtensa
  vector/header area **[PROVEN as bytes; layout per
  `dsp-firmware-map.md`]**, but which vector serves CCNI is not
  labelled in the image.

## 3. Shared memory (SYSRAM) — regions the DSP image references

All **[PROVEN]** as addresses the DSP code dereferences (literal pools
of the decompiled functions); ownership direction is as the DSP code
shows it, with cross-boundary direction marked **[INFERRED]** where
the CM4 side was not examined here.

| Runtime address | Size / extent | What lives there (DSP-side evidence) | DSP-side direction |
|---|---|---|---|
| `0x04561E7C` | 796 B (`0x31C`) | ANC state struct A; first word holds the `ANC_timer` handle | DSP writes (zeroed + populated at ANC init, file `0x51130`) |
| `0x04562B30` | 376 B (`0x178`) | ANC struct C, zeroed at ANC init | DSP writes |
| `0x04562E20` | ≥ `0x1E0` B used | ANC struct B: handles at `+0x1AC` (6×u32), type bytes at `+0x1C4` (6×u8 = 6), sub-block at `+0x1D0` (36 B) | DSP writes |
| `0x04563020` | 38,556 B (`0x969C`) | Full-adapt/passthrough stream work buffer, zeroed at stream init (file `0x53368`); guard word at `0x0456C6C0 + 0x31C` | DSP writes/reads |
| `0x0456C6C0` | ≥ `0x320` B | Stream context struct; field at `+0x31C` points to the work buffer above | DSP writes |
| `0x04557E90` | ≥ `0x2C` B | AUDIO CCNI RX context: init flag `+4`, pool ptr `+0x24`, callback list `+0x28` | DSP writes; pool contents are message-driven (CM4-originated) **[INFERRED direction]** |
| `0x045451F0` | vtable ptr | Stream-framework context vtable used by the passthrough stream init (slots `+0x00` buffer-size getter, `+0x10`) | DSP reads (framework-owned) |
| `0x04540FF0` | — | Address recorded in the image header table (file `0x50`); purpose unproven | — |
| `0x04680000` | — | Header-table address; also the base of the `0x04681CC8 / 0x04681D50 / 0x0468A530` framework/applier cluster the ANC and CCNI code calls into | DSP executes/calls |
| `0x04691E70`, `0x04691F60`, `0x04691EF4` | — | Header-table addresses (file `0x58…0x64`); purpose unproven | — |
| `0x06007xxx` tables | 11 tables, `0x060073E0…0x06007650` | ANC OMIX configuration tables selected by the adaptive-passthrough switch (file `0x29880`) | DSP reads |
| `0x06015050` | — | CCNI audio message descriptor/context passed at callback registration | framework-written **[INFERRED]** |
| `0x0601B920`, `0x0601F010`, `0x0601F070`, `0x0601F680` | — | Registration/log context pointers used by `anc_get_device_by_mic_enum` and the passthrough stream init | mixed |

**Placement conclusion [PROVEN]:** every ANC state/work structure the
DSP code touches sits in the **`0x045xxxxx` cluster** — the same
cluster the MCU-side strings describe as the shared sysram window
(`noncached_sysram_dsp`). The DSP therefore keeps ANC *control state*
in boundary-visible memory, not in DSP-private RAM. Whether the CM4
actually reads/writes these exact addresses is for the CM4-side spec
to confirm; the emulator must place them in the shared map either way,
because DSP code dereferences them absolutely.

## 4. DSP boot / liveness handshake — DSP side

* **[PROVEN]** Image entry structure: file offset `0x00–0x48` is the
  Xtensa vector/header area (first word `0x00000006`, then a jump-table
  pattern), followed at `0x48` by the header table: count word `0x15`
  (21), then the addresses `0x04680000, 0x04540FF0, 0x00040024,
  0x08026010, 0x04691E70, 0x04691F60, 0x04691EF4`, then region-descriptor
  pairs stepping by `0x20000000` (`0x20000002/0x20000000,
  0x40000002/0x40000000, …`). The table's exact semantics are unproven
  (`dsp-firmware-map.md`); the emulator should treat it as the section/
  region load descriptor the CM4 boot flow consumes **[INFERRED]**.
* **[PROVEN]** The DSP announces its own init completion in its log
  stream: `[DSP0]system initialize done[%s]` (file `0x9ED6E`), and its
  project path is `project/ab157x/apps/dsp0_headset_ref_design/…`
  (file `0x9ED94`). The DSP0 build brings up its own syscalls/RTOS
  (`syscalls.c`), stream task (`dsp_stream_task.c`, file `0x9E446`),
  then subsystem inits such as ANC init (file `0x51130`, which creates
  its timers and registers its six devices) and the CCNI RX callback
  registration (file `0x322F4`).
* **[UNKNOWN] Liveness handshake:** no shared-memory magic, heartbeat
  counter, or ready-flag that the DSP writes for the CM4 was identified
  in the decompiled DSP functions, and no DSP-side wait-on-CM4 flag
  was seen. The visible DSP-side pattern is *register-and-run*: the
  DSP registers CCNI callbacks and starts timers; liveness from the
  CM4's perspective is most plausibly "CCNI messages get answered"
  **[INFERRED]**. Dynamic step: CM4-side boot code (which loads/
  releases the DSP) will name the flag or message it waits for; the
  DSP-side counterpart can then be located by xref to that address.
* **[PROVEN] Reset/boot is CM4-driven in structure:** the DSP0 image
  is FOTA mover segment 0 with flash destination `0x14000`
  (`dsp-firmware-map.md`); the DSP image contains no code that loads
  *itself*. The emulator's boot model — CM4 places the image, releases
  DSP reset, DSP vectors from file offset 0 — follows from that
  **[INFERRED in part]**.

## 5. Audio data path across the boundary

* **[PROVEN]** ANC audio *state* crosses in sysram (§3): control
  structs and the 38,556 B full-adapt work buffer at `0x04563020` are
  in the `0x045…` shared cluster.
* **[UNKNOWN] Sample buffers:** no FF/FB mic or DAC sample buffer
  address appears in the decompiled DSP ANC code; samples are handled
  inside the stream framework (the passthrough stream init obtains
  buffer information through the vtable at `0x045451F0`, slot `+0x00`)
  and the actual sample movement (DMA vs framework copy, which side
  programs it) is **not visible from the DSP ANC code**. See
  `anc-audio-interface.md` §§2–3 for the full open-item list and the
  registration-trap step that resolves it.
* **[INFERRED]** Because the work buffer and state are in shared
  sysram while no DSP-private audio buffer was found, the emulator
  should default to: samples enter the DSP's stream framework from
  framework-owned buffers in the shared/DSP RAM the framework manages,
  and the boundary crossing that matters for ANC is the *control*
  crossing (CCNI + sysram state), not a per-sample CM4↔DSP transfer.
  This inference is explicitly revisable when the stream registration
  is trapped.

## 6. Clock evidence — DSP side

* **[PROVEN] No PLL/divider programming for the DSP core was found in
  the decompiled ANC/CCNI code**, and no nominal core-clock or
  sample-rate constant exists in the image's strings (full scan:
  rates appear only as `%d` variables — `fs_src`/`fs_snk` in the
  `[LTCS] Change of drift … sample_size:%d, fs_src:%d, fs_snk:%d`
  string, file `0x9F6D1`).
* **[PROVEN]** The DSP *measures* clock relationships at runtime:
  `[HWSRC_CLK_SKEW][%d] RCDC:%d %d(ppm), PCDC:%d, ECDC:%d,
  HWSRC(est.):%d, HWSRC:%d, diff:%d` (file `0x9F51F`) and
  `clk_skew_cal_com_samples` (file `0x9F4BC`, xref'd from code at file
  `0xAD50`, adjacent to the ANC ramp-mutex helper's cluster) — i.e.
  there is a hardware sample-rate-converter (HWSRC) whose skew against
  the audio clocks is calibrated in ppm by DSP code. Nominal rates are
  inputs to that calibration, not constants in it.
* **[PROVEN]** Timer periods in ANC init are given as raw OS-timer
  arguments (`ANC_timer` create args `(…, 4, 1, 0)`; two services
  started with config words `0x10000` / `0x20000`, callback
  `0x0806500C`, file `0x51130`). Their conversion to seconds requires
  the DSP RTOS tick rate, which the DSP image does not state
  **[UNKNOWN]**.
* **Consequence for the integrated emulator:** the clock tree cannot
  be sourced from the DSP image. It must come from the CM4-side clock
  configuration; the DSP side contributes only the *obligation* to
  model HWSRC skew (a ppm-level drift between sample-rate domains) if
  sample-accurate ANC behaviour is ever required **[INFERRED]**.

## 7. Shared addresses both specs must agree on (checklist)

For cross-checking against the CM4-side companion spec:

1. ANC state struct A `0x04561E7C` (796 B); struct C `0x04562B30`
   (376 B); struct B `0x04562E20` (handles `+0x1AC`, types `+0x1C4`).
2. Full-adapt work buffer `0x04563020` (38,556 B); guard/owner field
   `0x0456C6C0 + 0x31C`.
3. AUDIO CCNI RX context `0x04557E90` (flag `+4`, pool `+0x24` =
   1,536 B pool, list `+0x28`); message descriptor `0x06015050`;
   registered RX callback as written `0x080B7A40`.
4. Stream vtable pointer `0x045451F0`.
5. Framework/applier entries `0x04681CC8`, `0x04681D50`; ANC init's
   registration target `0x0468A530`.
6. OMIX config tables `0x060073E0…0x06007650` (11 tables).
7. Header-table addresses `0x04540FF0`, `0x04680000`, `0x04691E70`,
   `0x04691F60`, `0x04691EF4` (file `0x48` table, count 21).
8. DSP image flash destination `0x14000`, length `0xA8000` (mover
   segment 0).
9. Address-view deltas for strings: `+0x08014000` (main),
   `+0x08010000` (hw_vivid), `+0x841F0000` (HAL ANC wrappers) — the
   CM4 spec's load map must reproduce these or explain them.

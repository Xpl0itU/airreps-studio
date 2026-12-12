# ANC control path — decompiled reconstruction (DSP0 main image, S865)

Date: 2026-12-12. Sample: `dsp0_s865_V310.1.865.10.CC.bin` (DSP0 segment,
SHA-256 prefix `3fcca1fd8de11c17…` per `dsp-firmware-map.md`).
All addresses below are **file offsets in the DSP0 segment** unless a
runtime DSP address is explicitly given (runtime addresses are quoted
exactly as they appear in literal pools). No personal names are used;
"the maintainer" is the project owner.

> **Status of this document.** Everything here is a *decompiled
> reconstruction* produced with Ghidra 11.4.2's Xtensa decompiler from a
> raw, base-0 import of the image, seeded at `entry a1` sites (see
> `census-dsp0.json`). It is **pseudocode-faithful, not compilable
> source**: the Xtensa XCC toolchain (XtensaTools-14.08) is proprietary
> and absent, function names are inferred from string cross-references,
> and most calls go through literal-pool function pointers whose targets
> Ghidra could name only by runtime address. Per-function confidence is
> stated. Nothing was executed; nothing was flashed.

## How the ANC functions were found (method)

The image carries no symbol table. ANC code was located by string
cross-reference, which required solving the image's address views first:

* Code references strings via `L32R` literal pools. The literal value is
  a **runtime** address, not a file offset, and the image is reachable
  through several Xtensa address views. Three view deltas
  (`runtime_addr − file_offset`) were *proven* by counting how many
  known string starts each delta explains across all 12,492 `L32R`
  literals Ghidra decoded in the main region:
  * `+0x08014000` — explains **108** string references (the DSP0
    log/rodata view; e.g. `anc_control.c` path string at file `0x9EFB9`
    is loaded as `0x080B2FB9`).
  * `+0x08010000` — explains 6 (a second rodata view, used by the
    hw_vivid/ADAP_PT cluster around file `0x29880`).
  * `+0x841F0000` — explains 5 (a cached-data view; used by the
    `hal_audio_device_set_anc` wrapper cluster at file `0x2B0D8…`).
* A reference was accepted as an ANC xref only when its literal, under a
  proven delta, lands exactly on an ANC string start. The functions
  below are the ones containing those references.

## The ANC function set (file offsets)

| File offset | Size (B) | Identification (evidence) | Confidence |
|---|---|---|---|
| `0x51130` | 233 | ANC init — creates `ANC_timer` and `ANC_mic_switch_timer`, zeroes the ANC state struct (strings at `0x9F397`, `0x9F3A1`, `0x9F3CE` referenced in-body) | High |
| `0x46590` | 194 | `anc_get_device_by_mic_enum` — its error path passes the `anc_control.c` path string (`0x9EFB9`) and the literal function-name string `anc_get_device_by_mic_enum` (`0x9F01E`) to the log routine | High |
| `0x29880` | 402 | ADAP_PT (adaptive passthrough) OMIX switch — in the `hw_vivid_passthru` module; references the `[ADAP_PT] … ANC_OMIX_IIR_FF_AS_OMIX_FF_R` log string (`0x9EF60`) and `hw_vivid_passthru` / `clk_skew_protect.c` strings | High |
| `0x2B0D8`, `0x2B0FC`, `0x2B120`, `0x2B148` | 25/18/23/47 | `hal_audio_device_set_anc` wrapper family — each references the `hal_audio_device_set_anc` name string (`0x9F220`) in the `+0x841F0000` view; each indexes a per-device descriptor table with stride `0x4C` | Medium-High |
| `0x53368` | 131 | `stream_function_hw_vivid_passthru_initialize` — names itself via string `0x9F7B4`; emits `[Full Adapt ANC]Wrong buffer size` (`0x9F7E1`) | High |
| `0x0AAB8` | 70 | Ramp-timer mutex/semaphore give helper — references `anc_ramp_timer_mutex_give error` (`0x9EF40`) | Medium |
| `0x322F4` | 97 | CCNI message-callback memory-pool init — references `AUDIO CCNI MSG CB malloc mem poll failed !!` (`0x9DB7D`); allocates a `0x600`-byte pool. Not ANC proper; it is the CM4→DSP message path ANC commands travel on | Medium |
| — | — | `hal_anc_set_fir_biquad_coef` (string at `0x9EE6D`): **no in-image `L32R` reference to this string was found** under any proven view delta. The string is most plausibly a log/module tag emitted by a different mechanism (or the function lives in a loadable module loaded at runtime). The coefficient-setting *behaviour* is nevertheless visible in the ADAP_PT switch (§3), which calls coefficient/config setters in the `0x04681CC8`/`0x04681D50` runtime cluster | — |

## 1. ANC init — file `0x51130` (reconstruction)

State it touches (runtime DSP RAM addresses from its literal pool):

* **ANC state struct A** at `0x04561E7C`, zeroed over `0x31C` (796) bytes.
* **Struct B** at `0x04562E20`: sub-field at `+0x1D0` zeroed over `0x24`
  bytes; per-device handle array at `+0x1AC` (6 × u32) and per-device
  type bytes at `+0x1C4` (6 × u8, all set to `6`).
* **Struct C** at `0x04562B30`, zeroed over `0x178` (376) bytes.

```c
/* Decompiled reconstruction — not compilable source. */
void anc_init_reconstructed(void)          /* file 0x51130 */
{
    memset(ANC_STATE_A /*0x04561E7C*/, 0, 0x31C);
    memset(ANC_STRUCT_B /*0x04562E20*/ + 0x1D0, 0, 0x24);
    memset(ANC_STRUCT_C /*0x04562B30*/, 0, 0x178);

    /* Timer named "ANC_timer", callback 0x08062DE0, created via the
       OS timer factory at runtime 0x042799D4 with args (name, cb, 4, 1, 0);
       handle stored at *ANC_STATE_A. */
    *ANC_STATE_A = timer_create("ANC_timer", cb_08062DE0, 4, 1, 0, 0x08062DE0 /*pool*/);
    timer_start_like(0x0803F820, ANC_UNKNOWN_0456???);

    /* Six sub-objects (the six ANC mic/device channels), each created
       with argument 0x82 and the name "ANC_mic_switch_timer"
       (callback 0x0806500C); handles -> B+0x1AC[i], type byte 6 -> B+0x1C4[i]. */
    for (i = 0; i < 6; i++) {
        B_type[i] = 6;
        B_handle[i] = timer_create("ANC_mic_switch_timer", 0x82, 0,
                                   name_from_table_080B31F0[i], cb_0806500C);
    }

    /* Two periodic services started via runtime 0x08034190 with
       {enable=1, period_or_flag=0x10000} and {1, 0x20000},
       both with callback 0x0806500C. The 0x10000/0x20000 values are
       UNRESOLVED: period in an OS tick unit, or flag bits. */
    start_service({1, 0x10000, cb_0806500C});
    start_service({1, 0x20000, cb_0806500C});

    fn_0806DA50(8);
    fn_080328A4(8, 0x0468A530);
    fn_0806DA30(8);

    /* Register the six devices with hardware indices {0,1,2,3,6,7}:
       the loop passes u for u<4 and u+2 for u>=4. */
    for (u = 0; u < 6; u++) {
        hw = (u < 4) ? u : u + 2;
        fn_0805F184(hw, hw);
    }
}
```

Semantic notes:

* The **six-channel structure is real**: six mic/device channels, hw
  indices `{0,1,2,3,6,7}`. This matches the mic-enum mapping in §2
  (enums 0–5 and 8–13 are the valid inputs; 6 is explicitly invalid).
* Mode switching is **timer-driven**: a dedicated `ANC_timer` and a
  per-channel `ANC_mic_switch_timer` exist from init. The ramp/mutex
  helper at `0x0AAB8` (which logs `anc_ramp_timer_mutex_give error`)
  operates on a handle at `*(ctx + 0x78)` and branches on a signed
  counter (`< 0` → semaphore-style give with 4 args; else mutex-style
  give with a timeout out-parameter) — i.e. gain ramps are applied from
  timer context under a mutex, consistent with the `[ADAP_PT] FIRST
  RAMP_DOWN / RAMP_UP` log strings.
* The init function does **not** load coefficients: it zeroes state and
  creates timers. Coefficients arrive later, per §3.

## 2. `anc_get_device_by_mic_enum` — file `0x46590` (reconstruction)

```c
/* Decompiled reconstruction — not compilable source. */
int anc_get_device_by_mic_enum_reconstructed(ctx, int name_idx, unsigned mic_enum)
{
    if (mic_enum == 6) return 0;              /* enum 6: explicitly no device */
    dev = malloc(100);                        /* 100-byte device descriptor */
    if (!dev) { log_error(...); return -1; }
    if (mic_enum >= 8 && mic_enum <= 13) {    /* second mic bank */
        kind = 0x30; idx = mic_enum - 8;
    } else if (mic_enum <= 5) {               /* first mic bank */
        kind = (mic_enum & 1) ? 2 : 1; idx = mic_enum;
    } else {
        /* logs with "anc_control.c" + "anc_get_device_by_mic_enum" and asserts */
        assert_fail();
    }
    mask = 1 << ((idx >> 1) & 0x1F);          /* per-pair mic bit */
    memset(dev, 0, 100);
    build_descriptor(&kind, &mask, dev);      /* runtime 0x08044C28 */
    dev->field_0x0C = name_idx + 0x61;        /* 'a' + name_idx: a name char */
    register_device(0, 0x0601B920, 5, ctx, name_idx, mic_enum, kind, mask);
    attach(dev, dev->field_0, ctx);
    free_like(dev);
    return kind != 0 ? 0 : -1;
}
```

Semantic notes: the ANC subsystem addresses microphones by an enum with
two banks of six (0–5, 8–13), enum 6 (and 7, by the range logic) invalid.
Descriptors are 100-byte heap objects built on demand, not a static
table — the static per-device table with stride `0x4C` used by the
`hal_audio_device_set_anc` wrappers (§4) is a different structure (the
HAL device table).

## 3. ADAP_PT OMIX switch (adaptive passthrough) — file `0x29880`

This is the clearest mode/coefficient-switching function found. It
belongs to the `hw_vivid_passthru` module (its log strings name that
module and `clk_skew_protect.c`), and it is where the adaptive-ANC
**OMIX** (output-mix) filter configuration is switched at runtime.

```c
/* Decompiled reconstruction — not compilable source.
   ctx fields (byte offsets): +0x08, +0x14, +0x18, +0x20 (sub-state 0/1/2). */
int adap_pt_omix_switch_reconstructed(ctx, int event, int init_flag)
{
    /* Always: a 10-argument config/status call first. */
    fn_04681CC8(CTX_080B7AB0, TABLE_060073E0, 7, event,
                ctx->f14, ctx->f20, ctx->f08, ctx->f18, 1, init_flag);

    if (!init_flag) {
        if (event == 5) {
            switch (ctx->f20) {
            case 2: case 0:
                fn_04681CC8(CTX, TABLE_060075F0, 0);
                code = 0x2B; tbl = TABLE_06007650; break;
            case 1:
                fn_04681D50(CTX, TABLE_06007620, 0);
                code = 0x21; tbl = TABLE_06007540; break;
            default: goto tail;
            }
            set_omix_config(tbl, code, 1, 1, ctx);   /* runtime 0x0803D38C */
        } else if (event == 7) {
            if (ctx->f20 == 1) { fn_04681D50(CTX, TABLE_060075B0, 0); code = 0x21; ... }
            else if (ctx->f20 == 0) { fn_04681CC8(CTX, TABLE_06007570, 0); code = 0x2B; ... }
        }
    tail:
        fn_0803CF78(0, 0); fn_0803D280(); fn_0803BF2C(0);
        log_like(CTX, TABLE_06007650, 0);
        return 0;
    }

    /* init_flag != 0 path: program the current state into the HAL. */
    fn_08037154(0, (u8)ctx->f20);
    fn_0803DE6C(0, ctx->f14);
    fn_0803BF2C(1);
    fn_0803CF78(0, 1);
    if (event == 5) {
        switch (ctx->f20) {
        case 2: fn_04681CC8(CTX, TABLE_06007510, 0); code = 0x98; tbl = TBL_080AE820-ish; break;
        case 1: fn_04681D50(CTX, TABLE_060074E0, 0); code = 0x9A; break;
        case 0: fn_04681CC8(CTX, TABLE_060074B0, 0); code = 0x97; tbl = TABLE_06007540; break;
        }
        set_omix_config(tbl, code, 1, 1, ctx);
    } else if (event == 7) {
        fn_04681D50(CTX, TABLE_06007470, 0); code = 0x9A; set_omix_config(...);
    }
    /* Common tail: program a gain triple and a 256/256 pair. */
    fn_0428084C(0xC0000000, 0x10000000, 0x10000000);
    fn_0428084C(TABLE_060074B0-ish /*DAT_000299F0 = 0xC0000908 is a packed
                 pair, unresolved*/, 0x100, 0x100);
    log_like(CTX, tbl, 0);
    return 0;
}
```

Semantic notes (concrete):

* **Where coefficients come from:** the switch does not compute filter
  coefficients; it *selects* among pre-built configuration tables in the
  `0x06007xxx` data view (`0x060073E0, 0x06007470, 0x060074B0,
  0x060074E0, 0x06007510, 0x06007540, 0x06007570, 0x060075B0,
  0x060075F0, 0x06007620, 0x06007650` — eleven tables spaced
  0x30–0x90 B apart) and passes a **configuration code** (`0x21`, `0x2B`,
  `0x97`, `0x98`, `0x9A`) plus the table to the setter at runtime
  `0x0803D38C` with arguments `(table, code, 1, 1, ctx)`. The two
  callees at runtime `0x04681CC8` / `0x04681D50` (the `0x0468xxxx`
  IRAM cluster) are the anc_control-side appliers — plausibly the
  `hal_anc_set_fir_biquad_coef` family — but that naming is **inferred**,
  not proven (no string xref to them was found).
* **Mode flow:** two event codes (`5` and `7`) × sub-state
  `ctx->f20 ∈ {0,1,2}` select the table+code pair. The log string for
  the `event==5, f20==0` case is the `[ADAP_PT] … switch back,
  ANC_OMIX_IIR_FF_AS_OMIX_FF_R` message: sub-state semantics are
  OMIX routing states (which IIR/FIR feedforward path drives the output
  mix), not simply off/ANC/transparency. The off/ANC/transparency mode
  enum itself is **not** visible in this function; it arrives from the
  CM4 side (see §5) and is translated into these OMIX states elsewhere.
* **Gains:** the tail programs a gain triple
  `(0xC0000000, 0x10000000, 0x10000000)` and a `(0x100, 0x100)` pair via
  runtime `0x0428084C`. `0x10000000`/`0xC0000000` are consistent with
  Q28 fixed-point (1.0 = `0x10000000`, −4.0 = `0xC0000000`) and
  `0x100` with Q8 1.0 — **inferred** from the values only; the setter's
  own code was not decompiled in this pass.
* **Adaptive gains:** the `[ADAP_PT] g_anc_adaptive_pt_switch_omix %d,
  iir1_current_gain_value … fir1_current_gain_value …` string (file
  `0x9F2C8`) had **no proven-delta L32R xref** in the main region, so
  the function that reads/writes `iir1/fir1_current_gain_value` was not
  located in this pass. The variables are globals by name
  (`g_anc_adaptive_pt_switch_omix`); their RAM addresses are unknown.

## 4. `hal_audio_device_set_anc` wrappers — file `0x2B0D8` family

Four tiny wrappers share one shape (stride `0x4C` = 76-byte device
descriptors):

```c
/* Decompiled reconstruction — not compilable source. */
u32 set_anc_w1(short dev_idx, u32 val) { return fn(DAT_table + dev_idx * 0x4C, val); }
u32 set_anc_w2(short dev_idx, u32 val) { return fn(DAT_table + dev_idx * 0x4C, val); }
void set_anc_w3(short dev_idx, u32 val) { fn(DAT_table + dev_idx * 0x4C, val); }
void set_anc_w4(short dev_idx, u32 val) {   /* with a guard + barrier */
    e = DAT_table + dev_idx * 0x4C; fn(e, val); memw();
    if (*guard == 0) fn2(e, val);
}
```

The long `hal_audio_device_set_anc power detect enable(%d) smooth(%d)
THD(0x%x) a_gain_r(%d) r_gain_r(%d) a_gain_s(0x%x) r_gain_s(0x%x)
max_gain_s(0x%x)` format string (file `0x9F239`) documents the parameter
set of the underlying HAL call: power-detect enable, smoothing flag, a
THD threshold, and analogue/ramp gains for two channels (`_r`/`_s`
suffixes). The wrapper bodies do not pass these — they are set by the
callee from the 76-byte descriptor. **The descriptor layout beyond its
0x4C stride was not recovered.**

## 5. CM4↔DSP hooks (what talks to this code)

* **CCNI is the command path.** The DSP image contains the AUDIO CCNI
  message-callback machinery; file `0x322F4` initialises its memory pool
  (`0x600` = 1536 bytes, zeroed, stored at `ctx + 0x24`, with a list head
  at `ctx + 0x28`) and logs `AUDIO CCNI MSG CB malloc mem poll failed`
  on allocation failure. ANC mode commands from the CM4 (the YFY ANC
  mode setting, id 9, per the Studio-side analysis) necessarily arrive
  over this mailbox path and are dispatched into the stream/control
  functions above; the exact CCNI opcode → function dispatch table was
  **not** recovered in this pass.
* **Shared memory:** the DSP0 header and the MCU strings place a shared
  sysram window in the `0x045xxxxx` cluster (`noncached_sysram_dsp`).
  The ANC state structs themselves live at `0x04561E7C / 0x04562B30 /
  0x04562E20` — inside that cluster — so the CM4 can plausibly read ANC
  state directly from sysram. That the state was placed in sysram
  (rather than DSP-private RAM) is **inferred** from the address
  cluster; no CM4-side read of these exact addresses was verified here.
* **Timers, not interrupts, drive mode changes** on the DSP side:
  `ANC_timer`, `ANC_mic_switch_timer`, and the ramp mutex helper show
  mode/gain changes are applied from DSP timer context with ramped
  gain transitions (`RAMP_UP`/`RAMP_DOWN` first-step log strings).

## 6. Full Adapt ANC stream init — file `0x53368`

`stream_function_hw_vivid_passthru_initialize` (its own name string) is
the stream-framework initialise entry for the passthrough/full-adapt
path:

```c
/* Decompiled reconstruction — not compilable source. */
int hw_vivid_passthru_initialize_reconstructed(void)
{
    vtbl = *(void **)0x045451F0;              /* stream context vtable */
    avail = vtbl->get_buffer_size();          /* (*(code*)*vtbl)() */
    other = vtbl->field_0x10();
    log(1, 0x0601F680, 2, other, avail);
    if (*(u32 *)(0x0456C6C0 + 0x31C) == 0) {
        memset(0x04563020, 0, 0x969C);        /* 38,556-byte work buffer */
        *(u32 *)(0x0456C6C0 + 0x31C) = 0x04563020;
        if (0x969D > avail) {                 /* required > available */
            log_error("[Full Adapt ANC]Wrong buffer size",
                      "stream_function_hw_vivid_passthru_initialize", 0x196);
            return 0;
        }
    } else {
        if (*(char *)(*(u32 *)(0x0456C6C0 + 0x31C) + 5) != 0)
            log(1, 0x0601F010, 0);
    }
    fn_08067428(...); log(1, 0x0601F070, 0);
    return 1;
}
```

Facts: the full-adapt/passthrough stream needs a **38,556-byte**
(`0x969C`) zeroed work buffer at DSP RAM `0x04563020`, allocated once
(guard word at `0x0456C6C0 + 0x31C` — note: the same `0x31C` size as the
ANC state struct in §1; the two structs are related by layout, both
keyed off a 796-byte header struct). The required size it checks against
the framework's available buffer is `0x969D` (38,557 — the code compares
`required <= available` with required stored one larger than the memset
length; treat `0x969C` as the byte count and `0x969D` as the compare
constant, exactly as written).

## 7. What was NOT found (honest list)

* No static ANC coefficient table (consistent with
  `dsp-firmware-map.md`): coefficients are selected from the
  `0x06007xxx` config tables and/or computed adaptively into DSP RAM.
  The **layout of those tables** (taps/sections/Q-format) was not
  decoded — the tables live in a data view whose file-offset mapping is
  unproven, so their bytes cannot yet be extracted reliably.
* The per-frame *processing* (filtering) entry of the ANC path — see
  `anc-audio-interface.md`, which documents exactly what is known and
  what is missing for the emulator's audio interface.
* The function(s) behind the `ADAP_PT` gain log string (`0x9F2C8`) and
  the `hal_anc_set_fir_biquad_coef` name string (`0x9EE6D`): no proven
  xref in the main region. Both may be referenced from a loadable
  module or through an unproven address view.
* The CM4→DSP CCNI dispatch table for ANC commands.

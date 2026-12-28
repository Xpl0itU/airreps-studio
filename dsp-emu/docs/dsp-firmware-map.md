# AB157x DSP0 firmware — identification and map

Date: 2026-12-12. Primary sample: S865 `V310.1.865.10.CC` (unpacked image
`unpacked_V310.1.865.10_fota.bin.raw`); cross-checked against S705
`V310.1.705.59.CC` and S605 `V310.1.605.27.CC`. All offsets below are
**unpacked-image offsets** unless stated otherwise. No personal names are
used; "the maintainer" is the project owner.

## Verdict

**FOTA mover segment 0 (unpacked `0x000000–0x0A8000`, flash dst
`0x14000`, length `0xA8000`) is the DSP0 (Cadence Tensilica HiFi Mini)
firmware image.**

This corrects the label inherited from the community builder scripts
("Bootloader / FOTA mover region", firmware-analysis.md §2). Whatever
boot/FOTA-mover role region 0 has on the CM4 side, the bytes in it are a
Xtensa DSP image, not ARM code. The CM4 application is segment 1 as
previously documented.

Extracted copies (outside the repo, in the firmware corpus):
`dsp0_s865_V310.1.865.10.CC.bin`, `dsp0_s705_V310.1.705.59.CC.bin`,
`dsp0_s605_V310.1.605.27.CC.bin`, plus `dsp_segments_manifest.json`
(reproduce with `dsp-emu/tools/extract_dsp.py`).

| Image | Segment 0 SHA-256 |
|---|---|
| S865 V310.1.865.10 (CC/ULTRA/ARCADE/PATCH — identical) | `3fcca1fd8de11c17…` |
| S705 V310.1.705.59 CC | `086610e8652ce79a…` |
| S605 V310.1.605.27 CC | `92f15c29f9fb8597…` |

The four S865 community variants share one segment 0 — the DSP image is
not what the community builds patch. The 32-byte preamble at offset 0 is
byte-identical in every image in the corpus.

## Evidence

1. **No ARM code.** A Capstone ARM-Thumb linear sweep decodes 0.00
   coverage in every 64 KiB block of segment 0. (Segment 1, the CM4 app,
   is Thumb, as established previously.)
2. **Xtensa function structure throughout.** Capstone 6 Xtensa decode
   finds windowed-ABI `entry` instructions (3–16 per 64 KiB block) and
   `retw` returns (7–78 per block) in every block of segment 0 from
   `0x000000` to `0x090000`. In the CM4 region the same scan finds
   `entry` at chance level (0–2) and `retw` = 0 in every block.
3. **HiFi DSP instructions.** Segment 0 decodes include HiFi/Vectra
   boolean-register ops (e.g. `andb b4, b5, b15` at unpacked `0x40000`) —
   the HiFi audio datapath, not a generic Xtensa microcontroller build.
4. **The DSP0 build's own rodata is inside segment 0** (offsets are
   string locations in the S865 image):
   * `0x9ED6E` `[DSP0]system initialize done[%s]`
   * `0x9ED94` `project/ab157x/apps/dsp0_headset_ref_design/src/syscalls.c`
     — the DSP0 project's own syscalls, i.e. this is the dsp0 build, not
     MCU-side logging about it.
   * `0x9E446` `middleware/airoha/dspfw/port/chip/ab157x/src/dsp_upper_layer/dsp_stream_task.c`
   * `0x9EFB9` `middleware/airoha/dspfw/anc_protected/port/chip/ab157x/src/anc_control.c`
   * `0x9EE6D` `hal_anc_set_fir_biquad_coef`, `0x9F3A1` `hal_audio_anc_init…`
   * Audio-algorithm rodata deeper in the image: `LD_NR_get_FIR_COEF`
     (`0x63CC9`), `EC_PreLim_Coef_READBACK` (`0x83B6D`),
     `DaulMIC_power_Coef_READBACK` (`0x83B8B`),
     `BAND5_PreLim_Coef_READBACK` (`0x83C38`).
   The MCU-side DSP strings (CCNI errors, DSP fault dump) live in
   segment 1 by contrast, exactly as expected.
5. **Header shape.** Offset 0 decodes as an Xtensa jump and the first
   `0x48` bytes are a vector/header area shared by all corpus images.
   At `0x48` sits a table: a count-like word (`0x15` = 21), then words
   including DSP-space addresses `0x04680000`, `0x04540FF0`,
   `0x04691E70`, `0x04691F60`, `0x04691EF4` (two clusters, `0x045xxxxx`
   and `0x046xxxxx`), then from `0x68` a run of region-descriptor pairs
   stepping by `0x20000000`. This is consistent with a DSP image
   header/section+region table — the MCU firmware has matching strings
   (`DSP%d Regions Information`, `DSP%d Regions Data`) for dumping
   exactly such regions. The table's exact semantics are **not** proven;
   `dsp_emu.loader` exposes the raw words and does not invent section
   boundaries.

## Internal layout (as far as evidence goes)

* `0x00000–0x00048` — vector/header area (Xtensa).
* `0x00048–~0x00120` — header address/region table (above).
* `0x00120–0x5A80C` — main DSP image: Xtensa code (HiFi DSP + control),
  entropy ≈ 7.0.
* `0x5A80C–0x95524` — **eleven embedded Xtensa ELF shared objects**
  (next section).
* `0x95524–0x0A8000` — rodata-heavy tail (entropy dips to ≈ 6.0,
  zero-byte share ≈ 26%): the DSP0 log/assert strings and the ANC
  control strings (`0x9EF60–0x9F3A1`) live here — i.e. the ANC control
  code belongs to the main DSP image, not to one of the DSOs below.

## The eleven ELF DSOs (DSP loadable modules)

Found by the decompilation track (`work/decomp/s865-app-map.md`) and
extracted/inventoried here (`tools/extract_dsp_elfs.py`; files +
`dsp_elf_inventory.json` in the firmware corpus). All are ELF32
little-endian `ET_DYN`, `EM_XTENSA` (94), 11 sections each
(`.text .dynamic .rela.got .eh_frame .ctors .dtors .data .bss
.comment .shstrtab`), stamped `XtensaTools-14.08 clang version 10.0.1`.
These are the DSP's runtime-loadable audio libraries.

| # | Seg0 offset | Length | Identified as (evidence) |
|---|---|---|---|
| 00 | `0x5A80C` | 58,404 | unidentified (no naming strings) |
| 01 | `0x68C30` | 39,440 | unidentified |
| 02 | `0x72640` | 11,148 | unidentified |
| 03 | `0x751CC` | 6,144 | unidentified |
| 04 | `0x769CC` | 11,692 | unidentified |
| 05 | `0x79778` | 12,020 | INS + compander (`INS_Init/Prcs`, `compander_AU_SetINS_proc`, `get_LEQ_gain` log strings) |
| 06 | `0x7C66C` | 34,592 | Voice echo-cancellation family (`Voice_EC_Prcs`, `Voice_SWB_EC_Inear_Prcs`, NB/WB/SWB RX processing) |
| 07 | `0x84D8C` | 48,968 | "IGO" module logging `ff_eq_table[0..127]` (NB) and `ff_eq_table[0..255]` (WB) — an EQ-table-driven voice module |
| 08 | `0x90CD4` | 6,164 | unidentified |
| 09 | `0x924E8` | 9,360 | unidentified |
| 10 | `0x94978` | 2,988 | PEQ (`PEQ_SVN_version`, `get_PEQ_memsize`) |

Identification limits, honestly: the DSOs ship **without usable symbol
names** — there is no `.symtab`/`.dynsym` section, and the dynamic
string table is degenerate (`DT_STRSZ` = 1), so the DSP loader
evidently resolves modules without name lookup. Identities above come
only from log/format strings embedded in each object. **No DSO is
identifiable as "the ANC module"**; per the string geography, ANC
control is in the main image. ELF 07's `ff_eq_table` (128 NB / 256 WB
entries) is a real EQ table inside a voice-processing DSO — "ff" there
most plausibly denotes that module's own feed-forward EQ for call
audio; pinning the table's actual `.data` array requires disassembly
cross-references and was not done. It is **not** claimed as ANC data.

## ANC data — what was found and what was not

* The ANC **control code** is in the DSP image (`anc_control.c` in
  `dspfw/anc_protected`), including an **adaptive** path (`ADAP_PT`
  strings referencing live `iir1_current_gain_value` /
  `fir1_current_gain_value`) — the shipping ANC computes FIR/IIR gains
  at runtime rather than replaying one fixed table.
* Coefficients are **set programmatically** (`hal_anc_set_fir_biquad_coef`)
  and read back from DSP coefficient RAM (`*_Coef_READBACK` strings for
  the echo-canceller/noise-reduction blocks). **No standalone static
  ANC coefficient table was identified** in the image: there is no
  labelled/obvious float or fixed-point table that can be attributed
  to the ANC FF/FB filters with the evidence available. Anyone claiming
  to have "the ANC coefficients" from this image alone is guessing.
* The plausible persistent store for calibration/defaults is the NVDM
  segment (segment 2): it holds ~200 items in group `AB15` with binary
  payloads. Those payloads are **not yet decoded**; attributing specific
  items to ANC calibration is future work (the NVDM record format is
  documented in firmware-analysis.md §4).
* The ROFS (segment 3) contains **no** coefficient files — its 34 files
  are voice prompts/chimes plus `vpConfig.bin` and the two voice-prompt
  tables (full listing produced during this analysis).

Consequence for the ANC test lab: no variant in the lab is driven by
extracted firmware coefficients, because none were honestly extractable
(the DSO EQ table in ELF 07 is call-audio data with unproven relation
to ANC, and the ANC filters themselves are adaptive/runtime-computed).
All lab variants are labelled models. If the NVDM payloads get decoded
later, the lab's variant interface accepts an arbitrary magnitude curve,
so a firmware-derived curve can be dropped in without restructuring.

## What blocks full DSP execution (honest list)

1. **Load map unproven** — the header section table's semantics are not
   decoded, so code/data cannot yet be placed at the addresses the
   firmware expects, and the reset vector is chosen by the CM4 boot
   flow, not visible in the image alone.
2. **CM4↔DSP IPC unmodelled** — DSP0 is booted and fed by the CM4 over
   CCNI mailboxes plus shared sysram (`noncached_sysram_dsp`,
   `ccni_dsp0`). Neither the mailbox protocol nor the shared-memory
   layout is mapped.
3. **Peripheral MMIO undocumented** — codec, microphone/speaker
   front-ends (the ANC analogue path), timers: no public AB157x DSP
   register map exists, and the image alone does not prove one.
4. **HiFi AE instruction subset** — the ANC filtering runs on the HiFi
   audio-engine register file (`ee.*` operations). A partial
   interpreter that mis-executes these would produce confident garbage;
   the core therefore ships as an explicit stub
   (`dsp_emu.core.XtensaHiFiCore.step()` raises
   `UnimplementedExecution`).

## Safety note

Everything in `dsp-emu/` is static analysis and file-based simulation.
Nothing is executed on, or flashed to, real buds — and per the
maintainer's standing safety rule, nothing will be without the full
verification chain (byte-diff audit, recomputed SHA-256s, model/chip
match, rollback package). Unbounded ANC/driver gains are a real
hardware-damage vector (driver overexcursion and heating); the ANC lab
therefore treats output level as a tested safety dimension with hard
caps, not as an afterthought (see the lab README).

## Related research

Whether DSP0 can be dumped/flashed independently of the CM4 image
(routes, verification, relevance to the audio-loop companion-module
gap) is assessed in `~/workspace/research_notes/dsp-dump-flash-20261228/report.md`
(2026-12-28, research only).

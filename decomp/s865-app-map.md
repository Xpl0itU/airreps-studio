# S865 CM4 application map — V310.1.865.10 (stock CC)

Static map of the AB157x CM4 application segment, produced with capstone
(`tools/analyze_s865.py`) from the verified plaintext image
`unpacked_V310.1.865.10_fota.bin.raw`. No target code was executed.
Confidence labels: **proven** = directly decoded/verified from bytes;
**strong** = multiple independent artefacts agree; **tentative** =
single-artefact interpretation.

## Address conventions (**proven**)

| Space | Mapping |
|---|---|
| Unpacked/raw offset `X` | flash `0x08122000 + X` (community builder `BASE`) |
| CM4 app segment | raw `0x0A8000`, length `0x19D000`, flash XIP `0x081CA000–0x08367000` |
| CM4 SRAM | `0x04000000–0x04030000` (192 KiB); initial SP `0x04030000` |
| Second RAM window | `0x14200000–~0x1429A300`, also addressed via `0x042xxxxx` aliases (see scatter table) |

## Entry and startup (**proven** unless noted)

The app segment **begins with code, not a vector table**. First
instruction at `0x081CA000`: `ldr.w sp, [pc, #0xd0]` with literal
`0x04030000`. The vector table itself lives in flash at **`0x08342828`**
(raw `0x220828`), found by scanning for the reset pointer:

| Entry | Value | Note |
|---|---|---|
| [0] initial SP | `0x04030000` | matches the reset code's literal |
| [1] Reset | `0x081CA001` | segment base |
| [2] NMI | `0x040002C5` | points into SRAM (post-copy location) |
| [3] HardFault | `0x040002E9` | SRAM |
| [4..6] Mem/Bus/UsageFault | `0x040002F7 / 0x04000305 / 0x04000313` | SRAM |
| [11] SVC | `0x14202711` | second RAM window |
| [12] DebugMon | `0x04000321` | SRAM |
| [14] PendSV | `0x14202791` | second RAM window |
| [15] SysTick | `0x14202805` | second RAM window |
| [16..63] IRQ0–47 | all non-zero, 13 unique targets | default target `0x04000529` (SRAM) |

Reset path at `0x081CA000` (fully disassembled by the analysis tool):

1. `SP := 0x04030000`; `cpsid i`.
2. Chip-config block at `0xA2090000`: writes `0x110` @+0x00,
   `0x02000012` @+0x04, `0x01260125` @+0x84, unlock magic `0x1456789A`
   @+0x0C; then `0xA2090030 := 0x40`. (Module identity **tentative**:
   Airoha config/cache control.)
3. `bl 0x08266298` — cache-controller setup: keys on a version constant
   `0x00030000` (variants `0x34000/0x36000` select config words
   `0x20D/0x10D` vs `0x30D`), programs bases `0xE0180000`/`0xE0190000`
   (incl. region `0x08000100` @`0xE0190000`, end `+0x00800000`
   @+0x40). **Strong** that this is cache/flash-window setup.
4. Four words written to `0xE0181000`: `0x14200017, 0x04200000,
   0x10000023, 0x00000000` (cache region descriptors, **tentative**).
5. Inline zero of `[0x0402F000, 0x04030000)`.
6. Scatter-load via two helpers (below) — the full decoded table:

   | Op | Source | Destination range | Size |
   |---|---|---|---|
   | copy | `0x08342828` (vector table + data) | `[0x04000000, 0x040243CC)` | 0x243CC |
   | copy | `0x08366BF4` | `[0x040243CC, 0x040244DC)` | 0x110 |
   | zero | — | `[0x040244DC, 0x040286F8)` | 0x421C |
   | copy | `0x083394E0` | `[0x14200000, 0x14206D20)` | 0x6D20 |
   | copy | `0x08340200` | `[0x14206D20, 0x14208FC0)` | 0x22A0 |
   | copy | `0x083424A0` | `[0x04249340, 0x04249364)` | 0x24 |
   | copy | `0x083424C4` | `[0x0424B058, 0x0424B058)` | 0 (empty entry) |
   | copy | `0x083424C4` | `[0x04290000, 0x04290364)` | 0x364 |
   | zero | — | `[0x14208FC0, 0x14249324)` | 0x40364 |
   | zero | — | `[0x04249364, 0x0424B058)` | 0x1CF4 |
   | zero | — | `[0x0424B058, 0x0425CA70)` | 0x11A18 |
   | zero | — | `[0x04290364, 0x0429A2D8)` | 0x9F74 |

   The interleaved `0x042xxxxx`/`0x142xxxxx` ranges covering adjacent
   extents strongly suggest the two windows are aliases of one physical
   RAM (cacheable vs non-cacheable view) — **tentative**.
7. `blx 0x08266269` → pre-main at `0x08266268`: sets
   `SCB_VTOR (0xE000ED08) := 0x04000000` (the SRAM copy of the table),
   sets CPACR (`0xE000ED88`) FPU bits (`|= 0xF00000`, then `|= 0xF`),
   sets a control register bit at `SCB+0x14`. **Proven** as decoded.
8. `bx 0x08261ABD` → main entry at `0x08261ABC`: `push {r3, lr}` then a
   chain of `bl` init calls (`0x08261B58, 0x0823ACA4, 0x08262430,
   0x08262844, 0x081ECE78, 0x08266220, …`), a delay/timing call with
   `(0xC8, 0x15E)`, then platform bring-up. **Proven** as decoded;
   individual callee identities are future work.

## Startup helpers and runtime library (**proven**)

| Address | Size | Identity |
|---|---|---|
| `0x081CA180` | 16 B | `scatter_copy(src=r1, dst=r2, end=r3)` — word copy loop, ITTT-predicated |
| `0x081CA190` | 14 B | `scatter_zero(dst=r2, end=r3)` — word zero loop, ITTT-predicated |
| `0x081CA19E–~0x081CA1D0` | — | `__aeabi_dcmp*` family (ARM RTABI double compare; sign-flip + `teq` idiom) |

## Identified functions

| Address | Size | Identity | Evidence |
|---|---|---|---|
| `0x081F7E14` | 0x28 B code + 2 literals | CRC-8 (poly `0x31`, MSB-first) over `(buf, len, crc_in)`, result **bit-reversed** via the 16-byte nibble table at `0x0830F3FC`; CRC table at `0x0830F40C` | Table bytes match the generated poly-0x31 table exactly; loop + nibble-swap epilogue decoded; semantics identical to Studio's `crc8Airoha` (RACE 0x0402 page CRC) |
| `0x081E64C0` | 0x42 B | NVDM record checksum, one-section routine: `(acc, buf, len)` → updated `(even, odd)` pair, section-local even/odd indexing, per-add 8-bit truncation | Builder scripts cite this address for the checksum; disassembly matches; C reimplementation reproduces the stored checksums of **all 320** NVDM records (see `tools/test_checksum_semantics.py`) |
| `0x08263B0C` | — | Popup gate patch site | Stock bytes `73B5114C` verified byte-for-byte against the builder patch record |

## Scale (**tentative**)

Boundary scan over the whole segment: 6,056 `push {…, lr}` 16-bit
prologues + 2 `push.w`, 5,467 `pop {…, pc}`, 1,997 `bx lr`. The prologue
count is an upper bound (literal pools/data create false positives);
the true function count is in the several-thousand range (~4–6k).

## Library stamps

- Airoha BT stack: `[stack_lib_vern]2024/07/12 10:31:54 +0800`,
  `commit c17c81cf8a159fb8b5c932094b7d4c1fc921f8c5` (app+0x1633C6).
- Apple AACP plist blob carries `Copyright (c) 2007 Apple Inc.`
  (app+0x15F9D7) — payload data, not toolchain evidence.

## Mover region 0 correction (**proven**)

Region 0 (raw `0x000000–0x0A8000`, previously labelled only
"bootloader") embeds **at least 11 Xtensa ELF shared objects**
(`ET_DYN`, `EM_XTENSA` = 94, ELF32 little-endian, 11 sections each) at
raw offsets `0x5A80C, 0x68C30, 0x72640, 0x751CC, 0x769CC, 0x79778,
0x7C66C, 0x84D8C, 0x90CD4, 0x924E8, 0x94978`, each stamped
`XtensaTools-14.08 clang version 10.0.1`. These are the **DSP (HiFi)
loadable modules** (audio/ANC libraries) — the DSP firmware the
earlier analysis could not locate ships as ELF DSOs in region 0, not
inside the CM4 segment. The region's head (raw `0x0–0x5A80C`) remains
the boot/partition area.

## Compiler fingerprint — verdict

**The CM4 application was built with the ARM Compiler family
(armcc 5 / armclang 6, as shipped in Airoha's SDK). Confidence: high
for the family, low for the exact version.**

Evidence:

1. ITTT-predicated loop bodies in the startup helpers — a signature
   ARM Compiler code-generation pattern; GCC rarely emits this shape
   for these loops (and demonstrably does not here, see harness
   results).
2. The `__aeabi_dcmp*` implementation (sign-bit flip, `lsl/teq/orrs/
   mvns …, asr #21` sequence) matches ARM's RTABI runtime library
   structure; GCC's libgcc routes these through `__cmpdf2` with a
   different shape.
3. The NVDM checksum routine pushes its argument registers
   (`push {r0, r1, r2, r4–r7, lr}`) and uses the register-save area
   itself as 2-byte scratch (`strh r0, [sp, #6]`) — an ARM Compiler
   frame idiom; GCC frames locals with `sub sp, #imm`.
4. A neighbouring function returns via `ldr pc, [sp], #4`
   (`0x081E64B4`) — common in ARM Compiler output, rare from GCC.
5. Soft-float ABI throughout (doubles passed in `r0:r1`/`r2:r3`).
6. No GCC/newlib strings, no `__libc_init_array`-style startup, no
   GCC version stamp anywhere in the image.

**Consequence for byte-matching:** full-project byte-identical
recompilation from C with GCC is **not plausible** — every C candidate
in the harness differs, from byte 0–2 onward. Byte-matching is
achievable by (a) per-function **assembly** reimplementation
(demonstrated: `scatter_copy` matches 16/16), (b) the original Arm
Compiler toolchain if a licence is ever available (commercial; not
installed here), or (c) C reimplementations held to **semantic**
equivalence with ground-truth tests (demonstrated: NVDM checksum,
320/320 records). The track's working strategy is the hybrid (a)+(c),
gated by `harness.py`. The DSP modules are a separate toolchain
(Cadence Xtensa clang 10.0.1) and are out of scope for this track.

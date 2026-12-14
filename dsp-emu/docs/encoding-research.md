# Xtensa encoding research — online sources for the unidentified DSP encodings

Task DI, 2026-12-14. Commissioned before any further assumption work: find out
whether anyone has publicly documented the encodings that wall the AB1571AM
DSP (Xtensa core, Cadence HiFi Mini configuration per Airoha's own product
page). Every source below was fetched and read, not just listed. Where a
section says "searched, empty", the sources named were actually read and
contain nothing on the encoding.

Local reference points: `assumption-track.md` (assumptions A1–A4),
`xtensa-execution.md`, `census/CENSUS.md`.

## Sources read

- **xspe** (scarletnx/xspe, GPL-3.0) — a Lisp model of the Xtensa ISA built
  from the RC-2010.1 ISA manual; manual at scarletnx.github.io/manual/xspe/.
  Files read: `fp.lisp`, `mac16.lisp`, package index. Its DFPU sequence model
  explicitly follows QEMU.
- **QEMU** target/xtensa — commit f8c61370 "target/xtensa: implement FPU
  division and square root" (DFPU `fpu_ops[]` table, `fpu_helper.c`),
  `fpu_helper.c` current (FPU2000 helpers), `tests/tcg/xtensa/test_mac16.S`,
  `tests/tcg/xtensa/test_fp0_div.S` (canonical division sequence).
- **fileformats.org** Xtensa reference (Tensilica-derived, cross-checked
  against Espressif objdump) — index, base instructions, options (Code
  Density + MAC16), floating point pages.
- **LLVM** `XtensaDSPInstrInfo.td` (via OpenBSD cvsweb mirror) — MAC16
  TableGen encodings.
- **Airoha** official AB1577/AB1571 product page (via the workspace
  datasheet research) — DSP core identity and the "vivid" feature name.
- **ERNW / Insinuator** Dec 2025 Airoha RACE full disclosure + White Paper 74
  + `auracast-research/race-toolkit` (via the workspace datasheet research,
  re-checked locally 2026-12-14).
- GNU binutils Xtensa opcode tables and the NSA Ghidra Xtensa Sleigh spec —
  checked as part of the stock-map sweep (generic configuration only in both).

## 1. Density r=8 — halfword 0x824D (assumption A1)

**Searched, empty. No public documentation found.**

The halfword sits in the 16-bit density major group op0=0xD. Every public
stock map of that group assigns only two sub-opcodes:

> fileformats.org, Xtensa Options, "Code Density: 16-bit instructions":
> `mov.n at, as` = `0 s t d`; `ret.n` = `f 0 0 d`; `break.n` = `f s 2 d`;
> `nop.n` = `f 0 3 d`; `ill.n` = `f 0 6 d` — and: "The other narrow values
> of op0 (… 13 with other r fields) are not instructions."

So in stock Xtensa the r=1..14 space of op0=0xD is unassigned — it is
vendor/TIE space, and no stock semantics exist to borrow. QEMU ships no
HiFi Mini or Airoha core configuration and no overlay for this chip;
binutils' `xtensa-modules.h`, LLVM's Xtensa target, the Ghidra Sleigh spec
and xspe's density definitions all cover the same stock group only. GitHub
searches for Airoha DSP/TIE reverse engineering surfaced protocol-level
work only (see §7). ERNW's material is protocol-only (§7).

Verdict: unidentified publicly. A1's candidates and tilt are unchanged by
the research. The one structural fact gained: the whole r=1..14 range is
vendor space in every public map, so any future identification will come
from firmware evidence, not from a stock table.

## 2. Density r=9 (assumption A2)

**Searched, empty. No public documentation found.**

Same group, same sweep as §1 — QEMU, binutils, LLVM, Ghidra, xspe,
fileformats, GitHub Airoha RE, ERNW. Nothing documents an r=9 density op
in any Xtensa configuration. A2's candidates and tilt unchanged.

## 3. Trace-hook word 0x0B74A0 at RAM 0x046829E8

**Searched, empty. No public documentation found.**

Fields: op2=0, op1=0xB, r=7, s=4, t=0xA, op0=0. In the public FP tables
(fileformats.org floating point; xspe `fp.lisp`) the op1=0xB group is the
FP compare / conditional-move row and its assignments start at op2=1
(`un.s` = `1 b r s t 0`); op2=0 has no stock assignment there, and the
word matches no base-ISA row either (op1=0xB does not occur in the base
arithmetic map). It is not in QEMU's opcode tables, binutils, LLVM or
Ghidra for any public core configuration.

Verdict: unidentified publicly; consistent with a vendor TIE hook (the
"trace" characterisation is local inference from the call site, not a
documented mnemonic). Left untouched.

## 4. maddn.s / divn.s (assumption A3) — partially settled

Encodings are stock Tensilica FP (DFPU) sequence steps:

> fileformats.org, Xtensa Floating Point: `maddn.s` = `6 a r s t 0` —
> "The multiply-add step of the division and square-root sequences";
> `divn.s` = `7 a r s t 0` — "The last step of the division sequence". The
> same page explicitly lists "the exact step semantics of the division
> and square-root sequences" as **not described**.

Two public models exist, and they disagree in form but not in effect at
any site this firmware reaches:

- **QEMU** (commit f8c61370, DFPU `fpu_ops[]`): `maddn.s/.d` and
  `divn.s/.d` are `translate_nop` (as are div0/nexp01/addexp). The
  sequence's real arithmetic lives in the seed helpers:
  `mkdadj_s(env, a, b) = float32_div(b, a)` and
  `mksadj_s(v) = float32_sqrt(v)` in `fpu_helper.c`. QEMU's model is a
  sequence-level shortcut: inside a complete compiler div/sqrt sequence
  (canonical form in `tests/tcg/xtensa/test_fp0_div.S`), the intermediate
  maddn/divn steps do not affect the final result. The FPU2000 path has
  a real `fpu2k_madd_s = float32_muladd(b, c, a, 0, &fp_status)` for
  madd.s, but no maddn helper at all.
- **xspe** (`fp.lisp`): the only published per-instruction formula —
  **MADDN.S: `fr <- fr + fs * ft` (RNE, no flags)**; the index page adds
  "MADDN computes round-to-nearest-even FMA without updating FSR". This
  matches **none** of A3's three local candidates (residual
  `fr − fs·ft`, `−(fr + fs·ft)`, `fs·ft − fr`): the sign is carried by
  the operands of the sequence, not by the instruction.

Applicability limit, stated plainly: the Airoha corpus contains **no**
complete div/sqrt sequence (no div0-family seed instruction anywhere)
and every censused maddn.s result is dead at its site, so the QEMU-nop
model, the xspe formula, and all three local candidates are
indistinguishable on corpus data. xspe is a third-party model derived
from the RC-2010.1 manual plus QEMU behaviour — not a Cadence databook
for this configuration — so its formula upgrades A3's tilt leader but
does not settle the instruction.

## 5. TIE MAC word 0x601514 (A4) and sibling 0xFE860F

### 0x601514 — not a stock MAC16 encoding; stock layout tilts the selector

Fields: op2=6, op1=0, r=1, s=5, t=1, op0=4. Stock MAC16 (fileformats.org
options page; xspe `mac16.lisp`; LLVM `XtensaDSPInstrInfo.td`) puts op2=6
in the DA multiply group, where op1 ∈ 4..7 / 8..B / C..F selects
mul/mula/muls plus the half selector; op1=0 is unallocated. The stock
LDINC the local reading resembles lives elsewhere:

> xspe `mac16.lisp`: `ldinc (:rrr 8 0 ((0 2) (w 2)) ss 0 4)` — i.e.
> `ldinc mw, as` = `8 0 00ww s 0 4`, semantics
> `M[w] := mem32[a_s + 4]; a_s := a_s + 4` (load from the incremented
> address, with writeback). fileformats.org gives the same encoding.

So A4's LDINC-role semantics *shape* is corroborated by the stock op,
but the encoding is a different slot — this remains a vendor op. One
tilt: the stock layout puts the M-register selector **w at bits[13:12]**;
A4 currently reads the selector as `t&3` (bits[7:4]). At the single
reached site (0x601514) both readings select M[1], so they are
indistinguishable there; bits[13:12] is the stock-supported position to
prefer when a second site ever separates them.

### 0xFE860F — family now unified with the vivid wall (§6)

Fields: op2=0xF, op1=0xE, r=8, s=6, t=0, op0=0xF. No public stock map
assigns this space: it appears in none of the base / density / MAC16 /
FP / system tables read (fileformats, xspe, QEMU, binutils, LLVM,
Ghidra). An exact-constant web search for FE860F returned nothing.

New local-corpus finding from this task (byte-level, 2026-12-14): the
vivid module's wall instruction (§6) is the word **0xFE820F** — the same
family, differing only in the s field (2 vs 6). A byte-pattern scan
(byte0=0x0F, byte1 high nibble=8, byte2=0xFE) finds family-shaped words
across the main DSP image and DSOs 00, 01, 02, 04, 05, 06; a raw scan
overcounts (data and misaligned decodes included), but the two
instruction-boundary-confirmed sites are the kernel's 0xFE860F (s=6) and
vivid's 0xFE820F (s=2). Across candidate sites s ranges over many values
{2,3,4,5,7,8,9,10,12,14,15} while r=8 and t=0 stay constant — the shape
of **one unary vendor op with a single register operand s**. Its
semantics remain unidentified publicly; the strongest constraint is
still the local one (the op must write the register the following store
instruction uses).

## 6. The "vivid" module and its IRAM wall — module identified

**"Vivid" is Airoha's own hear-through feature.** Airoha's official
AB1577/AB1571 product page lists among the chip's audio features
"Vivid passthrough (Natural Ambient sound)" and names the DSP as the
Cadence HiFi Mini Audio Engine. So the PISPLIT DSO #00 (`hw_vivid_pt`)
is Airoha in-house transparency/passthrough code — not a third-party
library — built for the same core configuration as the main image.
(PISPLIT itself is the Xtensa position-independent loadable-module
format the firmware's HAL loader handles; no public format spec was
found.)

Consequence: the module's peculiar instruction is not a foreign ISA —
the wall word at runtime 0x04698E1B is **0xFE820F** (DSO #00 `.text`
vaddr 0x6E7B, file offset 0x6F7B in `dsp0_elf_00_at_0x5a80c.so`), i.e.
the §5 sibling family. Walls #5-sibling and #6 are one wall.

Core-identity note: Airoha's product *list* page says "HiFi 5" for the
same chip while the detail page says HiFi Mini — an inconsistency on
Airoha's own site, recorded in the workspace datasheet research. The
local census (no AE/vector instructions anywhere in the image) is
consistent with HiFi Mini; no public source supports reading any of
these words as HiFi 5 / AE instructions.

## 7. ERNW Airoha research — read, empty for encodings

ERNW's Dec 2025 disclosure (Insinuator blog, White Paper 74, and the
`auracast-research/race-toolkit` on GitHub) is the richest public Airoha
technical source, and it is entirely about the RACE protocol: packet
structure, command IDs, flash/RAM read-write primitives, FOTA behaviour,
CVE-2025-20700/20701/20702. It contains no DSP ISA, TIE, or instruction
material, and no memory map. Follow-on Airoha RE found on GitHub
(firmware parsers, RACE tooling) is likewise protocol/format-level.
Searched, empty for every encoding in this document.

## Ranked outcome

1. **A3 (maddn.s) — tilt leader replaced.** xspe's published formula
   `fr <- fr + fs * ft` (RNE, no FSR update) is the best-supported
   per-instruction candidate and replaces the local Newton-residual
   default as tilt leader. Still assumption-grade (third-party model,
   dead results at every corpus site, QEMU-nop indistinguishable).
2. **A4 (0x601514) — tilted, not changed.** LDINC-role shape corroborated
   by stock LDINC semantics; selector position tilted toward the stock
   bits[13:12] reading (indistinguishable at the one reached site).
3. **Walls #5-sibling and #6 — merged and upgraded in identification.**
   The vivid wall word is 0xFE820F, same unary vendor family as the
   kernel's 0xFE860F (r=8, t=0 constant; s = register operand). One
   unidentified op now accounts for both walls. Semantics still unknown.
4. **Module identification — settled.** Vivid = Airoha Vivid Passthrough
   (natural ambient hear-through), Airoha in-house, HiFi Mini target.
5. **Untouched by the research:** A1 (r=8), A2 (r=9), and the trace-hook
   word 0x0B74A0 — no public documentation exists in any source read;
   candidates, tilts, and fail-loud status on the verified track all
   stand as they were.

# RESULTS-IO — the two gaps before the first real audio metrics

Task IO (2026-12-27). Assumption track only; nothing here
feeds audit or D-claims; `decomp/src/` untouched; nothing
flashed. Predecessors: RESULTS-IN (export characterisation),
RESULTS-IM (genuine stream-open), RESULTS-IK / RESULTS-IL
(the A7 playbook and its gate discipline).

Standing facts (IN): export[2] (0x04694588) is the per-frame
processing export. Driven with its measured arguments
(workbuf+16, header) on the genuine stream-open state it works
802 instructions (staging copy + 64 counter increments), then
faults on the word 0x00842F at 0x04694614 (again at
0x0469461F). Just beyond sits a call8 at 0x04694625 to
0x046B6968, inside the registered IRAM region
{0x04691F60, 0x046C0000} but outside DSO #00's loaded text.
The call target computation was re-verified against the local
Ghidra Sleigh spec (xtensaMain.sinc: `rel = (inst_start & ~3)
+ (sext18 << 2) + 4` — signed PC-relative, identical to the
core's): **0x046B6968 stands**.

New crate mode: `io-item1` / `io-resume` / `io-drive` in
`decomp/tools/xtensa-rs/src/io.rs`; runner
`dsp-emu/audio-loop/run-io.ts`; raw record
`dsp-emu/audio-loop/io-a8-gates.json`.

## Item 1 — the missing code at 0x046B6968

### What was searched (exactly)

1. **The built DSP image as the harness builds it** (io-item1,
   boot-only core and genuine stream-open core): the window
   [0x046B6928, 0x046B6A68) is **all zero** in both states.
   After the genuine open, IRAM's populated ranges end at
   0x0469A958; everything from there to the region end
   0x046C0000 is zero.
2. **Every segment of the S865 DSP firmware in the corpus**:
   `dsp0_s865_V310.1.865.10.CC.bin` (sha256 3fcca1fd…, the
   ULTRA DSP image is byte-identical) — the word 0x046B6968
   occurs nowhere in it; the only aligned words in
   [0x046B0000, 0x046C0000) anywhere in the S865 images are
   two pointer constants, 0x046B042B (at XIP 0x08079908) and
   0x046B164C (at XIP 0x0801CF1C) — neither is the target.
3. **Every DSO/library the library_load mechanism can load**:
   an ELF-magic census of the whole corpus (all 76 files in
   `~/workspace/airreps/firmware/`, recursive) finds exactly
   the **same 11 DSO ELFs at the same offsets** in every S865
   image (stock, host-stock, ULTRA, arcade, popup-patched,
   v1.5.0, and the real-bud evidence dump at +0x14000). There
   is no twelfth module anywhere we hold. (S605's image has
   12 DSOs, S705's 11 — different models, not S865 loaders.)
   The 11 DSOs have no dynamic symbols (dynsym census: all
   empty) — inter-module calls cannot be symbol-resolved.
4. **The evidence dumps**: the 8 MB real-bud dump and the
   128 KB NVDM area were both searched for the target word —
   zero hits. The target word 0x046B6968 occurs in **no held
   file at all** (byte-pattern search over the full corpus).
5. **The load path itself, driven** (io-item1 call records):
   the genuine open's library_load (0x08067AE0) makes exactly
   one get_handle call (arg: ELF #00's XIP address
   0x0806E80C) and one pisplit_load call (arg: ELF #00's
   module-table entry), queueing exactly three copy
   descriptors — text 0x0806E90C→0x04691FA0 len 0x897C, data
   0x08077288→0x0456E4CC len 0x5778, param block
   0x04547A5C→0x04573C44 len 0x140 — which are precisely ELF
   #00's two PT_LOADs plus its parameter block. The load is
   **complete for ELF #00**; nothing else is queued.
6. **Resume experiment** (io-resume): a second library_load
   call on the genuine state (same empty arguments) runs 547
   instructions and faults on the wait primitive without
   reaching get_handle or pisplit_load; the queue still holds
   the first load's descriptors, the status word stays 7, the
   exports are unchanged, and the target window stays zero.
   The vivid load path is single-shot: it has no second step.
7. **Loader-cluster shape**: each of the 11 DSOs is referenced
   by exactly one l32r site in the XIP loader cluster
   (0x08052xxx–0x08059xxx, one wrapper per module; ELF #00's
   is library_load itself at 0x08067AFD). The registry at
   0x045479EC holds the module table (11 entries × 0xA8 at
   0x04550DE0); after the genuine open only ELF #00's entry
   carries load state (its text/data placements and status
   7); the other ten entries carry only their static
   descriptors (ELF pointer, text size +0x10, data size).
   The DRAM side is a bump allocator (ELF #00's data copy
   ends exactly where its param block begins, 0x04573C44).

### Loader verdict

The call is PC-relative with a link-time-fixed offset:
**target = vivid text base + 0x149C8**. In this drive the
allocator placed the vivid text first (region base + 0x40),
which is what makes the target 0x046B6968 here; on hardware
the vivid stream does not necessarily open first, and the
target moves with the base. The vivid library was therefore
linked as one member of a multi-module IRAM layout in which
a companion occupies base + 0x149C8 — 0xC04F bytes past the
end of the vivid text. **No load step in the vivid stream's
own path places it** (measured: complete single-shot load;
resume places nothing). The only code that can occupy IRAM
is the 11 DSOs, each loaded by its own stream's open through
its own wrapper; the sum of all 11 texts (+0x10 each) is
0x24CE7 against the region's 0x2E0A0, so a full multi-stream
layout fits — but **which module covers base + 0x149C8
depends on the device's stream-open order, and no held
artifact records that order or the resulting layout**.

So: the bytes for the target neighbourhood **exist nowhere
we hold as loadable content for that address** — no held
file contains code destined for it, no pointer to it exists,
and no legitimate firmware load path available to this drive
places code there. Hand-placing another DSO at the computed
address would be construction, not driving; per the brief it
was **not done**. The loader gap is named: **the companion
module's placement is performed, if at all, by a different
stream's module load in the device's full stream-open
sequence, which the single-stream DSP harness does not
reproduce and no held evidence describes.** Item 1 stops at
this measurement.

Consequence for Item 2 (pre-stated in run-io.ts before any
candidate ran): a candidate cannot be convicted for faulting
at the 0x04694625 call. Fault sites are discriminated as —
A: fault PC ∈ {0x04694614, 0x0469461F} (the word itself);
B: fault PC == 0x04694622 (the second vendor word, below);
C: any other non-return after the kernel words were passed
— gates recorded NOT EVALUABLE, blocked by this gap.

A note on the neighbour word at 0x04694622 (raw 0x42FC24,
op0=4, op2=4, op1=2): it is **not** a documented MAC16
encoding our core happens to miss. Against the xspe ISA
model's tables (mac16.lisp, [XTISA] tables 7-221..7-231):
MAC16 kind op2 values are 7/3/6/2 (AA/AD/DA/DD), UMUL exists
only in AA form, and the DA load forms with op2=4 carry
op1 ∈ {8..11} (MULA.*.LDINC). op2=4 with op1=2 is unassigned
in the documented space — the kernel window is vendor-
extended in the MAC space as well as in the op0=0xF row.
This word is outside Item 2's scope; it is site B in the
discrimination above.

## Item 2 — the kernel word, hypothesis search

### Correction first: the word as loaded is 0xFB842F

IN's "0x00842F (bytes 2F 84 00)" is the word in the
**unloaded segment**. Measured in the genuine stream-open
drive (io-drive, full assumption set — the standing harness
configuration): the byte at 0x04694616 in the loaded image
is **0xFB**, so the processor faces **0xFB842F**. The first
IO gate run keyed the A8 hook on the segment value and no
candidate ever fired (a8Execs = 0 across the board — the
runs were void and were discarded); the hook now matches
the loaded word exactly. The patch (third byte 0x00 → 0xFB)
is applied somewhere in the genuine load path — the only
writer between the segment bytes and the loaded image; in a
no-assumptions core, whose load path diverges at the boot
walls, the byte stays 0x00. Structurally the loaded word
sits in the vendor row as op0=0xF, **op2=0xF, op1=0xB** —
the FE family is op2=0xF, op1=0xE in the same row, so the
kernel word is the FE family's sibling sub-op, not an
isolated encoding. This strengthens the analogous grades
below. Nothing in IN changes: the word is unimplemented
under either value, and the fault site and the 802 count
are identical. (The second site, 0x0469461F, carries the
same loaded word: every candidate executed it, a8Execs = 2
per period.)

### Measured context at the fault (identity control)

The control drive reproduces IN exactly: every period faults
at 0x04694614 after 802 instructions (run-io.ts asserts this
of the white drive). The executed path is a straight line
from the staging loop (46 distinct PCs in the whole call):
l32i.n loads a4 from [a7+8]; slli scales an index; add.n
forms a3; then the word. Register state at the word (period
0, white): **a_s = a4 = 15, a_t = a2 = 0, a_r = a8 =
0x8F000000** (the frame constant), a3 = 0x12024, a7 = 0,
ACC = 0, M = [0, 0x100, 0, 0x0456E4C0]. The next instructions
are mul.aa.lh (a12 × a2 halves — a2 = 0), an s32i.n storing
a8, and a mactie.ldinc loading M0 from a3. Public-evidence
sweep (fresh, this task): the 0x0084xx space and the
op0=0xF / byte2=0x00 row are assigned by **no** public source
found (Xtensa ISA references, QEMU, the xspe model, the
local Ghidra Sleigh — the Sleigh decodes the row as illegal
outside the FE family); the word's r field (= 8) matches the
FE family's constant r = 8 signature in the same row. The
kernel window's other unassigned word (above) confirms the
window is vendor-extended. Candidates therefore rest on the
kernel context + the FE-row analogy, graded before running:

| candidate | semantics | grade | basis |
|---|---|---|---|
| A8a | a_r := a_s | analogous | FE-row register-move pattern; r-as-destination reading; the following s32i.n consumes a8 |
| A8b | a_r := a_t | speculative | symmetric control for A8a; no contextual reason to prefer t |
| A8c | a_r := a_s + a_t | speculative | binary-op reading of the two operand fields |
| A8d | a_r := mem32[a_s + (a_t << 2)] | speculative | load-class reading; at the site the computed address is 15 — implausible, not eliminable (the kernel's other accesses in this state also use near-zero bases) |
| A8e | a_r := ACCLO | analogous | MAC-window accumulator read (software-pipelined result fetch) |
| A8f | no operation | analogous | vendor-row marker/trace-hook precedent in the same row (A5 identity, A6) |

Falsification gates (pre-stated in run-io.ts, applied as
written): (i) ≥ 8 periods complete without fault under
white, tone and silence, with the site discrimination
above; (ii) instruction/store counts and store target sets
identical per period; (iii) IN's coupling criterion on
non-copy stores (≥ 2 distinct values AND white↔tone
divergence at ≥ 1 such store); (iv) port captures finite,
|x| ≤ 4.0. One implementation per candidate; no tuning.

### Gate outcomes

Every candidate covers both word sites and is then
convicted at gate (i) by the SAME deciding measurement —
site B. Per candidate, identical in all 8 periods of all
three drives (white, tone, silence): **807 instructions**
(802 identity + the word, mul.aa.lh, s32i.n, mactie.ldinc
and the second word), **a8Execs = 2**, fault at
**0x04694622** — the second vendor word 0x42FC24, which is
unassigned in the documented MAC16 space (Item 1 note) and
outside this search's scope. No candidate faults anywhere
else; no candidate is distinguishable from another at this
wall. Gates (ii)–(iv) are not evaluable for any candidate
(no period completes) and are recorded null in the raw
record, not as passes or failures.

| candidate | gate (i) | gates (ii)–(iv) | verdict |
|---|---|---|---|
| A8a RegS | FAIL, site B (807 insns, fault 0x04694622) | not evaluable | CONVICTED |
| A8b RegT | FAIL, site B (identical numbers) | not evaluable | CONVICTED |
| A8c RegAdd | FAIL, site B (identical numbers) | not evaluable | CONVICTED |
| A8d IndexedLoad | FAIL, site B (identical numbers) | not evaluable | CONVICTED |
| A8e AccLo | FAIL, site B (identical numbers) | not evaluable | CONVICTED |
| A8f Nop | FAIL, site B (identical numbers) | not evaluable | CONVICTED |

The identity control reproduces IN exactly (802
instructions, fault 0x04694614, every period — asserted in
run-io.ts). Raw record: `dsp-emu/audio-loop/io-a8-gates.json`.

What would reopen Item 2: a settling observation for the
vendor row's op1=0xB sub-op (hardware differential or the
vendor TIE definition), or a future tranche chartered to
search the 0x42FC24 word as well — under the present scope
the search stops where it was chartered to stop, with all
six candidates convicted on a wall that is not theirs.

## Item 3 — per-mode metrics

**Not run.** The precondition fails on both conjuncts: no
candidate survives all gates, and Item 1 leaves the drive
non-completable (even a surviving candidate would reach the
0x04694625 call, whose target no legitimate load places).
Per the brief, the deciding measurement is the result:
export[2] cannot complete a single period on any drive we
can legitimately construct — it stops at 807 instructions
on the second vendor word, and would stop at the unloaded
call target immediately beyond. The per-mode metrics
(ANC, transparency, Adaptive, conversation awareness, ENC)
remain not producible, now with both blockers measured to
their exact instructions.

## §ship-it gates

(a) **Numbers re-derived from raw files**: every figure
above was re-read from `io-a8-gates.json`,
`/tmp/io/item1.json` and `/tmp/io/resume.json` at write-up
(802/807 counts, fault PCs, a8Execs, the module-entry and
registry dumps, the corpus census counts). PASS.
(b) **Default drives field-identical to baseline**: on the
final stamped binary, `drives --assumptions default`
reproduces `baseline-stock.json` exactly — all six drive
records and the assumption exec counts identical (boot
541,424; stream_init returns 278,932; PEQ 577; gain 784;
process stop 232). The A8 machinery is inert with no
override set. PASS.
(c) **audioLoop.test.ts green**: 14/14 (vitest, this
session). PASS.
(d) **Name scrub**: the maintainer's personal name appears
in none of this task's files (grep over RESULTS-IO.md,
run-io.ts, io.rs, io-a8-gates.json, the assumption-track
addendum). PASS.
(e) **decomp/src/ untouched**: git status shows no
modification under decomp/src/ from this task (one
pre-existing working-tree modification there predates IO
and was left as found). PASS.

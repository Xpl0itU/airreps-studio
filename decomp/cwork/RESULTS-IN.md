# RESULTS-IN — Task IN: the real per-frame audio processing path

Everything in this file is **assumption-track data** (the
labelled A1–A6 set of `dsp-emu/docs/assumption-track.md`, plus
the A7 survivors of Tasks IK/IL where stated).
Assumption-relative everywhere; **no number here is audit
evidence and none feeds a D-claim or the verified track.**
Execution core: xtensa-rs (Task IA), resolved fail-closed
through `xtensa_rs_host.py`. Raw record:
`dsp-emu/audio-loop/in-exports.json`, produced by
`dsp-emu/audio-loop/run-in.ts` driving the `in-static` /
`in-drive` modes of xtensa-rs. Every number below was
re-derived from that raw file before writing.

**Headline: the per-frame path is found, and it is walled —
not by missing state, but by an instruction the core does
not implement. The process entry delegates its per-period
processing to export[2] (0x04694588) when the header+0x330
gate byte is set, calling it with (work buffer + 16, header
struct) — both facts measured at the call site. Driven with
exactly those arguments on IM's genuine stream-open state,
export[2] does real work: it copies the 64 staged words
verbatim into the work buffer and advances a counter, then
reaches its MAC kernel window and faults after 802
instructions on instruction word 0x00842F (PC 0x04694614),
which neither the verified core nor the assumption track
implements; a call8 to 0x046B6968 — code this stream's open
does not load — sits just beyond it. No export meets the
pre-stated coupling criterion (export[2] cannot complete a
period, so no coupling measurement exists for it), and the
per-mode metrics of item 3 were therefore not run. The
gain-apply thread is resolved: it is a one-word framework
message, not a signal path (§gain).**

## §characterisation — export[0..6] at 0x045451F0

Installed by the load callback (0x080679C0) on the genuine
open, reproduced from IM: [0x04692A00, 0x04693D68,
0x04694588, 0x04694210, 0x046929F8, 0x046948A8, 0x04698B20].
Static characterisation is a CFG walk with the verified
core's own decoder on the genuine core (`in-static`),
plus entry listings, a whole-image literal scan and an
l32r-reference sweep.

| # | Address | Extent | Body (measured) | Callers in the image | Role (evidence-based) |
|---|---|---|---|---|---|
| 0 | 0x04692A00 | 23 B, 9 insns | 1 callx to a framework fn with the module param struct 0x04696400; returns a computed value | stream_init (0x08067370) and fn 0x08067428 (0x080674D3), both with **no deliberate arguments** (call-log measured) | Default-parameter query (IM's slot-0 reading, confirmed dynamically) |
| 1 | 0x04693D68 | 1,190 B, 453 insns | 23 callx, 59 loads / 127 stores, **no MAC anywhere**; its 5 zero-overhead loops are small struct fills (≤8 stores, ≤2 loads); references every module param struct (0x04694A80, 0x04694AC0, 0x04696400…) | fn 0x08067428 (0x080674F2) **once, at stream-open**, with (workbuf+16, header+0x430, 5) — call-log measured | Stream-open initialisation / configuration apply. Not per-frame: its only in-image call happens inside stream_init |
| 2 | 0x04694588 | 797 B, 316 insns | **9 MAC, 6 loops** (two loop bodies contain MACs); writes URs; reads a config field at *(arg+208); direct call to 0x046B6968 | the process entry, gated on header+0x330 ≠ 0 (call site 0x08067743–0x0806774D, §drive) | **The per-period processing export** — the process entry's own delegate |
| 3 | 0x04694210 | 888 B (bounded by neighbours: export[1] ends 0x0469420E, export[2] starts 0x04694588) | entry listing shows mactie.ldinc ×3 and a mul.ad.hh inside a `loop`, a mode halfword read at *(arg2+208) with a branch to a tail shared with export[2] at 0x04694581. CFG walk undercounts (16 insns): the body embeds literal pools that decode as junk | none found (table only) | Mode-variant sibling of export[2]: same +208 mode read, same shared tail, MAC loop of its own |
| 4 | 0x046929F8 | 8 B, 3 insns | entry / l32r / retw stub | stream_init (0x08067377), immediately after export[0], no deliberate arguments | Required-work-buffer-size query: stream_init compares its return against the required 0x969D (§10.2) |
| 5 | 0x046948A8 | 132 B, 51 insns | address computation into the module param area 0x04694A80 + 1 callx; driven behaviour in §drive | none found (table only) | Module data-table fill / initialiser (driven: §drive) |
| 6 | 0x04698B20 | 31 B, 12 insns | builds a small descriptor from its argument + table 0x0469A540, 1 callx, returns an `sltu` boolean | none found (table only) | Capability / predicate shim. Not audio |

**Who consumes the table at all:** the l32r-reference sweep
finds the table base 0x045451F0 loaded at exactly six sites
— 0x080674C8 (fn 0x08067428), 0x08067545 (stream_init),
0x08067743 (the process entry), 0x080679DF and 0x08067A12
(the load callback), 0x08067C64 (unload) — **all inside the
vivid stream cluster itself**. The whole-image literal scan
agrees (the table's hits are the cluster's pools plus the
ELF's own static copy). No framework code anywhere else in
the image references the table base or any export address,
and there are **zero** DSO-internal l32r references to any
export. The framework per-period dispatcher remains
unlocated, now with a sharper statement: if it exists as CPU
code in this image, it reaches the table by a computed base,
not by any literal — or the process entry is itself the
per-period function and the "dispatcher" is the framework's
registration-table walk on the CM4/framework side. The
second export-table copy the literal scan shows at
0x0456EE80 is the prepared parameter block's static table
(the PISPLIT data copy), not a second consumer.

## §drive — the driven exports and the coupling criterion

**Plausibility test (stated in run-in.ts before driving):**
an export is driven iff (a) its body or entry listing
contains MAC16 or MAC-LDINC instructions, or (b) a
zero-overhead loop whose body both loads and stores, or
(c) it is called from the process entry's per-period path.
export[2] meets (a)+(b)+(c); export[3] meets (a);
export[5] meets (b). export[0]/[4]/[6] meet none (no MAC,
no loops, ≤12 insns); export[1] meets none (no MAC in 453
insns; loops are struct fills) and its measured call is at
stream-open, so it is characterised, not driven.

**Argument patterns** are the module's measured conventions:
p0 = (), p1 = (header struct), p2 = (work buffer + 16,
header struct). p2 is not a guess: the process entry's call
site (0x0806773A–0x0806774D) loads a4 = *(header+0x31C) (the
work-buffer pointer), sets a10 = a4 + 16 and a11 = header,
loads a5 = table[2] and callx8's it — export[2](workbuf+16,
header), gated on the byte at header+0x330. Each period of
each drive first runs the process entry on the genuine
state (all staging firmware-written, as in IM), then calls
the export. FE settings: identity (control) and A7a in
screening; 8 periods per input; inputs white-noise,
tone-1k, silence.

**Coupling criterion (brief item 2, operationalised in
run-in.ts before any drive ran):** copy-class store PCs =
the known staging copy helper [0x0468F398, 0x0468F3D0) or
any PC whose stored values are always verbatim fed-input
words in both runs; an (export, pattern, FE) drive is
input-coupled iff its non-copy stores take ≥2 distinct
values, the white-vs-tone store streams diverge at ≥1
non-copy store, per-period (instructions, storeCount) are
identical across all 8 periods of both runs with the
divergence in ≥2 periods — and the export call RETURNS in
every period. The return clause was made explicit after the
e2/p0 smoke run produced a non-returning drive
(instruction-limit, ~833k stores/period at the 5M cap; the
cap was then set to 250k): a call that never returns cannot
be the framework's per-period path. It disadvantages no
candidate — it excludes only drives that are not per-period
measurements at all.

**Measurements** (period-0 shape; all 8 periods identical
in instructions/storeCount unless noted):

| Drive | FE | Status | Insns | Stores/p | Non-copy distinct | White↔tone diverging non-copy | Coupled |
|---|---|---|---|---|---|---|---|
| e2/p2 | identity | **fault @0x04694614** | 802 | 129 | 1,025 (8 p) | 512 (8 p) | no — does not return |
| e2/p2 | a7a | **fault @0x04694614** | 802 | 129 | 770 (8 p) | 256 (8 p) | no — does not return |
| e2/p0, e2/p1 | both | instruction-limit | 250,000 | 41,664 | — | — | no — wrong-convention drives (a2 ≠ workbuf+16); the function iterates a bogus count/pointer space and never returns |
| e3/p0, e3/p1, e3/p2 | both | returned | 10 | 0 | 0 | 0 | no — exits immediately (§drive notes) |
| e5/p2 | both | returned | 1,825 | 1,304 | 1 | 0 | no — constant fill |
| e5/p0, e5/p1 | both | fault @0x00000000 | ~1,395 | 1,205 | 1 | 0 | no — wrong-convention drives (call through a null-derived pointer) |

**export[2] in detail (p2, the measured call).** Its 129
stores per period, identical shape every period: 64 at PC
0x046945C2 — the prologue loop copying the staged sample
block into the work buffer at 0x04563B00+; measured
verbatim: 64 of 64 stored values are members of the staged
word set (IM's copy-helper staging record, period 0,
identity drive). 64 at PC 0x046945D5 — an incrementing
counter (0x1C1, 0x1C2, …) written to workbuf+0x1C
(0x0456303C), input-independent. 1 stack store in the
prologue. The white↔tone divergence (64 of 64 stores at
0x046945C2 under identity; 32 of 64 under A7a, where the
process entry's own kernel had already overwritten half
the staging area with its constant word — a cross-check
that agrees with IM §coupling) is therefore **staging,
not processing**: the same passthrough class as fnB's copy
helper. After the prologue, execution enters the MAC
kernel window (mul.aa.lh at 0x04694617, mactie.ldinc at
0x0469461C) and faults at 0x04694614 on word **0x00842F**
(bytes 2F 84 00; identical word at 0x0469461F) — decoded
`ill` by the core: an unimplemented vendor-space
instruction (op0 = 0xF row) inside the kernel, on both
tracks, FE-independent (802 instructions and the same
fault PC under identity and A7a; export[2]'s body contains
no FE word). Just beyond it sits a direct call8 to
**0x046B6968**, inside the registered IRAM region but
outside DSO #00's loaded text — code this stream's open
does not load. A7b–A7d were not run for export[2]: the
fault is not an FE site, so no A7 variant can move it;
that is a measured property of the fault, not a skipped
step.

**export[3]** returns in 10 instructions with 0 stores
under every pattern and both FE settings: its mode
halfword read (at *(arg2+208)) does not select the MAC
path for any argument the module's conventions supply —
with p2, arg2 is the header struct and +208 lands in the
staging area, whose word is sample data, not the mode
value 1 its branch tests for. Its real caller state (the
struct whose +208 halfword is a mode field, and whoever
passes it) is not written by anything in the genuine open;
per the brief, that is stated with this evidence rather
than constructed.

**export[5]** (p2) returns after 1,825 instructions with
1,304 stores concentrated in the module's own data area
(store PCs 0x04694AA3/0x04694AA6 ×150 each, plus the
0x04694913–0x04694922 set ×24), exactly 1 distinct non-copy
value and zero white↔tone divergence in every period: a
constant table fill, input-independent by measurement.

## §gain — the gain-apply thread, resolved

Fn 0x0804E9BC is the framework's **generic apply/post
trampoline**, not an audio function: the l32r-reference
sweep finds **~140 call sites** across the whole XIP image
(0x08051B72 … 0x0807A0A6, including stream_init and fn
0x08067428). Its 22-instruction body packs caller registers
into a 0x30-byte stack message struct — first word the
descriptor pointer from its l32r literal 0x080B25A0 (the
stream-config table: the sample-rate list 8000…96000 and
the "strm" tag at +0x48), then the argument registers at
+4…+28 — and dispatches through the RAM framework fn
0x04681B44 via callx8. The process entry calls it **once
per period with id 111** (movi 111 at 0x080677A5, callx8 at
0x080677AB), in the tail section after the export[2] gate.

IM's descriptive divergence is thereby explained exactly:
the store at **0x0804E9D5 writes struct+24**, one of the
packed argument fields, and the process entry loads that
argument from the staged sample area — so one staged word
per period is forwarded as a message field to the RAM
dispatcher. **Its input-dependence reaches no processed
output**: no sample buffer flows through the trampoline
(it moves one word per period into a stack message), its
consumer is RAM framework code characterised by its
arguments only (the same evidence class as the PISPLIT
asynchronous engine, Task BZ), and in every drive on
record (IM and IN) the ports carry the fed input unchanged
or zeros. It is a per-period notification carrying a
sample word — plausibly a level/peak report to the
framework — not a processing path, and not a route by
which processed audio could appear.

## §metrics — item 3, not run

No export met the coupling criterion, so no per-mode table
is produced (ANC, transparency, Adaptive, conversation
awareness; ENC not attempted — the uplink stream never
opens in this drive, `harness.ts` ENC_WALL). For export[2]
specifically the blocker is not the criterion's arithmetic
but completion: the function that the firmware itself
delegates per-period processing to cannot finish one
period in the current core. Running the metric functions
over its prologue's staging copies would measure the copy,
not a mode — the fabrication the gate discipline exists to
prevent (RESULTS-IL §metrics, RESULTS-IM §metrics).

## §ship-it gates

(a) Every number above re-derived from the raw
`in-exports.json` before writing — pass. (b) Counts from
the raw file: 18 screening evaluations (2 FE × 3 exports ×
3 patterns × {white, tone, silence} drives), 0 coupled;
static characterisation over 9 functions — pass. (c)
Default behaviour unchanged: `drives` output re-verified
field-identical to `baseline-stock.json` (all six drive
outcomes and the assumption exec counts) on the final
stamped binary, and the resolver's admission gate passed
on the rebuilt binary — pass. (d) Name scrub over all
new/modified files — pass (0 matches). (e)
`emulator/audioLoop.test.ts` 14/14 — pass. No changes to
the shipped CM4 tree (`decomp/src/` untouched); nothing
flashed; all runs in the emulator only.

## §closing

Proven (assumption-track measurements, reproducible from
the raw record): the seven exports are characterised, and
the module's call conventions are measured from the
firmware's own call log and call sites, not inferred —
export[0] and export[4] are open-time queries, export[1]
is the open-time initialiser (its only call is inside
stream_init), export[5] is a constant table fill,
export[6] a predicate shim, export[3] a mode-variant
sibling that exits immediately on any state the genuine
open supplies. **The per-frame processing path is
export[2]**: it is the process entry's own gated delegate,
it takes the staged block into the work buffer, and its
kernel is a MAC window the current core cannot execute —
word 0x00842F is unimplemented on both tracks, and a call
to unloaded code at 0x046B6968 sits behind it. The
gain-apply thread is closed: a one-word framework message
per period, reaching no output.

**The observations that reopen the metrics item, in
order:** (1) the settling observation for word 0x00842F —
a hardware differential or a vendor TIE reference for this
op0=0xF-space encoding, the same evidence class that
settles A5's FE word; with it, export[2]'s kernel becomes
executable and the coupling criterion can be applied to a
completing drive. (2) Whatever loads code at 0x046B6968
(a sibling DSO's load, or a framework region this stream's
open does not trigger) — export[2] calls it from inside
the kernel window. (3) Second-order: the CM4-side AFE/mode
state that sets the header+0x330 gate byte, which would
let the process entry make the export[2] call in its real
context (the direct drives here used the call site's
measured arguments, so this changes the caller, not the
callee's inputs). Until (1) lands, the audio loop's
per-mode metrics remain blocked — now behind a located
function and a named instruction, not behind a missing
path.

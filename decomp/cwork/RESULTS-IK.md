# RESULTS-IK — Task IK: the ANC/audio optimisation loop, round 2

Everything in this file is **assumption-track data** (the
labelled A1–A6 set of `dsp-emu/docs/assumption-track.md`, plus
the A7 candidates below). Assumption-relative everywhere; **no
number here is audit evidence and none feeds a D-claim or the
verified track.** Execution core: xtensa-rs (Task IA), resolved
fail-closed through `xtensa_rs_host.py`; after every change in
this tranche the binary's default `drives` output was verified
field-identical to the pinned `dsp-emu/audio-loop/baseline-stock.json`,
including the process entry's pinned stop (232 instructions,
fault address 1). Raw records: `dsp-emu/audio-loop/ik-a7-gates.json`
and `dsp-emu/audio-loop/ik-partial-loop.json`, produced by
`dsp-emu/audio-loop/run-ik.ts` driving the `ik-process` /
`ik-handlers` modes of xtensa-rs. Every number below was
re-derived from those raw files before writing.

## §1 The wall, restated from measurement

Process entry 0x08067608, core-B recipe (boot + anc_init +
constructed ctx, exactly the pinned FN drive). At the ANC
kernel's first FE execution: a2 = a5 = 0x0456C6C0 (the ANC
header struct), a3/a4/a5-before = the three ctx port pointers
0x04572000 / 0x04571000 / 0x04570000, a6 = 1, a7 = 64, LCOUNT =
63. The loop body (0x08067650–0x0806765E) is: FE word 0xFE860F
(s=6) → `mul.ad.ll` → `s32i.n` at 0x08067656 → two A4 LDINC
words; a5 advances +8 per iteration over the header struct;
nothing but the FE word writes a6. The header struct is all
zero on core B; no special register holds an audio pointer at
the site; UR 246/247 (AE_CBEGIN0/AE_CEND0) read 0. Fresh
targeted searches (Cadence HiFi Mini ISA/TIE material, QEMU
target/xtensa, ESP32-S3 fork material) found no public source
assigning the 0xFE8s0F space — HZ's Q1 verdict stands.

## §2 Candidates, graded before running

| ID | Name | Semantics (a_s := …) | Grade |
|---|---|---|---|
| control | A5 identity | (no write) | — (pinned baseline) |
| A7a | TrackLoad | a_{s−1} | analogous |
| A7b | TrackLoadPlus4 | a_{s−1} + 4 | speculative |
| A7c | PortSweep | a_{s−3} + (63 − LCOUNT)·4 | speculative |
| A7d | WorkWindow | 0x04563020 + (s << 8), s = encoded field | speculative |
| A7e | TableLoad | mem32[a_{s−4} + (a_s << 2)] | speculative |

Eliminated before running, on measurement (recorded, not
implemented): an SR-load class (no SR holds an audio pointer
at the site) and a circular-buffer class (UR 246/247 = 0 at
the site; HiFi circular addressing binds AE coprocessor
loads/stores, not core `s32i.n` stores — HiFi 4 User's Guide
§2.4.2). A self-consistency constraint shaped the slate: any
form depending on a_s's current value breaks on iteration 2;
A7e knowingly violates it and was run as written.

Gate (ii) regions, named from the stream config BEFORE
running: port0 [0x04570000, 0x04571000), port1 [0x04571000,
0x04572000), port2 [0x04572000, 0x04573000), work buffer
[0x04563020, 0x0456C6BC), ANC header struct [0x0456C6C0,
0x0456C9E0), ANC structs A/B/C [0x04561E7C, 0x04562198) /
[0x04562E20, 0x04563020) / [0x04562B30, 0x04562CA8),
constructed ctx [0x04562800, 0x04562900), PEQ control struct
[0x045427D4, 0x04542804), ANC control struct [0x04561BD0,
0x04561C50), stack [0x045FE000, 0x04600000). Gate scope is the
strict one: ALL stores of the period count, framework and
tail stores included; the kernel-store subset is reported
descriptively only, never as the gate.

## §3 Gate outcomes (gates applied exactly as pre-stated)

**Control (A5 identity): CONVICTED at gate (i)** — fault, 232
instructions, fault address 1, 1 FE execution, 64 stores
logged before the fault. The rig reproduces the pinned wall
exactly; the experiment's measurements are trustworthy.

**A7a TrackLoad: CONVICTED at gate (ii).** Gate (i) passes:
returned, 902 instructions, 128 FE executions and 148 stores
per period, identical across all 8 periods. Gate (ii) fails:
4 of 148 stores land outside the named regions — PCs
0x0803F4A8 / 0x0803F4AA / 0x0803F558 / 0x0803F55C writing
0x04550D9C and 0x045479E4 (post-loop framework bookkeeping in
the module-table area; values 0x04549164, 1, then 0, 0).
Gates (iii)/(iv) NOT_EVALUATED. Descriptive only: all 64
kernel stores (PC 0x08067658) land in the ANC header struct,
0x0456C6C0..0x0456C8B8 step 8; raw port captures stay bounded
(max |sample| 0.256287 over 8 periods; silence run returns
902 with all-zero ports) — recorded as raw data, not gate
credit.

**A7b TrackLoadPlus4: CONVICTED at gate (ii).** Identical
shape: 902 instructions, 128 FE executions, 148 stores, the
same 4 out-of-region stores. Descriptive: kernel stores
0x0456C6C4..0x0456C8BC step 8 (header struct). Gates
(iii)/(iv) NOT_EVALUATED.

**A7c PortSweep: CONVICTED at gate (ii).** Identical shape
and the same 4 out-of-region stores. Descriptive: kernel
stores sweep port2 sequentially, 0x04572000..0x045720FC
step 4. Gates (iii)/(iv) NOT_EVALUATED.

**A7d WorkWindow: CONVICTED at gate (ii).** Identical shape
and the same 4 out-of-region stores. Descriptive: all 64
kernel stores hit the single work-buffer address 0x04563620.
Gates (iii)/(iv) NOT_EVALUATED.

**A7e TableLoad: CONVICTED at gate (i).** Fault at 235
instructions, fault address 0x3D2AAA00, after 4 FE executions
and 65 stores, on the standard white-noise probe.
Descriptive: on silence input the same candidate completes a
period (902 instructions, 128 FE executions, 148 stores) —
the table word it loads is sample-derived via the prologue
copy helper, so its value path is input-dependent. Gates
(ii)–(iv) NOT_EVALUATED.

**No candidate survives. The per-mode metrics of item 4
(ANC, transparency, Adaptive, conversation awareness, ENC)
were therefore NOT RUN: no per-mode table exists, and any
number produced under a convicted candidate would measure
the assumption, exactly the failure HZ named.** The 4
out-of-region stores that convict A7a–A7d are
candidate-independent framework bookkeeping reached by any
completing run; that observation is recorded here as an
ambiguity in the gate's region set, and per the tranche's
discipline it does NOT change any verdict — redefining the
regions after seeing the runs would be tuning. A future
attempt needs a new pre-stated gate set; that is a maintainer
decision, not this tranche's.

## §4 Partial loop — what genuinely runs today (item 5)

Drives: fresh booted core (boot + anc_init) per case, pinned
FN placements and arguments; outcome, exact word-level memory
footprint (page-diff) and control-struct after-state per case.
All swept gains within |s16| ≤ 256, conservative against the
documented host caps. Raw record: `ik-partial-loop.json`.

**PEQ handler (thunk 0x08044068) — 34 cases, all returned.**
32 field-sweep cases (phase {0,1} × enable {0,1} × band
{0..3}) with the fields carried in the descriptor (the pinned
recipe's location) and, as a second family, in the pointed
block at DESC+0: **every case is identical — 577 instructions
/ 834 cycles (the pinned baseline's 577 exactly), the same
20-word footprint, the same control-struct after-state.**
Argument probes: a null descriptor returns in 587
instructions / 849 cycles with a different footprint (writes
0x04542CF0 := 0x10000 where the recipe path writes
0x045448B0 := 0x10000) — the thunk does dereference its
argument and the null path is distinct and longer; passing
the pointed block as the descriptor reproduces the recipe
case exactly. The staged-block pointers (global struct
0x04557C9C +72/+76) read 0/0 in this state, and the
documented PEQ control struct at 0x045427D4 is never written
(no footprint address falls inside it): the measured
footprint is framework/stack bookkeeping plus the single
control word at 0x045448B0 and an MMIO-class word at
0x06010110 := 0x80000000. Finding, stated plainly: **in the
boot+anc_init constructed state the handler's
field-consuming path is not exercised by any swept field in
either location** — the §9.5 field→struct update requires
state this drive does not establish (a PEQ session /
stream-open state; the phase-1 activation pointers are null
here). What the loop can honestly measure for PEQ today is
its fixed bookkeeping cost: 577 instructions / 834 cycles,
20 words written.

**ANC-gain handler (0x0805D18C) — 15 cases, all returned.**
Vectors: all-zero, all +256, all −256, per-channel ±256.
**Every case is identical — 784 instructions / 1129 cycles
(the pinned baseline's 784 exactly), the same 28-word
footprint.** The gain values appear nowhere in the footprint;
the block pointer 0x04573000 is written into three framework
slots (0x045FEE98, 0x045FEF34, 0x045FEF6C), consistent with
the documented "forwarded unchanged" behaviour: the values
are consumed by the framework apply step beyond this drive's
observable boundary. Measurable ground truth: cost 784
instructions / 1129 cycles and the forwarding footprint.

## §5 Gates (Ship-It)

(a) All gate and handler numbers re-derived from the raw
JSON records before writing — pass. (b) Counts from raw
files: 6 gate runs × (1 standard 8-period + 1 silence) + 49
handler cases (34 PEQ + 15 gain) — pass. (c) Default
behaviour unchanged: `drives` output field-identical to
`baseline-stock.json` after the stamped rebuild; resolver
admission re-passed on both binary variants — pass.
(d) Name scrub over all new/modified files — pass (0
matches). (e) `emulator/audioLoop.test.ts` 14/14 — pass.
No changes to the shipped CM4 tree (`decomp/src/` untouched);
nothing flashed; all runs in the emulator only.

## §6 Honest closing statement

Proven (assumption-track measurements, reproducible from the
raw records): the A5 wall reproduces exactly under the
control; four of five A7 candidate semantics make the process
entry complete full frame periods with perfectly periodic
behaviour, and each keeps its 64 kernel stores inside the
named audio regions; all five candidates are nonetheless
convicted under the gates exactly as pre-stated (A7a–A7d at
gate (ii) on candidate-independent framework stores outside
the pre-named regions, A7e at gate (i)); the PEQ and
ANC-gain handlers' present-day measurable behaviour is their
fixed cost and footprint (§4). Assumption-relative and NOT
established: that any A7 semantics resembles the real FE
word — the completing candidates differ from each other only
in where the kernel's stores land, and the evidence grades
(one analogous, four speculative) are unchanged by the runs.
Not run, by the protocol: per-mode signal metrics — they
remain blocked, now behind a sharper statement than before:
the blocker is no longer only the FE word's semantics, but
also that no candidate has yet survived a pre-stated gate
set, and the PEQ handler's field path needs session state
the constructed drives do not establish.

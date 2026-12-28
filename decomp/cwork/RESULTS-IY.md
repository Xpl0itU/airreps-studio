# RESULTS-IY — export[2] past the Item-1 call, under assumption A10 only

**ASSUMPTION TRACK ONLY — every result in this file is
assumption-dependent (A10, plus the A8/A9 stacks of IP/IQ).
Nothing here feeds the verified track, the audit, or any
D-claim, and nothing here is .CUSTOM content. The
verified-track closure of RESULTS-IQ STANDS and is not
reopened by this task; IY measures whether that closure
extends past the companion call, on the labelled track
alone.**

Raw record: `dsp-emu/audio-loop/iy-results.json` (all runs,
all periods, full store streams, captures, histograms,
fault records, gate evaluations). Runner:
`dsp-emu/audio-loop/run-iy.ts` (gates pre-stated in its
header before the run). Drive mode: `iy-drive` in
`decomp/tools/xtensa-rs/src/iy.rs` (new module; the crate's
existing modes and the core are untouched — `main.rs`
gained one additive match arm, 69 insertions / 0 deletions).

## 0. Verdict

| Gate (pre-stated in run-iy.ts) | Result |
|---|---|
| (i) completion + fault hygiene | **FAIL as written** — completion sub-criterion PASS (see §3); hygiene sub-criterion FAIL on two non-vendor fault classes (§3) |
| (ii) coupling past the call | **FAIL** — 0 genuinely coupled words; 0 diverging non-copy words of any kind, both stacks, all 11 input classes (§4) |
| (iii) stability | **FAIL as written** for all 22 primary runs; deviations small and fully characterised (§5) |

**The closure extends past the call.** Under A10, export[2]
completes: 865 instructions, return value 0, the stubbed
call plus 57 further instructions executing 56 distinct
post-call PCs and 5 post-call stores to 3 targets — and
every one of those writes is input-invariant, identical
for white noise, a 1 kHz tone, silence, and three real
music excerpts alike. No §-loop metrics are earned; none
are reported. §4 gives the measured paragraph.

## 1. Assumption A10 (registered before any run)

Registered in `dsp-emu/docs/assumption-track.md` (commit
e8999d3d) before the first iy-drive execution. The Item-1
call at 0x04694625 (decoded on the genuine loaded image:
`call8`, target 0x046B6968 = vivid base + 0x149C8 — the
runner throws if a run decodes anything else) is stubbed
through the core's own call-stub facility, registered only
for that target and only around the export call: return to
caller, write no memory, change no register except leaving
the call8 return slot a10 at the value the caller placed
there. The stub does not model window rotation (stated in
the register entry).

**A10b was checked and NOT registered.** Its chartered
precondition — post-call code demonstrably testing the
return slot as a status — was checked against the post-call
disassembly: a10 is consumed as a multiplicand at
0x04694640 (`mull a4, a10, a4`), never tested. Measured
corroboration from the runs: the caller's a10 at the call
is a period offset (0, 64, 128, …, 448 across periods
0–7, identical for every input and both stacks — 176
stubbed calls recorded), i.e. an index the caller itself
maintains, not a status it awaits.

## 2. Recipe, validation, inputs

Recipe is IQ's, extended (run-iy.ts header): genuine
stream-open state; per period the process entry runs first
(A5 recipe in the primary configuration), then export[2] is
called directly with its measured arguments (workbuf+16,
header); the stub replaces IQ's `stop_pc`. Stacks: A8a+A9a
and A8f+A9a (IQ's primaries). Captures per period: IQ's
store stream + WB/HDR/STACKWIN regions, plus the DSO data
region diff across the export call (new in IY) and a
per-PC execution histogram.

**Recipe validation PASS:** for both stacks × {white,
tone, silence}, IQ's recorded period-0 store stream is an
exact prefix of IY's period-0 store stream, and ≥ 1 stubbed
call is recorded in every period of every primary run.
(Periods ≥ 1 are not prefix-checked by design: period 0's
completed call changes the state they start from.)

**Inputs (11 classes):** the 8 FN corpus probes (white,
tone-1k, pink, sweep, level-step, onset, speech-synth,
silence) plus 3 real-audio excerpts converted by
`dsp-emu/audio-loop/iy-real-audio.py` (deterministic:
ffmpeg decode to mono 48 kHz f32; excerpt = loudest
4800-sample window among non-overlapping windows in the
first 10 s; gained to −20 dBFS RMS; a fixed-offset excerpt
was rejected after one source's 1.0–1.1 s window measured
RMS exactly 0). Sources (Cat Gallery preview renders of
Kevin MacLeod's "Easy Lemon", held locally; measurement
inputs only): `01-easy-lemon-SHIPPED.mp3` (mix, excerpt at
sample 254400, source SHA-256 dd742262…), `r7-loop-main.wav`
(loop, excerpt at 254400, SHA-256 2da1cb46…),
`r8-stem-uke1.mp3` (ukulele stem; full manifest with all
hashes and gains embedded in iy-results.json).

**Control (A10 off, A8a+A9a, white/tone/silence):** the
call executes into the zero-filled target and faults at
0x046B6968 after 809 instructions (`illegal`, the core's
documented faulting stub at that address) — the stub, and
only the stub, is what carries execution past the call.

## 3. Gate (i) — completion PASS, hygiene FAIL, decomposed

Completion, primary configuration:

| Stack | Periods returned | Notes |
|---|---|---|
| A8f+A9a | **88 / 88** (11 inputs × 8) | 865 instructions in 77 periods, 863 in 11 (§5) |
| A8a+A9a | **11 / 88** | period 0 of every input returns (865); periods 1–7 fault (below) |

So export[2] completes at least one full period under the
stub on both stacks — in fact every period-0 run and every
A8f period. Return value 0 in all completing periods.

Fault hygiene, as pre-stated (every fault in every A10 run
at a PC in ip-census.json's 30 undecodable-class sites):
**FAIL**, on 109 faulting periods in exactly two classes,
neither of them a vendor word:

1. **A8a, periods 1–7 (77 periods):** `bus` fault,
   "read from unmapped address 0x0F1CAC18", recorded pc 0,
   at instruction 810 — one instruction past the stubbed
   call (the post-call instruction at 0x04694628 executes;
   the next step faults with pc 0, i.e. control was handed
   a target of 0). Period 0 completes on identical inputs,
   so this is state the completed period-0 call leaves
   behind interacting with A8a's reading of the kernel
   word; under A8f the same periods complete. The address
   0x0F1CAC18 shares its low half with the remainder's own
   computed constant 0x8F1CAC00 (§4) — noted as a
   correspondence, not a mechanism proof. Which state word
   carries the bad target is not pinned; the gate-(ii)
   accounting below covers these periods' executed stores
   regardless.
2. **Secondary A7a configuration (32 periods, §6):**
   `usage` fault, "unaligned 4-byte load at 0x6", recorded
   at the call-site pc. Proven stub-independent: identical
   with A10 off and with either stub scope. Its executed-PC
   set is a strict subset of the primary's prefix (the A9
   site is never reached), its 130 stores equal the
   primary's pre-call stores, and decode of the call site
   on that same core still yields call8 → 0x046B6968
   (recorded in the run header): the A7a-completed process
   entry (902 instructions, never store-censused) leaves
   state — memory and/or registers — under which the
   export path faults at that step. The exact state word
   is not pinned.

No fault in any A10 run is at an undecodable vendor word;
equally, the gate as pre-stated does not pass, and it is
reported as FAIL.

## 4. Gate (ii) — FAIL: no coupling past the call (or anywhere)

Method: IQ's, extended past the call (run-iy.ts header) —
the union of all word addresses export[2] writes in any
compared run (store stream + data-region diff), staging-
copy spans excluded by the rotation-aware construction,
passthrough = verbatim fed words of both runs (run-iq's
corrected encodeWord), silence as the null.

**Result, both primary stacks: 0 diverging non-copy words
— not "0 genuine after exclusions", 0 candidates at all.**
0 sub-word store divergences. The DSO data region diff is
0 words in every period of every run. The full written set
therefore has one value per word across white noise, tone,
pink, sweep, level-step, onset, speech-synth, silence, and
all three real excerpts.

The post-call remainder's complete writing (period 0,
identical in all 22 primary runs; the same set recurs in
every completing period):

| Writer PC | Target | Value(s) |
|---|---|---|
| 0x04694649 | stackwin 0x045FEFD0 | 0x04565904 |
| 0x0469464F | wb+0x18 (0x04563038) | 0x8F1CB400 |
| 0x04694658 | wb+0x18 (0x04563038) | 0x8F1CAC00 (final) |
| 0x04694851 | wb+0x13EC (0x0456440C) | halfword 1 |
| 0x046948A1 | wb+0x13EC (0x0456440C) | halfword 0 |

Five stores: a stack-window pointer, two writes of the
0x8F-family constant pattern (the same family IL measured
in the kernel: arithmetic on addresses/constants, here
0x8F1CAC00), and a flag byte set then cleared in the
epilogue. No sample, no filtered value, no state that any
input can reach.

**The measured paragraph (closure past the call):**
export[2]'s never-executed remainder, run under the
minimum labelled stub for its absent companion, is 57
instructions on the taken path (56 distinct post-call PCs,
reaching the body's own retw at its end, 0x046948A3) whose
entire observable effect is the five input-invariant
stores above; combined with IQ's prefix result, export[2]
as driven on the genuine stream-open state contains no
input-coupled processing on either side of the companion
call — before it (IQ) or after it (IY) — for synthetic
probes and real music alike, so the audio loop's measured
closure extends past the call, and the only unexecuted
remainder left in the body is the branch around
0x046946A8 (the 0x428C14 vendor word), which no driven
state on either configuration took and which this task
does not assume.

## 5. Gate (iii) — FAIL as written for the primary runs

Per run: instruction counts constant across periods AND
store target sets identical up to the copy rotation.

- **A8f+A9a (11 runs):** all fail on one period each —
  period 5 of every input executes 863 instructions
  instead of 865 (a period-index effect, identical for
  every input: a 2-instruction branch difference in the
  remainder's sixth pass). Target-set symmetric difference
  ≤ 3 in every run.
- **A8a+A9a (11 runs):** all fail on the §3 class-1 fault
  path (periods 1–7 at 810 instructions vs period 0's
  865); target-set symmetric difference ≤ 3.
- **Secondary (4 runs):** pass, trivially — the identical
  fault at 807 instructions in all 8 periods.

## 6. Secondary configuration (A7a process recipe)

Per the brief's "under A7a + A8/A9 stacks as in IP/IQ",
and IP/IQ's own recipe having in fact run the process
entry under A5, both configurations were driven (stated
in run-iy.ts). Secondary: process entry under FeSemantics
A7a (it completes, 902 instructions — IL's result), stub
registered for the whole period, inputs white/tone/
silence/real-lemon-mix. The process entry never calls the
companion (processStubCalls = 0 in all periods — its
export[2] gate stays closed on this state, as IM found),
and the direct export call faults per §3 class 2 before
reaching the A9 site. The post-call verdict therefore
rests on the primary configuration; the secondary agrees
with it everywhere the two overlap (identical pre-call
store streams) and diverges only in the fault above,
which is a process-state artefact, not a post-call
measurement.

## 7. Stub-influence analysis

Gate (ii) failed, so no metrics exist for the stub to
have manufactured; the analysis the brief asks for is
therefore short and complete. The stub's possible
influence channels were: (a) the a10 value it leaves —
measured: the caller's own period offset (§1), consumed
by the `mull` at 0x04694640 into arithmetic whose stored
results are the input-invariant constants of §4; the
a10:=0 sensitivity variant was built into the drive but
not run, because there is no coupled quantity for it to
bound; (b) the memory it does not write — a real
companion could write state the remainder reads; the
remainder's taken path reads none that any input
influences (its stores are constants under 11 input
classes), but a companion writing DIFFERENT state could
in principle route the remainder into its unexecuted
branch (§4) — that is precisely the reopening observation
the closure already names (companion bytes at vivid base
+ 0x149C8), unchanged by this task; (c) completion itself
is stub-dependent by construction (control, §2) and is
claimed as nothing more.

## 8. What this does not decide

- The verified-track closure (RESULTS-IQ) stands
  untouched; IY is assumption-track data about code past
  a stubbed call to an absent module.
- The branch around 0x046946A8 (word 0x428C14) remains
  unexecuted under every driven state; nothing here
  assumes it.
- Per-mode metrics (ANC / transparency / Adaptive /
  conversation awareness) remain unproduced, for IQ's two
  measured reasons; IY adds a third measured fact: the
  completable remainder past the call holds no processed
  output either. Reopening still needs, in order: the
  device's stream-open order / companion bytes, or a
  vendor TIE definition / hardware differential — both
  outside the no-hardware-evidence rule.
- ENC was not attempted (the uplink never opens).

## §gates

(a) Default-track non-interference: with the final binary,
`drives --assumptions default` reproduces every field of
`baseline-stock.json`'s drives record exactly (the binary
additionally emits 4 metadata fields — assumptions,
assumptionExecCounts, digestA, digestB — that the FN-era
baseline does not record; they are produced by HEAD code
this task did not touch: `git diff` on the crate is
`iy.rs` (new) + `main.rs` +69/−0, additive only).
(b) Standing audio gate: `emulator/audioLoop.test.ts`
14/14 PASS, re-run after all IY changes.
(c) Verified-track files untouched: no changes under
`emulator/`, `decomp/src/`, or the TS DSP core; the ledger
is untouched by this task (git status scoped to IY's
files: `dsp-emu/docs/assumption-track.md`,
`dsp-emu/audio-loop/{run-iy.ts, iy-real-audio.py,
iy-results.json}`, `decomp/tools/xtensa-rs/src/{iy.rs,
main.rs}`, this file).
(d) Name scrub: 0 matches for the maintainer's personal
name across all IY files.
(e) Boundary: A10 is default-off (a stub exists only
inside an `iy-drive` invocation that asks for it); the
register entry, the runner header, this file, and
iy-results.json all carry the assumption-track label.

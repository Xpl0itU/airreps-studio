# RESULTS-IQ — the audio hunt's final measurement round

Task IQ (2026-12-28). Assumption track only; nothing here
feeds audit or D-claims; `decomp/src/` untouched by this
task; nothing flashed. Predecessors: RESULTS-IP (census,
the stacked search, the gate-(ii) rotation measurement, the
corrected gate-(iii) record), RESULTS-IO Item 1 (the loader
verdict), RESULTS-IN (export characterisation, the coupling
criterion), RESULTS-IK §4 (the partial loop). Machinery:
crate mode `iq-drive` in `decomp/tools/xtensa-rs/src/iq.rs`;
runner `dsp-emu/audio-loop/run-iq.ts`; raw record
`dsp-emu/audio-loop/iq-results.json`.

**Headline: Part 1 passes for all 12 stacks — under the
corrected, rotation-aware criterion, gate (ii) was measuring
the function's own buffer placement, not instability. Part 2
fails for both primary stacks: after a full kernel period,
the contents of every word export[2] itself writes are
identical for white noise, a 1 kHz tone and silence. The
kernel's executed prefix leaves no processed output in its
buffers at all — its one kernel store is an input-independent
pointer constant — and every white↔tone difference anywhere
in the captured work buffer, header and stack window is a
verbatim fed word in the staging/history area. Per the
charter, the hunt closes: no per-mode metrics, and the
closing statement below is the deliverable.**

## Part 1 — gate (ii) re-evaluated from IP's raw data

Criterion (chartered before this analysis, applied as
written): store target sets are stable iff identical across
periods up to the measured rotation — period p's
staging-copy destination block (PC 0x046945C2's targets)
translated back to period 0's base, with bases B_0 =
0x04563B00 and B_p = 0x04563400 + 0x100·(p−1) for p ≥ 1; any
target not explained by identity-or-rotation is unexplained
and fails the run. No new drives: the evaluation runs over
`ip-stacked-gates.json`'s recorded store streams.

The rotation formula itself was verified against the raw
data first, per stack, per drive, per period: the copy PC's
distinct targets are **exactly** the 64 word addresses
[B_p, B_p + 0x100) in all 36 runs (12 stacks × white / tone
/ silence), no exceptions. Under the correction, every
period's target set has 67 members (64 translated copy
targets + the kernel store + the counter + the stack slot),
instruction counts (808) and store counts (130) are constant
in every period, and the unexplained count is **0 in every
period of every run**:

| Stack | white | tone | silence | Corrected gate (ii) |
|---|---|---|---|---|
| a8a+a9a | 0 unexplained | 0 | 0 | **PASS** |
| a8a+a9b | 0 | 0 | 0 | **PASS** |
| a8b+a9a | 0 | 0 | 0 | **PASS** |
| a8b+a9b | 0 | 0 | 0 | **PASS** |
| a8c+a9a | 0 | 0 | 0 | **PASS** |
| a8c+a9b | 0 | 0 | 0 | **PASS** |
| a8d+a9a | 0 | 0 | 0 | **PASS** |
| a8d+a9b | 0 | 0 | 0 | **PASS** |
| a8e+a9a | 0 | 0 | 0 | **PASS** |
| a8e+a9b | 0 | 0 | 0 | **PASS** |
| a8f+a9a | 0 | 0 | 0 | **PASS** |
| a8f+a9b | 0 | 0 | 0 | **PASS** |

So IP's gate-(ii) convictions were an artefact of the
criterion as chartered there, exactly as IP's own deciding
measurement showed (the per-period difference confined to
the copy destinations, identical across stacks): export[2]'s
executed prefix **is** period-stable, modulo a buffer
rotation the function performs by design. Combined with
IP's gates (i) and (iv), which all 12 stacks passed, the
only IP gate still standing against any stack is gate (iii)
— the coupling question, which Part 2 now measures on buffer
contents rather than on the store stream.

## Part 2 — buffer-content coupling (the un-run measurement)

Drives: export[2] call-truncated (IP's `stop_pc` handling;
the Item-1 call is never executed) on the genuine
stream-open state, stacks **A8a+A9a** and **A8f+A9a** (the
charter's primaries; they agree on every measurement below,
so no further stacks were driven), × {white noise, 1 kHz
tone, silence} × 8 periods. After each period the crate
captures the full work-buffer region [0x04563020, +0x969D),
the header region [0x0456C6C0, +0x500) and a stack window
[0x045FEFD0, +0x10). Recipe validation: each iq-drive's
store stream is **identical to IP's recorded store stream**
for the same stack/input, period by period (asserted in
run-iq.ts) — the capture machinery did not change the drive.

The kernel-written region K, derived from
`ip-stacked-gates.json` (every non-copy store target in any
run), is exactly three addresses:

| Address | Region | Writer |
|---|---|---|
| 0x04563030 | workbuf+0x10 | kernel store, PC 0x0469461C |
| 0x0456303C | workbuf+0x1C | counter, PC 0x046945D5 |
| 0x045FEFD4 | stackwin+4 | prologue pointer store, PC 0x046945A7 |

None lies in any period's copy span, so no exclusion
applies. **Divergence map on K: empty.** In all 8 periods,
under both stacks, the captured contents are:

| Slot | white | tone | silence |
|---|---|---|---|
| wb+0x10 (a8a+a9a) | 0x04563400 | 0x04563400 | 0x04563400 |
| wb+0x10 (a8f+a9a) | 0x04564330 | 0x04564330 | 0x04564330 |
| wb+0x1C (both stacks) | 0x40·p | 0x40·p | 0x40·p |
| stackwin+4 (both stacks) | 0x04563C00 | 0x04563C00 | 0x04563C00 |

The kernel slot holds the stack's run-constant pointer (the
same values IP measured in the store stream), the counter
counts periods, the stack slot holds a fixed pointer.
Silence meets the pre-stated null expectation exactly:
input-independent on all of K. **Zero diverging words on K,
zero genuine coupling, for either stack.**

Full-region context (recorded beside the criterion, same
passthrough classification): outside the copy spans, white
and tone diverge at 2,304 captured words per stack —
**2,304 of 2,304 are fed-verbatim passthrough pairs**
(white value a verbatim fed word of the white run, tone
value likewise), silence is 0 at every one, and the count
grows by exactly 64 per period (64, 128, …, 512 distinct
offsets over the run: header +0x0…, workbuf +0x3E0..+0xBDC).
That is the staging/history area retaining each period's
fed block — the process entry's input staging, visible in
the buffers precisely because it is copied, not processed.
There is **no** white↔tone divergence anywhere in the
captured regions, outside the copy spans, that is not a
verbatim fed word. The A8d stacks' gate-(iii) divergence in
IP is consistent with this picture and classified by the
same test: a fed word read by the assumption's own indexed
load into the wb+0x10 pointer slot — passthrough by
construction, at a bookkeeping store, not processing.

**Part 2 verdict: FAIL for both primary stacks.** The store
stream was not hiding the output: in the whole of
export[2] that any legitimately constructed drive can
execute, the kernel transforms no sample. Its MAC window
runs (808 instructions, both vendor words passed under the
stacks), but the only word it writes from that window is a
pointer it writes identically for every input — the
sample-transforming work, if this function performs it in
this configuration at all, sits at or behind the Item-1
call and in whatever the call sets up, none of which a
legitimate drive reaches.

## Part 3 — disposition: the hunt closes

Part 1 passes and Part 2 fails, so under the charter no
per-mode table is produced (ANC, transparency, Adaptive,
conversation awareness; ENC not attempted — the uplink
stream never opens, `harness.ts` ENC_WALL). The measured
statement of what the audio loop can and cannot produce
today:

**It can produce, and has:**
- The **cost axis**, pinned in `baseline-stock.json` and
  reproduced field-identically by this task's final binary:
  boot 541,424 instructions; stream_init returns in
  278,932; PEQ handler 577 instructions / 834 cycles;
  ANC-gain handler 784 / 1,129; process entry stops at 232.
- **Handler behaviour** (RESULTS-IK §4): the PEQ handler's
  fixed bookkeeping footprint (20 words; its field-consuming
  path is not exercised in the boot+anc_init state) and the
  ANC-gain handler's forwarding footprint (28 words; gains
  consumed beyond the drive's observable boundary) — the
  loop's honest handler ground truth.
- **export[2]'s executed prefix, fully characterised**: it
  executes its whole legitimately-reachable length (808
  instructions) under 12 stacked assumption pairs, is
  period-stable under the corrected gate, passes the output
  sanity gate, stages each period's fed block into a
  rotating work-buffer block, advances its counter — and
  writes exactly one kernel word, an input-independent
  pointer. Its buffer contents after a period are now
  measured, not inferred (this task).

**It cannot produce:** any per-mode signal metric. Two
independent, separately measured reasons: (1) export[2]
cannot complete a period — the call at 0x04694625 targets
vivid text base + 0x149C8, which no legitimate load places
(RESULTS-IO Item 1); (2) within the completable prefix,
there is no processed output to measure — the coupling
question is answered negatively on store values (IP) and
now on buffer contents (this task), for every stack tried.
Running the FN metric functions over the staging copies or
the history area would measure the feeder, not a mode.

**Reopening observations, in order:**
1. **The device's stream-open order — which companion
   module a real multi-stream open places at vivid text
   base + 0x149C8, and the bytes that belong there**
   (RESULTS-IO Item 1). With the target populated by a
   legitimate load, export[2] completes a period for the
   first time; the coupling criterion can then be applied
   to a completing drive, and a future charter can
   pre-state the rotation-aware stability gate in the
   measured form Part 1 supplies.
2. **A vendor TIE definition, or a hardware differential,
   for the vendor row** — the A5 FE word, A8's op1=0xB
   sub-op (0xFB842F) and A9's MAC slot (0x42FC24). This
   converts the stacked assumptions (A8a/A8f and A9a
   analogous-grade, the rest speculative) into evidence and
   settles which stack, if any, is the silicon's semantics;
   it does not by itself give export[2] a completing drive.

Until observation 1 exists, the per-mode metrics remain not
producible — now behind a measured 2-word path, a convicted
12-stack search whose stability conviction this round
reversed on the data, a buffer-content measurement with an
empty divergence map, and one named missing module.

## §ship-it gates

(a) **Numbers re-derived from raw files**: Part 1's
verdicts, the rotation verification, K's membership and
Part 2's divergence maps and slot contents were all
re-read from `ip-stacked-gates.json` and `iq-results.json`
at write-up (808/130 per period, 67-member corrected sets,
0 unexplained ×36 runs; 0 K divergences; 2,304/2,304
passthrough; the slot value table). PASS.
(b) **Default drives field-identical to baseline**: on the
final binary, `drives --assumptions default` reproduces
`baseline-stock.json` exactly — all six drive records, the
assumption set and the exec counts (4/3/1/0/1/2/10); the
resolver's admission gate passed on this binary during the
run-iq runs. The iq-drive mode and the A9 machinery are
inert with no override set. PASS.
(c) **audioLoop.test.ts green**: 14/14 (vitest, this
session). PASS.
(d) **Name scrub**: the maintainer's personal name appears
in none of this task's files (grep over RESULTS-IQ.md,
run-iq.ts, iq.rs, iq-results.json). PASS.
(e) **decomp/src/ untouched**: this task modified nothing
under decomp/src/ (git status shows only another tranche's
pre-existing working-tree modifications there, left as
found). PASS.

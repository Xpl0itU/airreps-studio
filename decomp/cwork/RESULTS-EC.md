# Task EC — C-conversion tranche 11: the genuine-divergence class first, then named near-closures, then coverage-partial steering

Date: 2026-12-15. Tree: fork `main` at c658650 (EA+EB integration).
Baseline: 286 C-byte + 441 C-semantic + 215 asm + 57 unattempted
= 999, +4 labelled out-of-census C-semantic.
Standard: relaxed behavioural equivalence on the emulator
differential runner; no assembly as a resting state; every
promotion individually verified on a fresh run; every stay
carries a mechanism or a named unblock.

Tooling built this tranche: `cwork/tools/trace_ec.py`, an
event-recording twin of the production directed runner
(identical construction: ITSTATE guard, window-callee
abstraction, call_model / env_advance). It records the full
in-window PC sequence and an observable event stream —
(callee, r0–r3) at each abstraction, writes outside the
stack/flash windows, the return value — for original and
candidate, and diffs the streams. Traces are preserved at
`cwork/trace-ec-0x082204f0-std6.json` and
`cwork/trace-ec-0x0830603e-std30.json`. Tranche runner:
`cwork/tools/verify_ec.py` (loads verify_ea's chain, adds
the registrations below). Staging: `cwork/tools/stage_ec.py`.

## 1. The genuine-divergence class (brief item 1)

The class is CLOSED as a class: all three records are the
Task DP cap-artefact mechanism, with a newly measured
overhead source. No candidate was wrong; no render was
wrong; no further harness defect was found. EA's framing
of 0x082204f0 ("the candidate spins ~2049 iterations in
its entry loop where the original completes ~25k
instructions, i.e. a genuinely divergent loop behaviour")
is REFUTED by the trace evidence below: the 2,049-iteration
loop is the gen_dp candidate's fixed `_frame` zeroing
prologue (the render zeroes its 2,048-byte frame array
byte-by-byte at entry, ≈10k instructions of pure candidate
overhead on every run), not function behaviour.

### 1b. 0x082204f0 (std case 6) and 0x0830603e (std case 30) — mechanism proven

First-divergence traces at cap 300,000 on the exact
seeded inputs the standard corpus builds for the failing
cases:

- 0x082204f0 case 6: the original returns in 26,386
  instructions; the candidate returns in 40,521 — against
  the 40,000 standard cap. A fresh raised-cap comparison
  on the regenerated inputs is IDENTICAL (compare =
  None). Event streams: 8 events each; the only
  difference is r3 at one call — a caller-saved leftover
  register the AAPCS-observable comparison does not gate.
  Candidate hot PCs: the frame-zero prologue (blob
  offsets 0x16–0x20, 2,049 visits; 0x9E ×2,048). The
  original's real hot loop is its own accumulation loop
  at 0x08220658 (1,927 trips).
- 0x0830603e case 30: the candidate returns at 42,961
  instructions (> 40,000 cap); the two event streams are
  FULLY IDENTICAL (2,506 events, no divergence); the
  raised-cap final-state comparison is identical. The
  candidate's hot loop is again the frame-zero prologue.

Remedy, at the indicted level (the DP/DW precedent: case
set and comparison unchanged, cap raised and declared):
both records are registered in verify_ec.py's STD_CAPS
at 3,000,000, the same value DW used for the two
walk-shaped records. Interim evidence at cap 300,000:
0x082204f0's first non-returning case moved from 6 to 30
and 0x0830603e's from 30 to 54 — the signature of a
cap-boundary population, not of divergence (a divergent
candidate fails at the same case at every cap). Both
records stay asm (coverage-partial, 33/42 and 53/69 at
their best recorded coverage) with the mechanism and the
raised cap declared in their ledger reasons. The
300,000-cap adjudications are recorded in
adjudication-ec.json; the 3M-cap re-adjudications were
launched this tranche but did not finish inside its
window on the contended box (section 3) — completing
them is the named next step, and no verdict in this
report depends on them: the mechanism rests on the
traces and the raised-cap single-case comparisons
above, which are complete.

### 1a. 0x08289b0c (generic case 107) — same mechanism, analytic + trace evidence

The original's hot loop (traced at caps 20,000 and
60,000; hot PCs 0x08289D30–0x08289D62, visits scaling
linearly with the cap) iterates an index up to the
seeded halfword [obj+2] of its r3 object. On generic
case 107's scratch pattern that halfword is 0x3000, so
the original needs ≈12,288 iterations × ~27 instructions
≈ 330k instructions — just over the 300,000 directed cap
once the candidate's fixed overhead (section 1 header)
is added. EA's adjudication is the other half of the
proof: at cap 300,000 the original completes case 107
and the candidate does not. The record is registered in
verify_ec.py's directed CAPS at 600,000 (covering the
measured original count plus the candidate overhead
ratio proven in section 1b); its raised-cap
re-adjudication was launched this tranche but did not
finish inside its window (section 3), so the record
stays asm (coverage-partial 43/60) on EA's adjudication
plus this mechanism evidence, with completing the
raised-cap run as the named next step. The three records' shared lesson is recorded
for the programme: the directed/standard caps sit inside
the completion envelope of data-driven loops whose trip
counts come from seeded object fields; per-record cap
registration, not candidate suspicion, is the remedy.

## 2. Near-closures (brief item 2)

### 0x082f50a0 — PROMOTED (47/47)

Gate analysis from the listing: the function is a
two-segment ring-buffer memcpy (no callees). Segment-1
length L = [r3+4] − [r1]; its Duff device runs when
L < r2 with pair count ip = L>>1 after the odd byte and
r8 = ip − 1. Block 0x082F50F0 is taken iff r8 == 0
⟺ L ∈ {2, 3}; block 0x082F5398 is taken iff the
remainder switch decrements r6 from r8−1 to exactly −1
⟺ ip ∈ 2..8 ⟺ L ∈ {4..17}. The seeded corpora never
form a small positive L (the cursor and end words are
independent seeded values). The bespoke corpus
(verify_ec.py `cases_082f50a0`) builds the ring in
scratch with controlled L ∈ {0, 1, 2, 3, 4, 5, 16, 17,
18, 40}: fresh adjudication — standard PASS, generic
8+5, bespoke 10/10, coverage 47/47. Promoted.

### 0x08297810 — PROMOTED (49/49)

Root cause of the callback-block miss found in the EA
bespoke builder, proven by trace: the callback variable
(literal at 0x082978F0) and the ==3-path gate variable
(literal at 0x0829796A) resolve to the SAME RAM word
0x14241A28 — one shared literal-pool entry. EA's `mk()`
built a single pokes dict with both keys, so the gate
value (0) silently overwrote the callback pointer
(STUB|1); a trace of EA case 41003 on the original
visits the callback block 0x082978F6 zero times. The EC
builder (v2) installs the pointer value in the aliased
word — on the ctr==3 route the same word is read first
as the gate (nonzero test) and then as the callback
pointer, so the pointer satisfies both — and adds the
phase-2 length-overflow case for block 0x082979A4
(ctr = 8, buf[0] = 1, length byte 10 ⇒ r5 = 14 > ctr).
Fresh adjudication under the declared environment
model: standard PASS, generic 24+17, bespoke 10/10,
coverage 49/49. Promoted.

### 0x0824c12c — stays (25/166), corpus built and run

The named 17-case TBH dispatch corpus was built
(verify_ec.py `cases_0824c12c`): a1 swept 0..0x10 plus
0x11 and 0xFF, × three callee treatments (pure
abstraction, all-zero returns, object returns) over
patterned pointer-rich objects = 57 bespoke cases,
zero failures; standard PASS (128/128), generic
148+96 clean. Coverage moved only 19/166 → 25/166: the
dispatch is reached on every index, but the case
bodies exit through shared early gates on the seeded
state before their deep blocks. Named unblock:
per-case entry-gate analysis (name each case body's
first gate and form it), one case family at a time.

## 3. Coverage-partial batch (brief item 3)

Population: coverage-partial asm records not adjudicated
in EA and not named in items 1–2, smallest first (43
records, sizes 604–716+). Fresh individual adjudications
were run in that order; each completed entry is in
adjudication-ec.json and staged (promotion only at full
coverage with all corpora clean; otherwise a refreshed
stay reason composed from the run). Completed this
tranche: 0x082d9840 (standard PASS, generic 148+96,
33/50 — stays) and 0x082b3600 (standard PASS, generic
148+96, 25/49 — stays). The remaining batch records
were not reached: this tranche's wall time was consumed
by the item-1 traces and by
multi-hundred-thousand-instruction runs on a contended
1.5-CPU box shared with other work (single
adjudications ran 6–35 minutes of wall time at roughly
a fifth of a CPU each; the 3M-cap standard corpora are
the most expensive runs the programme has used). They
carry their prior reasons unchanged and remain the
smallest-first queue for the next tranche, in the order
listed in section 5.

## 4. Totals

Promotions this tranche: 2 (0x082f50a0, 0x08297810),
both C-semantic.

- Record accounting (the ledger is the record):
  286 C-byte + 443 C-semantic + 213 asm + 57 unattempted
  = 999.
- Raw form counts agree: +2 C-semantic, −2 asm against
  the EA+EB baseline; no other record changed form. The
  only other staged changes are stay-reason texts on
  records adjudicated fresh this tranche.
- Out-of-census: +4 labelled C-semantic, unchanged.

## 5. Remainder by class (named next steps)

- Cap-boundary class: CLOSED as a defect class. The
  remedy (per-record cap registration in verify_ec.py:
  STD_CAPS 3,000,000 for 0x082204f0 / 0x0830603e, CAPS
  600,000 for 0x08289b0c) is the standing pattern for
  data-driven-loop records; expect further members in
  the coverage-partial population and adjudicate them
  at raised caps from the start.
- Coverage-partial steering queue (smallest first):
  the 41 un-reached batch records of section 3, then
  the rest of the ~150-record coverage-partial class,
  then 0x0824c12c's per-case gate analysis.
- Justified stays unchanged (caller-frame fragments,
  non-returning fatal paths, the FP-protocol signature
  0x08305330, the async poll loop, the throughput stay
  0x0827a380, 0x08252600 at 58/158, 0x0828fb28's TBH
  corpus).
- Out of this tranche's scope, unchanged: S705/S605
  promotion tranches, the boot-region remainder (97
  asm), the 7 hook functions, the 9 Task U holds, the
  3 Xtensa MagicPairing C modules, CM audit leftovers.

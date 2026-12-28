# RESULTS-IP — the vendor wall's full extent, and one stacked search

Task IP (2026-12-28). Assumption track only; nothing here
feeds audit or D-claims; `decomp/src/` untouched by this
task; nothing flashed. Predecessors: RESULTS-IO (A8 search,
Item 1 loader verdict), RESULTS-IN (export characterisation
and the coupling criterion), `dsp-emu/docs/assumption-track.md`
(A7/A8 sections), `dsp-emu/docs/dsp-control-parameters.md`
§10.

**Headline: the wall on export[2]'s executed path is
exactly 2 distinct undecodable words (3 sites), so the
stacked search ran — all 12 stacks pass both vendor words
and reach the Item-1 call site in every period of every
drive, and all 12 are convicted at gate (ii): the store
target sets rotate per period because the function's own
staging-copy destination block moves, a property identical
across every stack and independent of both assumption
layers. No stack survives; the per-mode metrics are not
run, and the observation that reopens them is the Item-1
one.** Machinery: crate modes `ip-census` / `ip-drive` in
`decomp/tools/xtensa-rs/src/ip.rs`; runner
`dsp-emu/audio-loop/run-ip.ts`; raw records
`dsp-emu/audio-loop/ip-census.json` and
`dsp-emu/audio-loop/ip-stacked-gates.json`.

## Part 1 — the census (the wall's measured size)

Method, stated once. All raw words are read from the
**loaded** image in the genuine stream-open core
(`drives::stream_path`) — never from the unloaded segment
(the RESULTS-IO byte-patching lesson: the word at
0x04694614 is 0xFB842F as loaded, 0x00842F in the segment).
Decodes are the core's own (`decode_at`), with the standing
assumption set on, as the genuine core runs. Classes:
`undecodable-ill` (op0=0xF row, no A8 override in the census
core), `undecodable-unassigned` (a slot the decoder leaves
nameless — the unassigned MAC16 space), `undecodable-dens`,
and vendor classes for words that decode only under a
standing assumption (A1/A2 density, A4 mactie.ldinc, A5 FE).
Two enumerations per region: a **CFG walk** (seeded at the
exports, following fallthrough, in-region branch targets and
in-region direct-call targets — one stated deviation from
IN's characterisation walk, which did not follow call
targets; a census should miss less) and a **linear sweep**
(step by decoded size, resync +2 on a bad word) as
cross-check. The **executed path** is measured, not walked:
export[2] driven by the IN/IO recipe under identity and
under A8a (8 periods each), the per-period PC histograms
unioned with the fault PCs, every PC up to the call site
decoded; the drives store nothing into the DSO text
(measured: 0 text stores in both drives), so the census
core's text is the drives' text.

### The executed path (exact)

Identity drive reproduces IN/IO: fault at 0x04694614 after
802 instructions per period (6,416 over 8). A8a drive: fault
at 0x04694622 after 807 per period (6,456 over 8). Union:
53 PCs in [export[2], call site]. The bad-class sites among
them:

| Address | Raw (loaded) | Class |
|---|---|---|
| 0x04694614 | 0xFB842F | undecodable-ill (A8's word) |
| 0x0469461C | 0x624314 | vendor-A4 (mactie.ldinc, covered) |
| 0x0469461F | 0xFB842F | undecodable-ill (A8's word) |
| 0x04694622 | 0x42FC24 | undecodable-unassigned (A9's word) |

**Distinct undecodable words on the executed path to the
Item-1 call site: 2 (0xFB842F, 0x42FC24); sites: 3.**
The Part-2 branch criterion (≤ 4) is met.

### export[2]'s full body (797 B, walk: 316 visited — IN's count exactly)

38 bad-class sites: 13 undecodable-ill, 15
undecodable-unassigned, 8 vendor-A4, 2 vendor-A1.
**Distinct undecodable values: 26; undecodable sites: 28.**
On-path sites are the four above; the rest, in address
order (raw, class): 0x046946A2 0x408A14 A4 · 0x046946A8
0x428C14 unassigned · 0x046946B0 0x408A14 A4 · 0x0469474C
0x408414 A4 · 0x0469474F 0x2C831F ill · 0x04694757 0xFD321F
ill · 0x0469475D 0xC43504 unassigned · 0x04694765 0x620204
A4 · 0x04694782 0x300334 unassigned · 0x04694785 0x601A14
A4 · 0x0469479C 0x601414 A4 · 0x0469479F 0x030214
unassigned · 0x046947A8 0x2D3682 unassigned · 0x046947AB
0xD72263 unassigned · 0x046947B0 0x7C3122 unassigned ·
0x046947D6 0xCBFC24 unassigned · 0x046947E2 0x000004
unassigned · 0x046947E5 0x000000 ill · 0x046947E8 0x000000
ill · 0x046947FD 0xFBADCF ill · 0x04694800 0xEDFC24
unassigned · 0x04694804 0x6C9E0F ill · 0x04694807 0x76D4E3
unassigned · 0x04694808 0x8076D4 unassigned · 0x0469480F
0xBBCDCF ill · 0x04694813 0x8F2DF4 unassigned · 0x04694815
0x9E1F8F ill · 0x04694816 0x6C9E1F ill · 0x0469481C
0xA287FF ill · 0x04694822 0x51FEFF ill · 0x04694825
0xFC2470 unassigned · 0x04694828 0x624414 A4 · 0x04694851
0x46822D A1 · 0x04694882 0x66822D A1.

Two honesty bounds on this table. First, it is an **upper
bound**: the walk's tail demonstrably desyncs — the sites
at 0x04694807 and 0x04694808 overlap (two decodes starting
one byte apart cannot both be instructions), and the zero
words at 0x046947E5/0x046947E8 are data the walk stepped
into (literal pools / embedded tables in the body's
extent). Sites in the coherent kernel region (through
~0x0469479C, where mactie.ldinc primes and MAC-slot words
interleave in the pattern the executed window shows) are
plausibly real code; tail sites past the desync are
recorded as walked, not vouched for. Second, the sweep
cross-check disagrees in the expected direction: 313
visited, 25 undecodable sites, 23 distinct values — a
sweep desyncs differently, not better. One pattern worth
naming: the 0x42FC24 slot shape (op0=4, op2=4, op1=2)
recurs at 0x046946A8 (0x428C14), 0x046947D6 (0xCBFC24) and
0x04694800 (0xEDFC24) in this body — word 2's vendor slot
is a family, not an isolated encoding, wherever those
sites are real.

### The whole vivid DSO text ([0x04691FA0, +0x897C), the loaded text copy)

Walk (union over all seven export seeds): 860 visited,
40 bad-class sites — the body's 38 plus two in export[3]:
0x0469422C 0x32FC24 unassigned (the same op2=4/op1=2 MAC
slot) and 0x04694232 0x3A113F ill. **Distinct undecodable
values: 28; undecodable sites: 30.** Vendor classes across
the DSO walk: A4 ×8, A1 ×2, no A5/A2 sites visited.
Sweep cross-check: 13,702 visited, 1,618 bad-class sites,
**1,347 undecodable sites / 998 distinct values** — the
sweep decodes every aligned offset in 35 KB of text
including its literal pools and data, so it is an upper
bound of the opposite kind; the walk covers only code
reachable from the seven exports (a lower bound — code
entered only through register-indirect calls or the
framework is not walked). The DSO's true undecodable count
lies between 30 and 1,347 sites; the number the search
turned on — the executed path's 2 — is trace-measured and
exact.

## Part 2 — the stacked search (ran: 2 ≤ 4; 12 stacks ≤ 12)

Word 1 keeps its chartered A8 set (six candidates, graded
in RESULTS-IO; all six pass both word-1 sites and reach
word 2, so all six are the layer-1 survivors). Word 2's A9
set, graded **before running** in the crate's
`assumptions.rs`: **a9a UMUL.DA.LH.LDINC** (analogous: the
word is the documented muls.da.hh.ldinc encoding 0x4FFC24
with op1 in the rows' UMUL slot — the row completed with
its own kind for that slot, suffix lh from op1&3, the
.ldinc load op2=4 carries in every documented row;
executed by the core's existing MAC16 machinery with
exactly the MacInfo the decoder builds for a documented
word of this shape) and **a9b Nop** (analogous: the
vendor-word no-op precedent, A5/A6/A8f). Eliminated before
running, on the documented slot assignments: signed MUL in
this slot (MUL is op1 4..=7 in every row), MULS in this
slot (op1 12..=15; the kernel's own muls word uses 15),
LDINC-only (no documented op performs the load without the
multiply), register-move (the op0=4 row has no move
member). Stacks: 6 × 2 = **12**, at the pre-stated cap.

**Item-1 handling, stated before the runs:** the period is
stopped **at** the call site 0x04694625 (crate `stop_pc`;
the call is never executed — IO Item 1 proved no
legitimate load places its target). A period ending stopped
at the call has passed every vendor word on the path;
faulting at the call cannot occur and cannot convict. All
gates are evaluated on the call-truncated period — the
whole of export[2] any legitimately constructed drive can
execute. Gates (pre-stated in run-ip.ts, applied as
written): (i) ≥ 8 periods without fault at any vendor word
under white, tone and silence; (ii) instruction counts,
store counts **and store target sets** identical per
period; (iii) IN's coupling criterion on non-copy stores
(≥ 2 distinct values AND white↔tone divergence at ≥ 1);
(iv) port captures finite, |x| ≤ 4.0. One implementation
per candidate; no tuning. The identity control reproduces
IN/IO exactly (fault at word 1, 802 instructions, every
period — asserted in run-ip.ts before any stack ran).

### Outcomes — all 12 stacks convicted at gate (ii)

Every stack, every drive, every period: **808
instructions, 130 stores, status stopped at the call site,
a8Execs = 2, a9Execs = 1** — gate (i) **passes for all
12** (A9a's ldinc load, from a12, faults nowhere; the two
layers are indistinguishable in counts). Gate (iv) passes
for all 12 (max |port| = 0.256287 ≤ 4.0, all finite).

Gate (ii) **fails for all 12**, on one deciding
measurement: instruction counts and store counts are
identical per period everywhere, but the store target sets
are not — the staging copy's (PC 0x046945C2) destination
block rotates per period: bases 0x04563B00 (period 0),
then 0x04563400, 0x04563500, 0x04563600, 0x04563700,
0x04563800, 0x04563900, 0x04563A00 (periods 1–7). Verified
across every stack and drive: the per-period target-set
difference against period 0 is confined **exactly** to
those copy destinations — every other target (67 per
period, including the counter block and the kernel store)
is stable. The rotation is the function's own per-period
buffer placement, identical under all 12 stacks and
independent of both layers' choices; no candidate in this
search can change it, and none was tuned to try. Gate (ii)
as chartered requires identical target sets, so it
convicts as written. (A rotation-aware stability criterion
would have to be pre-stated in a future charter; it is not
applied retroactively here.)

Gate (iii), for the record: **false for ten stacks** — 528
non-copy stores per run (the counter's 64, the prologue
pointer store, the kernel store, × 8 periods), 513–514
distinct values, **0** white↔tone diverging stores. The
kernel store (PC 0x0469461C → workbuf+0x10, 0x04563030)
carries a run-constant value under every layer-1 candidate
(A8a 0x04563400, A8b 0x00000004, A8c 0x04563404, A8e 0,
A8f 0x04564330) — input-independent in every case.
**True for the two A8d stacks**: 7 diverging non-copy
stores, all at that kernel store, periods 1–7, white
0xFCDA79FC vs tone 0x10137980 (period 0 agrees at 0) —
A8d's indexed load (mem32[a4 + (a2 << 2)], a2 = 0) reads a
word that is a verbatim fed word of the run (membership in
both fed sets verified), and it lands in the workbuf
pointer slot. That is a genuine value divergence at a
bookkeeping store, recorded as measured; it does not
rescue the A8d stacks, which gate (ii) convicts on the
same rotation as the rest.

| Stack | (i) | (ii) | (iii) | (iv) | Verdict |
|---|---|---|---|---|---|
| a8a+a9a, a8a+a9b | pass | FAIL (rotation) | fail (0 div) | pass | CONVICTED |
| a8b+a9a, a8b+a9b | pass | FAIL (rotation) | fail (0 div) | pass | CONVICTED |
| a8c+a9a, a8c+a9b | pass | FAIL (rotation) | fail (0 div) | pass | CONVICTED |
| a8d+a9a, a8d+a9b | pass | FAIL (rotation) | pass (7 div) | pass | CONVICTED |
| a8e+a9a, a8e+a9b | pass | FAIL (rotation) | fail (0 div) | pass | CONVICTED |
| a8f+a9a, a8f+a9b | pass | FAIL (rotation) | fail (0 div) | pass | CONVICTED |

### Disclosure — gate (iii)'s first evaluation was defective, and is superseded

This runner's first full evaluation reported gate (iii) as
**true for all 12 stacks** (512 diverging stores). That was
an artefact of the fed-set construction, inherited verbatim
from run-io.ts (where gate (iii) was never reached, every
candidate having been convicted at gate (i)): two defects,
both in `fedWords`/`encodeWord` — (1) `probeByName(...)
.samples` is a Float32Array and `TypedArray.map` coerces
the callback's returns to float32, so encoded words above
2²⁴ lost their low bits and almost no stored word could
match the fed set; (2) `Math.round` rounds half toward
+infinity where the crate's feeder rounds half away from
zero, and exactly one white sample in 512 sits on a tie
(fed word 0xFFB85802). Together they kept the staging-copy
PC out of the copy class, and its 512 staging stores —
white↔tone different by construction — manufactured the
pass: precisely the staging-vs-processing confusion IN's
criterion exists to prevent. Both defects are corrected in
run-ip.ts (Array.from before mapping; the drive's own
rounding), the stacks were re-run end to end under the
corrected evaluator, and the table above is the corrected
record (it agrees exactly with an independent offline
re-evaluation of the first run's raw drives). **No verdict
depends on the correction**: gate (ii) convicts every
stack under either evaluation. Whether IN's own coupling
evaluations were exposed to defect (1) is not re-audited
here; IN's export[2] verdict rested on its return clause,
not on the copy classification.

## Part 3 — metrics: not run; the closing measurement

No stack survives all gates, so no per-mode table is
produced (ANC, transparency, Adaptive, conversation
awareness; ENC not attempted — the uplink never opens,
`harness.ts` ENC_WALL). What this task adds to the wall's
measurement: the vendor words on the path are **passable**
— under every one of 12 stacked assumption pairs,
export[2] executes its full legitimately-reachable length
(808 instructions) and arrives at the call. The blockers
that remain are not vendor words: a stability criterion
that the function's own buffer rotation fails as written,
and behind it the call itself.

**The single observation that reopens the metrics item:
the device's stream-open order — which companion module a
real multi-stream open places at vivid text base +
0x149C8 (the Item-1 call target), and with it the bytes
that belong there.** With the target populated by a
legitimate load, export[2] could complete a period for the
first time, the coupling criterion could be applied to a
completing drive, and any future charter could also
pre-state a rotation-aware stability gate against a
function that demonstrably rotates its copy destination by
design. Until that observation exists, the per-mode
metrics remain not producible — now behind a measured
2-word path, a convicted 12-stack search, and a named
missing module, not behind an unmeasured wall.

## §ship-it gates

(a) **Numbers re-derived from raw files**: every figure
above was re-read from `ip-census.json` and
`ip-stacked-gates.json` at write-up (316/860 visited, the
site tables, 802/807 control counts, 808/130 per period,
the rotation bases, the gate-(iii) distinct/diverging
counts, the A8d divergence detail). PASS.
(b) **Default drives field-identical to baseline**: on the
final binary, `drives --assumptions default` reproduces
`baseline-stock.json` exactly — all six drive records, the
assumption exec counts (4/3/1/0/1/2/10) and the assumption
set identical; the resolver's admission gate also passed on
this binary during the run-ip runs. The A9 machinery, the
`stop_pc` support and the census/drive modes are inert
with no override set. PASS.
(c) **audioLoop.test.ts green**: 14/14 (vitest, this
session). PASS.
(d) **Name scrub**: the maintainer's personal name appears
in none of this task's files (grep over RESULTS-IP.md,
run-ip.ts, ip.rs, the assumption-track addendum,
ip-census.json, ip-stacked-gates.json). PASS.
(e) **decomp/src/ untouched**: this task modified nothing
under decomp/src/ (git status shows only another tranche's
pre-existing working-tree modifications there, left as
found). PASS.

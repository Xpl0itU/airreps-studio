# RESULTS-HY — cross-row fold for 0x081ca76c's last block

Date: 2026-12-27. Base: fork main a970bdb7 (checkpoint
c834de0d). S865 census at start: **7,237 in C of 11,228
active (64.5%)**, 422 dissolved.

## 0. Headline

**0x081ca76c is PROMOTED to C-semantic — 46 comparable,
0 failures, blocks 13/13 (full).** Route A, the
cross-row fold: the candidate's descent floor and the
original's span floor both drop to 0x081ca5f6, the head
of the shared pack tail inside the sibling row
0x081ca518's span, so both sides execute the tail's
real blocks. The three Task HX underflow cases
(hx-uf-min / hx-uf-edge / hx-uf-deep) — fault-skips
under every previous form — become comparable and
pass; comparable rises 43 → 46 over the HX standing
and the last uncovered block, 0x081ca8c8, is covered.
Post-merge census: **7,238 in C of 11,228 active
(64.5%)**. The sibling row's standing is untouched.

## 1. Route choice

Two routes were named (RESULTS-HX §1/§4):

- **Route A — cross-row fold.** Widen this record's
  declared unit to include the pack tail at
  0x081ca5f6, on both sides: the candidate renders the
  tail as internal blocks (the HT fold machinery's
  descent already handles shared tails inside a unit;
  the only new fact is that the tail's blocks belong
  to a sibling census row's extent), and the original
  executes the same bytes in place under HW's
  entry-offset span. Per-record declarations only;
  no runner change.
- **Route B — stack-saved-return completion.** A new
  completion model in the pair runner (resume an
  out-of-span *branch* at the stack-saved return
  address). A general runner change with a general
  soundness burden, for one record's block.

**Route A chosen**: it reuses two mechanisms already
proven on this very record (HT's fold, HW's span),
changes nothing in the daemon or the completion
model, and its soundness rests on facts checkable
statically (§2). Route B remains unbuilt; nothing in
this record needs it once the fold is admitted.

The GY-rule question — may a unit span two census
rows' extents? — is answered the way the brief framed
it: a unit proof converts only the row it adjudicates.
0x081ca518 stands promoted on its own Task HT proof
(46 comparable, 15/15); HY's proof exercising the
shared tail changes nothing on that row, and the
payload carries no entry for it.

## 2. The change

**Candidate** (tools/hy_gen.py →
cwork/hy-gen/sim/fn_081ca76c__081ca76c.c): Task HT's
folded unit (entry 0x081ca76c, helper 0x081ca8da
folded, unit span 464) regenerated with the gen_band
descent floor lowered 0x081ca6b4 → 0x081ca5f6. HT's
fold gates A–F re-checked on the widened unit
(ht_gen.check_gates: no refusal; Sim sp-delta fixed
point assigns every block). The render delta vs the
ht-gen candidate is exactly the widening and nothing
else:

- eight blocks added: the tail blocks 0x081ca5f6,
  0x081ca5fa, 0x081ca608, 0x081ca610, 0x081ca614,
  0x081ca64c, 0x081ca67c, plus 0x081ca750 (the tail
  head's `bgt.w` successor, split out of the old
  block 0x081ca74c by the new leader — a pure label
  split, no code change);
- the unit's two exits into the tail, previously
  rendered as plain returns, become internal gotos:
  block 0x081ca8c8's ending (`b #0x81ca5f6` at
  0x081ca8d2) and the division loop's pack arm
  (`bhi.w #0x81ca5f6` at 0x081ca894 — a second tail
  entry the old form also modelled as a conditional
  return; on it the tail is entered with r4 > 0 and
  takes the 0x081ca750 normal-pack arm);
- the tail's pop {r4,r5,r6,pc} exits render as frame
  restores + return at the same frame slots as the
  unit's own pop exits — both entries push
  {r4,r5,r6,lr}, so the tail returns through the live
  entry's stacked LR exactly as on hardware.

**Original span** (cwork/tools/ft_formed.py):
UNIT_LO_RECORDS[0x081CA76C] lowered 0x081ca6b4 →
0x081ca5f6. The candidate side is not widened (HW's
deliberate asymmetry stands).

**Guards, re-verified for the widened span** (HW §1's
two): the declared-callees set for the record is
still empty (`_callees_for` derives from the
entry-anchored blob map, independent of the floor;
checked directly), and the widened region contains
no call instruction — the tail is pure
branch/shift/pop code (checked over the widened
descent and over the sibling's own descent), so no
abstraction decision changes except the span-edge
completion the feature removes. ext_calls is empty
on both the old and the widened descent.

## 3. Regression (run BEFORE the target record)

HW's four controls re-adjudicated under the HY chain
(hm_run, population-hw-controls.json →
hy-controls-raw.json), after the UNIT_LO change and
with the hy-gen candidate in the tree — none of the
four is a UNIT_LO or hy-gen record, so all run under
unchanged declarations by construction:

| record | standing of record | HY re-run |
|---|---|---|
| 0x081ca518 (HT fold promotion) | C-semantic, 46 comparable, 15/15 | **identical** |
| 0x0824cec0 (HM item 3) | coverage-partial, 30 comparable, 3/8 | **identical** |
| 0x08342dd8 (ENTRY_LR, he-gen prior) | C-semantic, 36 comparable, 5/5 | **identical** |
| 0x08342ea8 (ENTRY_LR, he-gen prior) | C-semantic, 36 comparable, 5/5 | **identical** |

"Identical" is field-exact (verdict, comparable,
fail_detail, blocks covered/total/uncovered) against
hw-controls-raw.json — hy_gates.py (a2).

## 4. Adjudication (daemon only, hm_run configuration)

Population: population-hy.json's row (cross-row-fold
candidate cwork/hy-gen/sim/fn_081ca76c__081ca76c.c,
gcc13@-Os, adjudicated span 464 over census 348; the
11 Task HX DIRECTED_REGS cases ride the ladder as
before). Raw: hy-raw.json.

**Verdict: PROMOTE C-semantic — 46 comparable,
0 failures, blocks 13/13, uncovered set empty.**
Case accounting vs the HX standing: the 43 previously
comparable cases all pass again; the 3 hx-uf-* cases
change from original-side fault-skip
(UC_ERR_INSN_INVALID) to **pass** — the original now
executes block 0x081ca8c8, branches into the tail,
packs the gradual-underflow result and returns
through the stacked LR, and the candidate's rendered
tail produces the identical exit state. No case
fails; the joint solver has nothing left to diagnose
(joint_diag empty). The coverage denominator is the
chain's own plain-descent count (13 caller-region
blocks), unchanged by the widening — the tail blocks
are internal to the proof, as the fold region's
blocks were for Task HT.

Payload: adjudication-hy.json — the single PROMOTE
entry, size correction census span 348 → adjudicated
464 (Task HT's unit span, the span of record since
HT). Source staged: src/app/081c/app_fn_081ca76c.c.
**Post-merge census: 7,238 in C of 11,228 active
(64.5%).**

## 5. §gates (Ship-It)

(a) **Headers vs raw:** the single promotion's staged
header figures re-derived from hy-raw.json —
46 formed cases, block coverage 13/13 — and the
payload's formed figures equal the raw's (100% of
promotions; the sample rule is ≥10%) —
hy_gates.py (a): PASS. Regression controls
field-exact vs their HW standings — (a2): PASS.
(b) **Counts re-derived:** payload = 1 PROMOTE entry;
ledger fraction re-derived from the ledger itself:
7,237 C of 11,228 active pre-merge, 7,238 projected
post-merge — hy_gates.py (b): PASS.
(c) **Staged sources syntax-checked as a set:** the
staged source and the candidate source of record both
pass `arm-none-eabi-gcc -fsyntax-only
-mcpu=cortex-m4 -mthumb` — hy_gates.py (c): PASS.
(d) **Name-scrub:** zero matches across all HY
artefacts (payload, RESULTS, raws, report, population,
hy_*.py tools, ft_formed.py, both sources) —
hy_gates.py (d): PASS.
(e) **Confinement:** `build_segment.py --model 865
--baseline custom` with the staged source in the
tree: `"confinement_pass": true`. The parent's
post-merge rebuild is the check of record.
**Daemon discipline:** all adjudication ran on the
wired ae2run daemon via hm_run (HW's rebuilt,
GV-admitted binary — HY changes no daemon code);
Python ran only as generation/static analysis.

## 6. What remains

The FP-cluster family is closed outright: 0x081ca518
converted by HT, 0x081ca76c converted here, the two
helper rows (0x081ca6f4, 0x081ca8da) standing as
family-internal continuations under the GY unit rule.
Route B (stack-saved-return completion) stays
unbuilt and is no longer needed by any known record:
the one shape that motivated it is discharged by the
fold. The other 362 below-entry census members
(RESULTS-HW §3) carry no action — each would be
declared and re-adjudicated individually, candidate
first, if a future fold ever makes its truncation
bite; the widened-floor guard for any future
UNIT_LO declaration is the one HW recorded (empty
declared-callees set over the widened span, checked
before adjudicating — re-run here for the new floor).

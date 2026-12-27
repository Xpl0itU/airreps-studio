# RESULTS-HW — entry-offset (extent-anchored) original span for the pair runner

Date: 2026-12-27. Base: fork main cd5d9aed (checkpoint
06a37ab9). S865 census: **7,237 in C of 11,228 active
(64.5%)**, 422 dissolved — unchanged by this task (the
single payload entry is a STAY restatement).

## 0. Headline

Task HT's named follow-on is built: the formed chain's
pair runner now supports an **entry-offset original
span** — a declared per-record extent floor (`lo`)
below the entry, so the original executes the unit's
shared tails from the resident image instead of being
abstraction-completed at the entry-anchored span edge.
0x081ca76c's folded candidate (Task HT, refused at the
chain level) re-adjudicated under it: **HT's FAIL is
cleared — coverage-partial, 35 comparable, 0 failures,
blocks 10/13** — the record stands on the same figures
Task HM's corrected candidate produced, now reached by
the folded candidate itself. No promotion (the
standard gate is full coverage; §4). The below-entry
census over all 11,228 active rows: **363 members
(3.2%)**, every one of them unaffected unless
individually declared — the flag is opt-in per record
and 0x081ca76c is the only declaration.

## 1. Where the blob lived (and what actually had to change)

The pair runner's original blob is entry-anchored in
exactly one place: `orig = img[addr - FLASH :
addr + size]` in both adjudicate entry points, passed
to the daemon as (orig bytes, addr). Everything
downstream already knew the general shape:

- the runner (fresh and pooled paths alike) builds
  its span as `[opts.lo.unwrap_or(addr),
  addr + code.len())` — `RunOpts.lo` is the std
  chain's Task DW descent floor, honoured by the
  semantic and cover jobs since DW;
- the original-side cache key (`orig_key`) already
  serialises `opts.lo`;
- the Python reference `ae2._run_vma` and the
  coverage runner `vb._run_cov` both already take
  `lo`;
- the daemon's pair job was the one consumer that
  dropped it: `pair_opts` hardcoded `lo: None`.

So the change is a forwarding chain, not a new
mechanism (ponytail: no daemon runner surgery, no
wire-format change beyond one optional field):

1. **Daemon** (`tools/ae2run/src/main.rs`,
   `pair_opts`): a pair job may carry `"lo"`; it is
   applied to the ORIGINAL side's `RunOpts.lo` only.
   Rebuilt `--pgo` + `--v2` and GV-admitted (native
   md5 988af3544921611b5c2f1c3a3f1d69c3, v2 md5
   7190f58f1375e406b00c16068eb6228b; admission ran on
   the first job of the regression set — the parity
   sample + fail probe passed, subsequent jobs are
   sub-second).
2. **Shim** (`tools/gl/ae2run_formed.py`):
   `run_case_rs` / `run_cases_rs` gain `lo=None`,
   forwarded as the job's `"lo"` when set.
3. **Chain** (`cwork/tools/ft_formed.py`): the
   declared registry `UNIT_LO_RECORDS =
   {0x081CA76C: 0x081CA6B4}` (default: absent =
   entry-anchored, exactly as before), plumbed through
   `run_case` (daemon path and Python-reference path,
   original side only), the `_run_cases` batch path,
   and every `vb._run_cov` coverage call in
   `ft_formed.adjudicate` and
   `gi_formed.adjudicate_sized`.

**Soundness.** The widened floor changes only the
span test in the code hook. The bytes in [lo, addr)
are the resident image's own bytes — the full image
is written at the flash base on every run and the
orig overlay (entry-anchored) is byte-identical to
it — so widening cannot invent bytes: it can only let
the original execute more of its own image code
instead of being abstraction-completed, and the
compare is untouched. Two guards, both verified for
the one declared record:

- *Declared callees*: a callee declared via
  `_callees_for` is abstracted at call arrival even
  inside the span; if a declared target fell inside
  [lo, addr + len) the widening could interact with
  that model. For 0x081ca76c the declared set over
  its 464-byte span is **empty** (checked directly),
  so no abstraction decision changes except the
  span-edge completion the feature exists to remove.
- *Neighbour entries*: a branch from the widened
  region into a neighbouring function's entry is
  execution of real image code on the original side
  — that is precisely the semantics being restored
  (the unit's tails are shared code, entered by
  branch, not by call). The candidate side is NOT
  widened: its blob is one compiled function placed
  at the entry and already executes its true extent
  (HT's fold renders the tails as internal blocks),
  so widening it could only let a candidate wander
  into original bytes — the asymmetry is deliberate.

## 2. Regression (run BEFORE the a76c verdict, flag off)

All four controls re-adjudicated under the HW chain
code (rebuilt daemon, registry present — none of them
is in it, so all four run flag-off by construction),
via hm_run (the standing GU/HB + HM configuration):

| record | standing of record | HW re-run |
|---|---|---|
| 0x081ca518 (HT fold promotion) | C-semantic, 46 comparable, 15/15 | **identical** |
| 0x0824cec0 (HM item 3) | coverage-partial, 30 comparable, 3/8 | **identical** |
| 0x08342dd8 (ENTRY_LR, he-gen prior, HG promotion) | C-semantic, 36 comparable, 5/5 | **identical** |
| 0x08342ea8 (ENTRY_LR, he-gen prior, HG promotion) | C-semantic, 36 comparable, 5/5 | **identical** |

Raw: hw-controls-raw.json. With the flag available
(registry populated), the only record whose run can
change is the declared one — verified structurally
(the registry is consulted by address in run_case /
_run_cases / _run_cov) and empirically by the A/B:

**A/B on 0x081ca76c itself** (hw_ab.py removes the
registry entry in-process; same code, same daemon,
same population): flag OFF reproduces HT's FAIL
**exactly** — 21 comparable, 10/13, fail detail
"case arg1=0x0: r0 differs" (hw-a76c-off-raw.json).
Flag ON gives §4's verdict. The delta is the flag,
nothing else.

## 3. Below-entry census (hw_census.py, hw-census.json)

Over all **11,228 active census rows** (dissolved
excluded), using gen_band descents only (the chain's
own block machinery; window = the maximal contiguous
cluster of census spans containing the entry):

- **DIRECT: 363 rows** — the plain chain descent
  (adjudication's growth ladder, no fold) reaches a
  block that plain-branches below the entry into
  non-entry code in [cluster_lo, addr).
- **HELPER: 0 further rows** — the fold descent
  (fold = in-span call targets) adds no below-entry
  fold-region block on any row the DIRECT shape did
  not already catch (gen_band's plain descent follows
  direct edges aggressively, so helper regions are
  normally already in it).
- **descent-failed: 14 rows** (the known gen_band
  blind spots, all in 0x0831xxxx–0x0834xxxx; counted,
  not skipped).
- none: 10,851.

Of the 363: **236 are asm stays, 127 are already in
C**. The FP cluster contributes exactly its two known
members (0x081ca6f4, 0x081ca76c) — a calibration
point: the census finds the convicted population
where it should. Class membership is NOT an artefact
finding: a member's verdict is affected only if its
candidate's semantics diverge across the truncated
region (HT's fold was such a candidate; plain renders
model the same truncation on both sides, so their
standings stand). The declaration is per-record
opt-in precisely so the other 362 members change
only if individually re-adjudicated under it, with
their own evidence. The 127 in-C members are not
re-adjudicated and nothing here impugns them.

## 4. 0x081ca76c re-adjudication (daemon only, hm_run configuration)

Population: population-ht.json's row (folded
candidate `cwork/ht-gen/sim/fn_081ca76c__081ca76c.c`,
gcc13@-Os, adjudicated span 464 over census 348).
Raw: hw-a76c-raw.json.

**Verdict: coverage-partial — 35 comparable,
0 failures, blocks 10/13.** The artefact FAIL clears
outright; comparable rises 21 → 35 (the full base
ladder now passes — with the truncation gone, the
original and the folded candidate agree on every
formed case). The figures match HM's
corrected-candidate standing (35 comparable) exactly,
now produced by the folded candidate under the fixed
chain.

The 3 uncovered blocks are the helper's
special-operand arms, with the joint solver's own
diagnoses: 0x081ca880 and 0x081ca8b0 — "gate on a
logic/shift result the solver does not invert";
0x081ca8c8 — "no path of <= 12 edges from the entry
block". These are gates on compound operand structure
(the helper's denormal/gradual-underflow arms), the
same shape HT closed for 0x081ca518 with
DIRECTED_REGS. **Named follow-on:** a DIRECTED_REGS
derivation for 0x081ca76c's three arms (operand bit
patterns driving the helper past those gates). Not
attempted here: HW's scope was the chain feature and
the record's true standing, and inventing directed
cases without the HT-style operand analysis would be
guessing, not evidence.

Payload: adjudication-hw.json — the single STAY
entry restating the record at its HW standing. No
size correction (the 464 adjudicated span is HT's
unit span via the population prior; the ledger census
span stays 348). **Post-merge census unchanged:
7,237 in C of 11,228 active (64.5%).**

## 5. §gates (Ship-It)

(a) **Payload vs raw:** the single entry's figures
re-derived from hw-a76c-raw.json — comparable 35,
blocks 10/13, uncovered set and joint_diag equal
(100% of payload; there are no promotions, so the
staged-header check is vacuous). A/B figures
(21 comparable, 10/13, HT's fail detail verbatim)
and all four regression controls checked against
their raw files and standings of record —
hw_gates.py (a)/(a2)/(a3): PASS.
(b) **Counts re-derived:** payload = 1 STAY entry;
ledger fraction re-derived from the ledger itself:
7,237 C of 11,228 active; census tallies re-derived
from hw-census.json (363 direct + 0 helper +
14 descent-failed + 10,851 none = 11,228) —
hw_gates.py (b): PASS.
(c) **Syntax:** the payload entry's candidate source
of record passes `arm-none-eabi-gcc -fsyntax-only
-mcpu=cortex-m4 -mthumb` — hw_gates.py (c): PASS.
(d) **Name-scrub:** zero matches across all HW
artefacts (payload, RESULTS, census, hw_*.py tools,
ft_formed.py, gi_formed.py, ae2run_formed.py,
main.rs) — hw_gates.py (d): PASS.
(e) **Confinement:** `build_segment.py --model 865
--baseline custom` on the post-change tree:
`"confinement_pass": true`. No sources are staged by
this task (the payload entry is a stay); the
parent's post-merge rebuild is the check of record.
**Daemon discipline:** all adjudication ran on the
wired ae2run daemon (rebuilt + GV-admitted for this
task); Python ran only as census/static analysis,
never as an adjudicator.

## 6. What remains

The FP-cluster family is now fully closed at the
chain level: 0x081ca518 converted (HT), 0x081ca76c
standing on true evidence with its artefact
convicted and removed (HW). The one named follow-on
is 0x081ca76c's DIRECTED_REGS derivation (§4) — a
per-record operand analysis, not a chain feature.
The other 362 census members of the below-entry
class carry no action: each would be declared and
re-adjudicated individually if a future candidate
(a fold, a unit render) ever makes its truncation
bite.

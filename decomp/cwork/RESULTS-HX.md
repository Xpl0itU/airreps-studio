# RESULTS-HX — DIRECTED_REGS derivation for 0x081ca76c's three arms

Date: 2026-12-27. Base: fork main d8ccf9c4 (checkpoint
d8ae46ef). S865 census: **7,237 in C of 11,228 active
(64.5%)**, 422 dissolved — unchanged by this task (the
single payload entry is a STAY restatement).

## 0. Headline

Two of the three arms Task HW left uncovered are
closed by derived directed cases; the record improves
from coverage-partial 35 comparable, 10/13 to
**coverage-partial, 43 comparable, 0 failures, blocks
12/13** (raw: hx-raw.json, daemon adjudication via
hm_run, the standing GU/HB + HM configuration). The
third arm, 0x081ca8c8, is not closed — and the
failing step is convicted with trace evidence: its
**entry** derivation succeeds (the original provably
enters the block), but its only **exit** branches
below the span floor into the sibling unit's pack
tail, where the pair runner's out-of-span completion
resumes at PC := LR — and this routine clobbers LR
as a scratch register, so the original resumes at
PC = 0 and faults. No directed case in the current
candidate form can make that path comparable. No
promotion (the standard gate is full coverage).

## 1. Per-arm derivations

The record is the compiler FP cluster's soft-float
double divide: operands (r1:r0) and (r3:r2), ip =
0x7FF loaded at the entry, r4 = (r1 >> 20) & 0x7FF and
r5 = (r3 >> 20) & 0x7FF the biased exponents. The
helper fold and the extent span are Tasks HT/HW; the
entry calls the folded helper only when exp_a == 0 or
exp_b == 0x7FF, so normal-operand cases reach the
main body directly. All derivations are from the
disassembly of the unit [0x081ca6b4, 0x081ca93c);
the cases are declared in
`ft_formed.DIRECTED_REGS[0x081CA76C]` (11 cases) and
run through the same run_case path as the ladder.

### 0x081ca8b0 — CLOSED (4 cases pass)

Gate (0x081ca79c, `beq` on the `orrs` at 0x081ca794):
`r5 = r2 | (r3 << 12) == 0`. r2 is the divisor's low
word; r3 << 12 discards exactly the divisor's high
word's low 20 bits (its mantissa field) while the
exponent and sign bits shift out of the word. So the
gate holds iff the divisor's whole 52-bit mantissa
is zero: the divisor is ±0 or an exact power of two.
That is the logic/shift result the joint solver does
not invert (HW's diagnosis). Cases (all reach the
gate with no helper call — both exponents normal,
exp_b != 0x7FF):

| case | (r0, r1) | (r2, r3) | reading |
|---|---|---|---|
| hx-pow2-b | 1.5 | 2.0 | power-of-two divisor |
| hx-div0 | 1.5 | +0.0 | zero divisor |
| hx-pow2-neg | 1.5 | −0.5 | negative power of two |
| hx-pow2-a | −3.0 | 4.0 | sign/exponent variation |

All four pass and the block is covered (its
predicated GT arm returns inside the block for each:
exp_a − exp_b + 0x3FF = 0x3FE / 0x7FE / 0x400 /
0x3FE, all > 0).

### 0x081ca880 — CLOSED (4 cases pass)

Gate (0x081ca84c, `beq` on the `orrs.w lr, r5, r6`
at 0x081ca848): after a quotient group of the
division loop, the remainder (r5:r6) is exactly
zero. The other logic/shift gate the solver does
not invert — the zero test is on the loop's
accumulated remainder, not on an entry value, so it
must be inverted through the algorithm: with
identical operands the initial aligned subtraction
at 0x081ca7da (dividend − divisor, after the
compare at 0x081ca7c4/0x081ca7c8 sets C for the
equal case and `bhs` skips the divisor pre-shift)
leaves remainder 0, and every trial subtraction in
the first group then borrows, so the remainder is
still 0 at the first group check. The divisor must
have a nonzero mantissa (else the 0x081ca8b0 gate
diverts first) and both operands must be normal
(else the helper exits or normalises). Cases:
hx-exact-1 (1.5 / 1.5), hx-exact-2 (3.5 / 3.5),
hx-exact-3 (the 1.1 bit pattern against itself,
nonzero low word), hx-exact-neg (−1.5 / −1.5). All
four pass and the block is covered.

### 0x081ca8c8 — entry derived, exit walled (3 cases fault-skip)

The block is the fall-through of 0x081ca8b0 when
its predicated GT arm (0x081ca8be–0x081ca8c6) does
not execute: the `adds.w r4, r4, ip, lsr #1` at
0x081ca8b8 must leave r4 ≤ 0 (signed), i.e.
**exp_a − exp_b + 0x3FF ≤ 0**, on top of the
0x081ca8b0 gate (divisor ±0 or a power of two). A
zero divisor gives exp_b = 0 and a sum ≥ 0x400, so
the divisor must be a nonzero power of two with
exp_b − exp_a ≥ 0x3FF. (This also settles HW's
"no path of ≤ 12 edges" diagnosis: the only
predecessor is 0x081ca8b0, itself behind the
uninverted logic/shift gate, so the solver's
search had no feasible path to expand.) Cases:

| case | (r0, r1) | (r2, r3) | exp sum |
|---|---|---|---|
| hx-uf-min | 2^−1022 | 2^1023 | 1 − 0x7FE + 0x3FF = −0x3FE |
| hx-uf-edge | 1.0 | 2^1023 | 0x3FF − 0x7FE + 0x3FF = 0 (Z) |
| hx-uf-deep | 2^−1000 | 2^1000 | 0x17 − 0x7E7 + 0x3FF = −0x3D1 |

**The entry derivation is correct — trace-proven.**
hx_trace.py (self-declaring ground-truth harness;
traces only, never adjudicates) captured the exact
chain-built case for hx-uf-min and hx-uf-edge and
re-ran the original: both execute 22 steps through
0x081ca8b0 and enter 0x081ca8c8, continuing
0x081ca8cc, 0x081ca8d0, 0x081ca8d2
(hx-trace-hx-uf-min.json, hx-trace-hx-uf-edge.json).

**The failing step is the block's exit.** The
block ends with `b #0x81ca5f6` (0x081ca8d2) — into
the pack tail inside the sibling row 0x081ca518's
span, below this unit's span floor 0x081ca6b4. The
pair runner's span completion (ae2_probe._run_vma's
code hook) treats any out-of-span arrival as a
callee abstraction and resumes at PC := LR. That
assumption is false for this routine: LR is a live
scratch register — the sign word is extracted into
it at 0x081ca790/0x081ca8b0 (`and lr, lr,
#0x80000000`) and 0x081ca8c8 itself executes
`mov.w lr, #0` (0x081ca8cc) before the branch. The
original therefore resumes at PC = 0 and faults
(UC_ERR_INSN_INVALID); the trace's last recorded PC
is the branch target 0x081ca5f6, the fetch at the
resumed PC = 0 being what raises. All three cases
are fault-skips on the original side in the daemon
run (hx-raw.json) — discarded as malformed, never
comparable — and coverage counts passing cases
only, so the block stays uncovered even though it
is entered. (Control: raw Unicorn entering the
image at 0x081ca8d2 or 0x081ca5f6 in Thumb state
executes the pack tail without fault — the bytes
are valid; the wall is the completion model, not
the code. On hardware the tail runs and returns
through the entry-pushed LR on the stack.) The
folded candidate closes the block with a plain
`return`, so the two sides have no comparable
semantics for this path in the current form.

What would close it (named, not attempted — both
are chain work beyond a per-record directed case):
a candidate whose unit includes the pack tail (a
wider fold across the sibling row's span, changing
the record's declared unit), or a completion model
that resumes an out-of-span *branch* (as opposed to
a call arrival) at the stack-saved return address.

## 2. Adjudication (daemon only, hm_run configuration)

Population: population-ht.json's 0x081ca76c row
(folded candidate `cwork/ht-gen/sim/
fn_081ca76c__081ca76c.c`, gcc13@-Os, adjudicated
span 464 over census 348, UNIT_LO_RECORDS floor
0x081ca6b4). Raw: hx-raw.json.

**Verdict: coverage-partial — 43 comparable,
0 failures, blocks 12/13.** Case accounting: the 35
base cases all pass (HW's standing), the 8 new
directed cases for the two closed arms pass, the 3
hx-uf-* cases fault-skip on the original (§1).
Comparable 35 → 43; uncovered set shrinks
{0x081ca880, 0x081ca8b0, 0x081ca8c8} →
{0x081ca8c8}. The joint solver's diagnosis for
0x081ca8c8 stands verbatim in the raw
("no path of <= 12 edges from the entry block") —
§1 records why that is a solver-side shadow of the
real wall.

Payload: adjudication-hx.json — the single STAY
entry restating the record at its HX standing. No
size correction. **Post-merge census unchanged:
7,237 in C of 11,228 active (64.5%).**

## 3. §gates (Ship-It)

(a) **Payload vs raw:** the single entry's figures
re-derived from hx-raw.json — comparable 43, blocks
12/13, uncovered set and joint_diag equal — plus
the directed-case outcomes the verdict cites
re-derived from the raw case list (8 named cases
pass; the 3 hx-uf-* cases skip with
UC_ERR_INSN_INVALID; comparable == the count of
passing cases, 43 of 46) — hx_gates.py (a): PASS.
(100% of payload; there are no promotions, so the
staged-header check is vacuous.)
(b) **Counts re-derived:** payload = 1 STAY entry;
ledger fraction re-derived from the ledger itself:
7,237 C of 11,228 active — hx_gates.py (b): PASS.
(c) **Syntax:** the payload entry's candidate
source of record passes `arm-none-eabi-gcc
-fsyntax-only -mcpu=cortex-m4 -mthumb` —
hx_gates.py (c): PASS.
(d) **Name-scrub:** zero matches across all HX
artefacts (payload, RESULTS, raw, both traces,
hx_*.py tools, ft_formed.py) — hx_gates.py (d):
PASS.
(e) **Confinement:** `build_segment.py --model 865
--baseline custom` on the post-change tree:
`"confinement_pass": true`. No sources are staged
by this task (the payload entry is a stay); the
parent's post-merge rebuild is the check of record.
**Daemon discipline:** the adjudication of record
(hx-raw.json) ran on the wired ae2run daemon via
hm_run; Python ran only as the self-declaring
ground-truth trace harness (hx_trace.py,
AE2RUN_GROUND_TRUTH=1) and as static analysis.

## 4. What remains

0x081ca76c stands at 12/13 with the last block's
wall convicted to a named chain feature (§1): an
out-of-span branch completion that honours the
stack-saved return address, or a cross-row fold of
the pack tail. The FP-cluster family is otherwise
closed (0x081ca518 converted by HT; this record's
two other arms closed here). Nothing else in the
census is affected: DIRECTED_REGS is per-record,
and 0x081ca76c is the only record declared by this
task.

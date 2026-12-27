# RESULTS-HT — the FP-cluster entry-state divergence family (main track)

Date: 2026-12-27. Base: fork main c81d96c1 (checkpoint
59c438cc). S865 census at start: 7,236 in C of 11,228
active (64.4%), 422 dissolved.

## 0. Headline

The family is **not** an FP-state family. It is a
**non-AAPCS internal-helper contract**: a record whose
body calls an in-image helper that returns results in
callee-saved registers (r4/r5) and may exit directly
through the caller's frame, while the formed chain
abstracts the callee under the AAPCS contract (r0
return, callee-saved preserved). The candidate
therefore never sees the helper's real outputs. It
survives FP_HARD because FP_HARD fixed the candidate
*build* ABI (hard- vs soft-float); this family is GP
callee-saved state across an abstracted call in the
compiler's software-FP library cluster (hence the
"FP-cluster" label), not FP registers, FPSCR, or entry
APSR. HP's boot-track twin (0x08006424, "entry
callee-saved state read after stubbed calls") is the
same family.

Fix: **the gen_band fold** — a declared per-record
mechanism (default-off; empty fold set = byte-identical
generation, §5) that renders the helper's blocks inside
the caller's unit, plus **declared directed
entry-register cases** (`ft_formed.DIRECTED_REGS`) for
the special-operand arms the ladder and the joint
solver cannot drive.

Outcome: **+1 promotion** (0x081ca518, C-semantic,
46 comparable, blocks 15/15, size correction
586 → 596). Post-merge census: **7,237 in C of 11,228
active (64.4%)**. One fold refused at the chain level
with traced evidence (0x081ca76c, §4). Population:
2 family caller rows of 3,992 active asm rows screened;
5 screen hits excluded with evidence (exception stubs).

## 1. Family characterisation (from the specimen)

0x081ca518 (586 B) is the compiler cluster's soft-float
double multiply: (r1:r0) and (r3:r2) are the operands.
At 0x081ca534 it `bl`s its own special-case
continuation **0x081ca6f4** (own census row, 120 B,
caller_count 1) when either operand's exponent is
special (0 or 0x7FF — the IT-block flag chain at
0x081ca522–0x081ca534; its gen_band render was audited
and is behaviourally correct for the call decision).
The helper is not an AAPCS function:

- on the Inf/NaN/zero exits it pops {r4,r5,r6,pc}
  through the CALLER's frame (blocks 0x081ca71c,
  0x081ca760, 0x081ca762);
- on the denormal path (shared blocks at 0x081ca6b4,
  below the helper's entry) it normalises the
  operand(s) and returns via `bx lr` with **r4/r5
  holding the adjusted exponents** and r0–r3/r6
  normalised. The main body consumes r4/r5
  immediately (`add r4, r5` at 0x081ca538).

Trace (tools/ht_trace.py — HE's instruction-level
machinery under hm_run's exact chain configuration;
output ht-trace-0x081ca518.json), first failing case
1014 (arg1=0x0; entry r0=0x30003800, r1=0,
r2=0x30004000, r3=0x30004400): the ORIGINAL executes
the real helper — r5 := exp_b = 0x300 written at
0x081ca6f8, the normalise loop decrements r4 — and
returns to 0x081ca538 at step 159 with r4 = −22,
r5 = 0x300, r1 = 0x18001C; it exits r0=0, r1=0 in
200 steps (the product underflows to zero). The
CANDIDATE's call goes to the chain's callee
abstraction, which materialises drawn values (its
trace shows a drawn r4 at the stub); its C locals
continue with r4 = exp_a = 0 (unadjusted) and r5 = 0,
compute a full-length product (6,174 steps) and exit
r0=0x30004000. **First observable divergence = exit
r0; first state divergence = the register file
immediately after the call returns.** Zero non-stack
writes on both sides; both sides return. The helper's
outputs are a deterministic function of its inputs
computed by real in-image code — the class is
formable, not a no-producing-path wall.

## 2. Population derivation

- Screen 1 (tools/ht_screen.py, static, over all
  **3,992 active asm rows**; 50 rows descent-failed —
  the known descent blind spot): the raw signature
  (callee writes r4–r11 non-restore + caller reads
  after the call) matches **1,896 rows** — that is the
  AAPCS norm, not the family.
- Screen 2 (tools/ht_screen2.py): the discriminator
  is **unsaved result writes** — the callee writes a
  callee-saved register that is not in its own save
  set. **7 rows survive** of 5,693 (callee, register)
  pairs:
  - **Family (2 caller rows):** 0x081ca518 →
    0x081ca6f4 (the specimen) and 0x081ca76c →
    0x081ca8da (348 B, the next FP routine after
    dmul; HM coverage-partial 35 comparable, 10/12).
    0x081ca8da (98 B, own row) has no `bx lr` of its
    own: it branches into the same shared tails
    (0x081ca6b4, 0x081ca710, 0x081ca74c, 0x081ca762).
    Neither caller's main descent reaches the shared
    tails (verified). Helper standings: 0x081ca6f4
    no-comparable (GX); 0x081ca8da coverage-partial
    1/12 (GX).
  - **Excluded with evidence (5 rows):** 0x08342b10 /
    0x08342b1e / 0x08342b2c / 0x08342b3a / 0x08342b48
    → 0x08342a48 are Cortex-M **exception-dispatch
    stubs** (`mov ip, lr; bl prologue; mov r1, #code;
    ldr r3, [pc]; blx r3`), nested entries of one unit
    ending at 0x08342b80, all no-comparable stays (GE)
    because exception entry state (EXC_RETURN in
    lr/ip, stacked frame) is outside the formed
    model's entry model. Screen false positives by
    signature; operative class differs. Their payload
    entries carry the exclusion per record.

## 3. The fix (both mechanisms declared, per-record, default-off)

**gen_band fold** (tools/gen_band.py; all changes
no-ops when the fold set is empty): `Func(addr, size,
md, lo=None, fold=frozenset())`. A second descent from
the fold targets marks fold insns; fold targets leave
`ext_calls`; `_split_blocks` adds fold targets and
fold call fall-throughs as leaders; `successors()`
gains two guarded edge kinds (fold bl → [target] +
[predicated fall], carrying the call-site sp delta;
fold-region `bx lr` → all fold fall blocks +
[predicated own fall]); Sim renders a fold bl as
`_fold_ret = <fall>; goto L<target>;` (IT predication
applied) and a fold-region `bx lr` as a switch on
`_fold_ret`; `_fold_ret` is declared only when
fn.fold; the helper's pop {..,pc} renders through the
existing pop path at the caller's frame delta; Nat
refuses folded calls. The fold had to live inside the
single rendered function: the candidate build extracts
only `.text.<symbol>` and binds ext symbols to stub
VMAs.

**Soundness gates** (tools/ht_gen.py, per record; a
refusal is recorded, never worked around): A. the fold
target's entry block is a fold block (target not
already in the caller's descent); B. no call of any
form inside the folded region (a nested call would
overwrite the hardware lr the region's `bx lr`
returns on); C. no push inside the folded region (its
pop exits must read the caller's frame at the caller's
delta); D. lr read only as a bx target inside the
region; E. no fold block escapes into a caller block
from which a `bx lr` is reachable (escape into pure
exit blocks is sound); F. the sp-delta fixed point
succeeds for every block.

**DIRECTED_REGS** (tools/ft_formed.py, consumed by
both adjudicate entry points): per-record directed
(r0..r3) entry tuples appended to the ladder for the
named record only; default empty. For 0x081ca518:
11 cases (ht-pow2-b/a/neg, ht-uf-17/27/37, ht-uf-deep,
ht-uf-flush, ht-ovf, ht-ovf2, ht-denorm-pair) — raw
double bit patterns driving the power-of-two operand
block (0x081ca5cc) and its not-gt continuation
(0x081ca5ec), the three gradual-underflow shift
windows (0x081ca608/610/614/64c/67c), and the
overflow-to-Inf exit (0x081ca750).

## 4. Adjudication (daemon only, hm_run configuration)

- **0x081ca518: PROMOTE C-semantic** — 46 comparable,
  0 failures, blocks 15/15 (caller-region blocks of
  the unit extent [0x081ca518, 0x081ca76c); the fold
  region's 17 blocks are inside the same proof as
  internal blocks). The pre-fix standing was
  FAIL → coverage-partial 35 comparable, 7/15
  (ht-raw.json): the fold cured the divergence
  outright; the directed cases closed the coverage.
  All 11 directed cases pass. Size correction
  586 → 596. Source staged:
  src/app/081c/app_fn_081ca518.c.
- **0x081ca76c: fold REFUSED at the chain level; HM
  standing remains the verdict of record.** The
  folded candidate passed gates A–F and was generated
  (unit [0x081ca6b4, 0x081ca93c), entry 0x081ca76c,
  464 B), but its adjudication FAILs (21 comparable,
  10/13, "case arg1=0x0: r0 differs"). Traced
  (ht-trace-0x081ca76c.json, same case 1014): the
  original side executes **zero steps outside its
  blob** — the helper's shared tails lie BELOW the
  entry, outside the pair runner's entry-anchored
  original blob, so the original's helper execution
  is truncated at the first below-blob branch and
  completed by the callee abstraction, while the
  candidate executes the true folded tails. The two
  sides model different helper semantics; the FAIL is
  a chain-extent artefact, not a candidate defect.
  The fold is sound only for entry-anchored units
  (0x081ca518's shape: helper and tails inside the
  caller's span). The payload restates the HM verdict
  (coverage-partial, 35 comparable, 10/12) with this
  evidence; no size correction (census span stays
  348). Building entry-offset blob support into
  adjudicate_sized for one record was judged out of
  proportion and not done.
- Helpers 0x081ca6f4 / 0x081ca8da: STAY with GX
  standings restated + the family class note (per the
  Task GY rule a unit promotion converts only the
  head row; 0x081ca6f4 is exercised as fold-internal
  blocks inside 0x081ca518's proof).

## 5. §gates (Ship-It)

(a) **Headers vs raw:** the single promotion's staged
header re-derived from ht-raw2.json — 46 formed cases,
block coverage 15/15 — matches the raw chain output
exactly (100% of promotions checked; the sample rule
is ≥10%).
(b) **Counts re-derived:** payload = 9 entries
(1 PROMOTE + 8 STAY) re-counted from
adjudication-ht.json; adjudication figures re-read
from ht-raw.json / ht-raw2.json; population counts
re-derived from ht-screen2.json (3,992 rows screened,
7 signature survivors, 2 family + 5 excluded).
(c) **Staged sources syntax-checked:**
src/app/081c/app_fn_081ca518.c passes
`arm-none-eabi-gcc -fsyntax-only -mcpu=cortex-m4
-mthumb`. All HT Python tools parse (the set was run
end-to-end in this task).
(d) **Name-scrub:** zero matches for the maintainer's
personal name across all HT artefacts (payload,
RESULTS, traces, screens, tools, staged source).
(e) **Confinement (pre-integration):**
`build_segment.py --model 865 --baseline custom` with
the staged source in the tree: `confinement_pass:
true`, no diff ranges outside the change set. The
ledger merge itself is the parent's step; its
post-integration rebuild is the check of record.
**Regression:** (i) generator A/B — the 8-record HQ
sample (HM promotions and stays) rendered with the
current gen_band vs the pre-HT gen_band (git HEAD~1):
**8/8 byte-identical** (ht_regress.py,
ht-regress.json) — the fold is a no-op when unused.
(ii) chain — 0x0824cec0 (not a DIRECTED_REGS record)
re-adjudicated under the current chain reproduces its
HM verdict exactly: coverage-partial, 30 comparable,
3/8. (iii) daemon discipline held: all adjudication
ran on the wired ae2run daemon via hm_run; Python ran
only as trace ground truth under self-declaring
AE2RUN_GROUND_TRUTH=1 harnesses (ht_trace.py).

## 6. What remains of the family

Nothing unexamined: the population is 2 caller rows —
one converted, one convicted as a chain-extent limit
with the deciding trace on file. The named follow-on,
if the class is ever revisited, is entry-offset blob
support in the pair runner (orig code anchored below
the entry), which would also serve the boot track's
unit machinery shape; it is a chain feature, not a
per-record fix. The 322 oracle-terminal fragment rows
and the coverage-partial provenance wall are different
classes and untouched by this task.

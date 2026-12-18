# RESULTS-FB — the four proven-dead-arm records convert; the indirect-call harness model

Task FB, 2026-12-18. Executes the maintainer's 2026-12-18
decision: (1) the proven-dead-arm records convert, with the
dead arms reproduced in C as explicitly unreachable code;
(2) "build everything you need" — the indirect-call harness
model is approved. All four records PROMOTE to C-semantic
under the decision's gate, stated verbatim in each staged
proof header and each payload verdict:

> all REACHABLE blocks covered + zero failures on the full
> chain + each uncovered block proven unreachable by its
> recorded entry-state invariant + the C source reproduces
> those arms as unreachable code (e.g. guarded by a
> condition the invariant proves false, with the invariant
> cited in a comment). Behavioural equivalence argument:
> the arms never execute in the original; the candidate's
> reachable behaviour is fully differential-proven; the
> unreachable C exists for source completeness, not as a
> behavioural claim.

No record's invariant failed fresh re-examination, so the
work-order stop rule (item 4) was not triggered. Payload:
`adjudication-fb.json`. The parent merges the payloads;
this tranche does not touch `decomp/ledger.json`.

## 1. The indirect-call model

### 1.1 Why EZ2's formation failed (diagnosed, not repeated)

EZ2 formed the callback as a stub-intercepted callee
address: entry r3 = the EVEN address of a direct callee
(0x08274c68). An even `blx` target switches the core to
ARM state; the first fetch at the target then faults with
UC_ERR_INSN_INVALID on BOTH sides (original and candidate
alike — EZ2's note said "candidate-side fault"; the
original faults identically) before the code hook can
abstract it, and `directed_run_cap` silently skips a case
whose original does not complete, so the pair never
compared. Debug evidence (throwaway driver, both sides):
r3 = 0x08274c68 even → both fault; r3 = 0x08274c69 (odd,
address-keyed model on 0x08274c68) → compares clean and
reaches 0x0820ab48; r3 = sentinel 0x70000001 → emu_start's
until-address terminates the whole run at the callback.
CQ cases 6 and 7 are the only bespoke cases reaching
0x0820ab32; EZ2's 6 HAND clones never reach it.

### 1.2 Design (in place, sibling style; no new runner)

- `verify_dz.INDIRECT_CALL` — per-record registry mapping
  the record address to ONE declared indirect-call target,
  beside RELATIVIZE / SAVED_SLOT / ENV_MODEL. `run_unit`
  threads it into both `directed_run_cap` call sites and
  echoes it in the run entry. The std runner is untouched
  (std cases never declare the key).
- A case declares the model under the call_model key
  `"indirect_call"`: a list of per-occurrence specs in the
  address-keyed dict/int shape (int = return value; dict =
  `writes` / `abs_writes` / `ret`). The model keeps its
  OWN occurrence counter, never shared with an
  address-keyed model for the same numeric address
  (0x0820a9b4 also calls its target's neighbourhood
  directly at 0x0820acf8 — separation matters).
- Mechanism check (`verify_dp._indirect_check`), applied
  on BOTH sides at every arrival at the declared target
  when a case declares the key: the halfword at
  (LR&~1)−2 must be the 16-bit Thumb `blx rN` encoding
  (mask 0xFF80 == 0x4780) and the named register must hold
  exactly target|1. Any other arrival is a case FAILURE
  ("indirect-call violation"), never a silent pass and
  never a skip — `directed_run_cap` returns it as a fail
  even on the original side, where ordinary errors skip.
- Fail-closed declaration rule: a case declaring
  `"indirect_call"` for a record with no registered target
  fails the case outright.
- The declared target for 0x0820a9b4 is **0x0F000000** —
  unmapped space claimed by no callee, no image code and
  no RAM window, so the static preconditions (target ∉
  callees, target outside the record span) hold by
  construction; the cases form it as entry r3 =
  0x0F000001. Cases that do NOT declare the key keep the
  legacy plain abstraction at the target address, so the
  generic corpora and all other records run unchanged.

Self-checks (throwaway driver, recorded here):
`_indirect_check` truth table on a synthetic core —
blx r7 with r7 = target|1 → accept; r7 = target (even) →
reject; r7 = other|1 → reject; blx r3 with r3 = target|1
(r7 junk) → accept; a non-blx halfword at the site with
r7 = target|1 → reject. Upfront rule: a declaring case
with no registered target fails with the named message.
A registry/case mismatch (case forms X, registry declares
Y) cannot produce a false promotion: no interception
occurs, the modelled blocks stay uncovered, and the gate
requires the coverage figure.

### 1.3 Inertness (sweep statement)

Population: of the 804 promoted records in the S865
ledger, 395 spans contain at least one register-indirect
`blx`/`bx` (most are `bx lr` returns and register-formed
veneer calls, all previously handled by plain
abstraction). Inertness is by construction plus spot-runs:

- By construction: the new chook branch fires only when
  the record is registered in INDIRECT_CALL AND the case
  declares the key AND the PC arrives at the declared
  target; the upfront check fires only on a declared key.
  Every other path executes the pre-FB code unchanged
  (the diff is additive branches plus two new helpers).
- Spot-runs under the modified runner reproduce recorded
  verdicts exactly: 0x0821cd68 (EP promotion) — std PASS,
  gen 148 + gen2 96 zero failures, bespoke 2, **38/38**;
  0x082016fc (EW promotion, EX re-verified) — std PASS,
  gen 148 + gen2 96 zero failures, bespoke 117, **85/85**.
- The three non-a9b4 FB records themselves ran the full
  chain through the modified runner and reproduced their
  EX/EZ/EZ2 figures exactly (§2), a further 3 records of
  regression evidence across std/gen/gen2/bespoke/CQ
  paths.

## 2. The four conversions (fresh full-chain runs, Task FB)

Gate figures are from fresh `verify_ej.py run` executions
on 2026-12-18 under the modified runner. Each staged
source is code-identical to the proven candidate modulo
comments (verified by a comment-stripped diff) and
`arm-none-eabi-gcc -fsyntax-only -mcpu=cortex-m4 -mthumb`
clean.

### 0x082eea78 (span 884) — 37/41 + 4 dead

std PASS (128 cases); gen 148 + gen2 96 compared, zero
failures; no bespoke corpus; uncovered exactly
{0x082eeb8c, 0x082eebd8, 0x082eed8a, 0x082eedea}.
Invariant (Task EX; arithmetic re-derived in FB from the
entry disassembly): the selector is the signed halfword
[r0+2] (== 2 → r6 = 2, else r6 = 1); both clear counts
derive from r6 alone. First count r12 = 544·r6 − 1 ≥ 543,
so the zero-count fall-through (0x082eeb8c) is never
taken; second count r0 = 144·r6 ≥ 144, so the count == 1
fall-through (0x082eebd8) is never taken; the cascade
arms follow from the same counts (cascade count
144·r6 − 1 ≥ 143 consumed exactly by the unrolled chain,
0x082eed8a; drain count starts at 544·r6 − 2 ≥ 542,
0x082eedea). Note EX's correction stands: [r4+0x2c] /
[r4+0x40] are arena pointers, not count inputs.

### 0x082b613c (span 914) — 81/87 + 6 dead

std PASS (79 completed, 49 skipped); gen 116 + gen2 49
compared, zero failures; bespoke 1 compared, zero
failures (hand case A; case B is coverage-only by design
— a periodic rescan that never returns, the EX
looping-paths treatment); uncovered exactly {0x082b61f6,
0x082b6200, 0x082b6312, 0x082b632a, 0x082b63da,
0x082b6402}. Invariant (Task EZ; transcription shape
re-checked in FB): at every 0x082b61e4 arrival with both
phase slots zero the two counters are equal and ≤ 7; slot
clears preserve counter ≤ 7 and a counter at 8 freezes
its slot at 1 — the six dead arms are exactly the arms
gated on the impossible states. [r4+0x34] is a phase-1
OUTPUT (store at 0x082b633c), scaling phase 2's divisor.

### 0x082f5fc4 (span 1454) — 29/31 + 2 dead

std PASS (128 cases, 126 completed); gen 148 + gen2 96
compared, zero failures; bespoke 2 compared, zero
failures (EZ2 hand cases A/B); uncovered exactly
{0x082f60b2, 0x082f64ee}. Invariant (Task EZ2): the loop
count [sp+0xc] is stored only as 3 or 6 (0x082f606a /
0x082f6070, selected by [r1+0x40]); 0x082f60b2 needs
count == 1 after the subs at 0x082f60aa; 0x082f64ee
needs [sp+8] == 3 while [sp+8] = (count−1)&3 ∈ {1, 2} at
the dispatch's only entry (0x082f60ae).

### 0x0820a9b4 (span 896) — 53/54 + 1 dead, ceiling closed

std PASS (128 cases); gen 148 + gen2 96 compared, zero
failures; bespoke 16 compared, zero failures (CQ 8 + EZ2
clones 6 + FB indirect-call cases 2); uncovered exactly
{0x0820ac84}. The two FB cases are deep copies of CQ base
case 7 with the seed number KEPT (the EY clone rule) and
entry r3 = 0x0F000001: FB-A declares return 0 → block
0x0820ab48 (r8 bit 0 clear); FB-B declares return 1 plus
a write of byte 4 at [r1+9] — byte 9 of the sp+0x18
buffer is the sp+0x21 byte the body tests — → block
0x0820ab96. Both compared clean, which also proves the
candidate's compiled function-pointer call passes the
mechanism check (a non-`blx rN` emission would have
failed the case, not passed silently). Dead-block
invariant (Task EZ2; re-verified in FB against the
candidate header disassembly): entries to 0x0820ac5c are
exactly the `beq` at 0x0820aab8 (r7 == 0) and the `bne`
at 0x0820aac0 ([r4+3] ≠ 2); 0x0820ac84 needs r7 ≠ 0 at
0x0820ac82, which requires [r4+3] == 2 on the same
unmodified byte — impossible.

## 3. Port-closing accounting

On parent merge of `adjudication-fb.json`:

- **S865: 774 in C / 225 asm of 999** (was 770 / 229):
  +4 C-semantic (0x082eea78, 0x082b613c, 0x082f5fc4,
  0x0820a9b4), all under the dead-arm gate.
- The coverage-partial class's best-known uncovered sum
  moves **3,475 → 3,460**: the four records carried 15
  residual blocks; 2 (0x0820ab48, 0x0820ab96) are now
  covered reachable blocks, and the other 13 — the whole
  proven-dead population named at EZ2 close — are now
  CONVERTED under the maintainer's 2026-12-18 decision,
  not pending. No proven-dead blocks remain in the asm
  population.
- The asm remainder is unchanged in kind: the
  coverage-partial tail (next: the 19–33 band, Task FA's
  slice), the justified stays, the 38 no-extent fragment
  rows (closed population), and the small held
  populations (boot-region remainder, hook-containing and
  Task U holds).

## 4. Files

- Model code, in place: `decomp/cwork/tools/verify_dz.py`
  (INDIRECT_CALL registry + run_unit threading),
  `decomp/cwork/tools/verify_dp.py` (_indirect_check /
  _indirect_apply; trace_run / dn_run_cap /
  directed_run_cap), `decomp/cwork/tools/verify_ej.py`
  (0x0820a9b4 registration + the two FB cases in
  `_cases_0820a9b4`).
- Staged sources: `decomp/src/unassigned/func_082eea78__
  082eea78.c`, `func_082b613c__082b613c.c`,
  `func_082f5fc4__082f5fc4.c`, `func_0820a9b4__0820a9b4.c`.
- Payload: `decomp/cwork/adjudication-fb.json`.

# C-conversion programme — Task CP results (2026-12-14)

Coverage machinery for the holdout population: the 61 functions
Tasks CA and CO left coverage-incomplete (12 from the 32–127 B
recovery population, 49 from the 128–511 B band). Both tasks named
the same two missing pieces — a valid-object seed family and a
combination-aware directed search — and this task built them into
one recovery runner. Tooling: `cwork/tools/cp_recovery.py` (the
runner: provenance analysis, seed synthesis, conjunction solver),
`cwork/tools/cp_driver.py` (subprocess-per-function driver),
`cwork/tools/stage_cp.py` (landing). Machine records:
`cwork/adjudication-cp.json` (merged final adjudication; the
per-pass files `adjudication-cp-*.json`, `adjudication-cp2-*.json`,
`adjudication-cp3-*.json` are the audit trail),
`cwork/baseline-uncovered-cp-{ca,band3}.json`,
`cwork/cp-list-*.json` (populations), `cwork/staged-cp.json`.

## Outcome

- **21 of 61 recovered C-semantic** — 9 of 12 from the CA
  population, 12 of 49 from the CO band. Every promotion is on
  the unchanged discipline: full basic-block coverage plus
  steered differential agreement (≥6 compared cases, 10–15 in
  practice; AAPCS-observable state; frame-address caveat via
  constant delta where it applies). 21 source files landed in
  `decomp/src/`; all spot-compiled clean with GCC 13.2.1 `-Os`.
- **40 stay asm**: 37 coverage-incomplete with the remaining
  blocks and gating recorded per function, and **3 steered
  differential FAILs** the new machinery exposed (below).
- Ledger: exactly the 61 CP records changed (verified by diff
  against the pre-CP ledger); 21 records now C-semantic, 40 asm
  with the CP outcome appended to the reason.
- **Programme totals of 999: 150 C-byte + 209 C-semantic +
  52 asm + 588 unattempted** (CP moved 21 records from the asm
  bucket; the byte tier and the unattempted population are
  untouched).

The CA population — the seeded-memory list-walk family and its
neighbours — mostly fell: 0x0828dbe8 (the canonical five-block
list-walk holdout), 0x081fa540, 0x081faf9c, 0x0820cb74,
0x0826c5e0, 0x082750e0, 0x082776ec, 0x08295454, 0x08296754.
The band-3 population yielded 12, including 0x0828db40 (a
tranche-3 frame-address divergence case, now proven at full
coverage) and 0x0827ce58.

## Machinery built

**Valid-object seed family** (`SeedLayout` in cp_recovery.py).
The runner's provenance analysis (ObjAI) abstracts every value
the original's code can test — argument registers, fields of
objects reached from arguments/globals/callee returns at the
code's own dereference offsets, callee returns, derivations of
those (arithmetic/logic/shift chains) — and records every memory
access with its (root, path, offset, size). The seed family
materialises that abstract object graph as concrete memory:
nodes for every accessed (root, path), pointer fields wired to
child nodes, self-similar pointer fields expanded into chains
(length variants 1–3), argument roots bound as register
overrides, callee-return roots bound as occurrence-0 steering
plans, global (`addr`) roots placed **in place** at their own
address (fields poked at A+off — the same addresses the solver's
poke channel writes). Two fill patterns (zero, index-derived
sequence) plus solver-written field values. Every seed's
construction (roots, binds, node shapes) is recorded per
function in the adjudication record, so a verdict's basis is
auditable.

**Combination-aware directed search.** For each uncovered
block, the solver enumerates distinct CFG paths (simple paths
first, then paths with one loop unrolled — list walks reach
their exit-gated blocks only after an iteration), extracts the
path-condition conjunction edge by edge from the provenance
tags, solves each edge's conditions directly (constant folding,
seed/argument/poke/plan channels, derivation-chain inversion by
forward evaluation over a candidate pool), and assembles the
per-edge solutions as a unit — with channel-conflict detection
(two edges demanding different values on one channel invalidate
the combination, not just the run) and execution-guided
backtracking (the odometer advances at the diverging edge,
deepest-first on conflicts; base cases rotate across iterations
because uncontrolled environment can also gate a path). The
generic CA-era plan phases remain as a final fallback.

**Provenance completions found necessary en route** (each is a
soundness improvement to the abstraction, recorded in code with
its exposing function): store→load provenance forwarding through
memory (0x081fa540's callee-return field, stored then reloaded);
S-variant flag semantics (adds/lsls/… produce an 'arith' flag
the solver inverts through the op); two-operand and
register-operand arithmetic with a constant side; indirect-call
returns steered via the plan default (0x081faf9c); reg-reg
comparisons solved by fixing one side; pointer-base reduction
(cmp P+X vs P+d over one base is a condition on X — 0x0829598c's
header-length equality); two-source derivations (orr with a
shifted register operand — header-word assembly) solved by
joint enumeration; shifted cmp operands; ubfx/sbfx/rev/clz as
derivations; IT-block predicates as pseudo-edges (0x0827cd28's
`it eq; movs` flag); ROM-table fields read statically from the
image and the other side solved against the actual contents
(0x08296754's callback table); seed-binding-aware options (a
condition a seed head already satisfies costs no assignment,
and steering a seed-bound callee goes to occurrence keys so
the binding survives).

**Tooling defects found and fixed, with their exposing
divergences** (established discipline): (1) `assemble()` read
`options` on unconditional path edges, which carry none —
KeyError crashed 16 of 61 first-pass adjudications (exposed by
0x0827cd28); fixed by giving unconditional edges the empty
option list. (2) Flag-setting detection used the base mnemonic,
which strips the S — no arith flag was ever produced (exposed
by 0x0829598c's entry-block `lsls` gate, reported as "flags set
outside analysed span"); fixed by testing the raw mnemonic, and
two-operand `ands r6, r0` (0x0820cb74) now propagates. (3)
The candidate pool lacked the negation family — cmn gates
solve against −k, and 0x0820cb74's `(arg & mask) + 0x7f00000
== 0` needs source 0xf8100000 = −k; pool extended. (4) A seed
option check double-applied the wanted outcome for cbz/cbnz
(synthetic condition codes), both blocking a valid seed
solution (0x08295454) and claiming a false one (0x08275c98);
fixed with an explicit expectation parameter. (5) Non-seedable
roots (flash-resident tables) were materialised as seed objects
and poked; they are now skipped by the seed family and read
statically instead. (6) A driver-level trap worth recording:
cp_driver skips functions already present in its output file,
so re-running into the same adjudication file silently reuses
stale records — two CP passes were re-run after this was
caught (it cost one re-adjudication of 0x08296754, not a wrong
verdict: the stale record was a "stays", never a promotion).

## The 3 differential FAILs

Full or partial coverage under CP-found environments, then
observable divergence — the candidates stay asm on proof
grounds, with the diverging case recorded:

- 0x081fdd20 — memory writes differ (win_14000000) under a
  cp-solved plan, 3 compared cases.
- 0x0821d7c8 — **full coverage reached**, then memory writes
  differ (scratch window) under a cp-solved plan, 1 compared
  case.
- 0x0827a8a0 — candidate did not return under a cp-solved plan
  where the original completed.

Whether these are translation defects or callee-model artefacts
of the more adversarial CP plans is not decided by this task;
the records name the plan and the diverging window for whoever
re-opens them.

## Residual holdouts (40) — shape

- 25 stays are ≤5 blocks short (10 a single block); the other
  15 have 7–40 blocks uncovered, in every case a whole subtree
  behind one or two unsolved gate edges.
- By blocker class (from the final solver records): **15**
  unsolvable-edge provenance — values ObjAI still abstracts to
  `unk` (stack-object fields: the seed family does not
  synthesise `stk`-rooted objects; fixed-address peripheral
  reads, e.g. 0xb0010000 / 0x402445c — read-only registers with
  no static value; pointer+scalar sums tested directly);
  **16** joint-combination search limits (options exist per
  edge but the backtracking search does not find the joint
  assignment inside the run budget — several diverge only at
  the final edge, e.g. 0x0829598c at its last gate); **3**
  differential FAILs (above); **6** mixed/other.
- Three CA-population residuals have precise individual
  blockers: 0x08275c98 — the gating field is written by the
  function itself (constant 1) four instructions before the
  read; reaching the block requires the intervening callee to
  rewrite the field, which the steered-callee model cannot
  express. 0x0827cd28 — one list iteration with a specific
  callee-returned node's fields must set a flag a later cbz
  tests; the joint assignment exists in the option space but
  the search exhausts its budget across the four candidate
  paths. 0x0829598c — every edge is individually solvable
  (including the pointer-equality reduction); the joint
  assignment across the two routes' shared fields is not found
  within budget.

## Is the ≥512 B band (221 functions) worth running?

**Yes — with two machinery additions first, and in size
order.** Reasoning from this task's evidence:

- The CP yield on the hardest residue of the smaller bands was
  21/61 (34%); the ≥512 band is *unattempted*, not residue —
  it has never seen even the CA/CO-era pipeline, whose
  first-pass yield on fresh populations was substantially
  higher (tranche 3: 34/84 final, with plain adjudication and
  steering far weaker than the current runner). A reasonable
  expectation is that the current machinery promotes a large
  fraction of the band's lower half outright.
- Cost is the constraint: CP spent 8,701 coverage runs over 61
  functions (median 114 runs, ~2–4 minutes per function at
  band-3 sizes under no contention). ≥512 B functions carry
  roughly 2–4× the blocks; the path enumerator's caps (4 paths,
  18 blocks) will truncate some deep targets, and the two
  dominant residual classes both grow with size — stack-object
  fields (the `stk` seed family is the single highest-leverage
  addition: it is the named blocker on multiple band-3 stays)
  and joint-combination search (a channel-sharing constraint
  propagation pass, or a larger budget with the deepest-first
  backtracking already in place, is the second).
- Recommendation: build the `stk` seed family (stack slots are
  just another root — the frame layout is derivable from the
  function's own accesses relative to SP, and the harness
  controls the stack window), raise the path caps for the band,
  then run ≥512 B in ascending size order with the same
  promotion discipline. Do not run it with the current runner
  unchanged: the yield would still be real but the tail —
  already 66% at band 3's residue — would dominate the spend.

## Boot-region transferability

Not ported in this task (per brief). The machinery is
runner-agnostic in design — ObjAI provenance, seed synthesis
and the conjunction solver depend only on a Func, an image and
a steered executor — but the boot-region runner differs in its
executor and case model (and its holdouts include MMIO-poll
blocks that need volatile semantics, a class the solver here
records as unsteerable). Porting is a separate, bounded job:
the seed family and solver transfer as-is; the executor
adapter and the MMIO class are the work.

## Files changed (for integration)

- New: `decomp/cwork/tools/cp_recovery.py`,
  `decomp/cwork/tools/cp_driver.py`,
  `decomp/cwork/tools/stage_cp.py`.
- New records: `decomp/cwork/adjudication-cp.json` (+ per-pass
  `adjudication-cp-*.json`, `adjudication-cp2-*.json`,
  `adjudication-cp3-*.json`), `baseline-uncovered-cp-ca.json`,
  `baseline-uncovered-cp-band3.json`, `cp-list-*.json`,
  `staged-cp.json`, this file (`RESULTS-CP.md`); run logs
  `cp-*.log`, `cp2-*.log`, `cp3-*.log` (bookkeeping only).
- New sources: the 21 files in `cwork/staged-cp.json` under
  `decomp/src/unassigned/`.
- Modified: `decomp/ledger.json` — exactly the 61 CP records.

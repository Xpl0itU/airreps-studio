# RESULTS-FZ — joint-value steering over the coverage-partial pool

Task FZ: widen the steering vocabulary to joint values and re-run the
coverage-partial pool. Payload: `adjudication-fz.json` (the parent
merges; this task does not touch the ledgers). Staged promotion
sources under `decomp/src/app/<band>/` per the FG2 layout.

## 1. Closing table

Population: every record whose verdict in adjudication-fx.json /
adjudication-fv.json / adjudication-fy.json is a coverage-partial
PASS — extracted from the payloads, exactly 1,074 records
(FX 963 + FV 91 + FY 20, pairwise disjoint).

| sub-pool | records | PROMOTE | STAY |
|----------|--------:|--------:|-----:|
| FX       |     963 |     535 |  428 |
| FV       |      91 |      30 |   61 |
| FY       |      20 |      16 |    4 |
| **total**| **1,074** | **581** | **493** |

Stay classes (493): coverage-partial 479, formed-input divergence
12, no-comparable 1, thin (below the 4-case bar) 1.

581 of the pool's records convert: 54.1%. 578 of the 581 promotions
carry at least one joint-steering case; 3 promoted on the base +
single-change case set alone under re-adjudication.

Programme position once the parent merges this payload onto the
post-FY state: S865 3,644 + 581 = **4,225 in C of 11,278 active
census rows (37.5%)**.

## 2. The joint-steering mechanism (as built)

All in `tools/ft_formed.py`, behind the default-off `JOINT_STEERING`
flag; FT/FW/FX/FY behaviour is unchanged unless a caller opts in.
`verify_band._run_cov` gained opt-in `pokes`/`call_model` kwargs so
coverage attribution reproduces the compared run exactly for
poke/call-model-steered cases (defaults reproduce the old
environment; only the joint phase passes them).

Where the one-change-at-a-time sweep stalls, the joint phase runs
per still-uncovered block:

1. **Path**: predecessor walk over the function's block graph from
   the ENTRY block to the uncovered block (max depth 6 edges).
   Every edge on the path contributes its predicate — paths start
   at the entry block, never at an already-covered block, because
   entering a covered block mid-run carries its own incoming
   predicates (smoke-test conviction on 0x081ed944: the final edge
   also needed arg0 ≤ 3, which the covered-block start hid).
2. **Sites**: a sites-mode provenance sweep (`derive(..., sites)`)
   records, per flag-setting instruction (cmp/cmn/tst/cbz/cbnz/
   S-suffix ALU/tbb/tbh), the operand provenance AT THAT POINT,
   including two forms the base sweep cannot use: `callret`
   (r0 after a call) and `nld` (nested load through a pointer
   field). Verified: derive with and without sites returns an
   identical base structure; the sites-only forms resolve to None
   everywhere the base sweep consults provenance, so case
   formation is unchanged.
3. **Solve**: each edge's governing site (last flag-setter before
   the branch in its block) is turned into direct assignments
   (NULL tests on pointer operands) plus joint requirements
   (location, kind, cc, other-operand value, side). Requirements
   on one location are solved jointly over a candidate set built
   from the compared constants (±1, xor 1, 0..16, negation, sign
   boundaries, the location's base-case value); conditions are
   evaluated with `_cond_true` against capstone's arm_cc table
   (unit-checked incl. signed/unsigned lt/ge/hs, cmn, tst,
   mov/movn).
4. **Case**: the solved assignment becomes a formed case —
   scalar_overrides / nested_overrides / null_fields / argument
   registers / pointer-global poke-0 / a Task DZ `call_model`
   entry for callee returns — run on BOTH sides (the call model
   is passed to the original and the candidate alike). A joint
   case that fails the differential fails the record (standing
   steering discipline: every added case must compare identical);
   a joint case whose ORIGINAL does not complete is discarded as
   not completable under the full contract, never counted.

Budget: 32 joint cases per record (`JOINT_BUDGET`).

## 3. What the joint phase drew

862 of 1,074 records drew at least one joint case; 1,416 joint
cases total: 1,293 pass, 111 skip (original not completable on the
drawn assignment — discarded per discipline), 11 fail, 1
nonreturn-candidate (the 12 divergences of §5).

Assignment locations across the 1,416 cases (a case assigns 1–6
locations; pairs and triples dominate the multi-location tail):

| location | assignments |
|----------|------------:|
| callee return (call_model) | 1,125 |
| scalar global | 691 |
| scalar arg | 530 |
| scalar field | 139 |
| pointer-arg NULL | 94 |
| null test (field/global) | 36 |
| nested field | 37 |

Locations per case: 1 → 642, 2 → 438, 3 → 230, 4 → 78, 5 → 23,
6 → 3, 0 → 2. The dominant joint shape in this pool is a callee
return combined with one scalar (global or arg): most uncovered
arms sit behind a call's return value AND a scalar gate, which is
exactly the combination the one-change sweep cannot draw.

## 4. Tooling conviction inside the run: `_solve_site` IndexError

122 records (11.4% of the pool) errored in the first pass with
`IndexError: tuple index out of range`. Root cause, convicted by
traceback on 0x081e291c: `_solve_site`'s NULL-test branch built
its assignment key through a dict literal keyed by location kind;
the literal evaluated `loc[2]` for every kind, but the
pointer-global and pointer-arg location tuples have only two
elements. Any record whose uncovered arm was gated on a
pointer-global or pointer-arg NULL test crashed the whole
adjudication (before this fix those records received no verdict
at all from FZ, not even the base formed chain).

Fix: the key is built conditionally per kind. Verified: the
crashing record adjudicates (stays coverage-partial on its own
merits, 3/9), and the smoke record 0x081cbf28 still promotes
5/5 identically. The 122 error entries were cleared from the raw
checkpoints and re-run under the fixed code: 85 of the 122
promoted. Final raw state: 1,074 records, 0 error entries.

## 5. The 12 divergences (PASS → divergence flips)

Every divergence in this tranche is a joint case: an assignment
the single-change sweep never drew, on which the ORIGINAL
completes and the CANDIDATE disagrees. Unconvicted — recorded
with their drawn assignments in the payload verdicts; the shape
is named here because it repeats:

- 10 of 12 involve a callee-return assignment (ret = 0x0 or
  0xffffffff): the candidate's behaviour behind a modelled
  callee return differs from the original's (r0 differs ×7,
  memory writes differ ×2, candidate nonreturn ×1).
- 0x082109f4 and 0x082124d8 diverge on field/global + return
  combinations without a plain ret-only draw.
- 0x08342dd8 / 0x08342ea8 (a sibling pair): identical draw
  (arg3=0xf, fld0:0=0x0, ret=0x2), identical differing write
  window — a systematic candidate defect shape, not noise.

These 12 flip from coverage-partial PASS (FX/FV) to divergence
stays. They are the pool's only candidate-defect leads and the
natural first look for a future conviction tranche; FZ does not
convict them (no minimal reproduction isolated here).

## 6. Stay diagnosis — what remains undrawable (479 coverage-partials)

Per-block reasons recorded in each raw entry's `joint_diag`
(blocks / records affected; a record can carry several):

| reason | blocks | records |
|--------|-------:|--------:|
| gate value provenance not steerable (no-operand: the compared register's value is produced by an instruction form the provenance sweep does not model) | 245 | 103 |
| joint case satisfied its derived predicates and passed, but the target block was not entered — a further condition on the path is not modelled (state carried across calls / loop-carried state the path model cannot see) | 191 | 123 |
| gate on a pointer value beyond a NULL test | 115 | 41 |
| gate on fixed values the formed input cannot change | 103 | 55 |
| joint assignment drawn but the original does not complete on it (not completable under the full contract) | 91 | 70 |
| gate on a logic/shift result the solver does not invert | 76 | 36 |
| no path of ≤ 6 edges from the entry block | 75 | 35 |
| joint predicates on one location have no common value in the candidate set | 52 | 36 |
| joint assignment already drawn (dedupe across blocks) | 36 | 31 |
| no flag-setting site governs the gate branch | 26 | 7 |
| gate value provenance not steerable (fld+ / gld+ / derived-pointer / rhs forms) | 61 | 39 |
| gate couples a location to a value with no drawable base (callee-return 18, scalar-global 12, scalar-field 4, scalar-arg 2) | 36 | ~20 |

Named ceilings, in the brief's terms: **state carried across
calls** and **loop-carried predicates** present as the
"predicates satisfied, block not entered" class (123 records) —
the path model sees compare sites, not state a callee leaves
behind or a previous iteration establishes; **input relations
beyond the derived structure** present as the no-operand /
fld+ / gld+ / derived-pointer provenance classes (142 records)
and the no-drawable-base couplings; **pointer-value gates**
beyond NULL tests (41 records) and **fixed-value gates** (55)
are structural: the formed input cannot express them at all.
208 of the 479 stays drew zero joint cases — every uncovered
block's path solve failed before a draw (the pre-draw reasons
above).

## 7. Regression sweep

`tools/fz_sweep.py`: 51 already-promoted records (all 12 FT
promotions + every 50th FX promotion + every 6th FY promotion),
each adjudicated twice under its origin configuration with
JOINT_STEERING off vs on. Property per record: the non-joint
case statuses are identical between runs, the record promotes
under both, and no joint case fails. **Result: 51 records,
0 violations** (`fz-sweep.json`). The extension only ADDS cases;
the property the brief required is verified explicitly, not
assumed. (One known conservative limitation: `verify_band._run_cov`
does not map the ENTRY_REGS page, so joint coverage attribution
for the one ENTRY_REGS record in the pool, 0x0833f2ac, can only
under-count, never over-count.)

## 8. Incidents

Runtime restarts killed the background shards repeatedly: the
main 3-shard run twice (at 295 and 575 checkpointed), the
122-record fix run's shard 1 once (silent death at 2 of 34,
relaunched from checkpoint), the regression sweep once (at
3/51), and the first gates invocation once (relaunched under
nohup). Per-record checkpointing absorbed every kill: zero
records lost, final raw union verified at exactly 1,074 with
0 error entries. One shard-1 remainder was split across a
fourth raw file mid-run to parallelise the tail; the assembler
and gates merge raws 0–6. Total wall time ≈ 19 h, dominated by
restart churn and the 1.5-core box, not by adjudication
(~17–30 s/record uncontended).

## 9. External route

Used nowhere. Every record in the pool already had a candidate
from FT/FV/FY; the binding constraint was steering, not
generation — the same finding as FX. No external model was
consulted and no firmware material left the box.

## gates

Standing Ship-It pattern, `tools/fz_gates.py` → `fz-gates-out.json`:

- (a) headers vs raw: ALL 581 promotions checked (the brief's
  ≥10% plus every promotion whose steering used a joint shape —
  here that is 578 of 581, so the check ran at 100%): header
  comparable/coverage figures match the raw entries, no
  fail_detail, full coverage — 0 problems.
- (b) counts re-derived from the raw shards: payload rows
  1,074 == raw rows 1,074; payload promotions 581 ==
  raw-derived promotions 581; agreement True.
- (c) syntax: all 581 staged sources pass
  `arm-none-eabi-gcc -fsyntax-only` as a set — 0 failures.
- (d) name-scrub over all FZ products (payload, raws, fz-*.json,
  run/fix/sweep/gates logs, the fz_*.py tools, ft_formed.py,
  verify_band.py, RESULTS-FZ.md, staged sources): 612 files,
  0 occurrences.
- (e) segment confinement with sources staged:
  `build_segment.py --model 865 --baseline custom` rc=0,
  `confinement_pass: true`, diff 8,012 bytes (the standing
  custom-baseline diff). Pre-integration caveat: the staged
  sources are inert until the parent merges
  `adjudication-fz.json` into the ledger; the post-integration
  rebuild is the parent's check.

**GATES: PASS**

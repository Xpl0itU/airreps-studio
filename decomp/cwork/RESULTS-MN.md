# RESULTS-MN — clean-name migration, Task ML callee-closed set (Task MN, 2026-12-29)

Batch: the 25 callee-closed records of Task ML's fresh
census (RESULTS-ML §1: the named, unmigrated, C-form pool
of 119, minus its 94 callee-blocked records). **Outcome:
0 of the 25 migrated, and every record is accounted for.**
14 were excluded at fresh re-verification on the current
tree — 4 no longer hold a C standing (Task MQ demoted
them to asm after ML's census) and 10 are derivation-diff
(B4) records, excluded by the criterion every migration
batch applies. The remaining 11 were gated: **0 done** —
7 coverage-partial and 3 no-comparable baseline refusals
(baseline == variant on every measured field, 0 failures:
the rename is provably neutral, but the baselines do not
reproduce the standings at full block coverage on the
current route, so there is no exact hold to restate) and
1 build error (0x08238184, the recorded llvm-et@-Os
compile failure, reproduced verbatim). Nothing was
forced; no standing was touched. Payload
`adjudication-mn.json` is empty (0 rows); the ledger is
untouched; the headline is unmoved (§7). Artefacts:
`decomp/cwork/mn/` (census, selection, variants, gate
rows, simulations, scripts). All work ran in a scratch
worktree (`mn-wt`) based on origin/main 444b4cda7; the
shared tree was never touched. The FIXED generator
(Task LK, `assign_clean_names`) and IT2's simulator pair
were the only registry machinery used. Task MN was first
blocked by an execution-risk check on the checkout; the
maintainer gave the plain go-ahead on 2026-12-29 and the
batch then ran as briefed.

## 1. Census re-derivation (mn_census.py)

ML published the 94 blocked records per-record
(`ml-census2.json` blocked_detail) but never listed the
25 closed ones. mn_census.py recomputes ML's split with
ml_census2.py's definitions verbatim, on ML's own base
state (ledger + registry at dd9ad2e25, the commit
RESULTS-ML was based on; source texts from the current
tree). Faithfulness is proven, not assumed: **pool = 119,
blocked = 94, and the recomputed blocked set equals
ml-census2.json's blocked_detail exactly** — which also
proves no pool source changed between ML's census and
this run. The closed 25 (full list in mn-census.json):

0x081ca1ac, 0x081ca424, 0x081ca444, 0x081ca468,
0x081cc1ca, 0x081e30bc, 0x081e4488, 0x081fae8c,
0x08235c6c, 0x08238184, 0x082423f8, 0x0825c4bc,
0x0826b9d4, 0x0828329a, 0x08291a60, 0x082961d6,
0x082d259e, 0x082d2f80, 0x082d32a0, 0x082e87dc,
0x082f1c7c, 0x082f50a0, 0x08303ab0, 0x0833d9d2,
0x0834328e.

## 2. Selection — re-verified fresh on the current tree (mn_select.py)

Criteria unchanged from select_b1.py as Task MK applied
them. Of the 25: **11 eligible, 14 rejected**, every
rejection one of two classes:

- **Not a converted ledger row (form = asm) — 4:**
  0x081ca424, 0x081ca444, 0x081ca468, 0x0825c4bc. At
  ML's census these held C-semantic standings; Task MQ
  has since integrated Task MM's payload, whose six
  authorised demotions include these four (MM measured
  them FAIL on the current chain, digit-identical to
  their era baselines). A migration restates a C
  standing; these records no longer hold one, so there
  is nothing for this batch to restate. They are the
  re-certification line's, exactly as MQ left them.
- **Derivation-diff (B4) — 10:** 0x081e4488, 0x081fae8c,
  0x08235c6c, 0x082423f8, 0x0826b9d4, 0x0828329a,
  0x08291a60, 0x082961d6, 0x08303ab0, 0x0833d9d2.
  Members of IT's derivation sweep (their registry
  symbols come from the patched derivation route, not
  the legacy one); IT2, LJ, LV, MF and MK all excluded
  this class from migration batches by this same check,
  and this batch does not bend the rule for its own
  pool. They remain named, unmigrated, C-form and
  callee-closed — B4's property, restated in §8.

The 11-record batch (mn-batch.json): 0x081ca1ac,
0x081cc1ca, 0x081e30bc, 0x08238184, 0x082d259e,
0x082d2f80, 0x082d32a0, 0x082e87dc, 0x082f1c7c,
0x082f50a0, 0x0834328e.

## 3. Gate environment — daemon built in-worktree and cross-validated (MF §2 heeded)

The iv4-wt daemon binary LV pinned was NOT used (it
SIGILLs on the current host). The daemon was rebuilt in
this worktree from the committed source via
`tools/ae2run/build.sh` (native recipe): sha256
`89772766b73f103a191cb4dc75d96ebc7131c114629c38778a0d5bd22c768615`,
hostsig `45258db9ba7a15ef`. Gates ran through the LV/MF
pin mechanism (AE2RUN_BIN + AE2RUN_HOST_OFF=1) pointed
at this binary. **Verdict equivalence was proven before
the batch gate**: fresh legs on 3 LV-migrated records
reproduce LV's recorded variant keysets exactly, 3/3 —
0x081cb170, 0x081cb184, 0x081cc0c6, all MATCH
(`mn_daemon_xcheck.py`, `daemon-xcheck.json`).

## 4. Variant construction and simulation

Variant construction (make_variants2.transform, imported
verbatim): **11 written, 0 with leftovers, 0 errors** —
every batch record's migrated source constructs cleanly;
bindability is not what refuses this batch. Simulation
with the fixed generator/simulator pair (mn_sim.py):

| run | result |
|---|---|
| all 11 candidates, single-shot | clean: 0 duplicates, 0 not-landing, 0 renamed others |
| all 11, greedy in batch order | 11/11 stageable |
| gated-done set (empty), single-shot + greedy | clean trivially: 0 stageable, 0 refused |

The renumber model refuses nothing here either. The
batch is refused at the exact-hold gate, downstream of
both.

## 5. Exact-hold gates (mn-rows.jsonl, 11 rows)

IT2 criteria unchanged (baseline reproduces the standing
at ≥ its tier, 0 failures, full block coverage; variant
== baseline on verdict, comparable, failures, blocks and
candidate .text bytes). **0 done, 10 validation-failed,
1 error.** In all 10 validation-failed rows the variant
leg equals the baseline leg on every field — the rename
itself is neutral — and the refusal is the baseline's:
it does not reproduce the record's C-semantic standing
at full block coverage on the current route.

| record | baseline verdict | comparable | failures | blocks | .text |
|---|---|---|---|---|---|
| 0x081ca1ac | coverage-partial | 35 | 0 | 14/41 | 864 B |
| 0x081cc1ca | no-comparable | 0 | 0 | 0/2 | 12 B |
| 0x081e30bc | coverage-partial | 35 | 0 | 3/4 | 18 B |
| 0x082d259e | coverage-partial | 31 | 0 | 2/3 | 24 B |
| 0x082d2f80 | coverage-partial | 1 | 0 | 4/6 | 26 B |
| 0x082d32a0 | coverage-partial | 1 | 0 | 4/6 | 28 B |
| 0x082e87dc | coverage-partial | 57 | 0 | 4/17 | 788 B |
| 0x082f1c7c | coverage-partial | 58 | 0 | 6/49 | 1964 B |
| 0x082f50a0 | no-comparable | 0 | 0 | 0/47 | 928 B |
| 0x0834328e | no-comparable | 0 | 0 | 0/4 | 54 B |
| 0x08238184 | error — baseline compile fails | — | — | — | — |

0x08238184's error is the driver dying at the baseline
leg's compile: `clang: error: unknown argument:
'-fno-isolate-erroneous-paths-dereference'` under its
recorded build llvm-et@-Os — the mechanism MF recorded
for this record and MM reproduced; this run is the third
independent reproduction. No verdict exists to hold
against, so no migration can be gated.

**Corroboration that these are the records' properties,
not this run's:** IT2's own gate rows for 0x082d2f80 and
0x082d32a0 are validation-failed with the identical
figures (coverage-partial, comparable 1, blocks 4/6,
26/28 B) — this batch's daemon, cross-validated in §3,
reproduces IT2 digit for digit. MM's re-certification
rows for the three no-comparable records (0x081cc1ca,
0x082f50a0, 0x0834328e) record the identical outcome
(no-comparable, comparable 0, blocks 0/2, 0/47, 0/4) on
the current route; MM carried them as recipe-dependent
annotations, standings untouched. The coverage-partial
seven are the same shape MM found across its population:
era standings whose current case sets leave blocks
unexercised.

**Why refusal is the disciplined outcome:** a migration
batch may only restate a standing its baseline
reproduces exactly. IT2 refused its 13 baseline-leg
records of these same shapes (7 coverage-partial,
3 no-comparable, 3 FAIL); MF refused 0x0825c4bc with
baseline == variant on every field because the baseline
did not hold the standing. These 11 sit in exactly that
class. What unblocks them is corpus growth that
exercises their unexercised blocks — the
re-certification line's work — and, for 0x08238184, a
route that can compile its recorded build. Renaming
them anyway would restate standings on evidence the
gate does not have.

## 6. Caller gates

Not run, on Task ML's precedent: caller gates exist to
check outside callers against staged bindings, and this
batch stages nothing — there are no changed bindings
for a caller to be gated against. Running them would be
theatre. (mn_caller_gate.py was prepared and not used,
and is not part of the committed tooling.)

## 7. Staging, registry, ledger

Nothing staged (the gated-done set is empty), so the
registry was not regenerated — with no staged set, a
regeneration would only import unrelated population
drift from other tranches' landings (the LK/LV
precedent). Payload `decomp/cwork/adjudication-mn.json`
is empty (`{}`): record-diff against the ledger is 0
rows by construction and the ledger file was never
written by this tranche. Recount on the untouched tree:
**7,330 in C of 11,228** (7,313 C-semantic + 17 C-byte,
plus 5 out-of-census C-semantic) — unmoved, as a
zero-migration batch requires. Confinement on the
untouched tree: `build_segment.py --model 865
--baseline custom` → `"confinement_pass": true`, built
segment sha
`3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148`
unmoved.

## 8. Closing census

- Clean-name migration cumulative: 58 (IT2) + 29 (LJ) +
  51 (LV) + 148 (MF) + 66 (MK) + **0 (MN) = 352 records**
  — unchanged.
- ML's named, unmigrated, C-form pool of 119 restates
  as **115** on the current tree: the 4 demoted records
  of §2 (0x081ca424, 0x081ca444, 0x081ca468, 0x0825c4bc)
  left the pool when Task MQ demoted them to asm. The
  115 = **94 callee-blocked** (ML's set, untouched) +
  **21 callee-closed but unmigrated**: the 10
  derivation-diff (B4) records of §2 and the 11
  gate-refused records of §5 (7 coverage-partial,
  3 no-comparable, 1 build-error). No member of the 25
  remains unaccounted for: 25 = 0 migrated + 4 demoted
  out of the pool + 10 B4 + 11 gate-refused.
- B1 remainder (15 recipe-sensitivity, MK §7) and B3
  (6,574 placeholders, IT census figure) are not
  re-derived here; 0x08238184 is shared between this
  batch's refusals and MF's 2, as MF counted it.

## 9. Gates

- Census faithfulness: recomputed blocked set ==
  ml-census2.json blocked_detail, exactly (§1).
- Simulation before gating (§4): pass, fixed generator
  only, single-shot clean over all 11 candidates.
- Exact-hold gate per record: 0/11 done; refusals are
  baseline-leg properties, itemised in §5 and
  corroborated against IT2's and MM's independent
  measurements where those exist.
- Daemon provenance and cross-validation: §3 (in-worktree
  build, LV keysets 3/3 MATCH; the iv4-wt binary was
  never used).
- Ledger: untouched; record-diff 0 rows; headline
  recount unmoved (§7).
- Confinement: pass on the untouched tree, segment sha
  unmoved (§7).
- Name scrub over all MN artefacts, the payload and
  this file: **0** (pattern from `~/workspace/.scrub-name`,
  read, never printed). The maintainer's personal name
  appears nowhere in this batch.

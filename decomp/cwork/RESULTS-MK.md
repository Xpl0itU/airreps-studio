# RESULTS-MK — clean-name migration, B1 FINAL batch (Task MK, 2026-12-29)

Batch: the 66 never-in-batch B1 records of RESULTS-MF §7 —
**66 migrated, 0 refused**. This closes the B1 eligible
population: every B1 record that can migrate under the
current gates has migrated, and the B1 remainder is the
15 recipe-sensitivity records only (§7). Every record is
a restatement (clean-name migration); no standing changes
form, and the ledger headline is unmoved (§6). Payload:
`decomp/cwork/adjudication-mk.json`, integrated into
`decomp/ledger.json` by this tranche (§6). Artefacts:
`decomp/cwork/mk/` (selection, batch, variants, gate rows,
caller rows, simulations, staging, regen census, scripts).
All work ran in a scratch worktree (`mk-wt`) based on
origin/main 2b801c32d; the shared tree was never touched.
The FIXED generator (Task LK, `assign_clean_names`) was
used throughout; the pre-fix generator was not.

## 1. Selection (recomputed fresh at task start)

The pool is IT2's `b1-order.json` "rest": 216 records, all
app subsystem. Eligibility was re-verified record by record
on the current tree (post-MF registry, fixed generator)
with select_b1.py's criteria unchanged, plus the current
tranches' active sets (IR8/IR9 draws, selections and port
metadata). Result: **148 rejected, all one class —
already-migrated** (Task MF's keeps, which now satisfy the
fully-migrated test); **68 still eligible** = the 66
never-in-batch records + MF's 2 baseline-leg refusals. The
batch is the still-eligible set minus MF's batch set, so
the 2 refusals (0x0825c4bc, 0x08238184) are excluded by
construction and were not touched — they are the
re-certification tranche's (§7). Batch = 66, deferred
beyond batch = 0. (`mk_select.py`, `mk-selection.json`,
`mk-batch.json`.)

## 2. Gate environment — daemon built in-worktree and cross-validated (MF §2 heeded)

Per MF §2, the iv4-wt daemon binary LV pinned was NOT
used (it SIGILLs on the current host). The daemon was
rebuilt in this worktree from the committed source via
`tools/ae2run/build.sh` (native recipe): sha256
`991f7240ceac91590b5e91fd6ce431d9f886da0e41b250a6d32c659fc84db70c`,
hostsig `ce3fd0536697590d`. Gates ran through the same pin
mechanism as LV/MF (AE2RUN_BIN + AE2RUN_HOST_OFF=1)
pointed at this binary. **Verdict equivalence was proven
before the batch gate**: fresh legs on 3 LV-migrated
records (their current sources under their clean names —
exactly LV's variant-leg inputs) reproduce LV's recorded
variant keysets exactly, 3/3 — 0x081cb170, 0x081cb184,
0x081cc0c6, all MATCH (`mk_daemon_xcheck.py`,
`daemon-xcheck.json`).

## 3. Exact-hold gates (mk-rows.jsonl, 66 rows)

IT2 criteria unchanged (baseline reproduces the standing
at ≥ its tier, 0 failures, full block coverage; variant ==
baseline on verdict, comparable, failures, blocks and
candidate .text bytes): **66 done, 0 validation-failed,
0 error, 0 deferred-leftovers** (variant builder reported
0 leftovers over all 66). No refusal of any class; no
standing was touched by a failed gate because there were
no failed gates.

## 4. Simulation (fixed generator / simulator pair)

| run | result |
|---|---|
| all 66 candidates, single-shot | clean: 0 duplicates, 0 not-landing, 0 renamed others |
| all 66, greedy in batch order | 66/66 stageable |
| gated 66, single-shot | clean: 0 / 0 / 0 |
| gated 66, greedy | 66/66 stageable |

The carried-name generator again leaves no stability
class: no bystander renamed in any run.

## 5. Caller gates (IT2/LJ/LV/MF practice, IS precedent)

106 distinct converted callers bind a batch record (by
`ext_<addr>` or clean name); cap-48 deterministic sample
gated, baseline leg only, run before staging: **24
reproduce, 22 baseline-not-reproduced, 2 driver errors**
(the callers' own chain properties on this tree,
itemised in `mk-caller-rows.jsonl`). Skipped and counted:
0 in an active tranche set, 0 converted records with
missing sources. Per the IS precedent these are
pre-existing caller properties and do not block the batch.

## 6. Staging, registry, ledger

- 66 sources moved to their clean-name paths, 0 drift
  (staged bytes == gated variant bytes for every record).
- Registry regenerated deterministically at the settled
  tree state with the fixed generator (overlay-ledger
  route) and committed with the batch: 7,300 entries,
  676 named rows (population drift vs MF's file is other
  tranches' conversions landing since; census in
  `registry-census-mk.json`). **Clean-name changes outside
  the staged set: 0.** No staged name is ambiguous
  (`ambiguous_staged` empty); every staged record lands on
  symbol == clean_name == assigned name, indexed in
  by_clean_name.
- Ledger integration (this tranche, from the scratch
  worktree): record-diff = exactly the 66 payload rows,
  `c_conversion` only, subfields by/date/proof/source
  (LV/MF shape; the ledger `symbol` field keeps its
  pre-migration text, as in LV/MF). Recount: **7,295 in C
  of 11,228** (7,278 C-semantic + 17 C-byte; 5
  out-of-census) — unmoved, as restatements require.
- Confinement, on the integrated tree:
  `"confinement_pass": true` (stock_confinement), built
  segment sha
  `3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148`
  unmoved; 8,012 diff bytes, all inside the change set,
  0 ranges outside.

## 7. B1 CLOSING CENSUS

- Clean-name migration cumulative: 58 (IT2) + 29 (LJ) +
  51 (LV) + 148 (MF) + 66 (MK) = **352 records**.
- **B1 remainder = 15 records, all recipe-sensitivity** —
  the re-certification tranche's, none touched by this
  batch, none forced:
  - IT2's 13 baseline-leg refusals (the recorded build
    config does not reproduce the record's own standing
    through the driver route; the class as named in
    RESULTS-IT2 and carried through LV/MF).
  - MF's 2, of two distinct mechanisms (RESULTS-MF §3):
    0x0825c4bc — baseline verdict FAIL against its own
    C-semantic standing under its recorded config (the
    IT2 recipe-sensitivity shape exactly; baseline ==
    variant on every field, so the rename itself is
    neutral); 0x08238184 — its recorded build is
    llvm-et@-Os (pool-harvest) and the route's clang
    rejects the GCC-only flag
    '-fno-isolate-erroneous-paths-dereference' at the
    baseline leg's compile, so no verdict exists to hold
    against. Counted in this class per MF §7, its distinct
    mechanism named here as there.
- B2 (238 hub-blocked) and B3 (6,574 placeholders)
  untouched (IT's census figures, restated; this batch
  does not re-derive them).

### What unblocks B2 — the naming line's next design question (design only, not attempted)

B2's 238 records are blocked by hub structure, not by any
per-record property: a small set of hub functions is
called from a large share of the population (the top hub,
0x08309260, blocks 46 records), and a migration set is
only admissible when it is callee-closed — every caller
of a renamed symbol must either be in the set (so its
binding is rewritten in the same step) or provably keep
binding across the rename. A hub's caller set spans
subsystems and batch boundaries, so no B1-sized set
containing the hub is callee-closed, and no set containing
a caller but not the hub can be proven safe either; the
hub therefore freezes its whole caller fan-out. Three
design directions, in the order this tranche would test
them: (1) **atomic fan-out migration** — treat a hub plus
its complete caller closure as one indivisible migration
unit, gated as a unit (the closure is finite and
enumerable from the registry; the cost is one very large
exact-hold run and a single all-or-nothing staging);
(2) **carried alias binding** — extend the fixed
generator's carried-name state with a deliberate alias
entry, so callers keep binding to the hub's old name as a
registry-level alias for exactly one migration step while
the hub itself takes its clean name, then retire the
alias once the caller population has migrated (this
changes what "binding" means in the registry and needs
its own faithfulness proof in the simulator before any
use); (3) **caller-first ordering** — migrate the caller
population in waves ordered so that each wave's bindings
to the hub are rewritten to a stable intermediate form,
leaving the hub itself for last. Direction (1) needs no
new mechanism and is the conservative default; (2) is the
only one that scales if several hubs interlock. Choosing
between them — and whether B2's yield justifies either —
is the next design question for the naming line. B3's
6,574 placeholders sit behind B2 in IT's ordering and are
not re-examined here.

## 8. Gates

- Simulation before staging (§4): pass, fixed generator
  only, single-shot clean.
- Exact-hold gate per record: 66/66 (§3).
- Caller gates: run and itemised (§5), non-blocking
  per IS.
- Registry landing verification: every staged record's
  entry has symbol == clean_name == assigned name and
  source == new path; clean-name changes outside the
  staged set: 0.
- Syntax: gcc13 + gcc15 `-fsyntax-only` over all 66
  staged sources as a set: 0 failures (run inside
  `mk_stage.py`). ADDRTOK grep gate per staged file: 0
  address-shaped tokens.
- Daemon provenance and cross-validation: §2.
- Confinement: pass, segment sha unmoved (§6).
- Name scrub over all MK artefacts, the payload, the
  registry and this file: **0** (pattern from
  `~/workspace/.scrub-name`, read, never printed). The
  maintainer's personal name appears nowhere in this
  batch.

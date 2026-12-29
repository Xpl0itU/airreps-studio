# RESULTS-MF — clean-name migration, B1 continuation batch (Task MF, 2026-12-29)

Batch: the next 150 of Task IT2's 216 never-in-batch B1
records, in IT2's established order — **148 migrated**, 2
gate-refused on baseline-leg grounds (§3). Every record is
a restatement (clean-name migration); no standing changes
form, and the ledger headline is unmoved (§6). Payload:
`decomp/cwork/adjudication-mf.json`, integrated into
`decomp/ledger.json` by this tranche (§6). Artefacts:
`decomp/cwork/mf/` (selection, batch, variants, gate rows,
caller rows, simulations, staging, regen census, scripts).
All work ran in a scratch worktree (`mf-wt`) based on
origin/main 86b72049b; the shared tree was never touched.

## 1. Selection (recomputed fresh at task start)

The pool is IT2's `b1-order.json` "rest": 216 records, all
app subsystem. Eligibility was re-verified record by record
on the current tree (post-LV registry, fixed generator)
with select_b1.py's criteria unchanged, plus the current
tranches' active sets (IR8/IR9 draws, selections and port
metadata — 93 addresses collected; LN's population is asm
standings and cannot collide). **All 216 still eligible** —
no rejections of any class. Batch = the first 150 in IT2
order; the remaining 66 stay never-in-batch (§7).
(`mf_select.py`, `mf-selection.json`.)

## 2. Gate environment — the LV-pinned daemon is dead on this host; rebuilt and cross-validated

The first gate attempt produced 38 error rows, every one
"ae2run daemon died mid-job". Root cause, established by
direct replay: the iv4-wt daemon binary Task LV pinned
(sha256 dfbca956…) now dies with **SIGILL** on job
execution on the current host (AMD EPYC 7D13; AVX2 present,
no AVX-512). The daemon answers init normally; the same
captured job replayed against it exits -4 (SIGILL), and
the same driver leg fails identically from lv-wt — the
tree is not the difference, the host is. This is exactly
the failure Task GV's host-signature mechanism exists for;
the AE2RUN_BIN + AE2RUN_HOST_OFF=1 pin bypasses that
check, which is how the stale binary came to be used.
The 38 error rows were discarded and the rows file
restarted; no verdict was ever taken from the dead daemon.

Remedy: the daemon was rebuilt in this worktree from the
committed source via `tools/ae2run/build.sh` (native
recipe), sha256
36e7ce37d9f9c241cf9814cd50636a9a5e297422b61dcd0bea6721d4440a9564,
hostsig c9b9d56074ffdc1d — and the build is reproducible
(a second full build after an interrupted managed-path
rebuild produced a bit-identical binary). Gates then ran
through the same pin mechanism as LV, pointed at this
binary. **Verdict equivalence with LV's daemon was proven
before the batch gate**: fresh legs on 3 LV-migrated
records (their current sources under their clean names —
exactly LV's variant-leg inputs) reproduce LV's recorded
variant keysets exactly, 3/3 (`mf_daemon_xcheck.py`,
`daemon-xcheck.json`). One operational note: the client's
managed path (no pin) triggered an ae2run_host PGO rebuild
in this worktree and was abandoned for the pin route; the
interrupted rebuild's clean removed the first binary,
which was rebuilt as above.

## 3. Exact-hold gates (mf-rows.jsonl, 150 rows)

IT2 criteria unchanged (baseline reproduces the standing
at ≥ its tier, 0 failures, full block coverage; variant ==
baseline on verdict, comparable, failures, blocks and
candidate .text bytes): **148 done, 1 validation-failed,
1 error** — both refusals are baseline-leg properties of
the shipped source under its recorded build config,
before any rename question arises; standings untouched,
records unmigrated:

- 0x0825c4bc — validation-failed: baseline verdict FAIL
  (34 comparable, 1 failure, 4/5 blocks) against a
  C-semantic standing; baseline == variant on every field,
  so the rename is neutral. The IT2 recipe-sensitivity
  shape (baseline does not reproduce its own standing
  through the driver route).
- 0x08238184 — error, deterministic across two runs:
  its recorded build is llvm-et@-Os (pool-harvest) and the
  route's clang rejects the GCC-only flag
  '-fno-isolate-erroneous-paths-dereference' at the
  baseline leg's compile (cprobe). No verdict exists to
  hold against; the record cannot be gated through this
  route under its recorded config.

## 4. Simulation (fixed generator / simulator pair)

| run | result |
|---|---|
| all 150 candidates, single-shot | clean: 0 duplicates, 0 not-landing, 0 renamed others |
| all 150, greedy in batch order | 150/150 stageable |
| gated 148, single-shot | clean: 0 / 0 / 0 |
| gated 148, greedy | 148/148 stageable |

The carried-name generator has eliminated the stability
class for this population: no record needed the greedy
fallback, and no bystander was renamed in any run.

## 5. Caller gates (IT2/LJ/LV practice, IS precedent)

111 distinct converted callers bind a batch record (by
`ext_<addr>` or clean name); cap-48 deterministic sample
gated, baseline leg only, run before staging: **30
reproduce, 14 baseline-not-reproduced, 4 driver errors**
(the callers' own chain failures on this tree — a missing
file open and cprobe RuntimeErrors, itemised in
`mf-caller-rows.jsonl`). Skipped and counted: 0 in an
active tranche set, 0 converted records with missing
sources. Per the IS precedent these are pre-existing
caller properties and do not block the batch.

## 6. Staging, registry, ledger

- 148 sources moved to their clean-name paths, 0 drift
  (staged bytes == gated variant bytes for every record).
- Registry regenerated deterministically at the settled
  tree state with the fixed generator (overlay-ledger
  route) and committed with the batch: 7,228 entries,
  676 named rows (population drift vs LV's file is other
  tranches' conversions landing since; census in
  `registry-census-mf.json`). **Clean-name changes outside
  the staged set: 0.** No staged name is ambiguous
  (`ambiguous_staged` empty — the LV §6 case did not
  arise); every staged record lands on symbol ==
  clean_name == assigned name, indexed in by_clean_name.
- Ledger integration (this tranche, from the scratch
  worktree): record-diff = exactly the 148 payload rows,
  `c_conversion` only, subfields by/date/proof/source
  (LV's shape; the ledger `symbol` field keeps its
  pre-migration text, as in LV's integration). Recount:
  **7,223 in C of 11,228** (7,206 C-semantic + 17 C-byte)
  — unmoved, as restatements require.
- Confinement, staged tree and again after integration:
  `"confinement_pass": true` (stock_confinement), built
  segment sha
  `3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148`
  unmoved; 8,012 diff bytes, all inside the change set,
  0 ranges outside.

## 7. Closing census

- Clean-name migration cumulative: 58 (IT2) + 29 (LJ) +
  51 (LV) + 148 (MF) = **286 records**.
- B1 remainder: 229 at LV's count − 148 migrated =
  **81** = **66 never-in-batch** (the pool's tail, still
  eligible at §1's fresh verification) + **15
  recipe-sensitivity** (IT2's 13, plus this batch's 2
  baseline-leg refusals of §3 — 0x0825c4bc's mechanism is
  IT2's class exactly; 0x08238184's is a recorded-config
  compile failure, counted here as the same
  re-certification tranche's property, its distinct
  mechanism named in §3). Neither refusal was forced.
- B2 (238 hub-blocked) and B3 (6,574 placeholders)
  untouched, still queued behind B1's remainder (IT's
  census figures, restated; this batch does not
  re-derive them).

## 8. Gates

- Simulation before staging (§4): pass, fixed generator
  only, single-shot clean.
- Exact-hold gate per record: 148/150 (§3); the 2
  refusals are baseline-leg, named with mechanisms.
- Caller gates: run and itemised (§5), non-blocking
  per IS.
- Registry landing verification: every staged record's
  entry has symbol == clean_name == assigned name and
  source == new path; clean-name changes outside the
  staged set: 0.
- Syntax: gcc13 + gcc15 `-fsyntax-only` over all 148
  staged sources as a set: 0 failures. ADDRTOK grep gate
  per staged file: 0 address-shaped tokens.
- Daemon provenance and cross-validation: §2.
- Confinement: pass, segment sha unmoved (§6).
- Name scrub over all MF artefacts, the payload, the
  registry and this file: **0** (pattern from
  `~/workspace/.scrub-name`, read, never printed). The
  maintainer's personal name appears nowhere in this
  batch.

## Landing note (appended at push time)

The §6 recount (7,223) was taken on the integration base
(origin/main 86b72049b). Before this batch pushed,
origin/main advanced through Task LN/MI integrations that
promoted 72 further records; the batch rebased cleanly
onto 781dd37c6 and was re-verified there: all 148 payload
rows carry the MF restatements exactly, the headline on
the landed tree is **7,295 in C of 11,228** (7,278
C-semantic + 17 C-byte — MF's restatements move it by
zero, as required), and confinement re-ran PASS with the
built segment sha
`3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148`
unmoved.

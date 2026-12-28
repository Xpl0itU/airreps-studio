# Task IT2 — Clean-name migration, batch B1 part 1: results

Status: COMPLETE (Task LJ, 2026-12-28) — 87 of 150 batch
records migrated (chunks 1–3), ledger integrated,
confinement PASS. Caller spot-gates completed as far as
box contention allowed; the ungated remainder is itemised
in the completion addendum at the end of this file.
Original PARTIAL status at first writing: chunks 1–2
staged (58 records migrated); chunk 3 gated but not staged
(blocked by a concurrent interactive rebase in the shared
tree, see §6). Gate evidence for all 150 batch records is
complete.

## 1. Selection (recomputed fresh at task start)

Registry at selection time: 667 named rows (grew from IT's
664). Eligibility (named + converted C source + registry
source == ledger source + source present + not
shared-source + not in the derivation-diff 101 + not in
another tranche's active set + clean name unambiguous +
not already migrated + callee-closed in the bindable sense
— every ext_<addr> callee named AND its clean name in
by_clean_name): **366 records**. Batch = first 150 in
RESULTS-IT §4 order (bt 96, reference 1, startup 4,
app 49); the remaining 216 eligible are all app.
Rejection classes over named rows: rust-source 83,
active-set 40, derivation-diff 59, callee-not-bindable 88,
fully-migrated 27, ambiguous-clean-name 4.

## 2. Gate results (it2-rows.jsonl, 150 terminal rows)

Exact-hold criterion per Task IT's pilot: baseline
reproduces standing at equal-or-stronger tier, 0 failures,
full block coverage; variant == baseline on verdict,
tier, comparable, failures, blocks, .text bytes.

| chunk | done (exact hold) | validation-failed |
|-------|-------------------|-------------------|
| 1     | 45                | 5                 |
| 2     | 45                | 5                 |
| 3     | 47                | 3                 |
| total | **137**           | **13**            |

All 13 refusals are baseline-leg failures — the shipped
source does not reproduce its own standing through the
driver route, before any rename question arises; wherever
both legs ran, baseline == variant exactly (the rename is
neutral in every case). This is the known
recipe-sensitivity class; standings untouched, records
unmigrated:

- coverage-partial + partial block coverage (10):
  0x082d259e, 0x082d2f80, 0x082d32a0, 0x082e87dc,
  0x082f1c7c, 0x081ca1ac, 0x081e30bc, and (same coverage
  class) — full list in it2-rows.jsonl.
- no-comparable + partial block coverage (2): 0x082f50a0,
  0x0834328e (also 0x081cc1ca).
- baseline FAIL (3): 0x081ca424 (34 failures),
  0x081ca444 (34 failures), 0x081ca468 (4 failures) —
  startup records whose standings the driver route cannot
  reproduce at all; folds into the queued
  recipe-sensitivity re-certification tranche.

Caller spot-gates (baseline leg only per caller; a caller
baseline failure is a pre-existing chain property, not a
migration effect — IS precedent): chunk 1 — 63 distinct
affected callers, 7 skipped (active set), 48 gated in the
completed run (deduped last-wins: 42 done, 18
baseline-not-reproduced, 2 error at last full count;
the rows file was later partially reverted by concurrent
tree operations, see §6, and the on-disk file now carries
the chunk-2 run in flight). Chunk 2 caller gate was
running at report time (54 distinct callers so far across
the shared file: 40 done, 14 baseline-not-reproduced).

## 3. The registry renumbering hazard (new finding)

Task IT §2's collision argument — that a rename cannot
renumber anyone — is FALSE for disambiguated names.
gen_name_registry derives a migrated symbol's base from
its clean name itself; the symbol leaves its collision
group, and the group renumbers its remaining members: a
member after the migrated one inherits the migrated name
and generation fails on the duplicate (first observed:
lc_fn_3 at chunk-1 staging; the staging was reverted
cleanly, registry verified byte-identical).

Counter-measure built and used: simulate.py re-derives
the generator's full symbol model (importing its own
functions via stability.py), ASSERTS the model reproduces
the shipped registry's clean name for every entry
(faithfulness: 0 mismatches on both chunk runs, after
excluding transiently-missing sources and — from chunk 2
— preferring the registry's source path where the ledger
repoint has not yet landed), then greedily admits only
records whose migration the model proves renumber-safe
(duplicates / not-landing / renamed-others all empty).
Post-staging regeneration + full clean-name diff remains
the backstop: both staged chunks show ZERO clean-name
changes outside the staged set.

Staging outcome:

| chunk | gated | staged | stability-refused |
|-------|-------|--------|-------------------|
| 1     | 45    | 20     | 25                |
| 2     | 45    | 38     | 7                 |
| 3     | 47    | —      | not yet simulated |

The 32 stability-refused records are concentrated in the
large generic-name collision groups (word_copy_loop,
scan_loop, ret_const_0, struct_init_fields and their
subsystem subgroups) whose full membership is not
contained in the migratable set: a non-migrating member
after them in subgroup order blocks them. They migrate
when their subgroup's tail migrates (a later batch or the
generator fix below). Full refusal detail:
stageable-chunk1.json / stageable-chunk2.json.

Generator-fix sketch for the parent (NOT done — beyond
this task's brief): deriving a symbol's base by stripping
a trailing numeric disambiguator makes migrated numeric
names rejoin their group at the same position (solves the
numeric class, 263 symbols at IT census). The subsystem
class is not solvable by string rules alone — a trailing
subsystem word is indistinguishable from a genuine name
part without state (a carried-name/stable-id registry
would solve both classes).

## 4. Migrated set

**58 records** (chunks 1–2): entry symbol → registry
clean name, file renamed to match, in-source callee
references updated to clean names where named. Payload:
decomp/cwork/adjudication-it2.json (58 restatements; the
parent integrates — the ledger was never touched by this
task). Registry regenerated after each chunk; every
staged record lands on symbol == clean_name == assigned
name, indexed in by_clean_name; grep gate clean (no
_[0-9a-f]{8} / ext_[0-9a-f]{8} identifiers in migrated
sources); gcc13 + gcc15 -fsyntax-only clean over every
staged source.

## 5. Remaining B1

366 eligible − 58 migrated = **308 not migrated**:
79 gated exact-holds unstaged in this batch (32
stability-refused + chunk 3's 47 awaiting simulation and
staging), 13 gate-refused (§2), 216 eligible records
never in this batch (all app — B1 part 2).

## 6. Incidents / blockers

1. Chunk 2's gate rows were lost once when a concurrent
   integration reverted the (then-uncommitted) rows file
   to its committed state; all 50 records were re-gated in
   full and the rows file snapshotted
   (rows-snapshot-gates-complete.jsonl; all 150 rows also
   committed inside the chunk-2 commit).
2. The chunk-2 commit landed on a DETACHED HEAD
   (8a70a9b9, parent ea87bdb6) because the shared tree was
   mid-interactive-rebase by another tranche; its push
   was rejected (non-fast-forward). The commit is complete
   and self-contained (58 staged sources, registry,
   payload, all 150 gate rows) and needs a cherry-pick
   onto main once the rebase settles. Chunk 1's commit
   (1a5ed65b) is on origin/main.
3. At report time the tree is STILL mid-rebase
   ("interactive rebase in progress; onto f2ce1d80; no
   commands done"), so per the task's stop rule this task
   stops here: chunk-3 simulation/staging and the
   batch-end confinement build were NOT run — a simulation
   against a mid-rebase registry would be meaningless.
   Working copies of it2-rows.jsonl, caller-rows.jsonl,
   staged-moves.json and adjudication-it2.json are backed
   up outside the repo at
   ~/workspace/airreps/it2-backup-20261228/.

To finish (parent, once the tree settles on main):
cherry-pick 8a70a9b9; run simulate.py on
cand-chunk3.json; stage chunk 3 via stage_chunk.py 3;
caller gates for chunks 2 (finish) and 3; confinement
build_segment.py --model 865 --baseline custom with
everything staged; fold the outcome into this file.

## §gates (Ship-It)

(a) Proofs vs raw output: gate rows ARE the raw tables
    (it2-rows.jsonl); every staged record additionally
    passed stage_chunk's drift check — the variant
    transformation recomputed from the current shipped
    source reproduced the gated variant byte for byte
    (58/58, 0 drift).
(b) Counts re-derived from raw files: selection, gate
    and staging counts in this report were recomputed
    from selection.json, it2-rows.jsonl,
    stageable-chunk{1,2}.json and staged-moves.json, not
    from tranche summaries.
(c) Staged sources syntax-checked as a set: gcc13 and
    gcc15 -fsyntax-only over all 58 staged sources,
    0 failures (stage_chunk per chunk + an independent
    re-check of chunk 1's 20).
(d) Name scrub: 0 matches over all IT2 deliverables.
(e) Confinement: NOT RUN — blocked by the mid-rebase
    tree (§6.3). Built sha unmeasured for this batch;
    no .CUSTOM package implication either way (the
    optimisation-keeps flag rule stands).

## Completion addendum (Task LJ, 2026-12-28)

Task LJ finished IT2 from a scratch worktree on origin/main
(the shared tree was still mid-interactive-rebase at LJ
start and was never touched; the KN/KO pattern).

1. **Chunk-2 commit landed.** 8a70a9b9 cherry-picked onto
   origin/main (landed as 23de31e3, later rebased a9de9ab0
   with part 1 below). Content verified before pushing:
   58 staged sources present, registry landing 58/58
   (symbol == clean_name == payload source), payload 58
   rows, gate rows 137 done / 13 validation-failed
   (160 lines, last-wins terminal 150).

2. **Chunk 3 simulation.** cand-chunk3.json (47 gated
   records). The absolute IT2 greedy admits 0/47 on current
   main: the shipped registry carries ONE pre-existing
   model divergence, measured with the empty migration
   set — 0x0825ef5c computes to
   update_cached_byte_if_changed while the registry says
   update_cached_byte_if_changed_2, because 0x0820ebcc
   (the base-name holder) was Rust-ported by a later
   tranche and the registry predates the port. Baseline
   simulate({}) = exactly that one renamed_other, zero
   duplicates, zero not_landing; zero overlap with chunk
   3's candidates or their collision bases (the other 20
   faithfulness mismatches are asm-cluster reclassifications
   by concurrent tranches, likewise disjoint). LJ therefore
   ran the greedy baseline-relative (sim_chunk3.py): a
   candidate stages iff its trial adds no violation beyond
   the measured baseline — the IT2 invariant (the migration
   itself renumbers nobody) with the other tranche's
   staleness factored out, per IT2's own faithfulness
   exclusions. Result: **29 stageable / 47, 18 refused**
   (genuine collision-group tails: scan_loop_app and kin —
   the same stability class as chunks 1–2).

3. **Chunk 3 staged** via stage_chunk.py 3: 29 staged,
   0 drift, problems [], gcc13+gcc15 syntax clean over all
   87 staged sources. Backstop clean_name_changes_other =
   exactly {0x0825ef5c: _2 -> base}, the documented
   baseline divergence surfacing in the regenerated
   registry (registry_count 7198, named_rows 670). No other
   bystander changed. **Batch total: 87 migrated of 150
   attempted** (137 exact holds = 87 staged + 50
   stability-refused [25 + 7 + 18]; 13 gate-refused per
   §2). The 50 stability-refused records are the
   generator-fix tranche's population; the 13 stay with
   the recipe-sensitivity re-certification tranche.
   Remaining B1: 366 eligible - 87 migrated = 279
   (216 never in this batch + 50 + 13).

4. **Confinement (§gates (e), now run).**
   build_segment.py --model 865 --baseline custom with
   everything staged: "confinement_pass": true, built
   sha256 3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5
   d3087e59e3e681a2148 — the standing segment sha,
   unchanged by this batch.

5. **Ledger integration (done by LJ in the worktree).**
   adjudication-it2.json (87 rows) merged into
   decomp/ledger.json: record-diff = exactly the 87
   payload rows, c_conversion field only, sub-fields
   {by, date, proof, source} only, probe_semantic_build
   preserved; headline before == after (restatements move
   it by zero): C-semantic 7196, C-byte 17,
   C-semantic (out-of-census) 5, asm 4010 at integration
   time. Landed in commit a9de9ab0 (part 1) with the
   chunk-3 staging, registry, payload and this batch's
   sim/stageable artefacts.

6. **Caller gates — finals, and chunk 1 re-derived.**
   Rows provenance: the committed file (52 rows) was a
   partially reverted state; the backup (54) and the
   shared tree's working file (59, later 78) are strict
   supersets with zero status conflicts (verified by
   address). LJ seeded the worktree from the shared
   tree's 78-row file (54 done / 24 baseline-not-
   reproduced) and re-ran caller_gate.py per chunk.
   Chunk 1 re-derivation: IT2's "42 done / 18 bnr / 2
   error of 63 distinct" was the pre-revert count; the
   surviving file chain loses 10 of those rows (the
   committed 52-row file tallies 39/13/0); the superset
   chain plus LJ's runs supersede it. Final worktree
   caller-rows.jsonl: **81 rows — 54 done, 24
   baseline-not-reproduced, 3 error**. Per chunk (tool's
   own affected-set computations): chunk 1 — 63 distinct,
   5 skipped (active set; IT2 saw 6-7, the set drifts with
   other tranches' pools), final todo 33, of which LJ's
   runs attempted 6 legs across three attempts: 3 landed
   as error (0x082c1650 and 0x082c2510 hit the driver's
   1800 s cap twice each under daemon contention;
   0x082c2154 fails in cprobe — the linker cannot find
   its compiled object in the worktree build dir, a
   chain-environment failure, not a verdict); 30 chunk-1
   callers remain ungated. Chunk 2 — 127 distinct, 9
   skipped; its dedicated run never started in the
   worktree (chunk 1 never cleared); 48 rows in the final
   file are attributable to chunk-2 callees (29 done /
   19 bnr), inherited from the shared tree's in-flight
   run. Chunk 3 — 113 distinct, 11 skipped; no caller
   rows (its run never started). Three LJ attempts were
   killed by session cleanup or stalled on 1800 s
   daemon-timeout legs; the ungated remainder is a
   contention casualty, itemised here rather than
   silently dropped. Per the Task IS precedent a caller
   baseline result does not block a chunk; nothing in
   this section changes any standing. The ungated caller
   sets (chunk 1: 30, chunk 2: remainder of 118 gateable,
   chunk 3: 102 gateable) are re-runnable at any quieter
   window via caller_gate.py chunk-<n>.json — the tool
   skips finished addresses.
   Worktree caveat for whoever re-runs: the committed
   fw_opt_driver.py imports fw_readjudicate, which exists
   only as an uncommitted file in the shared tree's
   cwork/tools (with ~120 other uncommitted tranche
   tools); a pristine checkout cannot run the driver
   until that stratum is committed. LJ borrowed the one
   file read-only for its worktree runs; it is NOT part
   of LJ's commits.

7. **§gates completed.** (a) gate rows are the raw
   tables (it2-rows.jsonl; caller-rows.jsonl); chunk-3
   staging passed stage_chunk's drift check 29/29.
   (b) counts re-derived from selection.json,
   it2-rows.jsonl, stageable-chunk{1,2,3}.json,
   staged-moves.json and the ledger diff, not from
   tranche summaries. (c) gcc13+gcc15 -fsyntax-only over
   all 87 staged sources, 0 failures (stage_chunk).
   (d) name scrub: 0 matches over LJ's commits.
   (e) confinement: item 4 above — PASS, standing sha.

# RESULTS-EL — Ponytail deletion pass over cwork/tools (Task EL, 2026-12-16)

Priority stack applied: Ponytail ultra (deletion before addition) >
superpowers checking (fresh evidence, same run) > caveman reporting.
Deletion only — no live runner was merged, rewritten, or edited.

## Outcome

55 files deleted from `decomp/cwork/tools/` (85 → 30 files). Every
deletion is recoverable from git history; every record the deleted
tools produced lives on in `decomp/ledger*.json` + the
`adjudication-*.json` files (verified for the sample in §3).
Deletions mirrored to the work tree (which additionally held two
fork-absent appliers, `stage_dn.py` / `stage_do.py`, also deleted;
surviving sets now match, EK's four fork-only files excepted).

EK's in-flight files (`verify_ek.py`, `probe_ek.py`, `merge_ek.py`,
`stage_ek.py`) were not touched.

## Classification method (evidence, not era)

A tool survived iff at least one held:

1. **Live core / shared machinery** — the differential stack itself.
2. **Runtime closure** — a kept tool loads it at import/run time
   (mechanical `_load()`/import closure, computed over all files).
3. **Cited carrier** — a promoted record's ledger proof names it
   (`emulator differential (verify_X.py)`); it is the sole holder of
   that record's bespoke steering corpora (adjudication JSONs carry
   results only, never case definitions). Citation counts across all
   four ledgers: verify_dw 11, verify_dq 11, verify_dr 11,
   verify_dp 11, verify_ej 7, verify_dy 6, verify_ei 4, verify_eg 4,
   verify_ee 4, verify_dz 2, verify_do 2, verify_ec 2, verify_ea 1.

Cross-checks before deleting: no kept file references any deleted
file in an import/`_load()` (grep over the keep set, 0 hits); no
`.py` outside `cwork/tools` imports any deleted file (0 hits).

## Deleted (55)

**SUPERSEDED — one-shot stage appliers (19).** Each read its
tranche's adjudication JSON and wrote the ledger once; the outputs
are the ledger itself, and the parent now merges adjudication
payloads mechanically (Task EE precedent).
stage_band, stage_cp, stage_cq, stage_cv, stage_cx, stage_cx_rerun,
stage_dm, stage_dp, stage_dq, stage_dr, stage_dw, stage_dy,
stage_dz, stage_ea, stage_ec, stage_eg, stage_ei, stage_ej,
stage_recovery_ca.

**SUPERSEDED — per-tranche verify runners with no cited promotion
and no live consumer (6).** Their tranches' promotions are proven by
the ae2 seeded differential (live, §3 samples 1–2) or are stays whose
evidence is the adjudication JSON.
verify_cx_directed, verify_dm_batch, verify_dm_directed,
verify_dr_batch, verify_driver, verify_eg3.

**SUPERSEDED — tranche adjudicators (2).** adjudicate_dp,
adjudicate_dq (outputs: adjudication-dp/dq.json, on disk).

**DEAD — one-off probes, sweeps, traces, drivers (28).**
trace_ec, trace_eg, trace_eg2, trace_eg2v, trace_eg3 (diagnostics;
their trace JSONs persist in cwork/), itstate_probe, itstate_sweep,
collision_sweep (root causes landed in itstate_fix + RESULTS-EA/EB),
dq_explore, dq_scan, dr_blocks, dr_dump, cq_baseline, cp_driver,
cq_driver, recovery_driver, steer_driver, merge_band, diagnose_band,
gen_bulk, render_modules, coverage_recovery (superseded by the
cp_recovery class), boot_ce_a644, gen_bootregion_ce (CE-era one-offs;
outputs are the boot-region sources), builder_eg, sweep_eg,
run_synth_eg, run_synth_ei (thin drivers over the live
steering_synth).

## Kept (30) — one line each

- gen_band.py — CFG/render machinery every runner builds on.
- cprobe.py — compile/extract/image plumbing for all proofs.
- ae2_probe.py — the seeded differential engine (semantic_check_vma).
- verify_band.py — loaded at runtime by verify_dn/do/dp.
- verify_dn.py — core runner; frame_poke + itstate_fix wired in.
- verify_do.py — loaded by verify_dp/dz; generic corpora source.
- verify_dp.py — core runner; raised-cap + trace runs.
- verify_dq.py — cited carrier, 11 promotions.
- verify_dr.py — cited carrier, 11; loaded by verify_dz.
- verify_dw.py — cited carrier, 11; cap registries inherited by dz.
- verify_dy.py — cited carrier, 6 promotions.
- verify_dz.py — cited carrier, 2; directed_run_cap/SP_SHIFT shared
  by every later runner; loaded by steering_synth_validate.
- verify_ea.py — cited carrier, 1; loaded by verify_ec.
- verify_ec.py — cited carrier, 2; loaded by verify_ej.
- verify_ee.py — cited carrier, 4; loaded by verify_eg.
- verify_eg.py — cited carrier, 4 promotions.
- verify_ei.py — cited carrier, 4; frame-poke record's runner.
- verify_ej.py — cited carrier, 7; newest S865 tranche runner.
- gen_dp.py — candidate generator loaded by verify_dr/dw/dz.
- itstate_fix.py — ITSTATE guard, wired into all live runners.
- frame_poke.py — frame-poke model, wired into verify_dn/dp.
- steering_synth.py — steering synthesis (live programme tool).
- steering_synth_test.py — its unit tests (gate, §3).
- steering_synth_validate.py — its validation harness (loads dz).
- cp_recovery.py — CP/CQ constraint machinery; steering_synth reuses it.
- steer_recovery.py — loaded by cp_recovery.
- ghidra_types.h — compile header included by ae2/verify builds.
- verify_ek.py, probe_ek.py, merge_ek.py, stage_ek.py — Task EK in
  flight; untouched by this task.

## §3 Regression gate — fresh runs, post-deletion, kept runners only

| # | Record (era) | Runner | Result vs record |
|---|---|---|---|
| 1 | 0x081cd8ec (CQ) | ae2 semantic_check_vma, 128 cases | PASS — detail string identical to ledger proof |
| 2 | 0x08361230 (CX; DY's IT-affected record) | ae2 semantic_check_vma, 128 cases | PASS — detail string identical to ledger proof |
| 3 | 0x081ca468 (DY, IT-bearing) | verify_dy | std PASS, blocks 10/15, gen 148 + gen2 96, zero failures — identical |
| 4 | 0x081ca1ac (divider unit) | verify_dr | std PASS, blocks 40/41 (sole uncovered 0x081ca3b2, the proven-unreachable block), gen 148 + gen2 96 + bespoke 30, zero failures — identical |
| 5 | 0x0824e3c8 (frame-poke) | verify_ei | std PASS, blocks 37/38, gen 148 + gen2 96 + bespoke 19, zero failures, frame_poke_model true — identical |
| 6 | 0x0829598c (cap class) | verify_dw | std PASS at declared 3M cap, blocks 13/13, gen 148 + gen2 96 + bespoke 8, zero failures — identical |
| 7 | steering_synth unit tests | steering_synth_test.py | ALL PASS |

Notes: sample 4 was first attempted through verify_dy and was
OOM-killed twice (exit 137) while a sibling tranche's shard probe
held ~7.5/8 GB of the box — environmental, the EJ-reported
condition, not a deletion effect; the identical evidence was then
produced through verify_dr (kept, and the runner that built the
record's bespoke corpus). Sample 6's runner writes the shared
adjudication-dw.json; the file was restored from a pre-run backup
after the entry was read (entry itself byte-identical in content).

## Proposal only — future consolidation (not performed)

The surviving verify stack still duplicates: verify_dq/dr/dw/dy/dz
each re-implement run_unit as load-previous-runner + add-my-builders
(dz alone loads dn/do/dp/dr/dw). Smallest honest consolidation,
when a future task is authorised to rewrite: extract the one shared
run_unit (std + generic + bespoke loop, already 90% identical in
dz) into verify_dn as a parameterised entry point taking a builders
dict + cap registries, and reduce each cited carrier to a data-only
module (builders + caps + spans) that the shared runner loads.
Cited carriers must remain addressable by name — the ledger proofs
cite them — so the file names stay; only the duplicated engine
moves. Estimated saving: ~5 × 300 lines of near-copy engine, and
the registry-dropping bug class (EA's sweep) loses its habitat.
Risk if done casually: every cited record's reproduction path
changes at once; it needs the §3 gate extended to all cited
carriers' promotions before it lands.

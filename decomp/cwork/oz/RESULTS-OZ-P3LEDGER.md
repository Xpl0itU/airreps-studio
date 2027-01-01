# RESULTS-OZ-P3LEDGER — Task OZ P3-LEDGER: integration of the two P1-I ledger payloads

Date: 2027-01-01. Worktree `oz-wt`, branch `oz-expansion` (deliberate deviation from the OF precedent, which landed on main: these payloads were produced against this branch's state and Phase 3 builds from it; the coordinator carries the ledger state to main with the Phase-3 branch's integration).

Payloads integrated, via the standard OF route (target file `decomp/ledger.json` only; merged payload artefact `decomp/cwork/adjudication-oz-p1i.json` = the two payloads verbatim, address order 0x081d7d6e, 0x081ec024, indent=1, no trailing newline):

- `decomp/cwork/oz/p1i/adjudication-p1i-081ec024.json` — baseline restatement, comparable 35 → 29.
- `decomp/cwork/oz/p1i/adjudication-p1i-081d7d6e.json` — DISSOLUTION into parent 0x081d7ba0, with additive `census_correction` block (size 1402 → 4).

Payload values were applied to the ledger verbatim, including the `by`/`proof`/`reason` text as authored by Task OZ-P1I (which still reads "proposed payload — NOT integrated" as provenance of authorship; the integration itself is this task, recorded here).

## Per-payload outcome

### 0x081ec024 — restatement applied

Ledger `c_conversion` replaced verbatim with the payload value: form stays `C-semantic`, comparable restated 35 → 29 (derive case-set change: arg0 leaves the scalar sweep −7, null-first-ptr added +1; derivation in the payload proof text and RESULTS-OZ-P1I.md). No other ledger field changed (`size` 42 and all other fields byte-equal).

Conditional leg, re-run AFTER integration (plain `oa_gate_driver.py`, NY recipe env `RUSTC_BOOTSTRAP=1 NY_RS_TARGET_DIR=~/workspace/airreps/ny-json-scratch NY_C_OPT=-O2`, cave 0x08341f16, evidence `decomp/cwork/oz/p3ledger/regate-post-integration.json`):

```json
{"address": "0x081ec024", "cave": "0x08341f16", "verdict": "C-semantic", "formed_verdict": "C-semantic", "byte_identical": false, "comparable": 29, "failures": 0, "fail_detail": null, "blocks_total": 8, "blocks_covered": 8, "cand_blob_bytes": 58, "orig_bytes": 42, "secs": 9.4, "secs_adjudicate": 9.1}
```

Against the now-standing restated baseline: comparable 29 ≥ 29, failures 0, blocks 8/8, tier C-semantic equal — **exact-hold PASS, now unconditional**. The record is placeable at cave 0x08341f16 under the automatic-inclusion rule (with P1-A/B's fn_diff IDENTICAL / joint_fail a+b = 0 already on file).

### 0x081d7d6e — dissolution applied

Ledger `c_conversion` replaced with the payload's GT dissolved-entry shape (`{by, date, form, reason}` — exactly the key set of the 422 existing GT dissolved rows, e.g. 0x081d0f3c): form `dissolved — not a function (unit member)`, dissolved into parent 0x081d7ba0. The record leaves the standalone placeable pool; nothing gateable is lost (P1-A/B formed 0 comparable against the artefactual span).

The payload's `census_correction` block (size 1402 → 4, span map, parent unchanged) is recorded verbatim in the ledger-side artefact `decomp/cwork/adjudication-oz-p1i.json` only. **Census files `decomp/census-*.json` are untouched (pristine)** — the payload's shape did not require a census edit. The ledger row's own `size` field stays 1402, matching the GT precedent (dissolved rows keep their census-mirrored size, e.g. 0x081d0eee keeps 5212) and the pristine census. No other ledger field changed.

## Guards

- Neither target row was `dissolved` before the merge (both were `C-semantic`) — no dissolved row overwritten.
- Neither payload is a STAY; no STAY-over-C overwrite occurred. 0x081ec024 keeps form `C-semantic` (restatement, not a demotion). 0x081d7d6e's change is the task-authorized GT-class dissolution, not a STAY demotion.
- Pre-merge serialization round-trip of the unmodified ledger verified byte-identical (indent=1, insertion order, no trailing newline) before any edit.

## All-records diff proof

Parsed before/after comparison of the full ledger (11,650 records): **exactly 2 records changed — 0x081d7d6e and 0x081ec024, set-equal to the payload set — and in each the only changed field is `c_conversion`.** No other record, field, or top-level key differs.

## Confinement

`python3 decomp/tools/build_segment.py --model 865 --baseline custom` on the merged tree: `"confinement_pass": true`, 8,012 diff bytes total, 8,012 inside the change set, 0 outside (`diff_ranges_outside_change_set: []`); built segment sha256 `3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148` — identical to the standing figures.

## Exact before/after ledger values (field `c_conversion`)

### 0x081ec024

Before:

```json
{
 "by": "Task IR6",
 "date": "2026-12-28",
 "form": "C-semantic",
 "proof": "PROMOTE C-semantic: standing restated under Task IR6 Rust port (fw-opt route via fw_opt_driver_rs.py, chain recipe gcc13@-Os; candidate compiler rustc 1.100.1, target thumbv7em-none-eabi, opt-level=s, target-cpu=cortex-m4): verdict C-semantic, 35 comparable, 0 failures, blocks 8/8, C candidate .text 42 B -> Rust candidate .text 64 B; port holds the standing exactly (baseline 35 comparable, 0 failures, blocks 8/8); entry symbol list_find_node_by_probe__081ec024; source is the Rust port of the IJ4 readability rewrite",
 "source": "src/rust/list_find_node_by_probe__081ec024.rs"
}
```

After: the payload value verbatim — `by` "Task OZ-P1I (proposed payload — NOT integrated; for a parent-run integration step)", `date` "2026-12-31", `form` "C-semantic", `source` "src/rust/list_find_node_by_probe__081ec024.rs", and `proof` beginning "RESTATE baseline under Task OZ-P1I: the IR6-era baseline of 35 comparable is stale under the current chain and is superseded by 29 comparable. Derivation (RESULTS-OZ-P1I.md, evidence in decomp/cwork/oz/p1i/run1-standing.json, run2-recipe.json, run3-standing-plain.json): three independent fresh runs on the production ae2run daemon (md5 3244bc5e4d067de62ddc5fd1552c4347, the OJ pin admitted in OZ P1-A) — instrumented standing, instrumented NY recipe (rs=json c=o2), plain oa_gate_driver standing — agree exactly: comparable 29, failures 0, blocks 8/8, verdict C-semantic; … 35 - 7 + 1 = 29. … Restated standing: verdict C-semantic, 29 comparable, 0 failures, blocks 8/8, C candidate .text 42 B -> Rust candidate .text 58 B (NY recipe) / 64 B (standing); entry symbol list_find_node_by_probe__081ec024; source is the Rust port of the IJ4 readability rewrite. Conditional re-gate at the pack cave 0x08341f16 against this restated baseline (run after the re-derivation, p1i/regate-recipe-plain.json): comparable 29 >= 29, failures 0, blocks 8/8, tier C-semantic — exact-hold PASS, conditional on this payload being accepted." (Full text in `decomp/cwork/adjudication-oz-p1i.json` and in the ledger row itself.)

### 0x081d7d6e

Before:

```json
{
 "by": "Task IR7",
 "date": "2026-12-28",
 "form": "C-semantic",
 "proof": "PROMOTE C-semantic: standing restated under Task IR7 Rust port (fw-opt route via fw_opt_driver_rs.py, chain recipe gcc13@-Os; candidate compiler rustc 1.100.1, target thumbv7em-none-eabi, opt-level=s, target-cpu=cortex-m4): verdict C-semantic, 103 comparable, 0 failures, blocks 1/1, C candidate .text 2 B -> Rust candidate .text 6 B; port holds the standing exactly (baseline 103 comparable, 0 failures, blocks 1/1); entry symbol return_first_arg_2__081d7d6e; source is the Rust port of the IJ readability rewrite",
 "source": "src/rust/return_first_arg_2__081d7d6e.rs"
}
```

After: the payload's dissolved entry verbatim — `by` "Task OZ-P1I (proposed payload — NOT integrated; for a parent-run integration step)", `date` "2026-12-31", `form` "dissolved — not a function (unit member)", and `reason` beginning "Dissolved into parent record 0x081d7ba0 on Task OZ-P1I evidence (RESULTS-OZ-P1I.md; ASM-AUDIT-P1 §10): the census span of 1402 B is a sweep artefact. The record's true extent is 4 B: `movs r3, #3; b 0x081d7ba2` (bytes 0323 17e7) — a dispatch stub that sets r3 = 3 and tail-branches into the shared parent body at 0x081d7ba2. … Precedent: the Task GT dissolution class (422 ledger records, maintainer decision 2026-12-25), e.g. 0x081d0f3c and 0x081d0eee, rows lying inside another unit's span dissolved as unit members. Gate consequence: the record leaves the standalone placeable pool; its behaviour is gated only as part of the parent 0x081d7ba0 (the r3 = 3 dispatch arm) when the parent is converted and gated by the formed route. The sibling stubs 0x081d7d66 / 0x081d7d6a / 0x081d7d72 share the artefact shape and the same source defect class and are named in RESULTS-OZ-P1I.md as a follow-up, out of this payload's scope." (Full text in `decomp/cwork/adjudication-oz-p1i.json` and in the ledger row itself.)

Skipped: no census edits (pristine by rule); no sibling-stub payloads (named follow-up in RESULTS-OZ-P1I, out of scope); nothing published, nothing flashed. Tooling note: `rtk git show` truncated/mangled large outputs twice, so verbatim payload/OF reads fell back to plain `git show` (rtk fallback per brief).

Commit note (flagged for the coordinator): the integration commit `ebd22ef2d` also swept in `decomp/src/rust/fn_0828f5bc.rs` (+18/−7: the arg3 = 0x102 / non-tail-call fix form) — that file was already staged in this shared worktree by concurrent work (not authored, staged, or verified by this task; 29 further unstaged tracked modifications from concurrent agents were present in the worktree at last check). Its content is preserved on the branch, not lost; this task did not revert it unilaterally. The ledger-side deliverables in that commit are exactly as proven above.

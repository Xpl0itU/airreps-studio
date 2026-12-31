# RESULTS-OZ-P1AB-gates — Task OZ Phase 1-A: tooling port + relocated gating of Blocks 1+2

Date: 2026-12-31. Worktree `oz-wt`, branch `oz-expansion` (Phase 0 at f900059).
Per-record account JSONs: `decomp/cwork/oz/p1ab/account-<tag>.json`
(+ `account-control.json`); runner `p1ab/run_gates.py`; logs
`p1ab/gate-<tag>.log`, `p1ab/fndiff-<tag>.json`.

## Step 1 — tooling port (from branch `oa`, oa-wt @ 683f45692)

Ported verbatim:
- `decomp/cwork/tools/oa_gate_driver.py`, `oa_reloc.py`, `oa_fn_diff.py` (copied, byte-identical to oa-wt).
- CAND_ADDR hunks only in `decomp/cwork/tools/ft_formed.py` (+14/-2) and
  `decomp/tools/gl/ae2run_formed.py` (+14/-4): `git diff main` in oa-wt for
  those two files contains nothing else; oz-wt's copies were identical to
  main before the patch, which applied clean. Patch saved at
  `p1ab/cand_addr.diff`.

Extra port required by Step 3 (flagged, not in the Step 1 list): the NY
recipe hooks from branch `jv4`, without which the snapshot-6 recipe builds
cannot be gated at all in this worktree (oz-wt's driver had no recipe
mechanism; recipes are env-selected in the JV4 lineage):
- `decomp/tools/fw-opt/fw_opt_driver_rs.py`: `NY_RS_OPT` /
  `NY_RS_TARGET_DIR` (+ `NY_RS_EXTRA`) hunks, `import os` (+33/-0).
- `decomp/cwork/tools/cprobe.py`: `NY_C_OPT` / `NY_C_EXTRA` hunk (+8/-2).
Both hooks are inert when the env is unset (standing recipe exactly).
Patch saved at `p1ab/ny_hooks.diff`. All 7 ported/patched files parse
(`ast.parse` OK).

Control: in-place fn_diff of the known-good record **0x0834615c**
(NY build rs=o3 c=o2, `fn_diff_test.py --corpora a,b,c`, no harvest):
**verdict IDENTICAL, corpus a comparable 35** — exactly the expected
[a:35]. comparable_total 97 (a 35 + b 62), joint_fail 0, corpus c
untestable (no harvest). Account: `p1ab/account-control.json`.

## Step 2 — production daemon (fail-closed, no fallback taken)

- Built from oz-wt's own `decomp/tools/ae2run-blood/build.sh`:
  binary md5 **3244bc5e4d067de62ddc5fd1552c4347** (the OJ
  cand_addr+tail-exec pin, `EXPECTED_MD5` match), 1,996,480 B, stamp v2.
  No other daemon was pinned or used; `AE2RUN_BIN` unset throughout
  (managed route via `ae2run_host.ensure_binary`).
- First admission attempt REJECTED, exact reason:
  `gv_admit: REJECTED ...: parity sample too small (2)`.
  Root cause was the gate's sample, not the candidate: `parity.build_sample`
  needs the adjudication payloads' probe sources on disk; 45 of them
  (all `cwork/fp-band1/…` and `cwork/fv/cand/…`, untracked tranche
  artefacts present in os-wt) were absent in oz-wt, leaving only the
  2 nocomp-class records. The 45 files were copied from os-wt
  (untracked in both worktrees; NOT committed here) and admission re-ran.
  (A second spurious rejection, `ModuleNotFoundError: capstone`, was from
  invoking gv_admit with the system python instead of the decomp-tools
  venv; not an admission fact.)
- Admission then PASSED in full and was recorded by `ae2run_host.admit`:
  parity 8/8 records ok (0x0828e88e, 0x082ba8f8, 0x081cb500, 0x081cba16,
  0x081cb512, 0x081cbca4, 0x081cb26c, 0x081cb2d4), fail probe 36
  comparisons / 0 mismatches, `gv_admit: ADMITTED`. Log:
  `p1ab/gv_admit-oz.log`. One earlier admission run was killed by a VM
  restart (SIGTERM) at 6/8 parity-ok; the re-run completed.
  `admitted.json` entry: md5 3244bc5e…, hostsig c9b9d56074ffdc1d
  (hostsig changed across the VM restart; ensure_binary serves the
  binary warm under the current hostsig).

## Step 3 — relocated gates, Blocks 1+2 (10 records)

Method per record: `oa_gate_driver.py <addr> <census_span> <rs_src>
<ledger config> <entry_symbol> <pack_fragment cave>` then
`oa_fn_diff.py <addr> <cave> --corpora a,b,c` (no harvest; corpus c
untestable in every row, expected and stated). Build gated = the
record's snapshot-6 NY recipe (all 10 rows have `rs_after` present):
rs=o3 → `NY_RS_OPT=3`; rs=json → `RUSTC_BOOTSTRAP=1` +
`NY_RS_TARGET_DIR=~/workspace/airreps/ny-json-scratch`; C side
`NY_C_OPT=-O2`/`-O3` per `c_recipe`. Acceptance (NX-OI form):
gate exact-hold (comparable ≥ baseline, failures 0, blocks full and
≥ baseline, verdict = baseline tier) AND fn_diff IDENTICAL AND
joint_fail(a+b) == 0. **No fixes were made; failures are classified
only, for coordinator review.**

| addr | cave | build gated | gate comparable (base) | gate failures | blocks | fn_diff comparable | fn_diff divergent | joint_fail a+b | verdict |
|---|---|---|---|---|---|---|---|---|---|
| 0x082704d0 | 0x08326380 | NY rs=o3 c=o2 | 103 (103) | 0 | 4/4 | 233 | 0 | 0 | PASS |
| 0x081faf6c | 0x083264a6 | NY rs=o3 c=o2 | 113 (113) | 0 | 3/3 | 243 | 0 | 0 | PASS |
| 0x081f7560 | 0x08366d54 | NY rs=o3 c=o2 | 1 (35) | 34 | 1/1 | 97 | 0 | 95 | FAIL — C defect (shared) |
| 0x0823d220 | 0x08322cdc | NY rs=o3 c=o3 | 103 (103) | 0 | 1/1 | 233 | 0 | 0 | PASS |
| 0x082de130 | 0x08340ab2 | NY rs=json c=o2 | 29 (29) | 0 | 1/1 | 91 | 0 | 0 | PASS |
| 0x081ec024 | 0x08341f16 | NY rs=json c=o2 | 29 (35) | 0 | 8/8 | 92 | 0 | 0 | FAIL — testability |
| 0x082a1484 | 0x083265d8 | NY rs=json c=o2 | 29 (29) | 0 | 4/4 | 90 | 0 | 0 | PASS |
| 0x0825ef5c | 0x08327930 | NY rs=json c=o2 | 113 (113) | 0 | 4/4 | 243 | 0 | 0 | PASS |
| 0x081d7460 | 0x08327d92 | NY rs=json c=o2 | 0 (35) | 35 | 0/1 | 97 | 0 | 97 | FAIL — C defect (shared) |
| 0x081d7d6e | 0x08327964 | NY rs=json c=o2 | 0 (103) | 0 | 0/1 | 0 | 0 | 0 | FAIL — testability |

**Score: 6 PASS / 4 FAIL.** Corpus c untestable in all 10 rows
(no harvest supplied, per the task's no-harvest invocation).

### Failure classifications (diagnostics in `p1ab/diag-*.log`, accounts carry the full text)

- **0x081f7560 — C defect (shared C-twin + Rust vs stock; tail-class
  signature).** Minimized first-failing case: `case all-zero: r0 differs`
  (gate fail_detail). In-place gates FAIL identically under standing and
  recipe builds (comparable 1, failures 34) — relocation and recipe are
  excluded as causes. fn_diff joint_fail a=34/35, b=61/62: the C leg
  fails the same cases vs stock, so the Rust port mirrors the C twin.
  Worklist records tail_exits=7 for this record.
- **0x081d7460 — C defect (shared C-twin + Rust vs stock).** Minimized
  first-failing case: `case all-zero: r0 differs`. In-place gates FAIL
  identically standing and recipe (comparable 0, failures 35).
  fn_diff joint_fail a=35/35, b=62/62 — the C leg fails every
  comparable case vs stock identically.
- **0x081ec024 — testability (comparable shortfall vs stale ledger
  baseline; no failures).** Relocated and in-place gates agree exactly
  (comparable 29, failures 0, blocks 8/8, verdict C-semantic) under
  standing and recipe builds; fn_diff corpus a is also comparable 29,
  IDENTICAL, joint_fail 0. The ledger baseline of 35 comparable is not
  reproduced by the current chain in any geometry; no divergent case
  exists. (OA tier1's baseline for this record was likewise 35, at a
  different cave.)
- **0x081d7d6e — testability (artefact span).** Candidate blob is 2 B
  (`return_first_arg_2__081d7d6e`, a trivial entry; worklist
  coverage_class ARTEFACT, recipe size 6 B) against a census span of
  1402 B. Gate verdict `no-comparable` (0 comparable, 0 failures);
  fn_diff UNTESTABLE with 0 comparable in corpora a+b. No case could
  form, so no port behaviour was contradicted.

Skipped: no fixes attempted (separate step after coordinator review);
corpus c not run (no harvest, per task). Risk: the 45 copied parity
sample sources are untracked artefacts — a fresh oz-wt clone would
fail admission the same way until they are present; they were left
uncommitted because they are another tranche's generated inputs, not
OZ output.

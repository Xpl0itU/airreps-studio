# TASK OD-P3B — RESULTS: fn_diff + _section_size graduation (re-shadow → one real job each, incumbent as verifier)

Fail-closed throughout: no Blood result decided anything alone; every real
job was independently re-run by the Python incumbent and compared. Blood
0.0.28 fixed binaries (P1F): `bench-bin/blood-fndiff` sha256
e8ede23e5f6c3071bcccc0783f57af8dfd6da3325fa6ad1df4df1b4610acd2dd,
`bench-bin/blood-section` sha256
5f793d5ccb41075593c6b222394990e33ee2e0a3775daf56fd4ce8a7aa9d38e2
(both re-verified this run, matching P1F). Artefacts in
`~/workspace/airreps/nz-scratch/od/p3b/` (shadow/, real/, objdump/, logs/,
drivers fndiff_shadow.py, fndiff_real.py, section_shadow.py,
section_shadow2.py, section_real.py). Nothing committed. harness untouched
(out of scope: its real inputs are firmware images).

Context Mode note: ctx_execute was attempted first; the server did not
answer within 120 s (box load ~20, same failure P3 recorded). Bulk output
then went through direct exec with checkpointed drivers; all verdict
evidence is in full in the artefacts named. Section shadow v1 was killed
by a runtime restart at ~41 min with no summary written; v2 rebuilt the
identical case set from the saved objdump texts + manifest, checkpointed
every 250 cases, and completed — no evidence was lost or re-derived
differently (same 493 files, same case construction).

## 1. fn_diff kernels (case_outcome + tally) — USED ON REAL WORK

Gate/fix evidence: `od/p1f/RESULTS-P1F.md` Bug 4 — trailing-newline fix in
canonical source `nz-scratch/w1/fndiff/main.blood`; NZ set, P1b edges/scale
and 20-rep soak re-passed there.

Re-shadow (exact P3 method and material): real NV cross-validation case
files `nv-scratch/nv-orig/cap-xval-c.json` + `cap-xval-rs.json`, 104 real
cases, keys aligned 104/104, paired by key. Runs: 1 batch of 104 pairs +
104 single-pair runs, Blood vs Python pyref (`w2/pyref/fn_diff.py`, verbatim
driver of `decomp/cwork/tools/fn_diff_test.py`) vs Rust (`bench-bin/rust-fn_diff`),
byte-compare.

Result: **byte-identical on 105/105 runs.** Batch: all three outputs
2,059 B, sha256 fd465df9835e03f6d428383570e4b53a65b0b5a6f4fd6d6f6871ad113c75c6f5
(Blood == Python == Rust); singles: 0 mismatches. The P3 newline delta is
gone; no other divergence appeared. Tally: cases 104, comparable 104,
divergent 0, joint_fail 0 (all 104 pairs pass/pass — the agreement path;
divergent/joint-fail paths rest on P1b/P1F gate evidence, as in P3).
Record: `shadow/fndiff-shadow-summary.json`; outputs
`shadow/fndiff-batch-{blood,python,rust}.json`.

Real job: fn_diff pre-screen accounting over the same real 104-case NV
cross-validation batch (no larger real paired case corpus exists — P3
searched the tranche worktrees; re-checked here: `sel-xval`/`table-xval`
are selection/table artefacts, not paired C/Rust case files). Blood
produced the accounting (deliverable `real/fndiff-accounting-blood.json`,
2,059 B, sha256 fd465df9… as above). Verified two ways: (1) Python pyref
byte-for-byte — identical; (2) `case_outcome`/`tally` taken verbatim from
the original `fork-rewrite/decomp/cwork/tools/fn_diff_test.py` (AST-exec of
exactly those two functions; the module's import chain needs capstone,
absent in this env) — parsed-equal, tally cases 104 / comparable 104 /
divergent 0 / joint_fail 0. Record: `real/fndiff-real-job.json`; verifier
output: `real/fndiff-accounting-python-verifier.json`.

**Verdict: USED ON REAL WORK** (job: fn_diff pre-screen accounting over
the real NV cap-xval 104-case batch, Python-verified byte-for-byte and
against the original module's own tally).

## 2. _section_size — USED ON REAL WORK

Gate/fix evidence: `od/p1f/RESULTS-P1F.md` Bugs 1–2 — tab/whitespace-split
fix and non-hex crash-parity fix in canonical source
`nz-scratch/w1/section/main.blood`; NZ set (77/77), P1b edges (Blood matches
Python on every case; huge-size `ffffffffffffffff` remains a named native
trap boundary, not a wrap), scale and 20-rep soak re-passed there.

Shadow: real `arm-none-eabi-objdump -h` text from real builds on this box,
two sets — (A) the complete objdump text set of one full real build:
`fork-rewrite/decomp/build/segment/865-stock/` = `obj/*.o` (48) +
`segment.elf` (49 files); (B) `fork-rewrite/decomp/build/pipeline/*.o`
(444 files). Totals: **493 files, 773,352 bytes of objdump text** (saved
in `objdump/`, provenance in `shadow/section-manifest.json`). Cases: per
file, one case per distinct section name in its text, plus a `.text`
probe and an absent-section probe (`.no_such_section`) — **6,721 cases**.
Blood (batch, `{"cases":[{text,section}]}` → `{"sizes":[…]}`) vs Python
pyref `_section_size` vs Rust `bench-bin/rust-sectionsize`, value-identical
per case (the Blood port's wire form is the batch schema; P1F recorded
there is no single-case byte contract for this port, so the comparison
standard is per-case value identity across all three implementations,
exactly the NZ/P1b standard).

Result: **6,721/6,721 Blood == Python == Rust, 0 mismatches.**
Record: `shadow/section-shadow-summary.json`,
`shadow/section-blood-sizes.json`, `shadow/section-progress.json`.

Real job: section-size accounting for the real 865-stock segment build
object set — per-object section sizes and totals over the same 49 files
(48 `obj/*.o` + `segment.elf`), **3,515 (object, section) cases**, produced
by the Blood port. Deliverable: `real/section-accounting-blood.json`
(per-object map + totals by section; `.text*` total 613,566 B — dominated
by segment.elf's placed `.text.func_*`/`.residue.*` sections). Verified by
the Python original itself: `build_segment._section_size` imported from
`fork-rewrite/decomp/tools/build_segment.py`, run as in a real
build_segment run (it invokes `arm-none-eabi-objdump -h` per object) on
every one of the 3,515 cases — **0 mismatches**. Record:
`real/section-real-job.json`.

**Verdict: USED ON REAL WORK** (job: section-size accounting for the
865-stock segment build object set, 49 objects / 3,515 cases, verified by
the original `build_segment._section_size`).

## Summary

| tool | gate/fix | shadow | real job | verdict |
|---|---|---|---|---|
| fn_diff | P1F Bug 4 (newline) | 105/105 runs byte-identical Blood==Py==Rust, 104 real cases | cap-xval pre-screen accounting, byte-verified + original-tally-verified | USED ON REAL WORK |
| _section_size | P1F Bugs 1–2 (tab-split, non-hex crash-parity) | 6,721/6,721 cases value-identical, 493 real objdump texts / 773,352 B | 865-stock build section accounting, 3,515 cases, verified by original build_segment._section_size | USED ON REAL WORK |

harness: not touched (out of scope per brief — real inputs are firmware
images; the coordinator records that distinction).

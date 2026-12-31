# TASK OD-P3 — RESULTS: Blood tool graduation (shadow → one real job each, incumbent as verifier)

Fail-closed throughout: no Blood result decided anything alone; every real
job below was independently re-run by the Python incumbent and compared.
Artefacts in `~/workspace/airreps/nz-scratch/od/p3/` (shadow/, real/, logs/,
shadow_census.py, shadow_mw_fndiff.py, real_jobs.py). Nothing committed;
the coordinator lands this record. Blood 0.0.28 binaries as gated in P1.

## 1. census FULL contract — USED ON REAL WORK

Gate evidence: `od/p1a/RESULTS-OD-P1A.md` (full contract byte-identical vs
Python AND Rust on real + 10× + edges, soak 20/20). Port:
`od/p1a/censusfull/censusfull`.

Shadow (Blood vs Python pyref `nz-scratch/w2/pyref/census.py` vs Rust
`bench-bin/rust-census`, byte-compare, `shadow/census-shadow.json`):
9 inputs, Blood == Python on 9/9.

| input | bytes | records | result |
|---|---|---|---|
| fork-rewrite/decomp/ledger.json (live) | 7,047,313 | 11,650 | identical, sha e0e0b06767156a0b |
| mw-wt/decomp/ledger.json | 7,259,422 | 11,650 | identical, same sha |
| nc3a-wt/decomp/ledger.json | 7,328,792 | 11,650 | identical, same sha |
| nx-wt/decomp/ledger.json | 7,372,065 | 11,650 | identical, same sha |
| ny-wt/decomp/ledger.json | 7,372,065 | 11,650 | identical, same sha |
| oa-wt/decomp/ledger.json | 7,372,065 | 11,650 | identical, same sha |
| fork-rewrite/decomp/ledger-s605.json | 4,426,425 | (7 top keys) | crash-parity: Blood rc 1, empty stdout == Python rc 1, empty stdout (file is census-schema, not ledger-schema; Rust diverges here, rc 0) |
| fork-rewrite/decomp/ledger-s705.json | 4,351,147 | (7 top keys) | crash-parity, same as above |
| fork-rewrite/decomp/ledger-bootregion.json | 450,738 | (10 top keys) | crash-parity, same as above |

Clean-run count: 6/6 real ledgers byte-identical (all three implementations);
3/3 non-ledger-schema files fail identically to the Python incumbent.
(The six ledger files differ in bytes — later worktrees add fields outside
the census contract — and all six aggregate to the same 694-byte output.)

Real job: live census/ledger accounting of the current programme state from
the live fork ledger, run FOR REAL with Blood censusfull; Python census.py
verified byte-for-byte. Blood rc 0, Python rc 0, outputs byte-identical,
sha256 e0e0b06767156a0bfa9e9491de1fdc915bbcbf25cab387ebeb7fb1fd48dc659f.
Deliverable: `real/census-accounting-blood.json`; verifier output:
`real/census-accounting-python-verifier.json`. Accounting (the deliverable):
total 11,650; confidence confirmed 1,369 / heuristic 1,173 / probable 9,108;
tier byte-identical-recompiled 999, decompiled-to-C 12,
identified/bounded 10,638, semantically-verified-only 1; with_c_conversion
11,650; dissolved 374; leaf 2,930 (leaf_confirmed 260); named 8;
size_total 7,646,714; calls_total 30,554; caller_count_total 6,926;
byte_compare PASS 999 / FAIL 1; address range 136,093,696–137,784,280.

**Verdict: USED ON REAL WORK** (job: live programme census accounting from
fork-rewrite/decomp/ledger.json, Python-verified byte-for-byte).

## 2. fn_diff kernels (case_outcome + tally) — HELD AT SHADOW

Gate evidence: `od/p1b/RESULTS-P1B.md` (scale 2,025,000 pairs identical,
edge 8/8, soak 20/20 — all under NZ/P1B's canonical-JSON comparison).
Binary: `bench-bin/blood-fndiff` (file-arg contract
`{"pairs":[{"c","r"}], "rows":[…]}` per bench-bin README; Python/Rust take
stdin `{"pairs":[[sc,sr]]}`).

Shadow input (real tranche material, not NZ's synthetic pairs):
`nv-scratch/nv-orig/cap-xval-c.json` + `cap-xval-rs.json` — Task NV
cross-validation case files, 104 real cases, keys aligned 104/104, paired
by key. Runs: 1 batch of 104 pairs + 104 single-pair runs, Blood vs Python
pyref vs Rust.

Result: content-identical on 105/105 runs (batch tally:
cases 104, comparable 104, divergent 0, joint_fail 0 — all 104 pairs are
pass/pass, so this real batch exercises only the agreement path; the
divergent/joint-fail paths rest on P1B's gate evidence, not on this shadow).
Byte-compare, however, diverges on every run by exactly one byte: Python
(`print`) and Rust (`println!`) emit a trailing newline (87 bytes on the
minimal case); Blood emits none (86 bytes). Python == Rust byte-for-byte;
Blood == Python/Rust minus the final 0x0a. Minimal divergent input:
`{"pairs":[["pass","pass"]]}` — recorded in
`shadow/fndiff-minimal-divergence.json`.

Per the step-5 rule (any shadow divergence stops graduation at shadow; do
not tune to pass), no real job was run for fn_diff.

**Verdict: HELD AT SHADOW** (reason: trailing-newline byte divergence vs
both incumbents on 105/105 runs; content equal everywhere — a one-line
output-termination fix in the port would clear it, but that is a fix
shard's call, not this task's).

## 3. MW kernels (gate_report validate/measure, ledger_row render, nv_merge) — USED ON REAL WORK

Gate evidence: `od/p1c/RESULTS-P1C.md` (differential PASS on real + edge
inputs; no scale/soak — this shadow doubles as that evidence). Ports:
`od/p1c/ports/{gateport,ledgerport,nvmerge}`. Comparison standard is the
P1C checker's: parsed-JSON equality (the Python originals are library
functions with no canonical stdout byte form to compare against).

Real inputs (named): gate records rebuilt from live ledger proof prose by
the verbatim extraction logic of the incumbent's own
`mw_spike4_validate.py` (mw-wt/decomp/cwork/tools) over three real ledgers —
mw-wt 682 records, fork live 411, nx-wt 864 (1,957 total); NV merge
payloads `sync-go/decomp/cwork/adjudication-nv{a,b,c,d}.json`
(21+27+26+26 = 100 real rows), NV base ledger at commit
fdfe7e4f1dcab943ddd8e840d60b42636ddf04c6 (`git show`, extracted to
`shadow/nv-base-ledger.json`, 7.0 MB) and the sync-go current ledger.

Shadow results (`shadow/mw-fndiff-summary.json`, log
`logs/shadow-mw-fndiff.log`):

| kernel | real inputs | count | result |
|---|---|---|---|
| gateport (validate_record + measure_clause + validate_report) | records above + 3 reports (one per ledger, entries = its records) | 1,957 records, 3 reports | parsed-equal vs Python gate_report, rc 0, out 128,339 B, sha ea2f761bf26bcb9e |
| ledgerport (render_row + render_payload) | same 1,957 records, standing template `PROMOTE {form}: gate {measure_clause} at {build_config}` (from test_mw_gate_report.py); payloads in 50-record chunks | 1,957 rows (1,955 rendered, 2 null = Python exceptions, matched), 40 payloads | parsed-equal vs Python ledger_row, rc 0, out 607,813 B, sha f7a358a326160906 |
| nvmerge (guard/apply/diff/count) | case 1 pre-merge: ledger = NV base, base = NV base, payloads = 100 NV rows → Python ok (apply succeeds); case 2 post-merge: ledger = sync-go current, base = NV base, same payloads → Python guard-fail (already ported) | 2 cases, 100 payload rows each | Blood == Python on both cases, including the exact guard-failure outcome of case 2 |

Scale/soak evidence (this shadow is it): largest artefacts are the
1,957-record gateport input (`shadow/gateport-in.json`) and the
ledgerport input (`shadow/ledgerport-in.json`, 1,957 rows + 40 payloads),
and the 11,650-record nvmerge pre-merge case (`shadow/nvmerge-soak-in.json`).
Repeat count 20 reps each on the largest artefact: gateport 20/20, 1
distinct output hash (ea2f761bf26bcb9e); ledgerport 20/20, 1 distinct hash
(f7a358a326160906); nvmerge 20/20, 1 distinct hash (cc635bd6c92c6434).
Zero drift, zero crashes.

Real job: one real ledger-row rendering for a live tranche record set —
Blood ledgerport rendered the adjudication payload for the nx-wt live
ledger's gate records: 864 records extracted, 863 validate clean
(1 invalid, excluded by the incumbent's own validate_record), template as
above, single render_payload of 863 records → 863 payload rows. Python
ledger_row verified independently: parsed-equal (rows and payload),
Blood rc 0, Blood out sha256 prefix 7174281a56aad975. Deliverables:
`real/mw-payload-blood.json`, verifier: `real/mw-payload-python-verifier.json`,
record: `real/mw-real-job.json`. (A first attempt rendering all 864
unfiltered raised identically in both implementations — the invalid record
refuses the whole payload, fail-closed in both; the delivered job is the
validated 863-record set a real tranche would actually submit.)

**Verdict: USED ON REAL WORK** (job: ledger_row payload rendering for the
nx-wt live-ledger gate record set, 863 records, Python-verified).

## Notes

- Context Mode: the ctx_execute server timed out once (120 s, box load)
  early in the task; bulk output after that went through direct exec with
  small outputs. No evidence was lost; all verdict evidence above is in
  full in the artefacts named.
- Out of scope per brief and untouched: _section_size, harness, ae2run.
- Skipped: no other real fn_diff case files exist in the tranche
  worktrees (searched: no stored fn_diff_test --out JSON anywhere;
  cap-xval is the only real paired C/Rust case material found).

# RESULTS — OD-P3A: ae2run shadow on real gate traffic

## HEADLINE — DIVERGENCE FOUND, RUN STOPPED PER PROTOCOL

On real gate jobs the Blood daemon **faults where the production Rust
daemon completes**: 6 of the first 26 compared jobs diverge, all one
class — Blood returns `skip` with `fault: Invalid memory read
(UC_ERR_READ_UNMAPPED)` (once `UC_ERR_FETCH_UNMAPPED`) on **pair /
pair_batch** jobs whose Rust reply is `pass` with empty detail.
Deterministic on repro (below). Per the task protocol the shadow run
was stopped at this point, both daemons untouched, exact jobs + both
replies preserved in `divergence/`.

Divergent jobs (Rust → Blood):

| job | Rust | Blood |
|---|---|---|
| pair-0x082ba8f8 | pass, "" | skip, "fault: Invalid memory read (UC_ERR_READ_UNMAPPED)" |
| pair-0x081ce440 | pass, "" | skip, same READ_UNMAPPED fault |
| pair-0x081cbca4 | pass, "" | skip, "fault: Invalid memory fetch (UC_ERR_FETCH_UNMAPPED)" |
| pair-0x081cc8e0 | pass, "" | skip, READ_UNMAPPED fault |
| pair-0x081d0bfc | pass, "" | skip, READ_UNMAPPED fault |
| pair_batch-0x082ba8f8 | 4× pass | 4× skip, READ_UNMAPPED fault |

Repro (job `divergence/job-pair-0x082ba8f8.jsonl`, init + the exact
pair job): Blood 3/3 runs → skip/READ_UNMAPPED; Rust 2/2 completed
runs → pass (plus the pass-1 run: pass). Replies:
`divergence/replies-pass1-pair-0x082ba8f8.json`,
`divergence/repro-{rust,blood}-*.jsonl`; all six divergent jobs with
both replies: `divergence/divergent-jobs-and-replies.json`.

Shape evidence: divergent and identical pair jobs carry identical
field sets (no callees / call_model / pokes on either; case 0,
family-0 small-value regs, 64 KB scratch). Divergent records' orig
spans are 48–126 B. The fault is inside Blood's pair execution, not
in the job construction — the same jobs pass on Rust and 17 other
pair jobs (below) agree byte-for-byte modulo `elapsed_ms`.

## Material (provenance)

No stored verbatim daemon job streams exist in the fork tree or the
tranche worktrees (searched `*.jsonl` across `~/workspace/airreps`;
only unrelated row files and P2b's own synthetic batches). So, per
the task's fallback, both daemons were driven with the **production
harness's own job construction**, captured by monkeypatching the
harness modules' `run_job` / `_run_probe_job` send points
(`scripts/build_jobs.py`):

- Records: `decomp/tools/gl/parity.py:build_sample` over
  `decomp/cwork/adjudication-{gi,ge,fz,fx,gc,fq,fr}.json` +
  `decomp/ledger.json` (22 records: byte 4, sem 6, partial 6,
  nocomp 6); orig/cand bytes by `parity.py:build_cand` (production
  `cprobe` compile/link/VMA extraction against the S865 image
  `firmware/unpacked_V310.1.865.10_fota.bin.raw`).
- default (22): `ae2run_client.semantic_check_vma_rs`, cases=128.
  (First built with the parity harness's `trace:true` variant; that
  variant OOM-killed the daemon on a non-returning record under host
  memory pressure and trace is a parity extra, not gate traffic —
  rebuilt via the gate client, which sends no trace flag.)
- cover (22): `ae2run_cover.cover_batch`, cases from
  `verify_band.coverage_cases` (128/record).
- pair (22) + pair_batch (22): `ae2run_formed.run_case_rs` /
  `run_cases_rs`; (regs, scratch, case) inputs generated with
  `ae2_probe.semantic_check_vma`'s exact case generation, cases 0–3.
- probe (6): `ae2run_probe.probe_fn_rs` job construction.

Total built: **94 real jobs** (`jobs/real-jobs.jsonl`, 14,919,835 B;
meta `jobs/real-jobs-meta.json`). NZ synthetic jobs were not counted.

## Daemons

- Blood: `od/p2b/src/ae2run-blood/ae2run`, md5
  `e1101874390699141ceade566e7084a0` (P2b final build).
- Rust reference: P2b's x86-64-v2 build
  `od/p2b/refbuild/ae2run-tree/tools/ae2run/target-v2/release/ae2run`,
  md5 `c5e6a0ff64a81e9cc23ff500632632c8`. No `-march=native` binary
  used (host has no AVX512-VBMI). Smoke (P2b `smoke.jsonl`): both
  answered, replies identical modulo `elapsed_ms`.
- Rust run with `AE2RUN_POOL=0 AE2RUN_JOBS_PAR=0` (settings the Rust
  design notes declare observationally identical; the parity
  configuration) to cut peak RSS under sibling memory contention.
  Blood is serial/fresh-instance by construction. Replies compared
  as full JSON modulo the two P2b exclusions (`elapsed_ms`, bad-json
  text — no bad-json lines occurred in this material).

## Comparison at stop (pass 1, incomplete by protocol)

Replies collected when the divergence protocol stopped the run:
Rust 52 (pair 22, pair_batch 22, cover 8), Blood 26 (pair 22,
pair_batch 4). **Compared: 26 jobs — 20 identical, 6 divergent**
(the table above; 5 distinct records, all pair-kind).
Identical: pair ×17 (0x081cb26c, 0x081cb2d4, 0x081cb500, 0x081cb512,
0x081cb5ca, 0x081cba16, 0x081cbec0, 0x081cbee4, 0x081cbf6c,
0x081ce970, 0x081cedc8, 0x081cee80, 0x081cef2c, 0x081d8328,
0x0828e88e, 0x082d9650, 0x082eb4c8) and pair_batch ×3 (0x0828e88e,
0x082d9650, 0x082eb4c8). Not compared before the stop: default 22,
cover 22, probe 6, pair_batch 18 — no verdict is claimed for them.

Guest instructions: the protocol exposes counts only on pair kinds
(opt-in `count:true`). A labelled counting variant (Rust daemon,
same 26 compared jobs + `count:true`; statuses reproduced pass-1
exactly) totals **107,362 guest instructions** (orig 831, cand
106,531) for the compared set. Other kinds expose no count; the one
default job completed solo (Blood, below) reported 111 comparable
cases of 128.

## Host-contention note (not a divergence)

This box was heavily contended by sibling tasks (multiple foreign
ae2run daemons, ~4–5 GB RSS; available RAM often <1 GB). The Rust
daemon (peak ~800–900 MB on default/cover jobs) was OOM-killed
repeatedly; per-job fresh-daemon driving with up to 6 retries
recovered every light-kind job attempted. The Rust daemon never
completed default-0x0828e88e (OOM, 2 attempts at ~800 MB+ RSS);
Blood completed it solo: PASS, "111 seeded input cases (17 skipped)"
at ~55 MB RSS, 102 s wall. That asymmetry is host memory, not a
verdict difference — no Rust reply exists to compare. Blood daemon
deaths: none observed.

## Closing line

**The Blood daemon's shadow evidence is NOT consistent with its P2b
differential proof on real gate traffic**: on synthetic workloads it
matched the Rust daemon exactly, but on real formed pair jobs it
deterministically faults (UC_ERR_READ_UNMAPPED / FETCH_UNMAPPED →
skip) on 5 of 22 records where the production daemon passes. The
production daemon's verdicts stand for every job; nothing was tuned
or fixed — root-causing the pair-path fault is the follow-up task.

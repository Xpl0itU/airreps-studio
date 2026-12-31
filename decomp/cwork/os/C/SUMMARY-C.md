# Task OS Phase 1 — Worker C: broader differential sample + blast radius of the mirror repair

**UNEXPLAINED FLIPS: NONE.** Every verdict that differs between the old
mirror (`os-old-wt`, a0f239b24) and the repaired mirror (`os-wt`,
3c4cef5b2) sits on a record with a tail exit in OC's Phase-2 static
census, or is a sample-composition backfill caused by such a record
(full list: §3, `raw/flip-list.json`, 31 entries, 0 unexplained).

One directional warning, tail-class but worth the coordinator's eye:
in the time-boxed `formed_parity` prefix the repaired mirror's
agreement with the composed daemon got **worse** on 0x081d47cc
(mismatches 40 → 175 of 206) and 0x081e1c54 (69 → 280 of 320) —
its per-case statuses are mostly `skip` there — while it became
perfect on 0x081e54ec (70 → 0 of 70). See §2.2.

Environment for every run below: Python
`~/workspace/airreps/decomp-tools/venv/bin/python`; RS daemon
`/home/hatch/workspace/airreps/nxoa-daemon-src/target-v2/release/ae2run`
(md5 `44506103fee29d3fa5b60304ab0f8e9c`, verified before the runs).
The two trees differ only in `decomp/cwork/tools/ae2_probe.py`
(`git diff a0f239b24 3c4cef5b2 --stat`: 1 file, +32/−6).

---

## 1. Part 1 — broader differential sample (16 records × RS/PY)

Method (identical recipe to Worker B's `run-oswt.sh`): from `os-wt`,
`fn_diff_test.py <addr> --corpora a,b --out <json>` twice per record —
RS mode (`AE2RUN_BIN=<composed daemon>`) and PY mode
(`AE2RUN_CHAIN=0 AE2RUN_GROUND_TRUTH=1`, repaired Python mirror).
Raw JSON + logs: `raw/<addr>-{rs,py}.{json,log}`; machine comparison:
`raw/sample-comparison.json`; driver: `run_sample.sh`,
`raw/sample-driver.log`.

### Selection and justification

Excluded up front: the 4 exemplars {0x081dbf6c, 0x082bb9d0,
0x082827a8, 0x0829d42c} and OC's clean 12 {0x081cb26c, 0x081cc090,
0x081cf78c, 0x081dbc1c, 0x081e3044, 0x08210a60, 0x081ca518,
0x081ca76c, 0x081ca9c8, 0x081ca9d8, 0x081ca9e8, 0x081ca9fc}.

(a) **Tail-sensitive (8)** — `tail_exits ≥ 1` in
`oc2-wt/decomp/cwork/oc/phase2-census.csv`, C and RS twins both
present in the os-wt tree (every row below resolved `c_src` and
`rs_src` in its fn_diff JSON). Mix: 4 placed (v5 and/or v6, all
NX class FAILED — the convicted population) + 4 pool-only (all NX
VALIDATED — the population the old gates passed). Tail-exit counts
1–8, addresses spread 0x081cb–0x0820f.

(b) **Tail-free (8)** — `nx-wt/decomp/cwork/nx/nx-master-account.csv`
class exactly VALIDATED and census `tail_exits = 0`, spread across
0x081caa–0x081cc3. These are the control group: the mirror repair
should change nothing for them.

### Results — 16/16 exact agreement

For every record the RS and PY runs agree on the **verdict and on
every per-corpus tally** (cases / comparable / divergent /
joint_fail, corpora a and b). Tallies below are therefore stated
once (they are byte-identical in both modes' JSONs).

| record | group | census tail_exits / affected | NX class | verdict (RS = PY) | a: comp/div/jf | b: comp/div/jf |
|---|---|---|---|---|---|---|
| 0x081cc2ac | tail, placed v6 | 8 / True | FAILED | UNTESTABLE | 0/0/0 | 0/0/0 |
| 0x081cf064 | tail, placed v6 | 1 / True | FAILED | IDENTICAL | 35/0/35 | 62/0/62 |
| 0x081d9e5c | tail, placed v5+v6 | 1 / True | FAILED | UNTESTABLE | 0/0/0 | 0/0/0 |
| 0x0820fc80 | tail, placed v5+v6 | 1 / False | FAILED | IDENTICAL | 12/0/0 | 31/0/0 |
| 0x081cb500 | tail, pool-only | 2 / True | VALIDATED | IDENTICAL | 28/0/28 | 67/0/67 |
| 0x081cd36a | tail, pool-only | 1 / True | VALIDATED | IDENTICAL | 35/0/35 | 62/0/62 |
| 0x081ce434 | tail, pool-only | 1 / True | VALIDATED | IDENTICAL | 35/0/2 | 62/0/3 |
| 0x081cee80 | tail, pool-only | 1 / True | VALIDATED | IDENTICAL | 1/0/1 | 2/0/2 |
| 0x081caa10 | tail-free | 0 / False | VALIDATED | IDENTICAL | 35/0/0 | 62/0/0 |
| 0x081caa38 | tail-free | 0 / False | VALIDATED | IDENTICAL | 35/0/0 | 62/0/0 |
| 0x081cae68 | tail-free | 0 / False | VALIDATED | DIVERGENT | 35/34/0 | 62/61/0 |
| 0x081cb170 | tail-free | 0 / False | VALIDATED | IDENTICAL | 21/0/0 | 66/0/0 |
| 0x081cbe10 | tail-free | 0 / False | VALIDATED | IDENTICAL | 103/0/0 | 130/0/0 |
| 0x081cc058 | tail-free | 0 / False | VALIDATED | IDENTICAL | 28/0/0 | 62/0/0 |
| 0x081cc1a4 | tail-free | 0 / False | VALIDATED | IDENTICAL | 28/0/0 | 62/0/0 |
| 0x081cc354 | tail-free | 0 / False | VALIDATED | IDENTICAL | 28/0/0 | 62/0/0 |

Notes:

- **0x081cae68 DIVERGENT in both modes** — not a mirror disagreement:
  both backends report the same tallies and the same 38-entry
  `divergent_cases` list (fn_diff's headline count; the per-corpus
  `divergent` tallies above count per-leg divergences, 34 + 61).
  The C-vs-RS candidate divergence on this tail-free VALIDATED
  record reproduces identically under daemon and repaired mirror.
- **0x081cc2ac and 0x081d9e5c are UNTESTABLE in both modes** with
  identical case counts (a: 206 cases, b: 130 cases, comparable 0,
  reason `no comparable case in any corpus`). Agreement, but zero
  comparable evidence — these two records say nothing about the
  mirror either way.
- Incident: the first sample driver died during `0x081cb170` PY
  (empty log, no JSON, driver process gone; cause not observable —
  `dmesg: read kernel buffer failed: Operation not permitted`).
  Retried once per instructions; the skip-existing logic resumed
  at exactly that run and the sample completed (`ALLDONE`).

---

## 2. Part 2 — blast radius

### 2.0 Consumer enumeration

Machine enumeration: `raw/consumer-grep.csv` (132 files under
`decomp/tools/gl/*.py`, `decomp/tools/gm/*.py`,
`decomp/cwork/tools/*.py` that mention `AE2RUN_GROUND_TRUTH`, import
`ae2_probe` / `ft_formed` / `verify_band`, or call the mirror entry
points) and `raw/grep-ground-truth.txt` (57 grep hits for
`AE2RUN_GROUND_TRUTH` in those trees). What anchors to the mirror:

| consumer | what it uses the Python mirror for |
|---|---|
| `decomp/cwork/tools/ft_formed.py` | The gatekeeper. Its `run_case` runs `ae2._run_vma` (the mirror) for both legs; with `AE2RUN_CHAIN=0` it **refuses** to run Python unless the caller declares `AE2RUN_GROUND_TRUTH=1` (Task GV ban on Python adjudication). Every formed-chain verdict produced in ground-truth mode passes through the mirror here. |
| `decomp/cwork/tools/ae2_probe.py` | The mirror itself: `_run_vma` + `semantic_check_vma` / `probe_fn`. The OS patch (3c4cef5b2) touched only this file. |
| `decomp/cwork/tools/verify_band.py` | Band adjudication reference: `semantic_check_vma` via `ae2` (§ lines 629–634) and `ae2._run_vma` directly in `classify_frame_address` and the coverage compare (lines 443–447). **Separate surface:** its `_run_cov` is an independent twin of `_run_vma` with its own code hook that still abstracts every out-of-span arrival — the OS patch did **not** touch it (see §2.3). `_rs_enabled()` is its daemon-vs-Python gate. |
| `decomp/tools/gl/ae2run_probe.py` | Daemon twin of `ae2_probe.probe_fn`; its Python fallback is refused unless `AE2RUN_GROUND_TRUTH=1` — i.e. the mirror is the declared reference the daemon is checked against. |
| `decomp/tools/gl/ae2run_client.py`, `ae2run_formed.py`, `ae2run_cover.py` | Daemon twins of `semantic_check_vma`, `ft_formed.run_case`, `verify_band._run_cov` respectively. They do not run the mirror; their verdicts are *anchored* to it by the parity harnesses below. |
| `decomp/tools/gm/formed_failprobe.py` | **Re-run in §2.1.** Python `run_case` vs daemon `run_case_rs` on stub candidates (fail-branch exercise); self-declares GT. Also calls `ae2._run_vma` directly for the original, whose result (`orig_r0`, scratch word) is baked into the stubs — so mirror changes move its inputs too. |
| `decomp/tools/gm/formed_parity.py` | **Re-run in §2.2.** Python `run_case` vs daemon on the 44-record formed sample, both chain flag configurations. Self-declares GT. |
| `decomp/tools/gm/cover_groundtruth.py` | **Re-run in §2.3.** Generates `cover-groundtruth.json`: per-case (completed, hits) from Python `verify_band._run_cov` + `block_coverage` aggregates — the reference file `cover_parity.py` judges the daemon against. Self-declares GT. |
| `decomp/tools/gm/cover_parity.py` | Daemon cover job vs the Python ground-truth file, per-case and aggregate, plus variant parity against direct Python `_run_cov` calls. Self-declares GT. Could not be re-run (no GT file exists in either tree; §2.3). |
| `decomp/tools/gl/gv_admit.py` | Admission verdicts: `ae2.semantic_check_vma` (Python) vs `semantic_check_vma_rs` must agree per record. Sets GT itself. (Worker A's territory; not re-run here.) |
| `decomp/tools/gl/gn_e2e.py`, `mutation_battery.py` | End-to-end chain check and mutation battery; both set GT. `mutation_battery` also calls `vb._run_cov` (the unpatched twin) for its coverage leg. |
| `decomp/tools/gl/parity.py`, `parity2.py`, `parity2b.py`, `probe_parity.py` | GL parity harnesses: record/wrap `ae2._run_vma` and compare against the Rust daemon job-for-job — the original mirror-vs-daemon evidence base. |
| `decomp/tools/gl/robust_probes.py`, `soak.py` | Robustness/soak probes over `vb._run_cov` (unpatched twin). |
| `decomp/tools/gl/formed_time.py`, `gr_bench.py`, `gr_profile.py`, `hf_bench.py`, `hf_bench_ft.py`, `hf_profile.py`, `micro_split.py`, `profile_chain.py` | Timing/profile harnesses wrapping `_run_vma` / `_run_cov`; they consume mirror wall-time, not verdicts. |
| `decomp/cwork/tools/fq_steer.py`, `verify_band.py` (cwork) | Mention the GT contract in guards/docstrings; `fq_steer` directs ground-truth runs (`AE2RUN_CHAIN=0` + GT) for steering probes. |
| `decomp/cwork/tools/test_jr.py` | JR harness tests: spawns legs with `AE2RUN_CHAIN=0, AE2RUN_GROUND_TRUTH=1` env — the mirror is the expected-behaviour reference for the chain tests. |
| 24 self-declaring cwork dive/repro harnesses: `gw_fail_dive.py`, `gw_m1_check.py`, `gx_dive.py`, `he_convict.py`, `he_trace.py`, `hg_caseflip.py`, `hg_debug.py`, `hg_repro.py`, `hg_repro2.py`, `hg_repro3.py`, `hg_repro4.py`, `hl_dbg3.py`, `hl_dbg4.py`, `hl_dbg5.py`, `hl_dbg8.py`, `hl_exp1.py`, `hl_exp2.py`, `hl_exp2b.py`, `hl_exp2c.py`, `hl_exp2d.py`, `hl_exp2e.py`, `hl_exp3.py`, `ht_trace.py`, `hx_trace.py` (plus `gw_run.py`, which sets GT in the env it spawns) | One-off conviction/diagnostic harnesses, each sets `AE2RUN_GROUND_TRUTH=1` itself and runs the Python mirror as the reference for a specific record or case (fail dives, M1 checks, case-flip and trace repros). Their recorded verdicts in past RESULTS files were produced against the **old** mirror wherever the record is tail-sensitive. |
| ~90 remaining `decomp/cwork/tools/*_{assemble,gates,steer,run,classify,…}.py` files importing `ft_formed` and/or `ae2_probe` (full list in `raw/consumer-grep.csv`) | Chain tranche drivers. In normal mode they adjudicate through the daemon (`run_case` delegates to `run_case_rs` when `AE2RUN_CHAIN` ≠ 0) and the Python path is refused; they anchor to the mirror only when a gate harness runs them in ground-truth mode. They do not independently consume the mirror. |

### 2.1 (i) `formed_failprobe.py` — full run, both mirrors

Command (each tree): `AE2RUN_BIN=<composed daemon> python
decomp/tools/gm/formed_failprobe.py`. Logs:
`raw/failprobe-{old,new}.log`. Both runs completed: 36 comparisons,
6 records used.

- Old mirror: **36 comparisons, 16 mismatches.**
- Repaired mirror: **36 comparisons, 0 mismatches.**
- The 6 records used **differ**: old used {0x081cfc1c, 0x081d47cc,
  0x081dbf6c, 0x081e1c54, 0x081e54ec, 0x081e9e1c}; repaired used
  {0x081cfc1c, 0x081dbf6c, 0x081e54ec, 0x081e9e1c, 0x081ea41c,
  0x081eb1b8}. The probe takes the first 6 records whose original
  completes under the mirror in use; under the repaired mirror the
  originals of 0x081d47cc and 0x081e1c54 no longer complete
  (`ae2._run_vma` returns None for the probe case — tail-body
  execution, where the old mirror abstracted the exit and
  completed), so the probe moved on to the next two records.
- On the 24 comparisons sharing a record: 20 identical, 4 flipped
  (all 0x081e54ec, §3).

### 2.2 (ii) `formed_parity.py` — time-boxed prefix of the default run

Exactly what ran: the script's **default invocation** (44-record
sample, both flag configurations, `AE2RUN_BIN=<composed daemon>`)
in each tree, with the checkpoint file
(`formed-parity-progress.json`) removed beforehand so records ran
fresh, under `timeout 1200` per tree. Both runs were killed by the
timeout (rc=124) mid-sample — the full default run was not
completed in either tree (historical per-record Python times in
the stored run sum to ≈2,900 s). Both trees completed the same
first 5 records; the repaired tree also finished a 6th
(0x081e9e1c, 412 comparisons, 0 mismatches) that has no fresh
old-mirror counterpart in this run and is therefore not a flip.
Logs: `raw/formed-parity-{old,new}.log`; checkpoints:
`raw/formed-parity-progress-{old,new}-run.json`. The trees'
original checkpoint/result files were restored byte-identical
afterwards (backups: `raw/formed-parity-{progress-,}{old,new}-ORIGINAL.json`).

Common prefix — 5 records, 1,166 comparisons per side:

| record | census tail_exits / affected | comparisons old = new | mismatches old → new | py by_status old → new |
|---|---|---|---|---|
| 0x081cfc1c | 0 / False | 158 | 0 → 0 | pass 158 → pass 158 |
| 0x081d47cc | 1 / True | 206 | **40 → 175** | pass 206 → skip 200, pass 4, fail 2 |
| 0x081dbf6c | 1 / True | 412 | 0 → 0 | nonreturn 412 → nonreturn 412 |
| 0x081e1c54 | 1 / False | 320 | **69 → 280** | nonreturn 320 → skip 310, nonreturn 10 |
| 0x081e54ec | 2 / True | 70 | **70 → 0** | pass 70 → fail 70 |

Totals over the common prefix: mismatches **179 (old) → 455
(new)** of 1,166. The increase is entirely the two records whose
Python statuses collapsed to `skip` under tail execution
(0x081d47cc, 0x081e1c54); 0x081e54ec moved the other way, to full
agreement. (The repo's stored GM-era `formed-parity.json` shows 0
mismatches over all 44 records, but that run predates the composed
daemon and is not the same comparison; it is not used as flip
evidence here.)

### 2.3 (iii) `cover_groundtruth.py` / `cover_parity.py` — time-boxed

Exactly what ran: `cover_groundtruth.py` default invocation in
each tree under `timeout 1500`. Both runs were killed by the
timeout (rc=124) after completing **21 of the 44** sample records
(the script writes `cover-groundtruth.json` only at the end, so
no GT file was produced in either tree, and `cover_parity.py` —
which loads that file — could not run in either tree; stated
plainly, not substituted). Logs:
`raw/cover-groundtruth-{old,new}.log`, driver
`raw/cover-driver.log`.

Per-record verdict lines (size / blocks / covered / completed)
for the 21 records completed in both trees are **identical in
all 21** (diff of the two logs with the `py=` time field stripped:
no differences). The 21 include 7 census tail-exit records
(0x081fd6ec, 0x0821477c, 0x0829688c, 0x082968cc, 0x082176e0,
0x08259b54, 0x08272070; 5 of them `affected=True`) and 2 records
not in the census (0x08273cdc, 0x082776ec). **Zero flips.**

Structural reason, verified from the tree diff: the OS patch
changed only `ae2_probe.py`. `cover_groundtruth.py` runs
`verify_band._run_cov`, a separate twin whose code hook still
abstracts every out-of-span arrival (PC := LR after the
call_model check) in both trees — so the cover surface does not
consume the repaired `_run_vma` at all, and no flip was possible
on it. **The cover consumers anchor to a mirror twin the repair
did not repair** — if the maintainer wants cover verdicts to
reflect tail execution, `_run_cov` (and its daemon twin's
reference) needs the same treatment; that is a decision for the
coordinator, not something this worker changed.

---

## 3. THE FLIP LIST (complete for the runs above)

Machine form: `raw/flip-list.json` (31 entries). **Unexplained: 0.**

### formed_failprobe (16 verdict flips, all tail-class-expected)

- **0x081d47cc** (census tail_exits=1, affected=True) — 6
  comparisons present under the old mirror, all MISMATCH
  (py `fail …` vs rs `skip, fault: Invalid instruction
  (UC_ERR_INSN_INVALID)`): {A-rdiff, B-spdiff, C-memdiff} ×
  {A-default, B-fy-gi}. Under the repaired mirror the record
  produces **no comparisons at all** (its original no longer
  completes the probe case; the probe skips it).
- **0x081e1c54** (tail_exits=1, affected=False; its census exit is
  class `called`) — same shape: 6 old-mirror comparisons, all
  MISMATCH with the same rs fault string; no comparisons under
  the repaired mirror.
- **0x081e54ec** (tail_exits=2, affected=True) — 4 comparisons
  flip MISMATCH → MATCH: B-spdiff × {A-default, B-fy-gi}
  (rs `fail, r0 differs` → `fail, sp differs`, now matching py)
  and C-memdiff × {A-default, B-fy-gi} (rs `fail, r0 differs` →
  `fail, memory writes differ (['scratch', 'win_04000000'])`,
  now matching py). Mechanism visible in the script: the stubs
  are built from the mirror's own original-run result, so the
  repaired mirror changed the stub inputs as well as the py leg.
- Unchanged on shared records: 0x081cfc1c (6/6 MATCH both),
  0x081dbf6c (6/6), 0x081e9e1c (6/6), 0x081e54ec A-rdiff (2/2).

### formed_failprobe composition backfill (12 entries, NOT verdict flips)

- **0x081ea41c** and **0x081eb1b8** (both census tail_exits=0,
  tail-free) appear only in the repaired-mirror run, 6 comparisons
  each, all MATCH. They are in the sample solely because
  0x081d47cc / 0x081e1c54 dropped out of the first-6 window.
  Classified composition-backfill, not unexplained: the cause is
  the tail-class dropout above, and neither record's own verdict
  changed (they had no old-mirror comparison in this harness).

### formed_parity, time-boxed prefix (3 record-level flips, all tail-class-expected)

- **0x081d47cc** (tail 1, affected=True): mismatches 40 → 175 /
  206; py statuses pass×206 → skip×200, pass×4, fail×2.
- **0x081e1c54** (tail 1, affected=False): mismatches 69 → 280 /
  320; py statuses nonreturn×320 → skip×310, nonreturn×10.
- **0x081e54ec** (tail 2, affected=True): mismatches 70 → 0 / 70;
  py statuses pass×70 → fail×70 (now agreeing with the daemon).
- No flip: 0x081cfc1c (tail-free control, 0 → 0), 0x081dbf6c
  (tail 1 affected, 0 → 0 mismatches — a tail record that did
  not flip).

### cover_groundtruth (0 flips)

21/21 records identical old vs repaired (§2.3) — expected, as
this consumer anchors to `verify_band._run_cov`, which the patch
did not touch.

---

## 4. Deliverables and state

- This summary: `decomp/cwork/os/C/SUMMARY-C.md`.
- Raw outputs: `decomp/cwork/os/C/raw/` — 32 fn_diff JSONs + logs,
  `sample-comparison.json`, `sample-driver.log`, failprobe logs,
  formed-parity logs + run checkpoints + original-file backups,
  cover-groundtruth logs, `cover-driver.log`, `gm-driver.log`,
  `parity-driver.log`, `consumer-grep.csv`, `consumer-grep.txt`,
  `grep-ground-truth.txt`, `flip-list.json`.
- Drivers kept for reproducibility: `run_sample.sh`, `run_gm.sh`,
  `run_parity.sh`, `run_cover.sh` in `decomp/cwork/os/C/`.
- Nothing committed. Both worktrees' `decomp/tools/gm/` tracked
  files were restored to their pre-run bytes after the parity
  runs; no GT/cover output files remain in either tree.
  `~/workspace/airreps/jv4-wt` was not touched.

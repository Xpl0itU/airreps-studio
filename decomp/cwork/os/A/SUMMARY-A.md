# Task OS Phase 1 — Worker A: admission-sample mirror-vs-runner agreement

## Verdict

- Run 1 (repaired mirror, os-wt 3c4cef5b2 × composed daemon 44506103): **8 of 8 records agree** (py == rs, verdict+detail).
- Run 2 (repaired mirror, os-wt 3c4cef5b2 × OC daemon 32ef6f1f): **8 of 8 records agree**.
- Run 3 (OLD mirror, os-old-wt a0f239b24 × composed daemon 44506103, control): **6 of 8 agree, 2 disagree, 0 errors** (attempt 2, the one complete run; `run3-osoldwt-composed.json`). It reproduces OK's mismatch at 0x081cb500 exactly (see below), plus one further detail-only mismatch at 0x081cb512.

Method: `run_agreement.py` in this directory reproduces gv_admit leg 1 (`decomp/tools/gl/gv_admit.py`) per record — `py = ae2.semantic_check_vma(orig, cand, addr, cases=128, returns_value=rv, observe_s0=fp)`, `rs = ae2run_client.semantic_check_vma_rs(same args)`, orig/cand from `parity.build_cand(rec, capstone md)`, sample `parity.build_sample(2)` — with env `AE2RUN_CHAIN=0`, `AE2RUN_GROUND_TRUTH=1`, `AE2RUN_HOST_OFF=1`, `AE2RUN_BIN=<daemon>`, sys.path as gv_admit (cwork/tools, decomp/tools, tools/gl, tools/gm). gv_admit itself was not modified. Python: `~/workspace/airreps/decomp-tools/venv/bin/python`. Raw per-record tuples (address, py tuple, rs tuple, equal flag) are in the JSON files in this directory.

Sample (8 records, same in all runs): 0x0828e88e (byte), 0x082ba8f8 (byte), 0x081cb500 (sem), 0x081cba16 (sem), 0x081cb512 (partial), 0x081cbca4 (partial), 0x081cb26c (nocomp), 0x081cb2d4 (nocomp).

## 0x081cb500 under the repaired mirror (runs 1 and 2, identical)

- py = `('FAIL', 'case 1: r0 differs (orig r0=0x0600048B cand r0=0x0000007A)')`
- rs = `('FAIL', 'case 1: r0 differs (orig r0=0x0600048B cand r0=0x0000007A)')`
- equal = True in both runs.

## Run 3 control: does it reproduce OK's mismatch?

Yes. At 0x081cb500, same record, same case 1, same r0 values:

- py (old mirror) = `('PASS', '128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)')`
- rs (composed daemon) = `('FAIL', 'case 1: r0 differs (orig r0=0x0600048B cand r0=0x0000007A)')`
- equal = False.

Second run-3 mismatch, at 0x081cb512 (detail only, verdict PASS on both sides; reproduced identically in attempts 2 and 3, so it is stable, not a flake):

- py (old mirror) = `('PASS', '126 seeded input cases (2 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 126 case(s) (not gated, see model note)')`
- rs = `('PASS', '112 seeded input cases (16 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 112 case(s) (not gated, see model note)')`

Under the repaired mirror (runs 1 and 2) 0x081cb512 agrees exactly: both sides `112 seeded input cases (16 skipped)`.

All other records agree in every run.

## Setup note (sample sources)

As created, os-wt and os-old-wt contained almost none of the candidate `.c` sources that `parity.build_sample` filters on (`(DECOMP / src).exists()`), so `build_sample(2)` there returned only 2 records (0x081d0074, 0x081fd5b8), not the 8-record gv_admit sample. The 8 sample records' source files (untracked in the main tree, present in `~/workspace/airreps/fork-rewrite/decomp/cwork/`) were copied, unchanged, into the identical relative paths in both os-wt and os-old-wt:

- `fp-band1/nat/fn_0828e88e__0828e88e.c`, `fp-band1/nat/fn_082ba8f8__082ba8f8.c`
- `fp-band1/sim/fn_081cb500__081cb500.c`, `fp-band1/sim/fn_081cba16__081cba16.c`, `fp-band1/sim/fn_081cb512__081cb512.c`, `fp-band1/sim/fn_081cbca4__081cbca4.c`, `fp-band1/sim/fn_081cb26c__081cb26c.c`, `fp-band1/sim/fn_081cb2d4__081cb2d4.c`

After the copy, `build_sample(2)` in both worktrees returns exactly the canonical 8 addresses in the same order as in fork-rewrite (verified before running). No harness code was changed. An initial 2-record run-1 output produced before the copy was overwritten by the real run 1.

## Run-3 attempts and the verbatim error

Run 3 was executed three times because the box OOM-killed the ae2run daemon mid-job in attempts 1 and 3 (the exec wrapper reported `subprocess.oom_killed`; attempt 3's wrapper reported 8 OOM kills). The harness was not tuned; attempts are preserved as `run3-osoldwt-composed.attempt{1,2,3}.json` / `run3.attempt{1,2,3}.log`:

- Attempt 1: 6 agree, 1 disagree (0x081cb500), 1 error (0x081cb512).
- Attempt 2: 6 agree, 2 disagree, 0 errors — the complete control run, also saved as `run3-osoldwt-composed.json`.
- Attempt 3: 6 agree, 1 disagree (0x081cb512, identical tuples to attempt 2), 1 error (0x081cb500).

Verbatim error recorded for the errored record in attempts 1 and 3:

```
RuntimeError: ae2run daemon died mid-job and recovery failed: EOFError('ae2run daemon closed the job channel'). No verdict was taken from the killed run; Python adjudication is banned (Task GV).
```

Runs 1 and 2 each completed in a single attempt with 0 errors.

## Files

- `run_agreement.py` — the comparison script.
- `run1-oswt-composed.json` — run 1 raw results (8/8 agree).
- `run2-oswt-oc.json` — run 2 raw results (8/8 agree).
- `run3-osoldwt-composed.json` — run 3 attempt 2 raw results (6/8 agree); `run3-osoldwt-composed.attempt1.json`, `.attempt3.json` — the two OOM-interrupted attempts.
- `run1.log`, `run2.log`, `run3.log`, `run3.attempt1.log`, `run3.attempt2.log`, `run3.attempt3.log` — console logs.

Nothing was committed.

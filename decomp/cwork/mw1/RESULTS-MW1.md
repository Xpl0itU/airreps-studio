# RESULTS-MW1 — Task MW Spike 1: targeted symbolic solving for uncovered blocks (Jetset pattern)

Date: 2026-12-29. Worktree: mw1-wt, branch mw-spike1, base
f801c7d03. Governing rule: RESULTS-MW.md (mw-wt) SPIKE 1,
pre-registered before any spike ran.

## Pre-registered rule (quoted from RESULTS-MW.md)

> Budget ≤ 20 CPU-min per record (solver + modelling), ≤ 7
> CPU-hours for the arm. A record SCORES if ≥1 of its named
> uncovered blocks is exercised by a produced entry-state seed
> that replays GREEN through the daemon gate (the seed added
> as a case in the record's gate corpus via the chain's
> per-case runner — `ft_formed.run_case` path — comparable
> against stock, no failure; adjudication in the daemon only,
> the solver produces inputs, never verdicts).
> **ADOPT if ≥ 10 of 20 records score within budget.**

## Verdict: ADOPT — 14 of 20 records scored, 20 newly-exercised blocks

Run output as printed (run.log, run2.log in this directory):

```
0x0822ec34 scored=True new=['0x0822ecca', '0x0822ece2'] wall=0.17min err=None
0x0827f430 scored=True new=['0x0827f49e'] wall=0.07min err=None
0x0821c144 scored=True new=['0x0821c1bc'] wall=0.06min err=None
0x082eb220 scored=False new=[] wall=0.02min err=None
0x0821c55c scored=False new=[] wall=0.04min err=None
0x081fce0c scored=True new=['0x081fce58', '0x081fce66'] wall=0.09min err=None
0x081dea30 scored=True new=['0x081deaa8'] wall=0.03min err=None
0x08347db0 scored=False new=[] wall=0.01min err=None
0x082fd7cc scored=True new=['0x082fd858', '0x082fd85c'] wall=0.1min err=None
0x08214604 scored=True new=['0x0821463c'] wall=0.04min err=None
0x081e39c4 scored=False new=[] wall=0.01min err=None
0x081ea4a8 scored=True new=['0x081ea4d6'] wall=0.03min err=None
0x08282bac scored=True new=['0x08282bd4'] wall=0.05min err=None
0x082e1c4c scored=False new=[] wall=0.42min err=None
0x0827b7fc scored=False new=[] wall=0.02min err=None
0x081edfc0 scored=False new=[] wall=0.05min err=None
0x08348960 scored=True new=['0x083489c0'] wall=0.07min err=None
0x083531d0 scored=True new=['0x083531e0', '0x08353248'] wall=0.06min err=None
0x0829bd40 scored=True new=['0x0829bd62', '0x0829bd6c'] wall=0.06min err=None
0x08229fe0 scored=False new=[] wall=0.08min err=None
```
Run 2 (after the solver-bug fixes named below; run2.log):
```
0x0821c144 scored=True new=['0x0821c198', '0x0821c1bc'] wall=0.15min err=None
0x082eb220 scored=False new=[] wall=0.04min err=None
0x0821c55c scored=True new=['0x0821c5ce'] wall=0.06min err=None
0x08347db0 scored=False new=[] wall=0.02min err=None
0x081e39c4 scored=False new=[] wall=0.03min err=None
0x0827b7fc scored=True new=['0x0827b81a'] wall=0.07min err=None
```
Merged: **14/20 scored, 20 newly-exercised blocks**
(results-merged.json). Every scored attempt's daemon replay
verdict in results.json / results2.json is `replay: pass`
with `target_hit: true` (ft_formed.run_case against the
admitted ae2run daemon; coverage attribution by
verify_band._run_cov, the gate's own cover runner).

## Per-record table

| record | target block(s) | solver outcome | seed? | daemon replay | wall min |
|---|---|---|---|---|---|
| 0x0822ec34 | 0x0822ecca, 0x0822ece2 | sat a0=0xc0 / a0=0x100 | yes | pass, hit (both) | 0.17 |
| 0x0827f430 | 0x0827f49e | sat g34=buf b2=255 g44=255 | yes | pass, hit | 0.07 |
| 0x0821c144 | 0x0821c198, 0x0821c1bc | sat f18_word4=8 / =4294967287, f10=0 | yes | pass, hit (both, run 2) | 0.15 |
| 0x082eb220 | 0x082eb234 | sat *stackptr=5, [Q+8]=1073741824 | yes | **fail**, hit — candidate diverges on the newly-covered path; not green, does not score | 0.04 |
| 0x0821c55c | 0x0821c5ce | sat ctx_word4 == alloc_ret | yes | pass, hit (run 2) | 0.06 |
| 0x081fce0c | 0x081fce58, 0x081fce66 | sat lookup ret=buf, global==ret, new ret!=0 | yes | pass, hit (both) | 0.09 |
| 0x081dea30 | 0x081deaa8 | sat a0=0 global=0x100 (1<<table[0]) | yes | pass, hit | 0.03 |
| 0x08347db0 | 0x08347e00 | modelling failure: record table base literal = 0x04025b98, outside the gate segment image (FLASH 0x08122000, len 0x297000); table bytes not readable in this harness | no | — | 0.02 |
| 0x082fd7cc | 0x082fd858, 0x082fd85c | sat int16 field of r0 / r1 == 0x7fff | yes | pass, hit (both) | 0.10 |
| 0x08214604 | 0x0821463c | sat global == r0, [r0+0xb]==0 | yes | pass, hit | 0.04 |
| 0x081e39c4 | 0x081e39f4 | no (index, word) option in tables — the modelled loop equality has no witness in the flash tables as read | no | — | 0.03 |
| 0x081ea4a8 | 0x081ea4d6 | sat a0 = table halfword | yes | pass, hit | 0.03 |
| 0x08282bac | 0x08282bd4 | sat ret_obj=buf; callee writes [spbuf+0x10]=1 | yes | pass, hit | 0.05 |
| 0x082e1c4c | 0x082e22e0, 0x082e20fe | sat [sb+5]=1; sat [G+8]=buf, [buf+0x14]=0 | yes | pass, **no hit** (both) — path model incomplete for this 1,974 B record | 0.42 |
| 0x0827b7fc | 0x0827b81a | sat count=1 tbl[0]=0x1234 a0=0x1234 | yes | pass, hit (run 2) | 0.07 |
| 0x081edfc0 | 0x081edfd6 | sat byte3(r1)==0, callee ret 0 | yes | pass, **no hit** | 0.05 |
| 0x08348960 | 0x083489c0 | sat ret=buf byte4=1, global byte=0 | yes | pass, hit | 0.07 |
| 0x083531d0 | 0x083531e0, 0x08353248 | sat flag byte == 1 / flag!=1, global word == r0 | yes | pass, hit (both) | 0.06 |
| 0x0829bd40 | 0x0829bd62, 0x0829bd6c | sat stack byte at entry sp+4 = 255 | yes | pass, hit (both) | 0.06 |
| 0x08229fe0 | 0x082a05a | sat count=1, len=0, limit=0x1000, cmp ret=1 | yes | pass, **no hit** | 0.08 |

## Inherited vs redone

Inherited from the killed predecessor agent (artefacts
10:24–10:37 CET, ~13 min wall, no completed solver run — no
results file existed): mw1-venv (z3 5.5.0), disasm.txt for
all 20 records, population.json + sample.json (the 20
pre-registered sample records), and mw1_solve.py — the full
concolic-Z3 model set for all 20 records plus the daemon
replay driver. Nothing of it was restarted.

Redone / added by this continuation:
- Daemon provisioning (below) — the predecessor never got
  a daemon admitted in this worktree.
- Four small bug fixes in the inherited mw1_solve.py, each
  convicted by a run-1 solver error: `Ctx.solve` now uses
  `model_completion=True` (3 records died on
  `'BitVecRef' object has no attribute 'as_long'`);
  `z3.SLT`/`z3.SGE` (do not exist) replaced by signed BitVec
  operators (0x082eb220); flash-table scans bounded by the
  image length (0x08347db0, 0x081e39c4 IndexErrors — the
  bound exposed 0x08347db0's real cause, an out-of-image
  table base). Run 2 re-ran only the 6 error records:
  +2 records scored (0x0821c55c, 0x0827b7fc), +1 block on
  0x0821c144.
- The two runs, the merge, this report.

## Daemon provisioning and admission (proof artefacts in this directory)

The in-worktree daemon was built via decomp/tools/ae2run/
build.sh (native; first completed build md5
28db555cf5830b5206031c602b34e7a5) and gv_admit passed it
(gvadmit.log):
```
parity 0x0828e88e ok
parity 0x082ba8f8 ok
parity 0x081cb500 ok
parity 0x081cba16 ok
parity 0x081cb512 ok
parity 0x081cbca4 ok
parity 0x081cb26c ok
parity 0x081cb2d4 ok
fail probe ok: 36 comparisons, 0 mismatches
gv_admit: ADMITTED /home/hatch/workspace/airreps/mw1-wt/decomp/tools/ae2run/target/release/ae2run
```
Repeated VM reboots on this box (5 during this task) kept
destroying the build mid-flight and rotating the host
signature (45258db9ba7a15ef → c9b9d56074ffdc1d →
ce3fd0536697590d), which invalidates the per-tree admission
cache key. The binary that finally adjudicated the spike
(md5 40debedc4b3e06683e534c7c40e80b4c, daemon-md5.txt /
daemon-stamp.json — the chain recovery's own rebuild,
stamped by ae2run_host) was admitted under the current
hostsig by a fresh gv_admit run (gvadmit6.log, same output
as above: parity 8/8, fail probe 36/0, ADMITTED), and
`ae2run_host.ensure_binary()` returned it before the
solver ran. Two intermediate gv_admit runs (gvadmit4/5.log)
were REJECTED because the daemon process was OOM-killed
mid-job by sibling-agent memory pressure — no verdict was
taken from those runs. AE2RUN_HOST_OFF was never used to
adjudicate; no Python adjudication was substituted; the
iv4-wt binary was never pinned or run. The untracked
fp-band1/ + fv/ corpora gv_admit's parity sample needs
were already present in this worktree (MS5/MSG pattern).

## Cost accounting

- Solver + replay (the arm's measured work): run 1 wall
  sum 1.48 min for 20 records; run 2 wall sum 0.37 min for
  6 records. Worst single record 0.42 wall-min — every
  record far under the 20 CPU-min/record cap. (results'
  cpu_min fields count only the solver process's own CPU;
  daemon CPU runs in the daemon process, so wall is the
  honest per-record figure.)
- Predecessor estimate: ~13 min wall (artefact timestamps
  10:24–10:37 CET), hand modelling + disassembly only, no
  completed run; ≤0.2 CPU-h.
- This continuation's provisioning (daemon builds incl.
  three reboot-killed attempts, six gv_admit runs, one
  chain-recovery rebuild): ≈0.9 CPU-h measured from the
  exec records.
- **Arm total ≈1.1 CPU-h of the 7 CPU-h budget.**

## Artefacts (this directory)

mw1_solve.py (inherited + fixes), population.json,
sample.json, disasm.txt, results.json (run 1),
results2.json (run 2), results-merged.json, run.log,
run2.log, gvadmit.log, gvadmit2–6.log, admit.log,
daemon-build.log, cargo-build.log, daemon-stamp.json,
daemon-md5.txt, RESULTS-MW1.md (this file).

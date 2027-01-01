# RESULTS-PZ — Steps 2+3: PX+PY+PZ landed on main, production switched

Answer first: DONE, all verdict legs green, production switched.
One line: production now serves 04d1e0385d22b83848f9284b2d49307e, admitted, control IDENTICAL, cap N=2.

Nothing flashed, nothing published, no ledger changes.

## 1. Signal design (Step 1, cited, not re-run)

Auto gear in `cover.rs` wincache (PZ commit 8772a6b89): HIGH iff
own_pop_RSS + 652 MB (one more daemon allowance) ≤ 2,000 MB budget
AND MemAvailable ≥ 512 MiB floor; LOW otherwise. Own population =
/proc scan (daemon exe basename starts `ae2run` + drivers
fn_diff_test.py / ae2run_client / capture.py). Signal or meminfo
unreadable → LOW, log once (fail-closed for memory; reverses PY's
fail-HIGH for meminfo). Proc root indirected via
`AE2RUN_PROC_ROOT` (default /proc). Overrides
(`AE2RUN_WINCACHE_MODE=high|low`, `AE2RUN_WINCACHE_MIB`) and the
throttled re-read (1,024 inserts / 5 s) unchanged.
Gear log format: `[ae2run] wincache cap {cap} MiB (auto,
own_pop={own} MiB, avail={avail} MiB, budget_ok={bool},
floor_ok={bool})`.

Step 1 both-directions proof (SHARD-PZ-S1.md, experimental pin
md5 04d1e0385d22b83848f9284b2d49307e): HIGH session40 x2 daemon
CPU 14.68 / 15.04 s, peak RSS 636,284 / 637,276 kB, gear line
576 MiB own_pop=115; LOW under forced own population
1,475,760 kB → fresh auto 48 MiB, own_pop=1353,
budget_ok=false; fail-safe (unreadable proc root) → 48 MiB LOW,
IDENTICAL; clean-auto control 0x0834615c IDENTICAL [a:35].

## 2. Landing record (Step 2)

Method: fast-forward merge, chosen because the ancestry is
exactly linear — merge-base(origin/main, px-mem) = origin/main
tip d19cff2da (PV), and px-mem 860f3ea5b → py-opt 3bfee8519 →
pz-signal 1b05d29a9 are successive tips. A cherry-pick series
would have rewritten 30+ proven commits for zero benefit; the
ff-merge lands PX, then PY, then PZ in their original order with
original hashes. No conflicts, no resolutions needed.
Worktree: ~/workspace/airreps/pz-land-wt (branch pz-land).
Push: normal fast-forward push, no force:
`d19cff2da..1b05d29a9 HEAD -> main`. Landing tip on origin/main
= 1b05d29a9 (the pz-signal tip; PX tip 860f3ea5b and PY tip
3bfee8519 are its ancestors in order).

Scope landed: daemon sources (cover.rs shrinker + signal,
runner.rs ORIG_CACHE cap + TB flush + malloc_trim, main.rs),
client ae2run_client.py (semaphore N=2, compile-cache default,
warm opt-in), fn_diff_test.py (compile cache), and the tracked
PX/PY/PZ report trees (decomp/cwork/px, py, pz). No untracked
corpora, capture artefacts or scratch were added by the landing
(the corpora provisioned into the worktree for admission stay
untracked, §3).

Content verification after push — `git show origin/main:<path>`
md5 byte-matches the pz-signal tip for every landed source:
- decomp/tools/ae2run/src/cover.rs 7d01263be0d7d328a2c3f8f814d83ae7 MATCH
- decomp/tools/ae2run/src/runner.rs f282874658a80f583f788770a65cfc1a MATCH
- decomp/tools/ae2run/src/main.rs 244f3d53be4978b11d96127db94a2f59 MATCH
- decomp/tools/gl/ae2run_client.py 2e1a2970f26a55f109a6535ec70d40cc MATCH
- decomp/cwork/tools/fn_diff_test.py d5fdf8979b57042880527cbebbb8b824 MATCH
- decomp/cwork/pz/SHARD-PZ-S1.md, px/RESULTS-PX.md, py/RESULTS-PY.md MATCH

## 3. Build + fresh admission (Step 3)

Build: from the landed tree (pz-land-wt @ 1b05d29a9),
`tools/ae2run/build.sh --v2` under fg-run, exit 0.
- md5 `04d1e0385d22b83848f9284b2d49307e` — byte-identical to
  Step 1's experimental binary (reproducible build, same
  sources).
- sha256 `7f17541ec9d05b92bfa3bda25ba91ea2da66e27cb65591f20897d4681e943961`
- Stamp: variant v2, required_flags [pni, ssse3, sse4_1, sse4_2,
  popcnt], hostsig `45258db9ba7a15ef`,
  built_at 2027-01-01T22:12:47+0000.

Fresh admission on the landed tree: the fresh worktree's
fp-band1 / fv corpora were provisioned the standing way (copied
untracked from the main repo checkout at identical paths;
10,018 / 9,938 files, matching PY's recorded counts; no
threshold touched). `gv_admit.py` on the built binary, exit 0:
parity 8/8 ok (0x0828e88e, 0x082ba8f8, 0x081cb500, 0x081cba16,
0x081cb512, 0x081cbca4, 0x081cb26c, 0x081cb2d4), fail probe
36 comparisons / 0 mismatches, **ADMITTED**. The
`ae2run_host.admit()` wrapper then confirmed `ADMIT_OK True`
and recorded md5 04d1e038… under hostsig 45258db9ba7a15ef in
the landed tree's admitted.json. During that gate the gear
signal fired live in both directions, incl. one
`floor_ok=false` → 48 MiB line when MemAvailable dipped to
459 MiB under host contention.

## 4. Switch

Outgoing binary preserved before replacement:
`~/workspace/airreps/pz-scratch/ae2run-outgoing-32ef6f1f67b95a773cbee8759916a6a1`
(+ its .hostsig.json beside it), md5 verified
32ef6f1f67b95a773cbee8759916a6a1.
New binary + stamp placed at the resolver's canonical
production pin `decomp/tools/ae2run/target-v2/release/ae2run`
in the main repo checkout (md5 verified 04d1e038… after copy),
and the production tree's `ae2run_host.admit()` wrapper
re-admitted it there: `ADMIT_OK True` (parity/fail-probe gate
re-run by the wrapper on that tree). The landed worktree's pin
holds the identical built binary by construction.

## 5. Verdict proof (final production binary, standard client
path, NO env overrides, NO scratch pin; drivers from the
landed tree)

(a) Control: `fn_diff_test.py 0x0834615c --corpora a` →
**IDENTICAL [a:35]**, exit 0.
(b) 40-job run: `fn_diff_test.py --list
cwork/py/p0w2/growth-list.txt --corpora a` → 40 lines, exit 1
(same as baseline). Full log diff vs the outgoing production
binary's recorded log
(`~/workspace/airreps/px-scratch-w1/growth.log`, md5
42996cc033743e896eadd75e8fa6f767, the PY P2-W5 baseline):
**EMPTY** — including the pre-existing
`0x081cae68 DIVERGENT [a:35] — 34 divergent case(s)` reproduced
exactly at line 37.

## 6. Concurrency proof (production pin, no env overrides)

4 concurrent control drivers through the standard client path
(harness ~/workspace/airreps/pz-scratch/capproof_pz.py):
- max live daemons = **2**
- max summed RSS (daemons + drivers) = **1,316,760 kB**
  ≤ 2,000 MB budget
- driver 0 kill -9'ed mid-run while holding a slot (exit -9);
  the remaining 3 drivers — including the queued ones —
  proceeded unaided, all exit 0, all IDENTICAL [a:35].

## 7. Clean-shell post-switch verification

Fresh shell, `env -i` (no AE2RUN_* set):
- Resolver ensure, landed tree: serves
  `/home/hatch/workspace/airreps/pz-land-wt/decomp/tools/ae2run/target-v2/release/ae2run`,
  md5 04d1e0385d22b83848f9284b2d49307e.
- Resolver ensure, main repo checkout: serves
  `/home/hatch/workspace/airreps/fork-rewrite/decomp/tools/ae2run/target-v2/release/ae2run`,
  md5 04d1e0385d22b83848f9284b2d49307e.
- Fresh control through the untouched client path:
  IDENTICAL [a:35], exit 0.
- Gear log line from that real session (HIGH, as expected
  tonight — own population small):
  `[ae2run] wincache cap 576 MiB (auto, own_pop=120 MiB, avail=1316 MiB, budget_ok=true, floor_ok=true)`

## 8. Not to plan / named

- Nothing failed a verdict leg; the switch stands.
- Host contention was present throughout (MemAvailable swung
  ~0.44–2.8 GiB during the gates); it exercised the floor leg
  live (§3) but changed no verdict.
- The main repo checkout's local git state was not advanced
  (it carries other work); only its untracked production pin
  binary + stamp + admitted.json were switched, exactly the
  PQ/PV pin mechanics. The tracked landing lives on
  origin/main at 1b05d29a9 plus this report's commit.

production now serves 04d1e0385d22b83848f9284b2d49307e, admitted, control IDENTICAL, cap N=2

Token-savers: rtk 29 calls, ctx 0 calls

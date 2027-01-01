# RESULTS-PZ2 — cand_addr runner fix landed, production switched

Answer first: DONE, all verdict legs green, production switched.
One line: production now serves e906c9c621c55534af184225483eb8ea, admitted, control IDENTICAL, cap N=2, relocated spot-check PASS.

Nothing flashed, nothing published, no ledger changes.

The fix (proven by PR-P1-W4, RESULTS-P1-W4.md on oz-v8 @ 084038a94):
the daemon's pair/pair_batch jobs silently ignored the job's
cand_addr field, so formed::run_pair executed a relocated (OA cave)
candidate at the entry address instead of its cave link address.
run_pair/run_pair_counted now take a separate cand_addr; both pair
job kinds parse it, defaulting to addr (non-relocated jobs behave
exactly as before). The Python mirror had the same omission and is
fixed the same way (§2).

## 1. Landing record (Step 1)

origin/main fast-forwarded 19162d99c → 90c5eb77e, normal push,
no force. Two commits:

- d94ca677e — daemon fix: decomp/tools/ae2run/src/formed.rs,
  src/main.rs (the ae2run paths of 084038a94 only).
- 90c5eb77e — mirror fix: decomp/cwork/tools/ft_formed.py,
  decomp/tools/gl/ae2run_formed.py, plus the before/after driver
  and evidence (decomp/cwork/pz2/mirror_replay_0825ef5c.py,
  mirror-before.txt, mirror-after.txt).

Content verification (md5, worktree = origin/main after push):

- formed.rs 323553f57247b2831ff63f6855ac99a6 — byte-identical to
  084038a94's formed.rs.
- main.rs 720f456100e5d71b33ae0ab35b5f435f — diff vs 084038a94's
  main.rs is ONLY the PY malloc_trim block (on main, absent on
  oz-v8); diff vs pre-fix origin/main is exactly the fix hunks.
  No other ae2run source touched.
- ft_formed.py 3f8fd4c8…, ae2run_formed.py a8afd8ec… (the latter
  byte-identical to oz-v8's).

Unit leg on the landed tree: `cargo test --release arrival` —
4 passed, 0 failed (R3's leg, reproduced).

Finding beyond the charter's premise: on origin/main the client
plumbing was missing too — ft_formed had no CAND_ADDR global and
ae2run_formed.py had no cand_addr parameter at all (the premise
"the client already sends it" held on oz-v8 only). W1 ported the
oz-v8 Task OA plumbing verbatim (CAND_ADDR global, cand_addr
forwarding in both RS job kinds, it_arms_cand at cand_addr) and
added the mirror fix proper: ft_formed's Python path runs the
candidate side via ae2._run_vma at CAND_ADDR when set, else addr —
unset behaviour byte-identical. AE2RUN_GROUND_TRUTH=1
self-declaration discipline untouched; the mirror remains a
reference, never an adjudicator.

## 2. Mirror before/after (Step 1, second half)

Record 0x0825ef5c, case 1000, cave 0x8327930 (W4 capture idx 113).
The W4 pickle was not executed (it failed an execution-risk
check); the spec was rebuilt from capture-0825ef5c.json (plain
data) plus the capture's shared 64 KiB scratch image extracted by
a pickletools opcode parse only (image md5
fcd6bcb56c1689fcef28b57c22475bad), plus the W4 blobs — the
smallest equivalent driver, committed at
decomp/cwork/pz2/mirror_replay_0825ef5c.py.

- BEFORE (unmodified mirror), mirror-before.txt:
  `mirror identity: pass` · `mirror C pair: pass` ·
  `mirror R pair: nonreturn fault: Unhandled CPU exception
  (UC_ERR_EXCEPTION)` — agrees with the broken daemon (W4 §2(i)).
- AFTER (fixed mirror), mirror-after.txt:
  `mirror identity: pass` · `mirror C pair: pass` ·
  `mirror R pair: pass` — agrees with the fixed daemon.

## 3. Build + fresh admission (Step 2)

Build from the landed tree (pz2-wt @ 90c5eb77e),
`tools/ae2run/build.sh --v2` under fg-run, exit 0:

- md5 `e906c9c621c55534af184225483eb8ea`
- sha256 `b2a2c84403e2fe701b05138296c3f452e4492f87b75b88a048a4e983b5fba735`
- Stamp: variant v2, required_flags [pni, ssse3, sse4_1, sse4_2,
  popcnt], hostsig `ce3fd0536697590d`,
  built_at 2027-01-01T23:35:12+0000.

md5 ≠ R3's 5414df0a9e4949219504ede17fd57ad7, as expected and
source-explained: R3's binary was built from oz-v8 sources, which
lack main's PX/PY/PZ changes (cover.rs shrinker + own-population
signal, runner.rs caps, main.rs malloc_trim). Not a verdict
risk; fresh admission ran in full regardless.

Fresh admission on the landed tree: fp-band1 / fv corpora
provisioned the standing way from the main repo checkout
(10,018 / 9,938 files, matching PZ's counts; no threshold
touched). `gv_admit.py` exit 0: parity 8/8 ok, fail probe
36 comparisons / 0 mismatches, **ADMITTED**. The
`ae2run_host.admit()` wrapper confirmed `ADMIT_OK True` in the
landed tree.

## 4. Switch (Step 3)

Outgoing preserved before replacement:
`~/workspace/airreps/pz2-scratch/ae2run-outgoing-04d1e0385d22b83848f9284b2d49307e`
(+ its .hostsig.json), md5 verified
04d1e0385d22b83848f9284b2d49307e.
New binary + stamp placed at the canonical production pin
`decomp/tools/ae2run/target-v2/release/ae2run` in the main repo
checkout; post-copy md5 e906c9c621c55534af184225483eb8ea;
re-admitted in the production tree (`ADMIT_OK True`). The
pz2-wt pin holds the identical binary (coordinator re-verified
both pins at e906c9c6… after all runs).

## 5. Verdict proof (final production binary, standard client
path, NO env overrides, NO scratch pin; drivers from the
landed tree)

(a) Control: `fn_diff_test.py 0x0834615c --corpora a` →
**IDENTICAL [a:35]**, exit 0.
(b) 40-job run: `fn_diff_test.py --list
cwork/py/p0w2/growth-list.txt --corpora a` → 40 lines, exit 1
(same as baseline). Full log diff vs the outgoing production
binary's recorded log (`~/workspace/airreps/px-scratch-w1/
growth.log`, md5 42996cc033743e896eadd75e8fa6f767): **EMPTY**
— including `0x081cae68 DIVERGENT [a:35] — 34 divergent
case(s)` reproduced exactly at line 37. In-place jobs are
behaviour-identical, as the fix's default requires.
(c) Concurrency at the production pin
(pz2-scratch/capproof_pz2.py, adapted from PZ's harness):
4 concurrent control drivers — max live daemons = **2**,
max summed RSS = **1,317,496 kB** ≤ 2,000 MB; driver 0
kill -9'ed mid-run while holding a slot (exit -9 by design);
the remaining 3 proceeded unaided, all exit 0, all
IDENTICAL [a:35].
(d) Clean shell, `env -i` (no AE2RUN_* set): resolver ensure
serves md5 e906c9c621c55534af184225483eb8ea from BOTH the
pz2-wt and fork-rewrite pins; fresh control through the
untouched client path IDENTICAL [a:35], exit 0. Gear line
from that session: `[ae2run] wincache cap 576 MiB (auto,
own_pop=120 MiB, avail=3331 MiB, budget_ok=true,
floor_ok=true)`.
(e) Relocated spot-check through the production client path:
record 0x0825ef5c (build-form, W4 §2(i) representative).
Driver decomp/cwork/pz2/regate_build_pz2.py — the W4 driver
re-pointed ONLY in pin/md5/AE2RUN_BIN to the production
fork-rewrite pin, pz2 account names, single-record scope.
Driver-internal control IDENTICAL 97. Record **PASS**: gate
exact-hold (comparable 113 ≥ baseline 113, failures 0, blocks
4/4, tier C-semantic), fn_diff IDENTICAL, comparable_total
243, joint_fail_ab 0 — numbers identical to W4's account on
the scratch-pinned fixed binary, now exhibited by the
production path itself. Accounts committed (095e89760).

## 6. Not to plan / named

- No verdict leg disagreed; no restore was needed; the switch
  stands.
- The landed binary does not reproduce R3's scratch md5
  (§3) — expected, source-explained, and covered by the full
  fresh admission + the §5(e) spot-check reproducing W4's
  exact numbers on the production pin.
- Raw evidence logs: ~/workspace/airreps/pz2-scratch/
  (build.log, gv_admit.log, admit_wt.log, admit_prod.log,
  proof-a-control.log, growth.log, proof-b-stderr.log,
  proof-c.log + capproof/, proof-d.log, proof-d-control.log,
  proof-e.log).
- The widened re-gate is not part of this task; the campaign
  continuation fires on this report.

production now serves e906c9c621c55534af184225483eb8ea, admitted, control IDENTICAL, cap N=2, relocated spot-check PASS (0x0825ef5c, production pin)

Token-savers: rtk 58 calls, ctx 0 calls

# Task OS — Phase 1 worker D: admission matrix + incumbent characterization

Date: 2026-12-31. Method: `gv_admit.py` run DIRECTLY
(`<venv-python> gv_admit.py <binary>`) per run; it self-declares
ground-truth mode and spawns the candidate itself. No
`ae2run_host.admit()` calls were made and no admission was recorded
by any run in this task (verified: no `admitted.json` exists in
os-wt or os-old-wt after the runs; the oh-wt and fork-rewrite
`admitted.json` files retain mtimes predating the runs —
2026-12-31T11:09:30Z and 2026-12-29T00:51:34Z). Nothing committed.

Python: `/home/hatch/workspace/airreps/decomp-tools/venv/bin/python`
(Python 3.12.3). Current hostsig (from `ae2run_host.py sig`):
`ce3fd0536697590d`.

Binaries (md5 re-verified before the runs, all match the brief):

| name | path | md5 |
|---|---|---|
| OJ candidate (Blood + tail-exec) | ok-wt/decomp/tools/ae2run/target-blood/release/ae2run | 3244bc5e4d067de62ddc5fd1552c4347 |
| incumbent Blood (tail-blind) | oh-wt/decomp/tools/ae2run/target-blood/release/ae2run | 49a1eb8e8a109655f680bd8d696bbef8 |
| composed audit daemon (tail-exec) | nxoa-daemon-src/target-v2/release/ae2run | 44506103fee29d3fa5b60304ab0f8e9c |
| OC daemon (tail-exec) | oc-wt/decomp/tools/ae2run/target-v2/release/ae2run | 32ef6f1f67b95a773cbee8759916a6a1 |
| production Rust v2 (scratch, Part 2) | fork-rewrite/decomp/tools/ae2run/target-v2/release/ae2run | 7190f58f1375e406b00c16068eb6228b |

## Part 1 — admission matrix

Final runs (logs `run-*.log` in this directory):

| mirror | binary | exit | verdict | fail probe | expected | match |
|---|---|---|---|---|---|---|
| repaired (os-wt) | OJ candidate | 0 | ADMITTED | 36 comparisons, 0 mismatches | ADMITTED | yes |
| repaired (os-wt) | composed audit daemon | 0 | ADMITTED | 36 comparisons, 0 mismatches | ADMITTED | yes |
| repaired (os-wt) | OC daemon | 2 | REJECTED (daemon died mid-job, ×3 attempts) | never reached | ADMITTED | **NO — deviation, see below** |
| repaired (os-wt) | incumbent Blood | 2 | REJECTED (parity mismatch at 0x081cb500) | not reached (leg 1) | REJECTED | yes |
| repaired (os-wt) | production Rust v2 (scratch) | 2 | REJECTED (parity mismatch at 0x081cb500) | not reached (leg 1) | REJECTED | yes |
| old (os-old-wt) | OJ candidate | 2 | REJECTED (parity mismatch at 0x081cb500) | not reached (leg 1) | REJECTED at 0x081cb500 (RESULTS-OK) | yes |
| old (os-old-wt) | incumbent Blood | 0 | ADMITTED | 36 comparisons, 0 mismatches | ADMITTED | yes |

Every ADMITTED run printed exactly
`fail probe ok: 36 comparisons, 0 mismatches`.

### Exact rejection text — tail-blind incumbent under the repaired mirror

From `run-repaired-incumbent-blood.log`, verbatim:

```
gv_admit: REJECTED /home/hatch/workspace/airreps/oh-wt/decomp/tools/ae2run/target-blood/release/ae2run: parity mismatch at 0x081cb500: py=('FAIL', 'case 1: r0 differs (orig r0=0x0600048B cand r0=0x0000007A)') rs=('PASS', '128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)')
```

The production Rust v2 binary was rejected under the repaired
mirror with the identical mismatch (same record, same case, same
values; `run-repaired-prod-rust-v2-retry.log`): py FAIL / rs PASS
at 0x081cb500, `orig r0=0x0600048B cand r0=0x0000007A`.

The old-mirror OJ rejection is the mirror image (py PASS / rs FAIL,
same record and values; `run-old-oj.log`), reproducing RESULTS-OK:

```
gv_admit: REJECTED /home/hatch/workspace/airreps/ok-wt/decomp/tools/ae2run/target-blood/release/ae2run: parity mismatch at 0x081cb500: py=('PASS', '128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)') rs=('FAIL', 'case 1: r0 differs (orig r0=0x0600048B cand r0=0x0000007A)')
```

### Deviation — OC daemon under the repaired mirror

Expected ADMITTED; observed REJECTED on all three attempts, never
via a parity mismatch and never reaching the fail probe. Every
attempt ended with the same gate error (verbatim, from
`run-repaired-oc.log`, `run-repaired-oc-retry.log`,
`run-repaired-oc-retry2.log`):

```
gv_admit: REJECTED /home/hatch/workspace/airreps/oc-wt/decomp/tools/ae2run/target-v2/release/ae2run: candidate errored in the gate: RuntimeError("ae2run daemon died mid-job and recovery failed: EOFError('ae2run daemon closed the job channel'). No verdict was taken from the killed run; Python adjudication is banned (Task GV).")
```

The daemon died at a different parity record on each attempt:
attempt 1 at record 4 (0x081cba16), attempt 2 at record 8
(0x081cb2d4), attempt 3 at record 6 (0x081cbca4). No parity
mismatch was observed in any completed record; across attempts,
records 1–7 each passed at least once, and record 8 (0x081cb2d4)
never completed for this binary. The two exec sessions that ran
Rust-daemon gates recorded OOM kills (9 and 6) against a heavily
loaded, memory-tight box; that is context for the deaths, not a
proven cause. The composed audit daemon (also a Rust target-v2
build) completed the same gate ADMITTED in the same period, so
the failure is specific to the OC binary's daemon surviving a
full parity leg in this environment, not to the gate itself.
Classification of the OC daemon's admissibility under the repaired
mirror is therefore OPEN: gate verdict as run = REJECTED
(daemon death), tail-parity verdict = not established.

The production Rust v2 first attempt died the same way (at record
2); its retry produced the parity rejection above, so its verdict
is established.

### Environment incidents during the runs (all logs kept)

1. Attempt 1 (12:23Z): all runs REJECTED with
   `parity sample too small (2)` — the os-wt / os-old-wt worktrees
   were still materializing (untracked cwork sources absent).
   Logs: `run-*-attempt1-incomplete-tree.log`.
2. Attempt 2: parity legs ran, but the fail probe errored with
   `RuntimeError('compilation terminated.')`. Root cause, proven
   by a direct compile reproduction: `cc1: fatal error:
   .../os-wt/decomp/cwork/fp-band1/sim/fn_081cfc1c__081cfc1c.c:
   No such file or directory` — 41 untracked candidate source
   files of the fail-probe sample were missing from both OS
   trees. Repair: copied byte-identical files from ok-wt (md5
   cross-checked identical in oh-wt and fork-rewrite; no tracked
   file touched; mirror code untouched). Full list with md5s:
   `env-repair-copied-files.txt`. Logs:
   `run-*-attempt2-failprobe-missing-src.log`.
3. A runtime restart interrupted the old-incumbent run mid-parity
   (5 of 8 records done, no exit code); log kept as
   `run-old-incumbent-blood-attempt3-interrupted-runtime-restart.log`.
   The re-run completed: ADMITTED, 36/0.

`gv_admit.py` itself is byte-identical in os-wt and os-old-wt;
the mirror difference is the code it imports (in particular
`decomp/cwork/tools/ae2_probe.py`: os-wt md5
9f65c13fcaf9828ae221e0f7446825a8 = commit 3c4cef5b2;
os-old-wt md5 5f51a9853aa1bc8be80ba4628b4e7c49 = pre-patch).

## Part 2 — incumbent characterization (proof 1(iv))

Source read in full: `decomp/tools/gl/ae2run_host.py` (os-wt).
Line numbers below are that file's.

### How admission is cached

- Crate-relative, per-tree: `HERE = Path(__file__).resolve().parent`
  (gl dir), `DECOMP = HERE.parent.parent`, `CRATE = DECOMP /
  "tools" / "ae2run"` (line 61), `ADMITTED = CRATE /
  "admitted.json"` (line 66). Whichever tree's `ae2run_host.py`
  the chain imports, that tree's `tools/ae2run/admitted.json` is
  the cache. There is no shared or global cache.
- Key = (binary md5, hostsig). `_admitted_md5s()` (lines 145–155)
  returns the md5s of entries whose `hostsig` equals the current
  `hostsig()`; `hostsig()` (lines 89–92) is the first 16 hex of
  sha256 over the host's ISA-relevant `/proc/cpuinfo` flags.
  **The mirror (Python ground-truth) version is not part of the
  key and is never consulted on a cache hit.** A mirror repair
  therefore invalidates nothing by itself.
- `_record_admission()` (lines 157–170) appends
  `{md5, hostsig, variant, at}`; it is called only from `admit()`
  (lines 173–185) after `gv_admit.py` exits 0.
- `usable()` (lines 127–142): binary exists, `<binary>.hostsig.json`
  stamp exists, stamp md5 equals the file's md5, and the host
  covers the stamp's required ISA flags.

### ensure_binary on a cache miss / hostsig rotation

Production flavour is Blood (Task OH): `flavour()` (lines
209–216) defaults to `"blood"`; `AE2RUN_DAEMON=rust` is the only
switch. `_ensure_blood()` (lines 219–262):

1. Fast path: if `usable(BLOOD_BIN)` and its md5 is in
   `_admitted_md5s()` → return it. **No gate re-run.**
2. On a miss (including any hostsig rotation, which makes every
   existing entry invisible to `_admitted_md5s()`): under the
   flock `CRATE / ".recover.lock"` (line 67), re-check, then
   `admit(BLOOD_BIN)` — a fresh `gv_admit.py` run.
3. If the gate rejects: rebuild on-host via
   `ae2run-blood/build.sh` (`_build_blood()`, lines 199–206),
   re-check `usable()`, `admit()` again.
4. If that also fails: `raise RuntimeError("ae2run Blood daemon
   unavailable on this host (hostsig ...): ... . No fallback was
   taken: the Rust daemon is reachable only via the deliberate
   AE2RUN_DAEMON=rust switch (Task OH); Python adjudication is
   banned (Task GV); no record was adjudicated.")`.

The Rust flavour path in `ensure_binary()` (lines 265–311) is
the same shape: cached native → cached v2 → fresh `admit()` of
each → rebuilds (`build.sh --pgo`, `--v2`) with re-gating →
`RuntimeError`. `AE2RUN_HOST_OFF` (line 273) bypasses all checks
and returns the flavour's binary directly; it is a harness-only
escape (build.sh PGO step, gate harnesses), not a fallback.

**Fallback on gate rejection: none. The resolver is fail-closed.**
No Python adjudication, no substitution of another daemon flavour
(the Blood path never substitutes Rust), no use of an unadmitted
binary. The only recoveries are a fresh gate pass or an on-host
rebuild that then passes the gate.

### admitted.json inventory (production-relevant trees)

Snapshots copied into this directory (`admitted-*.json`).

- **fork-rewrite** (main tree): `decomp/tools/ae2run/admitted.json`
  exists, 19 entries (md5 / hostsig / variant / at). Hostsigs
  present: `c9b9d56074ffdc1d`, `ce3fd0536697590d`,
  `45258db9ba7a15ef`. Current hostsig is `ce3fd0536697590d`, so
  the entries live on this host are the `ce3fd0536697590d` ones
  (all variant "native"; no "v2" entry carries the current
  hostsig). There is **no target-blood binary and no Blood entry**
  in fork-rewrite: the OH Blood production path is not populated
  in the main tree. (A second, unrelated cache,
  `decomp/tools/xtensa-rs/admitted.json`, uses a different format
  — a flat `"<md5>:<hostsig>": "<timestamp>"` dict, 27 keys —
  and is not read by `ae2run_host.py`.)
- **oh-wt**: `decomp/tools/ae2run/admitted.json` exists, 2 entries:
  `c5e6a0ff64a81e9cc23ff500632632c8` (v2, hostsig
  `ce3fd0536697590d`, 2026-12-31T11:06:47Z) and
  `49a1eb8e8a109655f680bd8d696bbef8` (v2, hostsig
  `ce3fd0536697590d`, 2026-12-31T11:09:30Z) — the incumbent Blood
  binary, admitted under the **current** hostsig.
- **ok-wt**: no `admitted.json` (the OJ binary there has a valid
  stamp but no cached admission; a resolver run in ok-wt would
  gate it fresh).
- os-wt / os-old-wt: no `admitted.json` (and none created by this
  task's direct gate runs).

### (a) Does each incumbent's cached admission survive the mirror repair?

- **Incumbent Blood (49a1eb8e…, oh-wt): YES, untouched.** Its
  entry's hostsig `ce3fd0536697590d` equals the current hostsig,
  and its stamp is valid (stamp md5 = file md5, variant "v2",
  required v2 flags present on this host). A chain resolving
  through oh-wt's `ae2run_host.py` takes the `_ensure_blood()`
  fast path and serves the tail-blind binary **without re-running
  the gate**. The mirror repair changes no cache key, so the
  repair alone does not dislodge it. (In fork-rewrite there is
  nothing to survive: no Blood binary, no Blood entry.)
- **Production Rust v2 (7190f58f…, fork-rewrite): NO — but for a
  hostsig reason, not a mirror reason.** The binary is located at
  `decomp/tools/ae2run/target-v2/release/ae2run` in fork-rewrite,
  md5 `7190f58f1375e406b00c16068eb6228b`; its stamp is valid on
  this host (variant "v2", stamp md5 matches). Its admission
  entry, however, carries hostsig `c9b9d56074ffdc1d` (admitted
  2026-12-29T00:51:34Z), which is **not** the current hostsig
  `ce3fd0536697590d`. It is therefore already invisible to
  `_admitted_md5s()` today: a resolver run in fork-rewrite would
  re-gate this binary even with the old mirror in place. Its
  cached admission does not currently serve on this host at all.

  Tail-exec check on origin/main, as briefed:
  `decomp/tools/ae2run/src/runner.rs` on origin/main (1,702
  lines) has **no tail-exec classification for out-of-span
  arrivals**. `is_call_arrival` (line 338) is consulted only
  inside the code hook (line 429) at lines 437–440, and only for
  an in-span address that is in the `callees` set. Every other
  arrival — including every out-of-span (tail) arrival — falls
  through to the callee abstraction, which ends at line 519
  (`reg_write(RegisterARM::PC, lr)`): PC := LR, target body never
  executed, call vs non-call never distinguished. (Contrast: the
  repaired Python mirror in os-wt, `ae2_probe.py` lines 287–313,
  classifies the out-of-span arrival via
  `_arrival.is_call_arrival(...)` and executes non-call arrivals.)

### (b) What a hostsig rotation does, post-repair

A hostsig rotation (host migration changing the ISA flag set)
changes `hostsig()`, so `_admitted_md5s()` returns an empty set
for every previously admitted binary: **all cached admissions
lapse at once, for both incumbents.** The next `ensure_binary()`
then runs a fresh `gv_admit.py`:

- Incumbent Blood: fresh gate under the repaired mirror →
  REJECTED at 0x081cb500 (exact text above, measured in Part 1).
  `_ensure_blood()` then rebuilds via `ae2run-blood/build.sh`
  (hash-pinned output: the same tail-blind binary), re-gates →
  REJECTED again → `RuntimeError`, fail-closed. No fallback to
  Rust, no Python adjudication, no record adjudicated. Net
  effect: rotation converts the incumbent Blood daemon from
  silently served (cached) to **hard-down** the first time the
  chain resolves it after the rotation.
- Production Rust v2: same mechanism on the rust flavour path —
  and, per (a), it does not even need a rotation: its entry is
  already stale under the current hostsig, so the next resolver
  run in fork-rewrite re-gates it. Under the repaired mirror the
  fresh gate REJECTS it at 0x081cb500 (measured, Part 1 scratch
  run); rebuilds (`--pgo` / `--v2`) of the same tail-blind source
  re-gate and reject again → `RuntimeError`, fail-closed.

## Bottom line

Under the repaired mirror, every tail-exec binary that completed
the gate was ADMITTED (OJ, composed; fail probe 36/0 in both) and
both tail-blind incumbents were REJECTED at 0x081cb500 with the
identical r0 mismatch. The old mirror inverts exactly that one
record's verdict (OJ rejected, incumbent admitted, 36/0). The
incumbents are nonetheless still served today wherever a
current-hostsig cached admission exists (Blood in oh-wt), because
the cache key is (md5, hostsig) only and the repair does not
touch it; the first hostsig rotation — or, for the Rust v2
binary, the next resolver run in fork-rewrite, its entry being
already stale — forces a fresh gate that both incumbents fail,
and the resolver then fails closed with no fallback. The OC
daemon's admissibility under the repaired mirror remains
unestablished: three gate attempts each ended in a mid-parity
daemon death with no parity mismatch observed.

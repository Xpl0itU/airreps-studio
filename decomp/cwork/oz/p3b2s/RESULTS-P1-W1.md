# RESULTS-P1-W1 — Task PR-P1-W1 Step 1 comparability spot re-gate
# on the production Rust daemon

Branch `oz-v8`, worktree `~/workspace/airreps/oz-wt`.

## HEADLINE: STOPPED AT THE DAEMON PIN — NO GATING RUN

The task's non-negotiable precondition could not be met in
this worktree, and its own fail-closed rule applies: "If
oz-wt lacks that binary, build it in-worktree via
decomp/tools/ae2run/build.sh --v2 and verify the md5 matches
exactly; if it does not match, STOP and report — do not gate
on a different binary."

## Evidence

- Required production daemon (PQ RESULTS-PQ.md §2):
  `decomp/tools/ae2run/target-v2/release/ae2run`,
  md5 **32ef6f1f67b95a773cbee8759916a6a1**, size 2,372,584 B,
  sha256 28ca1ff160290cf098bddf1c53017f4d809531521dccfc08ba7f9715e1b1797c.
- oz-wt pre-existing binary at that path: md5
  c5e6a0ff64a81e9cc23ff500632632c8 — the stock-runner build
  PQ W1 REJECTED at parity 0x081cb500 (2/8).
- In-worktree rebuild executed exactly as tasked:
  `./build.sh --v2` in `decomp/tools/ae2run`, exit 0,
  3m 14s compile. Resulting binary md5:
  **c5e6a0ff64a81e9cc23ff500632632c8** (2,371,976 B) —
  byte-identical reproduction of the rejected stock build,
  NOT 32ef6f1f….
- Root cause, on disk: oz-wt's daemon source predates PQ's
  tail-exec landing. `decomp/tools/ae2run/src/runner.rs`
  md5 in oz-wt: be526bd56f06e9e660fd78d97ca07195; in pq-wt
  (PQ production source, origin/main 8ab23b485):
  13cbcc3729ba0e9f6fb90a6577e1c3d2. oz-wt has no tail_exec
  in runner.rs and its resolver
  (`decomp/tools/gl/ae2run_host.py` line 212) still defaults
  `AE2RUN_DAEMON` to "blood". Building this source can never
  produce the pinned binary.
- The correct binary does exist, verified this run:
  `~/workspace/airreps/pq-wt/decomp/tools/ae2run/target-v2/release/ae2run`
  md5 32ef6f1f67b95a773cbee8759916a6a1. It was NOT copied
  into oz-wt and NOT gated on: the task authorised only the
  in-worktree build route, and copying a binary built from
  a different source tree into oz-wt (whose resolver still
  defaults to Blood) is exactly the silent-substitution the
  pin rule exists to prevent.

## What was NOT done (all gated on the pin)

- Control 0x0834615c fn_diff: NOT run (running it would
  mean gating on the c5e6… binary).
- Set (a) 9 in-span build-form FAILs: NOT re-gated.
- Set (b) 33 relocated build-form PASSes: NOT re-gated.
- Set (c) recovery PASS sample: NOT run and NOT
  pre-registered — pre-registering a sample for gates that
  cannot run this round would contaminate a later round's
  sample discipline; the seed method (python random, seed
  20270101, over the sorted 186-passer list from
  `p3b2s/rec190-*.json`) is recorded here for the resume.
- Set (d) 3 coverage-partial recovery FAILs
  (0x081f8d70, 0x082d0d90, 0x082d1942): NOT re-gated.
- No per-record rust accounts were produced. No population
  files touched, nothing rebuilt (the daemon rebuild above
  is the task-prescribed exception and it reproduced the
  pre-existing binary byte-for-byte; tracked tree unchanged
  by it).

## Resume precondition (for the parent)

One of, explicitly approved:
1. Land PQ's tail-exec source (runner.rs 13cbcc37… and the
   resolver flip, origin/main 8ab23b485) into oz-v8, rebuild
   `./build.sh --v2` in oz-wt, verify md5 32ef6f1f…; or
2. Authorise installing pq-wt's verified 32ef6f1f… binary
   at oz-wt's target-v2 path (with its hostsig stamp) as
   the in-worktree daemon.
Then: control first (0x0834615c fn_diff IDENTICAL, as in
p3b2s/bfndiff-control.json), then sets (a)–(d) per the
charter, AE2RUN_DAEMON=rust on every leg, never blood.

Verdict on comparability: UNDETERMINED — no Rust-daemon
verdicts exist yet; B2S's outgoing (Blood, md5 3244bc5e…)
verdicts stand unchallenged and unconfirmed by this round.

Token-savers: rtk 5 calls, ctx 0 calls

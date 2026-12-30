# RESULTS-OC-P0 — ae2run runner fix: exit tail calls execute (Task OC phase 0)

Branch `oc-fix` at origin/main 63dda2cd1 + commits 234ac1ea4,
9649c1f5a and this report's commit. Scope: `decomp/tools/ae2run/
src/runner.rs` only. ft_formed / fn_diff_test semantics untouched,
per the brief.

## The fix

NX §1.1 convicted the runner: `install_vma_hooks`' code hook
abstracted ANY out-of-span arrival (apply call model if one exists,
then PC=LR), so a stock exit tail call's callee body never executed
in either leg and a candidate that simply returned produced the
same observable.

The hook now classifies every out-of-span arrival by the last
executed instruction (`prev`), using the existing `is_call_arrival`
decode:

- CALL arrival (BL / BLX to the arrival address): the existing
  abstraction, unchanged — including from inside a tail-executed
  body, where PC=LR returns into that body (prev still names the
  call instruction, whose target is not the return address, so the
  next firing executes normally).
- NON-call arrival (tail branch `b.w`/`b`/`bx reg`, or fallthrough
  span exit): the target body EXECUTES from the image (the runner
  image is the full stock image with the candidate span overlaid,
  so the callee's stock bytes are present in both legs). A new Ctx
  flag `tail_exec` records this; while it is set, out-of-span
  instructions execute normally with `prev` updated every
  instruction, so nested arrivals classify the same way (nested
  CALL arrivals abstract, nested non-call branches keep
  executing). The flag clears when execution returns into the
  span or reaches the sentinel page, and is reset per run in both
  the pooled and fresh paths, alongside `prev`.

Fault semantics unchanged and unmasked: a fault inside tail
execution surfaces as the run's normal fault — stock leg → the
case's existing skip path, candidate leg → nonreturn.
Instruction counting is unchanged: the counter still increments
only on the in-span branch, so tail-executed instructions never
count (benchmark basis unchanged). No new dependencies.
`is_call_arrival`'s decode was split into a pure
`call_arrival_decode(hw1, hw2, base, address)` so the
classification is unit-testable without a Unicorn instance.

Diff: runner.rs +102/−6 across the two code commits (Ctx field +
hook classification + decode split + tests + comments).

## Binary pin

Built in-worktree: `decomp/tools/ae2run/build.sh --v2`
(x86-64-v2 only; no iv4-wt binary used anywhere).

- Binary: `decomp/tools/ae2run/target-v2/release/ae2run`
- md5 `32ef6f1f67b95a773cbee8759916a6a1`
- hostsig `ce3fd0536697590d` (stamp `ae2run.hostsig.json`,
  variant v2, built 2026-12-30T14:23:45Z; stamp md5 read back
  equal to the binary's md5 after all runs)

Every gate run below ran with
`AE2RUN_BIN=/home/hatch/workspace/airreps/oc-wt/decomp/tools/ae2run/target-v2/release/ae2run`
and the decomp-tools venv python
(`~/workspace/airreps/decomp-tools/venv/bin/python`), from the
oc-wt tree.

## Leg 4 (unit coverage) — run first, it gates the rest

The crate had no test harness (no `#[test]` anywhere). Added a
focused one: `runner::arrival_tests`, 4 tests over
`call_arrival_decode` with dossier-verified real stock bytes —
BL at 0x082110e6 → 0x08212ec4 (hw 0xF001/0xFEED) is a call at its
target only; the B.W tail at 0x081dbfbe → 0x081dbaa0 (hw
0xF7FF/0xBD6F, NX R1 F5's dropped callee) is NOT a call; BLX-reg
is a call, BX-reg is the tail form; a plain movs is neither.
(First-cut hand-encoded BL vector was wrong — imm11 overlaps the
J bits in hw2 — and the test caught it; vectors were replaced
with the real bytes above.)

```
cargo test --release (v2 flags, CARGO_TARGET_DIR=target-v2)
running 4 tests
test runner::arrival_tests::b_wide_is_not_call ... ok
test runner::arrival_tests::plain_insn_is_not_call ... ok
test runner::arrival_tests::bl_wide_is_call_at_target_only ... ok
test runner::arrival_tests::blx_reg_is_call_bx_reg_is_tail ... ok
test result: ok. 4 passed; 0 failed
```

## Leg 2a (stock control, fn_diff)

```
fn_diff_test.py 0x0834615c --corpora a
0x0834615c IDENTICAL [a:35]
```
Exactly NX's recorded control. (Artefact: `control-0834615c.log`.)

## Leg 1 (conviction — the four NX exemplars)

Reading note: fn_diff's headline verdict tracks Rust-vs-C
divergence only; a C twin failing against stock while its
faithful Rust port fails identically is tallied as `joint_fail`,
not `divergent`, so the headline still reads IDENTICAL. The
conviction evidence is the per-leg fail status: under the old
runner every one of these cases passed (NX: all four records
IDENTICAL, 0 failures). Under the patched runner, corpora a+b
(`fn_diff_test.py <addr> --corpora a,b`, per-record runs,
artefacts `leg1-<addr>.json/.log`):

| Record | a: comparable / joint_fail | b: comparable / joint_fail |
|---|---|---|
| 0x081dbf6c | 113 / **1** | 130 / 0 |
| 0x082bb9d0 | 28 / **1** | 80 / **1** |
| 0x082827a8 | 79 / **79** | 105 / **35** |
| 0x0829d42c | 35 / **35** | 62 / **62** |

Per-leg case details, corpus (a), from the formed adjudication
per leg (artefacts `leg1-corpus-a-<addr>.txt`):

- 0x081dbf6c — C leg 112 pass / **1 fail**:
  `joint@081dbfb6:glob0x1420a39d=0x0,glob0x1420a7db=0x1f` →
  **fail, "memory writes differ (['scratch'])"** — the steered
  case sets exactly NX R1 F5's conditions (flag byte &1, loaded
  byte 0) and the tail callee's `|= 0x100000` store now lands in
  the stock leg and is missing from the candidate. R leg fails
  the same case identically.
- 0x082bb9d0 — C leg 27 pass / **1 fail**: `all-one` →
  **fail, "r0 differs"** (the gating-byte clearer's result now
  materialises in the stock leg). R leg identical.
- 0x082827a8 — C leg **65 fail / 14 skip / 0 pass**; R leg
  **79 fail / 0 pass**. Failing details are "r4 differs"
  (e.g. `arg3=0x5d5043`, `arg3=0x32415b00`, `arg3=0x4143324c`)
  — the dropped copy callee's effect on the returned/kept
  pointer. (The 14 C-leg skips are cases whose stock leg
  faults in tail execution under the C leg's steered formed
  state — the specified skip path; the R leg's differently
  steered cases fail instead. See Surprises.)
- 0x0829d42c — C leg **35 fail / 0 pass**; R leg 35 fail.
  Details "r0 differs" (e.g. `arg2=0x3`, `arg3=0x0`) — stock's
  tail callee writes two zero bytes and returns 1; the twins
  return the pointer (NX §1.1).

All four C twins now FAIL against stock, as required.

## Leg 2b (counting control, 0x081d1738)

Method: NU's own route (iu_driver.py, IU_COUNT=1, AE2RUN_BIN =
the patched binary), C and RS legs; per-case counts compared
against NU's recorded captures (`nu/cap/081d1738_{c,rs}.json`,
`nu/nu-rows.jsonl`: 38 cases, C 38, RS 114, orig 185).
Artefacts: `count-081d1738-{c,rs}.json`,
`leg2-count-081d1738.json`.

- 35 of NU's 38 case keys regenerate identically today. On the
  30 that remain comparable, EVERY per-case count matches NU
  exactly: orig per-case counts equal (sum 121 = 121), C
  candidate 1 insn/case, RS candidate 3 insns/case — the
  recorded figures' basis (38 × 1 = 38, 38 × 3 = 114) is
  reproduced per case, and today's regenerated corpus totals
  31 / 93 over its 31 comparable cases at the same per-case
  counts.
- The totals 38 / 114 cannot be re-measured as sums, for two
  named reasons, neither a counting change: (1) the 5 tail-arm
  cases (1007–1011, arg0 ∈ {0,1,2,3,5}) now SKIP — executing
  stock's tail callee 0x081d1608 under the formed entry state
  faults (UC_ERR_INSN_INVALID / READ_UNMAPPED), and a stock-leg
  fault is the case's existing skip path, per the brief's own
  fault rule; under the old runner those cases passed only
  because the callee was abstracted away. (2) The 20000-series
  joint-steering cases regenerate with different arg0 targets
  than NU's run (steering drift in the chain since NU; the
  runner is not involved in case generation).
- Candidate instruction counts — the benchmark basis the brief
  protects — are exact per case. Orig-side counts are exact on
  every case that remains comparable.

## Leg 3 (clean sample — fail-closed check)

12 records from `nx/nx-master-account.csv` class=VALIDATED with
no tail exits (the 6 placed were also line-reviewed clean by
NX R1): placed 0x081cb26c, 0x081cc090, 0x081cf78c, 0x081dbc1c,
0x081e3044, 0x08210a60; pool 0x081ca518, 0x081ca76c, 0x081ca9c8,
0x081ca9d8, 0x081ca9e8, 0x081ca9fc. fn_diff corpora a+b under
the patched daemon (artefacts `leg3-batch{1..4}.json/.log`):

All 12 IDENTICAL, divergent 0, joint_fail 0 on both corpora.
Comparable counts unchanged:

- The 6 placed records match NS's `fndt-all.json` tallies
  EXACTLY on both corpora (comparable / divergent / joint_fail):
  e.g. 0x081cb26c a 103, b 130; 0x08210a60 a 113, b 130;
  0x081e3044 a 21, b 61 (one b case non-comparable in both
  runs, identically).
- The 6 pool records' corpus-(a) comparable counts match their
  ledger proof standings exactly (46, 46, 35, 35, 35, 35);
  corpus (b) 62 comparable each, 0 divergent, 0 joint_fail.

No movement. The patched runner is cross-validated against the
clean population at the same standard NX used.

## Surprises / notes

1. **0x081d1738's tail-arm cases skip instead of failing**
   (leg 2b): the tail callee 0x081d1608 cannot execute to
   completion under the formed entry state (it faults on
   state a real caller would have set up). This is the
   brief's specified stock-fault → skip semantics, not a
   masked fault — but it means records whose tail callees
   need richer entry state will lose those cases to skip
   rather than gain convictions. 0x082827a8 shows the same
   split (14 C-leg skips vs 0 R-leg skips, because the two
   legs' steered case sets differ).
2. **fn_diff's headline verdict does not move for convicted
   records** (it is an RS-vs-C divergence verdict; faithful
   ports joint-fail with their twins). Anyone reading future
   fn_diff output for tail-class convictions must read
   `joint_fail` and the per-leg statuses, not the headline.
3. The first combined leg-1 batch run was OOM-killed by box
   contention after printing the first two records; all legs
   were re-run per-record / in small batches and completed.
   The two records the killed run printed (0x081dbf6c,
   0x082bb9d0, IDENTICAL headlines) match their per-record
   re-runs' tallies.
4. A debug-instrumented scratch build (OCDBG eprintlns in the
   hook, target-dbg, never committed, since removed) confirmed
   the mechanism directly before the batch runs: tail-exec
   fired at 0x081dbaa0 with prev = the b.w at 0x081dbfbe and
   the callee body executed instruction by instruction; on
   0x081d1738 it fired 873 times across the adjudication,
   entering 0x081d1608 from the b.w at 0x081d1752.

## NOT patched by this phase (named, per the brief)

The Python ground-truth mirror `ae2._run_vma` (ground-truth
harnesses only) is NOT patched: it still abstracts every
out-of-span arrival. Any future ground-truth comparison against
the patched daemon will diverge on tail-exiting records by
exactly this class, until a separate phase mirrors the rule
there. `_callees_for` in ft_formed.py (BL/BLX targets only) is
likewise untouched in this phase.

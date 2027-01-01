# STATE-PW-P1 — RESUMED 2027-01-01 23:28 CET

## Resume / engine refresh (2027-01-01 23:28 CET)
- Refreshed pw-wt gitignored paths from main checkout (~/workspace/airreps/fork-rewrite) at identical paths: decomp/tools/ae2run/target-v2/release/ae2run + ae2run.hostsig.json + decomp/tools/ae2run/admitted.json.
- Verified: ae2run_host.ensure_binary() in pw-wt returns target-v2/release/ae2run, md5 04d1e0385d22b83848f9284b2d49307e, hostsig 45258db9ba7a15ef (current host). No fresh admission needed.
- Pre-pause results (2 lines, gated on outgoing binary md5 32ef6f1f67b95a773cbee8759916a6a1) preserved verbatim in results-prepause.jsonl beside results.jsonl. results.jsonl emptied for re-gate.
- Step 0 consistency re-gate: DONE, NO CHANGE. 0x081d1f6c: old UNTESTABLE-no-comparable-cases/0 -> new UNTESTABLE-no-comparable-cases/0 (Kuna 31.31 s, gate 21.47 s). 0x08274ef8: old DIVERGENT/34 -> new DIVERGENT/34 (Kuna 25.38 s, gate 15.0 s). Same fail_details.
- Control 0x0834615c re-run: Kuna DIVERGENT/8 blocks 6/6 (fail "case all-zero: r0 differs", Kuna 46.7 s, gate 4.31 s); standing same-session IDENTICAL/35 blocks 6/6. Kuna worse than standing — reason analysis owed in shard.
- COMPLETE 2027-01-02: 40/40 gated on new binary. Step 0: no verdict change. Controls: 10/10 Kuna worse than standing (7 named structural reasons, 3 "no reason found" semantic mis-decodes). Frontier gate-passing (rule b): 1/30 (0x082c0b84). Ghidra batch: 40 ok, 16 s wall total, no per-record figures produced. Shard: SHARD-PW-P1.md + results.csv. Verdict under fixed rules: NOT ADOPT-WORTHY.
- Progress: 3/40 valid on new binary.
- HOST MIGRATION mid-trial (2027-01-02 ~00:00 CET): VM/host changed, hostsig 45258db9ba7a15ef -> ce3fd0536697590d. Canonical binary md5 04d1e0385d22b83848f9284b2d49307e was NOT admitted for the new hostsig; resolver auto-recovery started a rebuild, which was stopped; canonical binary+stamp re-copied from main checkout. First gv_admit attempt REJECTED: "parity sample too small (2)" — pw-wt lacked the untracked fp-band1/fv corpora (parity sample sources under cwork/fp-band1/sim + cwork/fv). Provisioned both corpora from the main checkout at identical paths (rsync; untracked, never committed). Parity sample then 8 (= main). Fresh gv_admit: ADMITTED (fail probe 36 comparisons, 0 mismatches); ensure_binary() returns md5 04d1e038 under hostsig ce3fd0536697590d. Same binary for all gating; records 1-28 gated on the 45258 host, remainder on the ce3f host, admission proven on both.
- Batch B (remaining 9 controls) DONE: 12/40. All 9 Kuna worse than standing same-session (3 compile-fail, 4 no-comparable, 2 DIVERGENT with comparable 2 and 1 vs standing 104/162). Standing same-session verdicts: 2 IDENTICAL, 7 PASS-coverage-partial (not full IDENTICAL — same-session re-gate is authoritative per method). Candidate-quality reasons per control owed in shard (inspect cand/ Kuna raw for each).

# STATE-PW-P1 — checkpoint at PAUSE (2027-01-01 20:41 CET)

PAUSED by the maintainer's order (2027-01-01 20:41 CET): no new gate
runs, no new ae2run launches, until the pause is lifted. This file is
the cold-pickup state. Nothing below was run after the pause order;
the one in-flight batch (batch 1) finished its current run before
this checkpoint was written.

## Branch / commits

- Worktree `~/workspace/airreps/pw-wt`, branch `pw-kuna`.
- `a9514d205` Phase 0 shard (SHARD-PW-P0).
- `5a7bc263a` Phase 1 sample selected in advance (sample.json +
  select_sample.py).
- This checkpoint commit adds: adapt.py, pw_gate.py, results.jsonl,
  kuna/ raw outputs, cand/ adapted candidates, this state file.

## Sample (40 records, fixed in advance, from origin/main ledger)

Committed in `sample.json` (generator `select_sample.py`,
deterministic, evenly-spaced picks over address-sorted eligible
lists):
- 10 controls: 0x081d20bc, 0x08202988, 0x08216b64, 0x082512ac,
  0x0827117c, 0x0827801c, 0x0829552c, 0x082c6f90, 0x082df6c8,
  0x0834615c (C-semantic, ledger proof PASS with full coverage;
  authoritative standing comparable = same-session re-gate, method
  step 4, because ledger proofs phrase counts in many eras).
- 15 coverage-partial: 0x081ca1ac, 0x081d1f6c, 0x081eb5fc,
  0x081ff7fc, 0x0821e264, 0x082375c4, 0x0825fa8c, 0x08274ef8,
  0x0828cc18, 0x082ae4fc, 0x082d2f44, 0x082f91f0, 0x0834ec1c,
  0x0835b754, 0x0836457c.
- 10 no-candidate: 0x081ca000, 0x082584ec, 0x082b4bc0, 0x082c0b84,
  0x0830f8ae, 0x08311d3a, 0x08312904, 0x083139d0, 0x0832fd1a,
  0x0835b036.
- 3 fragment-of-unit: 0x081d9ddc, 0x082b6b98, 0x08362ad4.
- 2 unit-head-asm: 0x081d9d16, 0x081ee8ee.

## Method as built (all in this directory)

- Kuna: pinned release binary 1.1025, sha256 56fd648d… (Phase 0),
  at `~/workspace/tools/src/kuna-release/kuna-v1.1025-linux-x86_64/kuna`.
  Invocation per record: `kuna decompile <IMAGE> <addr|1> --raw-image
  --target ARM:LE:32:v8:default --base 0x08122000 --isa thumb`.
  IMAGE = `~/workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw`
  (the fn_diff pipeline's own image, cprobe.IMAGE; file offset 0 maps
  to 0x08122000 per cprobe.FLASH_OF_RAW0).
- Adaptation: `adapt.py` — mechanical rules R1–R5 in its docstring
  (entry rename to fn_<addr>, uint32_t entry, ext_<addr> callee
  binding, dat_<hex> context forms, fixed prelude). No hand-fixing.
  Two adapter bugs were found and fixed during batch 1 (regex group
  index; dat_ is an address VALUE in Kuna output, not a word-at-
  address — context forms now: `&dat_H`→`0xH`, `*dat_H`→word deref,
  bare `dat_H`→`0xH`; entry signatures with trailing `// comment`
  before `{` now parse).
- Gate: `pw_gate.py` drives `fn_diff_test.adjudicate`
  (gi_formed.adjudicate_sized, standing chain flags) on the
  production Rust daemon, resolver default. Daemon admission
  VERIFIED before batch 1: pw-wt resolver serves
  `decomp/tools/ae2run/target-v2/release/ae2run` md5
  32ef6f1f67b95a773cbee8759916a6a1, admitted 2027-01-01 19:22 for
  the current hostsig ce3fd0536697590d (binary + stamp +
  admitted.json copied into pw-wt's gitignored paths from the main
  worktree; `ae2run_host.ensure_binary()` returns it). No fresh
  admission run was needed.
- Verdict mapping (pw_gate.verdict): comparable 0 →
  UNTESTABLE-no-comparable-cases; fail_detail → DIVERGENT;
  comparable > 0, no fail, blocks covered = total → IDENTICAL;
  else PASS-coverage-partial-<covered>/<total>.
- Driver: run under `~/workspace/tools/supervisor/batch-run
  ~/workspace/airreps/decomp-tools/venv/bin/python pw_gate.py
  <addr>...`; appends one JSON line per record to results.jsonl and
  skips addresses already present there.

## Results so far (2 of 40 validly completed; in results.jsonl)

| record | class | Kuna s | gate s | Kuna comparable | blocks | verdict |
|---|---|---|---|---|---|---|
| 0x081d1f6c | coverage-partial | 145.19 | 50.91 | 0 | 0/5 | UNTESTABLE-no-comparable-cases (fail_detail: "case all-zero: r0 differs" — candidate fails the base case, so no comparable case passes; standing ledger: 113 comparable, blocks 4/5) |
| 0x08274ef8 | coverage-partial | 153.79 | 10.7 | 34 | 2/3 | DIVERGENT (fail_detail: "case arg0=0x2: r0 differs"; standing ledger: 53 comparable, blocks 2/3) |

Invalid / not counted:
- 0x0834615c (control): its first adapter run hit the pre-fix
  adapter bugs and produced UNTESTABLE-kuna-no-function-definition;
  that line was REMOVED from results.jsonl at this checkpoint. Its
  raw Kuna output is kept at kuna/0834615c.c (Kuna decompile took
  51.81 s). It must be re-run on resume (the driver's done-set will
  no longer skip it). No standing-candidate gate has run for any
  control yet.
- Batch-1 wrapper note: the batch itself printed BATCH DONE; the
  trailing shell tail was OOM-killed once (failureKind
  subprocess.oom_killed) after results were written — results.jsonl
  is intact.

Preliminary signal only (2/40, do NOT quote as the trial verdict):
both completed frontier records failed to yield a passing Kuna
candidate (1 divergent, 1 no-comparable). Kuna decompile wall time
is high under current host load (145–154 s/record in batch 1 vs
51.8 s for the earlier single run).

## Exact next step on resume (when the maintainer lifts the pause)

1. Re-run batch 1 remainder + continue in batches of ~10, checkpoint-
   committing after each batch:
   `batch-run venv-python pw_gate.py 0x0834615c <next addresses…>`
   in sample.json order (controls first, then coverage-partial,
   no-candidate, fragment/unit-head). The driver skips addresses
   already in results.jsonl.
2. Controls: the driver already gates the standing candidate in the
   same session (results fields standing_*).
3. Ghidra timing: NOT yet done. No per-record recorded headless
   figure was found in the repo records checked. Plan was: one
   headless batch via decomp/tools/ghidra_decompile.py --addresses
   for all 40 (needs decomp/build/app_segment.bin — the main
   worktree's copy is byte-identical to IMAGE[0x081ca000-0x08122000:];
   base 0x081CA000), reported as a batch figure, never fabricated
   per-record.
4. After all 40: write SHARD-PW-P1.md + results CSV/JSON, apply the
   fixed verdict rules from the task (adopt-worthy iff controls hold
   AND ≥3 of 30 frontier records yield gate-passing Kuna candidates).

## Boundaries held

Nothing landed in the ledger; no conversion recorded; standing
pipeline untouched. Kuna candidates exist only under cwork/pw/cand/.

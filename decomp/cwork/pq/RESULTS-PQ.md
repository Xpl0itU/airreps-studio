# RESULTS-PQ — cleanup step 1 (precondition): OZ quiesced, production gate daemon reverted to the Rust build, gating continuity proven

**HEADLINE: PRECONDITION MET.** The production ae2run gate daemon is the Rust
tail-exec x86-64-v2 build again, admitted fresh under the repaired mirror,
control-clean, shadow-identical to the outgoing daemon on a real workload.
OZ is quiesced at a committed checkpoint with its step-5 rebuild explicitly
held on the daemon decision this report provides. PO (mimalloc trial) needs
nothing from the production resolver (disk-evidence answer, §3). Nothing was
deleted in this task.

Shards: [W1-REVERT-PROOFS.md](W1-REVERT-PROOFS.md) (stock-Rust rejection),
[W3-TAILEXEC-PROOFS.md](W3-TAILEXEC-PROOFS.md) (diagnosis + tail-exec proofs),
[W2-OZ-CHECKPOINT-DRAFT.md](W2-OZ-CHECKPOINT-DRAFT.md) (OZ cold-restart draft).

## 1. Diagnosis — the 0x081cb500 divergence (charter extension)

- Stock record at 0x081cb500 is 12 B, no call/return exit; both paths leave
  by tail branch: `b.w #0x81cb310` (at 0x081cb508) / `b.w #0x81cb3e8`
  (at 0x081cb50c). The 0x81cb310 body computes the returned r0.
  (Disassembly quoted verbatim in W3 §0.)
- Case 1, ground truth: the mirror executes the stock bytes directly (full
  image mapped, candidate span overlaid — the orig leg IS stock execution):
  `py=('FAIL', 'case 1: r0 differs (orig r0=0x0600048B cand r0=0x0000007A)')`.
- Main's stock Rust runner said `rs=('PASS', …)`. **The runner was the wrong
  side**: it abstracted the tail arrival, so the tail callee's real effects
  never materialised. The mirror was right; no mirror change was made, so
  no mirror-grounded verdict needs re-checking on this account.
- The repair already existed, unlanded: branch `oc-fix` (Task OC Phase 0),
  single file `decomp/tools/ae2run/src/runner.rs` (tail_exec state +
  call_arrival_decode; all other ae2run/src files byte-identical to main).
  PQ landed it on main (below). With it, the daemon FAILs case 1 exactly as
  the mirror does — parity restored by agreement with stock execution.

## 2. The revert — proof record (citable by Task PR without re-running)

Resolver BEFORE (origin/main at PQ start, 193fe2378):
- `decomp/tools/gl/ae2run_host.py`: `flavour()` default `"blood"`
  (`os.environ.get("AE2RUN_DAEMON", "blood")`); `_ensure_blood()` serves
  only the Blood binary; Rust only via deliberate `AE2RUN_DAEMON=rust`.
- `decomp/tools/gl/ae2run_client.py`: `_CANONICAL_BIN` =
  `decomp/tools/ae2run/target-blood/release/ae2run`.

Production binary BEFORE: Blood build, md5
`3244bc5e4d067de62ddc5fd1552c4347`, sha256
`b1540270ab5ca28ea19ad962c0e3012c55519f81d8e6928a57c764b4773e95b6`,
1,996,480 B (oz-wt copy, W1-verified).

Resolver AFTER (origin/main `8ab23b485`, pushed, verified by content with
plain `git show` — RTK's git-show output is lossy and was not used for
byte verification):
- `flavour()` default `"rust"`; Blood remains only as the deliberate
  `AE2RUN_DAEMON=blood` selection, never a silent fallback.
- `_CANONICAL_BIN` = `decomp/tools/ae2run/target-v2/release/ae2run`
  (= `ae2run_host.V2_BIN`).
- `runner.rs` on origin/main: md5 `13cbcc3729ba0e9f6fb90a6577e1c3d2`,
  65,370 B — byte-identical to the oc-fix source (commits 264e47f35 +
  9649c1f5a provenance; PQ commits bf58989c1 + 8ab23b485 on main,
  40fef8651 + 295e10145 on pq-revert).

Production binary AFTER (the pin):
- Path: `decomp/tools/ae2run/target-v2/release/ae2run`
- Size: 2,372,584 B
- md5: `32ef6f1f67b95a773cbee8759916a6a1`
- sha256: `28ca1ff160290cf098bddf1c53017f4d809531521dccfc08ba7f9715e1b1797c`
- Build: `./build.sh --v2` in-worktree (x86-64-v2 stamp only), exit 0;
  cargo unit tests for the arrival decode: 4 passed. The build is
  byte-identical to OC's verified daemon (md5 32ef6f1f… in RESULTS-OS);
  a later rebuild during resolver recovery reproduced the same md5.
- Stamp (verbatim, refreshed at final build):
  `{"variant": "v2", "required_flags": ["pni", "ssse3", "sse4_1", "sse4_2", "popcnt"], "md5": "32ef6f1f67b95a773cbee8759916a6a1", "hostsig": "ce3fd0536697590d", "built_at": "2027-01-01T14:21:08+0000"}`

Admission (FRESH gv_admit, repaired mirror, corpora provisioned the
standing way and removed after; W3):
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
gv_admit: ADMITTED …/target-v2/release/ae2run
```
Parity 8/8, fail probe 36/0, exit 0. (Contrast: the stock-runner build,
md5 c5e6a0ff64a81e9cc23ff500632632c8, was REJECTED at 0x081cb500 after
parity 2/8, fail probe not reached — W1.)

Control: `0x0834615c IDENTICAL [a:35]`, exit 0 (explicit-binary route).

Shadow (fresh, real workload, P3A real-stream, 94 jobs,
fresh-daemon-per-job): tail-exec Rust vs outgoing Blood —
`RESULT: ALL EQUAL`, 94/94 identical, every job raw-identical,
including all 5 jobs for 0x081cb500.

Resolver mechanics proof (post-flip, no env var set):
- pq-wt: `ae2run_host.py ensure` (decomp-tools venv python) → served
  `…/pq-wt/decomp/tools/ae2run/target-v2/release/ae2run`, fresh admission
  recorded: `{"md5": "32ef6f1f67b95a773cbee8759916a6a1", "hostsig": "ce3fd0536697590d", "variant": "v2", "at": "2027-01-01T14:24:39+0000"}`.
- fork-rewrite (integration tree, pulled to origin/main 8ab23b485,
  tracked-clean before pull): the same binary + stamp installed at
  target-v2, the same admission entry merged into its admitted.json;
  `ensure` → served
  `/home/hatch/workspace/airreps/fork-rewrite/decomp/tools/ae2run/target-v2/release/ae2run`
  in 0.088 s, exit 0.
- Environment note, recorded honestly: a first `ensure` attempt under the
  system python3 failed because that interpreter lacks `capstone`
  (gv_admit candidate error, not a verdict); the standing chain
  interpreter is the decomp-tools venv python (capstone 5.0.7), under
  which admission passes as recorded above. The failed attempt's
  recovery rebuilds reproduced the v2 binary byte-identically (same
  md5); the accidentally built native binary was removed so the v2 pin
  is what the resolver serves.

## 3. Coordination

OZ (placement expansion) — QUIESCED.
- At PQ start OZ was actively gating (P3-B2S §3 regate190 batch, 3 shard
  drivers). The batch completed during PQ: **186 PASS / 4 FAIL of 190**
  (RESULTS-OZ-P3B2S.md §3; the 4 fails are named there).
- Checkpoint, exact location: worktree `~/workspace/airreps/oz-wt`,
  branch `oz-v8` (local, ahead 9 of origin/oz-expansion, NOT pushed),
  commits `06fda6983` ("OZ P3-B2S checkpoint: steps 1-4 complete …;
  step 5 rebuild held on daemon-confirmation gate") + `d6568ffde`
  (checkpoint tidy). Report: `decomp/cwork/oz/RESULTS-OZ-P3B2S.md` in
  oz-wt. Tracked status clean; no gate process alive at PQ close.
- Step 5 (segment rebuild + PH audit) is held by OZ pending the daemon
  decision — this report is that decision: on resume, OZ gates on the
  Rust daemon above; per W2's draft, comparability is already proven by
  PQ's shadow (§2), and OZ's own resume precondition (control
  0x0834615c IDENTICAL before trusting prior verdicts) is satisfied by
  PQ's control leg ([a:35] IDENTICAL).
- No messaging route exists from PQ to sibling coordinators (subagent
  scope); coordination was by disk/process evidence + the parent's
  earlier hold instruction, which OZ's checkpoint commit cites in
  substance. The parent should relay this report's §2 to OZ on resume.

PO (mimalloc trial) — NO DEPENDENCY on the flip (W2, disk evidence):
- No PO leg needs the production resolver default in fork-rewrite main.
  PO builds explicitly (`./build.sh --v2`) inside po-wt; gv_admit takes
  the candidate as argv[1] with AE2RUN_HOST_OFF=1; its production-Blood
  reference is the oz-wt/os-wt target-blood binary file (md5 3244bc5e…),
  untouched by PQ. PO Phase 4 (shadow vs production) had not run at PQ
  close; its planned reference is that binary file, not the resolver.
  The flip therefore invalidates no PO baseline leg.

## 4. Boundaries kept

Nothing deleted (no files, branches, worktrees, installs, memory
entries). The only removals were PQ's own accidental native build
artefact and the temporary corpora copies, both created inside PQ's own
worktree during this task. No package built, nothing flashed, no ledger
standings changed, PO's worktree untouched, OZ's worktree read-only.

Token-savers: rtk 59 calls, ctx 0 calls

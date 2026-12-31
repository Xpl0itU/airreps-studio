# TASK OK — adoption of the OJ daemon as the production pin: BLOCKED at admission

**Verdict: NOT ADOPTED.** Production stays on the OH canonical
Blood binary, md5 `49a1eb8e8a109655f680bd8d696bbef8`. The
maintainer's decision (2026-12-31 12:57 CET, verbatim: "Adopt
the OJ daemon as the production pin") was executed under the
fail-closed-fast-path rules; the standing admission gate
rejected the candidate binary, so the switch did not take
effect anywhere. No fallback was taken, no record was
adjudicated by the candidate, and the gate was not modified,
tuned or bypassed. Worktree: ok-wt, branch ok-adopt on
origin/main `2e444ad9a`; the only commit this task added to
main is this report — main's daemon pin and resolver are
byte-unchanged from OH. No firmware
files or packages touched, nothing flashed, ledger.json
untouched. Task JV4's tree, branch and daemon pins were not
touched; no shared-state interaction was found (JV4 pins its
own audit daemons per-tree; the production resolver on main
is byte-unchanged).

## The blocker

`gv_admit.py` (the standing admission gate, run forced-fresh
through the normal path) **REJECTED** the OJ binary
(md5 `3244bc5e4d067de62ddc5fd1552c4347`):

```
parity mismatch at 0x081cb500:
  py=('PASS', '128 seeded input cases (0 skipped): registers +
       non-stack memory writes identical (callee-stub model);
       frame-private stack bytes differed in 128 case(s)
       (not gated, see model note)')
  rs=('FAIL', 'case 1: r0 differs (orig r0=0x0600048B
       cand r0=0x0000007A)')
```

exit 2. The gate's mini-parity leg requires the candidate's
verdict + detail to equal the **Python ground truth** on every
one of the 8 sample records (128 cases each).

## Diagnosis — the rejection is a property of the sample vs any tail-exec daemon, not an OJ defect

Controls run in this task, same tree, same corpora, same gate:

| binary | gv_admit |
|---|---|
| OJ candidate `3244bc5e…` | REJECTED — mismatch at 0x081cb500 (above) |
| Composed audit daemon `44506103…` (OA source + oc-fix runner.rs; the reference standard every NX-OA/OI/NX-OI relocated gate ran on) | REJECTED — **byte-identical mismatch**: same record, same case 1, same r0 values (`0x0600048B` / `0x0000007A`) |
| Outgoing canonical `49a1eb8e…` | **ADMITTED** — exit 0, parity 8/8, fail probe 36 comparisons / 0 mismatches |

Mechanism: gv_admit's parity sample is anchored to the Python
ground-truth mirror `ae2._run_vma`, which **still abstracts
every out-of-span arrival** — OC Phase 0 repaired the Rust
runner only and recorded the mirror as a named non-goal
(RESULTS-OC-P0, oc-fix branch: "The Python ground-truth
mirror `ae2._run_vma` (ground-truth harnesses only) is NOT
patched: it still abstracts every out-of-span arrival").
Sample record 0x081cb500's pair passes only under tail-blind
execution: under tail-exec, the daemon executes the stock
tail body and the pair's real divergence from its twin
becomes visible, so the daemon's verdict (FAIL, r0 differs)
no longer equals the mirror's (PASS). Both tail-exec daemons
— the candidate and the independent composed reference —
produce the identical FAIL with identical values, while the
tail-blind outgoing binary reproduces the mirror's PASS and
admits. OJ's own equivalence legs against the composed
daemon (NZ workload 5/5, real-traffic shadow 94/94,
relocated gates 7/7 including both NX-OA convictions
reproduced, control IDENTICAL; RESULTS-OJ) stand unrefuted:
on every input where the two tail-exec daemons were compared
directly, they agree exactly.

So the candidate is blocked by an admission sample that
cannot, by construction, admit any daemon carrying the
tail-exec repair — the same repair whose absence in the
production gate hid the NX defect class in the first place.

## What was proven before the stop

1. **Source fidelity.** OJ's patch
   (`decomp/cwork/oj/blood-candaddr.patch`, from
   origin/oj-blood-candaddr `e75667d3c`) applied cleanly to
   the durable home `decomp/tools/ae2run-blood/main.blood`;
   the result is **byte-identical** to OJ's built source
   (md5 `a17d337c901bcdf1a752f2dad46c3e77`, cmp clean against
   oj-scratch `verify/main.blood`).
2. **Pin + build.** `ae2run-blood/build.sh`'s EXPECTED_MD5
   moved `49a1eb8e…` → `3244bc5e…` (refusal mechanism
   unchanged; pin history recorded in the script header).
   The durable-route build in ok-wt installed a binary
   **byte-identical to OJ's**: md5
   `3244bc5e4d067de62ddc5fd1552c4347`, sha256
   `b1540270ab5ca28ea19ad962c0e3012c55519f81d8e6928a57c764b4773e95b6`,
   1,996,480 B, cmp clean vs the OJ scratch binary; stamped
   `v2` (hostsig `ce3fd0536697590d`); `env -i` exit 0;
   `ldd` = libm/libc only. This was all proven on the
   ok-adopt branch **before** any resolver-visible change —
   and the resolver-visible change never happened (below).
   (Vendored Unicorn archives were seeded from oh-wt's
   harvest; build.sh's own md5 checks verified them —
   a331cde7… / 0e029d5c… / 96824a90… — before building.)
3. **Fail-closed at the production entry point.** In ok-wt,
   `ae2run_host.py ensure` (no pin) attempted admission,
   rebuilt via build.sh, re-attempted admission, and raised
   `RuntimeError: ae2run Blood daemon unavailable on this
   host … admission gate failed [… parity mismatch at
   0x081cb500 …]`, exit 1, ending: "No fallback was taken:
   the Rust daemon is reachable only via the deliberate
   AE2RUN_DAEMON=rust switch (Task OH); Python adjudication
   is banned (Task GV); no record was adjudicated." The
   resolver never served the unadmitted binary.

## Legs not run, and why

The after-switch proofs (ensure serving the new binary,
control 0x0834615c through the resolver, NZ parity, fresh
shadow, relocated-through-production sample, self-heal) are
proofs *of an effected switch*. Admission failed, the switch
must not take effect, and the charter's stop rule ("any
verification mismatch stops the adoption") ends the task
here. Running them against a manually pinned binary would
manufacture evidence for a state production is forbidden to
enter, so they were not run. OJ's pre-existing differential
record (above) is the standing evidence for the binary
itself.

## State left behind

- **origin/main: production configuration unchanged.**
  Production resolves exactly as Task OH left it: Blood `49a1eb8e…` by
  default, Rust only via `AE2RUN_DAEMON=rust`, no silent
  fallback. The outgoing binary's admission was re-proven
  warm in this task's control run (ADMITTED, exit 0).
- **Branch ok-adopt** (commit `38fd4b4a4`) holds the pin
  change + patched source, preserved but inert: nothing on
  main references it, and checking it out is the only way it
  could build — at which point admission still refuses the
  binary, as proven above.
- ok-wt's local build artefacts (target-blood binary,
  corpora provisioned the standing untracked way) are
  scratch state only.
- **Rollback:** none needed — nothing was switched. The
  documented rollback for a future successful adoption is
  unchanged from OH: reverting the pin commit restores
  `49a1eb8e…` exactly (its sources and build remain
  reproducible — OJ's route-faithfulness control and OH's
  rebuilds), and `AE2RUN_DAEMON=rust` is untouched.

## What unblocks this

A separate, deliberate change to the admission gate — NOT
part of this task, and not to be smuggled into an adoption
run: gv_admit's parity anchor must stop treating the
tail-blind Python mirror as ground truth for tail-exec
daemons. Options, for the maintainer's decision: (a) repair
the mirror's tail abstraction (OC's named non-goal, taken
up deliberately), or (b) re-anchor the 0x081cb500-class
sample records' expected verdicts to a tail-exec reference
(the composed daemon), keeping the fail probe and the other
7 records as-is. Either change alters what the gate can see
and must land with its own proof that the repaired gate
still fails the known-bad exemplars (the fail probe's 36
comparisons are the standing pattern). Until one of those
lands and the candidate re-runs admission green through the
untouched standing path, production stays on `49a1eb8e…`.

## Context note (not part of this task's work)

During this task's window the unattributed oh-wt working-tree
rollback (Task OH-TIDY, closed and restored at 11:49 UTC)
appeared again in oh-wt (mtimes 11:49:51 UTC, the same 6
paths set to pre-OH content) and oj-wt showed
RESULTS-OJ.md deleted in its working tree. Committed origin
state (main `2e444ad9a`, oj-blood-candaddr `e75667d3c`) was
verified intact by ls-remote and content read-back; this
task read OJ's patch and sources from origin and from
oj-scratch artefacts, never from the dirty trees, and did
not touch either tree. Recorded here so the recurrence is on
the record next to OH-TIDY's "could recur" warning.

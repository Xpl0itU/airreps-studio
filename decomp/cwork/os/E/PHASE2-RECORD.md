## Phase 2 — OJ daemon adoption re-run: BLOCKED at the build pin (Worker E)

Phase 1's mirror repair removed the ground that blocked
Task OK: gv_admit's parity anchor no longer treats the
tail-blind mirror's verdict as truth for tail-exec daemons,
so the OJ candidate (md5 `3244bc5e4d067de62ddc5fd1552c4347`,
1,996,480 B) was expected to build, admit and serve through
the standing path in the os-wt tree (branch `os-work`, HEAD
`48e27b562`). The adoption did not take effect. The build
stopped it, correctly, before anything was installed.

**Build.** The durable route (`decomp/tools/ae2run-blood/build.sh`,
Blood 0.0.28 pinned, vendored x86-64-v2 Unicorn hashes
verified `a331cde7…` / `0e029d5c…` / `96824a90…`) compiled
the tree's `main.blood` and produced md5
`49a1eb8e8a109655f680bd8d696bbef8` — the OH canonical
binary — against the pin `3244bc5e…`. build.sh refused it
("binary hash drift: got 49a1eb8e…, expected 3244bc5e… —
not installed", exit 1; log `os/E/build.log`). No
byte-identity proof against OJ's binary exists because no
candidate binary was produced; `cmp` was never reached.
Nothing was installed: os-wt has no `target-blood/`, no
stamp, no `admitted.json`.

**Admission and after-switch proofs.** Not run. Admission
(Step 2) and proofs (a)–(f) — warm-cache serving + formed
smoke, the 0x0834615c IDENTICAL control through the
production daemon, NZ workload parity, the fresh 94-job
real-traffic shadow, the relocated-through-production
sample, and self-heal — are proofs of an effected switch;
with the build refused there was nothing to admit or
serve, and the RESULTS-OK precedent forbids manufacturing
the evidence against a pinned or refused binary. OJ's
standing differential record (NZ 5/5, shadow 94/94,
relocated gates 7/7 including both NX-OA convictions
reproduced, control IDENTICAL; RESULTS-OJ) remains the
evidence for the binary itself, unrefuted and unchanged.

**The ok-adopt stale-main.blood discrepancy, corrected.**
The ok-adopt commit carried a `main.blood` lacking the
tail-exec hunks, and the Phase 2 correction commit meant
to replace it with oj-blood-candaddr's source. Worker E's
build proves the correction landed the wrong file a
second time, in a subtler form: `oj-blood-candaddr` never
committed the patched source as `main.blood` at all — the
branch's committed `main.blood` (md5 `840c6bb6…`) is the
pristine OH source, and OJ's change lives on that branch
only as `decomp/cwork/oj/blood-candaddr.patch`. Copying
the branch's `main.blood` therefore copied the pristine
file (0 `cand_addr` references; its build is `49a1eb8e…`
by construction). OJ's actual built source is
`oj-scratch/verify/main.blood`, md5
`a17d337c901bcdf1a752f2dad46c3e77` — the same md5
RESULTS-OK §1 recorded for the patched durable-home
source. Applying the branch's patch to the tree's current
`main.blood` reproduces `a17d337c…` exactly (verified in
/tmp, tree untouched). The durable source a successful
adoption must carry is `a17d337c…`; the stale copies
(`a17d337c`'s absence in ok-adopt, `840c6bb6` here) would
each fail build.sh's pin check, and this one did — the
fail-closed pin caught a source error that two successive
commits' worth of md5-eyeballing missed, because both
commits verified a file other than the one they carried.

**Fix and re-run.** One step for the coordinator: set
os-wt's `decomp/tools/ae2run-blood/main.blood` to the
`a17d337c…` source (apply `blood-candaddr.patch`, or copy
`oj-scratch/verify/main.blood`), verify the md5, and
re-dispatch the adoption from the build step. All Phase 2
expectations downstream of the build are unchanged.

**ROLLBACK (post-repair world, stated exactly).**
Reverting the pin restores 49a1eb8e…'s sources and build,
but under the repaired mirror that binary cannot pass
fresh admission (gv_admit rejects it at 0x081cb500, py
FAIL / rs PASS); its service after a rollback rests
entirely on its surviving cached (md5, hostsig) admission
stamps — the incumbent Blood entry under hostsig
ce3fd0536697590d in the tree where it was admitted — and
any hostsig rotation after a rollback leaves the reverted
incumbent unadmittable and the resolver raising (no
fallback exists; Python adjudication is banned).

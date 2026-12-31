## Phase 2 — OJ daemon adoption re-run: ADOPTED (Worker E2)

Phase 1's mirror repair removed the ground that blocked
Task OK: gv_admit's parity anchor no longer treats the
tail-blind mirror's verdict as truth for tail-exec daemons.
After Worker E's run convicted the first correction
commit's source (the pristine OH file, md5 `840c6bb6…`,
whose build the pin refused), the coordinator landed the
real OJ source and re-dispatched the adoption from Step 1
in the os-wt tree (branch `os-work`, HEAD `1d942fd00`).
This time the adoption took effect in full.

**Build byte-identity.** The durable route
(`decomp/tools/ae2run-blood/build.sh`, Blood 0.0.28 pinned,
vendored x86-64-v2 Unicorn hashes verified) compiled the
tree's `main.blood` (md5 `a17d337c901bcdf1a752f2dad46c3e77`)
in 42.4 s and installed the binary at
`decomp/tools/ae2run/target-blood/release/ae2run`:
md5 `3244bc5e4d067de62ddc5fd1552c4347`, 1,996,480 B,
sha256 `b1540270ab5ca28ea19ad962c0e3012c55519f81d8e6928a57c764b4773e95b6`
— build.sh's pin passed, and `cmp` against OJ's binary in
ok-wt is clean: the production binary is byte-identical
to the one OJ verified. Stamped `v2`, hostsig
`ce3fd0536697590d`.

**Admission.** Through the standing path in a fresh
process: `ae2run_host.ensure_binary()` ran gv_admit
(parity vs the repaired mirror + the GM fail probe) and
served the binary. `admitted.json` went from absent to a
single entry (md5 `3244bc5e…`, hostsig `ce3fd0536697590d`,
variant `v2`). A standalone gv_admit run on the installed
binary reproduces the gate verbatim: parity 8/8 records
ok (0x081cb500 included), fail probe 36 comparisons /
0 mismatches, `gv_admit: ADMITTED`. Cold ensure took
588.4 s under load average ~5 (one-time admission).

**After-switch proofs (all through production entry
points, no pinning except where the harness's own swap
mechanism is the method).** (a) A second fresh process
serves `3244bc5e…` from cache in 0.019 s, and one
`ae2run_formed.run_case_rs` smoke call on a real record
returns `pass`. (b) The control through the production
daemon: `fn_diff_test.py 0x0834615c --corpora a` →
`IDENTICAL [a:35]`, matching OH's leg B and OJ's leg 3.
(c) NZ workload parity: OH's figure was 5/5 replies
raw-identical, `RESULT: ALL EQUAL`, on the nz5 stream
(474,071,360 guest insns/pass); the same stream driven
fresh to the production binary and the composed Rust
reference reproduces that figure exactly — 5/5
raw-identical, ALL EQUAL (walls contention-inflated on
both sides, recorded in SUMMARY-E2). (d) A fresh
real-traffic shadow batch (P3A's 94-job stream,
fresh-daemon-per-job, production binary vs the composed
Rust reference) is 94/94 identical, `RESULT: ALL EQUAL`,
compare exit 0 — with llvm-nm on PATH for both sides even
the probe jobs are raw-identical, so no elapsed_ms-class
exception was needed. (e) The relocated-through-production
sample, run with OJ's gate machinery and OJ's
conviction-leg configuration (oa-wt tier1 manifest and
gate driver, original twins, daemon = os-wt's
production-served binary): all 4 sampled NX-OA-validated
records pass at their OJ tallies (0x081ddc9c 35/0 blocks
5/5; 0x081ecfe8 29/0, 11/11; 0x08202fd0 103/0, 4/4;
0x0820ebcc 87/0, 5/5), and both sampled NX-OA-convicted
records FAIL with RESULTS-NXOA §3's tallies and details
reproduced exactly — 0x0821283c FAIL, comparable 79,
24 failures, "case all-one: memory writes differ
(['win_00000000'])"; 0x08298d18 FAIL, comparable 0,
18 failures, "case all-one: r0 differs" — with the
0x0834615c control IDENTICAL alongside. Relocated gating
and the tail-exec repair now run on the production
daemon, and the daemon does not pass everything. (An
earlier run of the same script against nxoa-wt's current
manifest sources — OI's fixed twins — passed all records;
that is OJ's fixed-twins leg, recorded separately and not
counted here.) (f) Self-heal: with the binary and its
stamp moved aside inside os-wt's crate, `ensure_binary()`
rebuilt via build.sh, re-ran admission, and served
`3244bc5e…` again in 179.4 s; the healed binary is
byte-identical to the one hidden.

**The main.blood provenance.** OK's commit carried the
right source: the patched durable-home `main.blood` it
recorded, md5 `a17d337c901bcdf1a752f2dad46c3e77`, is OJ's
actual built source. The branch's committed copy,
`840c6bb6…`, is the pristine OH source — `oj-blood-candaddr`
never committed the patched source as `main.blood` at all;
OJ's change lives on its branch as
`decomp/cwork/oj/blood-candaddr.patch`. The first Phase 2
correction copied the branch's committed `main.blood`
believing it to be the patched file, and Worker E's build
proved the error when the pin refused the pristine build
(`49a1eb8e…`). The durable home now carries the patched
source directly — the OJ patch applied to the pristine
source, committed-blob md5 verified `a17d337c…`, 13
`cand_addr` references — and build.sh's pin verified it
in the build: the binary it produced is the pinned
`3244bc5e…`, byte-identical to OJ's.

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

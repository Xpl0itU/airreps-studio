# RESULTS-OS — Python ground-truth mirror tail repair (Phase 1) + OJ daemon adoption re-run (Phase 2)

Maintainer decision (2026-12-31 13:14 CET, verbatim: "Repair
the Python mirror's tail abstraction") — option (a) from Task
OK's unblock analysis, chosen over re-anchoring the admission
sample. Executed under the fail-closed-fast-path rules.
Worktree: os-wt, branch os-work. Phase 2 runs only on a fully
green Phase 1; the Phase 1 verdict and its named exceptions
are below.

## Phase 1 — the mirror repair

### The change (commit 3c4cef5b2)

One file: `decomp/cwork/tools/ae2_probe.py`, `_run_vma`'s code
hook (+32/−6). Before: ANY out-of-span arrival was abstracted
(apply call model if one exists, then PC := LR) — the blind
spot NX §1.1 convicted in the Rust runner and OC Phase 0
repaired there, with the mirror explicitly left as a named
non-goal (RESULTS-OC-P0, "NOT patched by this phase").

After: the arrival is classified by the last executed
instruction, exactly as runner.rs's repaired hook — the
existing `itstate_fix.ArrivalTracker.is_call_arrival` (the
decode the Rust `is_call_arrival` itself mirrors) decides:

- CALL arrival (BL/BLX to the arrival address): the existing
  abstraction, unchanged — including from inside a
  tail-executed body, where PC := LR returns into that body.
- NON-call arrival (tail branch `b.w`/`b`/`bx reg`, or
  fallthrough span exit): the target body EXECUTES from the
  image (the mirror maps the full stock image with the
  candidate span overlaid, so the callee's stock bytes are
  present in both legs). The tracker now notes every executed
  instruction — tail-body ones included — so nested arrivals
  classify the same way the runner's per-instruction `prev`
  does. No note on a call arrival: prev keeps naming the call
  instruction, whose target is not the return address.

The mirror's role is unchanged: a ground-truth REFERENCE for
the verification harnesses only. Python still never
adjudicates (Task GV ban intact — `ft_formed.run_case`'s
refusal guard untouched). The repair changes what the
reference computes, not its role. The runner's `tail_exec`
flag itself is bookkeeping (never read for a decision in
runner.rs — verified by grep), so the mirror needs no
counterpart state; classification by prev is the whole
semantics. Instruction caps agree (both engines cap total
executed instructions at the case cap; the mirror's
`emu_start(count=cap)` and the runner's `emu_start(..., cap)`
are the same Unicorn parameter).

### Proof (i) — mirror vs repaired runner agreement

- **Admission sample (gv_admit leg 1, reproduced exactly;
  worker A artefacts `os/A/`):** repaired mirror vs composed
  daemon (44506103…): **8/8 records agree** (verdict+detail
  tuples, 128 cases each). Repaired mirror vs OC daemon
  (32ef6f1f…): **8/8 agree**. At 0x081cb500 both sides now read
  the pair's real FAIL, identically:
  `('FAIL', 'case 1: r0 differs (orig r0=0x0600048B cand r0=0x0000007A)')`.
  Old-mirror control vs composed daemon: 6/8 — reproduces
  RESULTS-OK's mismatch at 0x081cb500 exactly (py PASS / rs
  FAIL, same case, same r0 values), plus one extra detail-only
  mismatch at 0x081cb512 (skip counts 126/2 py vs 112/16 rs)
  that the repair also fixes (112/16 both sides).
- **NX exemplars (worker B, `os/B/`):** clean sample (OC-P0
  leg 3's 12 records): **perfect agreement** — both modes
  IDENTICAL, divergent 0, joint_fail 0, comparable counts
  identical per record and equal to OC-P0's quoted counts.
  Fixed twins (0x081dbf6c in oc-p1a; 0x082bb9d0, 0x0829d42c in
  oc-p1c; repaired-mirror overlay, restored afterwards): both
  modes pass, joint_fail 0, tallies equal. Unfixed twins:
  mirror and runner agree with each other in-tree on 3 of 4;
  their tallies differ from OC-P0 leg 1's by tree case
  generation (comparable 37/45 here vs 28/35 in oc-wt; the
  fixed-tree runs reproduce 37/45, and OC-P0 leg 2b already
  recorded steering drift) and by classification bookkeeping
  (in this tree the legs fail non-identically, tallying
  `divergent` rather than `joint_fail`, in BOTH modes
  symmetrically). The convictions themselves stand in both
  modes. **Exception E1: 0x082827a8** — see below.
- **Broader differential sample (worker C, `os/C/`):** 16
  records chosen from OC's Phase-2 census (8 tail-sensitive:
  4 placed NX-FAILED, 4 pool NX-VALIDATED, tail_exits 1–8)
  and the NX account (8 tail-free VALIDATED controls):
  **16/16 exact agreement** — verdict and every per-corpus
  tally (cases/comparable/divergent/joint_fail, corpora a+b).
  Includes 0x081cb500 itself. (0x081cae68 is DIVERGENT in both
  modes with identical tallies and the same 38-case divergent
  list — a candidate divergence, not a mirror disagreement;
  0x081cc2ac and 0x081d9e5c are UNTESTABLE in both modes,
  0 comparable — agreement with zero evidence, stated.)

### Proof (ii) — the repaired gate still convicts

Full `gv_admit.py` runs (worker D, `os/D/`; direct gate runs,
no admission recorded by any of them):

| Mirror | Binary | Verdict | Fail probe |
|---|---|---|---|
| repaired | OJ Blood `3244bc5e…` | **ADMITTED**, exit 0 | 36/0 |
| repaired | composed `44506103…` | **ADMITTED**, exit 0 | 36/0 |
| repaired | incumbent Blood `49a1eb8e…` | **REJECTED**, exit 2 | (leg 1) |
| repaired | production Rust v2 `7190f58f…` | **REJECTED**, exit 2 | (leg 1) |
| old | OJ Blood `3244bc5e…` | REJECTED at 0x081cb500 | (leg 1) |
| old | incumbent Blood `49a1eb8e…` | ADMITTED, exit 0 | 36/0 |

The tail-blind rejection under the repaired mirror, verbatim:
`parity mismatch at 0x081cb500: py=('FAIL', 'case 1: r0 differs
(orig r0=0x0600048B cand r0=0x0000007A)') rs=('PASS', …)` — the
exact inverse of RESULTS-OK's rejection of the OJ binary.
The production Rust v2 binary was rejected with the identical
text. The gate now admits exactly the tail-exec daemons and
rejects exactly the tail-blind ones — the structural point of
the repair. (The OC daemon's own full gv_admit run died three
times mid-job under box OOM in worker D's attempts and once
more in the coordinator's retry, which printed parity ok for
the first 6 records including 0x081cb500 before the kill. No
parity mismatch was ever observed for it; its leg-1 parity is
established 8/8 by worker A's direct comparison. Full-gate
completion for that binary is environment-blocked only; it is
not the adoption candidate. Named open item, not a
disagreement.)

### Proof (iii) — blast radius and the flip list

Consumer enumeration (worker C, `os/C/raw/consumer-grep.csv`,
132 files): the verdict-anchoring consumers of
`ae2._run_vma` are `ft_formed.run_case` (behind its GV guard)
and everything that drives it or `ae2.semantic_check_vma` in
ground-truth mode — gv_admit (parity + fail probe),
formed_parity, formed_failprobe, the GL parity/mutation
harnesses, gn_e2e, verify_band's gate side, and ~24
self-declaring cwork dive/repro harnesses whose PAST verdicts
were produced against the old mirror (those verdicts are
historical records; they are not silently re-based — any
future re-run of those harnesses now uses the repaired
reference). One separate twin was found: the cover surface
anchors to `verify_band._run_cov`, its own runner, which does
NOT consume `_run_vma` and was NOT changed by this task;
cover_groundtruth re-runs show 21/21 per-record verdict lines
identical old vs repaired (no flips), and changing `_run_cov`
is a separate deliberate step if the maintainer wants the
cover reference tail-repaired too.

Re-run flips (old mirror → repaired mirror, identical inputs,
composed daemon as rs): **31 flip-list entries, 0
unexplained** (`os/C/SUMMARY-C.md` §2). Every flip is on a
tail-class record. The material ones:

- **formed_failprobe: mismatches 16 → 0** (36 comparisons in
  both runs). Composition shift, stated plainly: under tail
  execution the originals of 0x081d47cc and 0x081e1c54 no
  longer complete the probe's selection case, so their 12
  comparisons are replaced by 12 from tail-free records
  (0x081ea41c/0x081eb1b8, all MATCH). On shared records, 4
  flips, all 0x081e54ec stubs MISMATCH→MATCH. The gate leg
  gv_admit actually runs still yields 36 comparisons /
  0 mismatches (proof (ii)).
- **formed_parity common prefix (5 records, 1,166
  comparisons/side): 0x081e54ec mismatches 70 → 0** — py now
  fails exactly where rs fails; full agreement gained.
- **Exception E2: 0x081d47cc (40 → 175) and 0x081e1c54
  (69 → 280)** — py statuses collapse to `skip`. Mechanism,
  probe-proven by the coordinator (below): both records'
  stock legs tail-chain into seeded RAM garbage; on identical
  clean-state inputs py and rs agree EXACTLY (same skip, same
  fault text); the mismatch growth is the daemon's pooled
  instances leaking state across formed_parity's long
  batches, flipping its own verdicts on garbage-executing
  cases. The mirror (fresh Unicorn per run) is the
  deterministic side.

**The E1/E2 mechanism (one class).** 0x082827a8's stock exit
tail chain runs b.w veneers to a `bx ip` stub whose target
(0x04000379) is RAM-resident code absent from the flash
image; 0x081d47cc's chain reaches seeded RAM at 0x04003a70
via a seeded-pointer callback and dies on a wild write
(UC_ERR_WRITE_UNMAPPED at the top page, the FO refusal).
Execution there is pseudo-random bytes — identical bytes in
both engines (mt.rs `seeded_page` is a byte-exact port of
the mirror's `_seeded_page`). Coordinator probes: (1) on
identical hand-built inputs, mirror and daemon fault
identically (`UC_ERR_INSN_INVALID`, same skip); (2) on
formed_parity case 29 of 0x081d47cc, py and rs both return
`('skip', 'fault: Invalid memory write (UC_ERR_WRITE_UNMAPPED)')`
first-in-process — and after cases 0..28 run in the same
daemon process, the daemon's verdict on the SAME case flips
to `('pass', '')` and stays flipped. The daemon's pooled
snapshot/restore does not fully reset demand-mapped state,
so its verdicts on cases whose stock execution enters
seeded RAM garbage are batch-history-dependent. fn_diff's
0x082827a8 tallies (PY comparable 6/79 + 16/136 vs RS
joint_fail 79/35) are the same phenomenon in a different
harness. In every instance: no verdict that was sound flips;
headline verdicts agree everywhere (0x082827a8 is IDENTICAL
in both modes and both trees; its comparable subset
joint-fails in both modes, divergent 0 in PY); the old
mirror's better-looking tallies on these records were the
convicted blindness (it completed the original by
abstracting the tail). E1's record was already PULLED by OC
for exactly this class ("tail chain ends in RAM memcpy");
the named unblock remains a runner modelling RAM-resident
callees from a real RAM dump — for BOTH engines.

### Proof (iv) — incumbent consequence, characterized

From `decomp/tools/gl/ae2run_host.py` read in full (worker D,
`os/D/SUMMARY-D.md`): admissions are cached in
`<crate>/admitted.json`, keyed by **(md5, hostsig) only**
(`_admitted_md5s`, L145–155) — the mirror's version is not
in the key, so **the repair invalidates no cached
admission**. Current hostsig: `ce3fd0536697590d`.

- Incumbent Blood (49a1eb8e…): oh-wt's admitted.json holds
  its entry under the current hostsig → its cached admission
  **survives the repair untouched**; the resolver serves it
  without re-gating. (fork-rewrite's tree has no Blood
  binary/entry; ok-wt has the OJ binary but no admitted.json.)
- Production Rust v2 (7190f58f…, fork-rewrite target-v2):
  its admitted.json entry carries a STALE hostsig
  (`c9b9d56074ffdc1d` ≠ current), so it already does not
  serve from cache today, independent of the repair.
  origin/main's runner.rs is confirmed tail-blind
  (`is_call_arrival` consulted only for in-span callee
  targets, L437–440; every out-of-span arrival falls through
  to the PC := LR abstraction, L519).
- **Hostsig rotation:** all cached admissions lapse at once
  (key mismatch). Post-repair, a fresh gate rejects BOTH
  incumbents at 0x081cb500 (proof (ii) demonstrates it for
  both binaries); `_ensure_blood` (L219–262) then rebuilds
  via ae2run-blood/build.sh, re-gates, and raises
  RuntimeError — "No fallback was taken… Python adjudication
  is banned". There is no fallback of any kind. So a
  rotation converts the Blood incumbent from silently served
  to hard-down, and the Rust incumbent (already non-serving)
  stays down. This is the rollback constraint Phase 2's
  documentation must carry: after the adoption, reverting
  the pin restores 49a1eb8e…'s sources/build, but its
  admissibility rests entirely on its surviving cached
  stamps — one hostsig rotation after a rollback, the
  reverted incumbent cannot re-admit, by design of the
  repaired gate.

### Phase 1 verdict

GREEN, with the two named exceptions E1/E2 (one mechanism,
documented above with probe evidence) and the one named
open item (OC daemon's full gv_admit completion,
environment-blocked; its parity established by direct
comparison). No unexplained flip anywhere. The mirror diff
is one file; the admission procedure (gv_admit's structure,
fail probe, sample composition) is untouched; ledger.json
untouched; v5 byte-frozen; nothing packaged or flashed.

Artefacts: `decomp/cwork/os/` (STATE.md; A/, B/, C/, D/
worker summaries + raw outputs in the os-wt worktree).
Setup note: the OS worktrees lacked the chain's untracked
candidate sources; workers copied the needed files
byte-identical from fork-rewrite/ok-wt (md5-cross-checked,
lists in `os/A/SUMMARY-A.md` and `os/D/env-repair-copied-files.txt`).
No tracked file other than ae2_probe.py was modified by
Phase 1.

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

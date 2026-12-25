# RESULTS-GV — daemon host-resilience (Task GV)

Maintainer ruling (2026-12-25, after RESULTS-GT §5): never
fall back to the slow Python for adjudication; prevent or
handle host changes structurally. GT's failure being
prevented: a -march=native daemon binary SIGILLed after a
silent VM host migration (AVX512-VBMI gone), a second
migration killed the on-host rebuild too, and 137 records
were finished on the Python chain.

## Design as built (core commit d3e0fe20)

- **Host signature** (`decomp/tools/gl/ae2run_host.py`):
  the ISA-relevant subset of /proc/cpuinfo flags.
- **Build stamps**: build.sh writes `<binary>.hostsig.json`
  (variant, required ISA flags, binary md5, host signature)
  for the native and the x86-64-v2 builds. A binary is
  usable only if the stamp's md5 matches the file and the
  current host covers every required flag.
- **Resolver** (`ae2run_host.ensure_binary()`, the chain's
  one resolution path, called by the shims in
  ae2run_client / ae2run_cover / ae2run_formed): native
  variant → v2 variant → on-host rebuild (build.sh --pgo)
  → on-host v2 build. A variant is used only after the
  **admission gate** (gv_admit.py: GL parity sample, 8
  records × 128 cases, verdict + detail vs Python ground
  truth; GM fail probe, 36 comparisons) passes for that
  binary on this host; admissions are cached in
  admitted.json keyed by (binary md5, host signature).
  Recovery is serialised by an flock. Total failure raises
  RuntimeError naming the daemon problem.
- **Daemon-death handling**: the shims' run_job respawns a
  dead daemon through the resolver and retries the job
  exactly once; a second death raises. No verdict is ever
  taken from a killed run.
- **Python-adjudication guard**: verify_band and ft_formed
  refuse AE2RUN_CHAIN=0 with a loud RuntimeError unless the
  caller declares AE2RUN_GROUND_TRUTH=1, which only the
  gate harnesses set (they self-declare; gn_e2e,
  mutation_battery, the gm parity/failprobe tools).
  Python remains the gate ground truth, never an
  adjudicator.
- AE2RUN_HOST_OFF=1 disables the resolver for explicitly
  pinned binaries (build.sh's PGO training, gate
  harnesses).

## GV-core corrections (found by the proof runs)

1. **build.sh's recovery rebuild could be a cargo no-op.**
   The first rebuild-path attempt "recovered" in 109 s
   with the binary's mtime unchanged: the fingerprint
   cache left the old binary and the sys crate's C core
   untouched, and the script stamped a binary it had not
   built (GT's in-place-rebuild trap, from the other
   side). Had the binary itself been foreign, only the
   admission gate would have caught it — by failing loud,
   not by recovering. Fix: every build.sh mode now starts
   with `cargo clean -p ae2run -p unicorn-engine-sys
   --release` (in --pgo mode once, before pass 1; pass 2
   must find pass 1's .gcda). After the fix the same
   scenario visibly recompiles (rustc on the sys build
   script and C core) and relinks: binary mtime updates.
   The rebuilt binary's md5 reproduced the previous
   on-host build bit-identically (c3f1f863…) — same
   source, flags and host, so the build is deterministic.
2. **gv_admit crashed off-contract on a dead candidate.**
   A candidate that dies at spawn produced an unhandled
   EOFError traceback and exit 1, not the gate's own
   "exit 2 = rejected, reason on stderr". The resolver
   already treated any nonzero exit as rejection, so
   adjudication was never exposed; the gate now wraps the
   candidate run and reports REJECTED with the reason
   (verified on /bin/true: rc=2, "died at init").

## Measurements (this host: AMD EPYC 7D13, no AVX-512)

Verify stage, gn_e2e 6 records, steady = records 2–6,
3 runs each, gr_bench:

| variant | totals (s) | s/record | median s/record |
|---|---|---|---|
| native + PGO | 7.85 / 6.45 / 6.11 | 1.57 / 1.29 / 1.22 | **1.29** |
| x86-64-v2 | 7.37 / 5.94 / 6.44 | 1.47 / 1.19 / 1.29 | **1.29** |

Semantic per-run: native 2.73–3.80 ms, v2 2.63–3.28 ms.
On this host the portable variant costs nothing measurable
against native+PGO — the migration fallback is free.
(GS's 1.54 s/record was measured on the previous host;
the same-host A/B here is native vs v2.)

- Dispatch overhead, warm (binary admitted): ensure
  returns in 0.015–0.070 s per chain launch.
- First resolution on a host (admission gate through the
  resolver): 133.7 s, once per (binary, host) pair.

## Proof run (i) — simulated migration

The native stamp was made to require avx512_vbmi, a flag
this host does not have — the GT situation, with detection
due before any job runs.

- ensure_binary rejected the native binary on the stamp
  check (no process was spawned from it), admitted the v2
  variant through the full gate, and returned it:
  125.7 s, dominated by the one-time v2 admission.
- An 8-record adjudication batch (parity sample, 128
  cases each) then ran through the chain shims: 8/8
  completed, and the serving daemon's /proc/<pid>/exe was
  the target-v2 binary.
- The batch process carried a tripwire: the Python
  adjudicator (ae2_probe.semantic_check_vma) was patched
  to raise on any call. It never fired — **zero Python
  adjudications**.
- Verdicts and detail hashes were identical to the
  native-binary control run of the same records.

## Proof run (ii) — mid-run daemon kill

Control: the same 8-record batch, unkilled, native daemon.
Kill run: the daemon (pid 53366) was killed with SIGKILL
after record 2 completed. The shim dropped the dead
daemon, re-resolved, respawned (pid 54842), retried the
interrupted job and finished the batch: 8/8 records,
verdicts and detail hashes **byte-identical to the
control run**, batch process exit 0, tripwire silent.

## Recovery timing — the rebuild path

Both variants made unusable at once (native path held a
binary its stamp disowns; v2 stamp required a missing
flag; both verified unusable immediately before launch):
ensure_binary detected both, ran build.sh --pgo with the
forced clean, admitted the rebuilt daemon through the
gate and returned it — **305 s end to end**, no human in
the loop. Afterwards the v2 stamp was restored (its binary
had never been touched) and warm resolution returned to
0.070 s.

## Guard check

- AE2RUN_CHAIN=0: verify_band._rs_enabled and
  ft_formed.run_case both raise the loud refusal naming
  the ban; with AE2RUN_GROUND_TRUTH=1 the Python path
  opens for harnesses only.
- Ground-truth mode exercised: gn_e2e (self-declared)
  compared Python vs daemon on the standard 6 records —
  6/6 agree on verdict and coverage, rc=0.

## Final table — verify stage, s/record

| configuration | s/record |
|---|---|
| GS shipped (previous host) | 1.54 |
| GV resilient, native + PGO (this host) | **1.29** |
| GV resilient, x86-64-v2 fallback (this host) | **1.29** |

Resilience costs ~15–70 ms of stamp/signature checking
per chain launch and nothing per record.

## Operator note — the next real migration, no human in it

1. The VM lands on a new host. Nothing notices or needs
   to: no daemon is running yet.
2. The first chain process that needs the daemon calls
   ensure_binary. The native stamp's required flags are
   checked against the new host's /proc/cpuinfo.
3. If the new host covers them and the binary is already
   admitted for this host signature, work starts
   immediately (~50 ms).
4. If the host is weaker (the GT case): the native binary
   is refused before it can SIGILL. The v2 variant — which
   any x86-64-v2 host covers — is admitted through the
   parity + fail-probe gate (~2 min, once) and the chain
   runs on it at the same measured speed.
5. If neither variant is usable (both binaries foreign
   or missing): the resolver rebuilds on-host (build.sh
   --pgo, forced clean, ~5 min measured end to end
   including the admission gate) under an flock, so
   concurrent chain processes heal once and share the
   result.
6. If a daemon dies mid-batch anyway (OOM, kill): the
   shim respawns it through the same resolver and retries
   the job once; verdicts come only from completed runs.
7. If every route fails, the chain raises an error naming
   the daemon problem and adjudicates nothing. Under no
   path does adjudication degrade to Python; Python runs
   only inside the gate harnesses, as ground truth.

One observation from the proof runs: a parallel task in
this tree (GU) also operates the daemon layer, and a stamp
file was seen restored to its pristine content between two
proof steps. The design tolerates foreign writes to its
state — stamps are re-verified (md5 + ISA subset) on every
resolution and admissions are keyed by (md5, host
signature) — so a disturbed stamp costs a re-check or a
rebuild, never a wrong binary.

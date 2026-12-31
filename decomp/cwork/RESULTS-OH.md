# TASK OH — production ae2run daemon switched to the Blood port

The maintainer's decision (2026-12-31 10:14 CET, verbatim):
"Switch the production daemon to the Blood port" — taken on
Task OD's evidence (shadow 94/94 identical, ~1.4× CPU cost,
~1/15 the memory). Charter: RESULTS-OD.md + OD shard reports.
Worktree: oh-wt, branch oh-switch on origin/main 098048344.
No firmware files or packages touched, nothing flashed,
ledger.json untouched.

## What production was, and what changed

Selection path before (Task GV, unchanged in shape): every
production caller reaches the daemon through
`decomp/tools/gl/ae2run_client.py`, whose default binary is
resolved by `ae2run_host.ensure_binary()` — stamp check
(`usable()`: sidecar `.hostsig.json` md5 + required ISA
flags ⊆ host), then the `gv_admit.py` admission gate
(mini-parity, 8 records × 128 cases vs the Python ground
truth, plus the GM fail probe, 36 comparisons), admissions
cached in `tools/ae2run/admitted.json` keyed by
(binary md5, host signature), flock-serialised recovery.
Entry points inheriting that path: verify_band, ft_formed
(and fn_diff_test through it), pool_run, fq_steer,
gx_declared, hg_debug, nb2_run, iu_driver, ae2run_cover /
ae2run_formed, and the tranche fleet through them. One
exception existed: `ae2run_probe.py` spawned the canonical
path directly, bypassing stamp and admission (split-brain).

Changes (commits 38e4c84f0, db9d9b21e, f43cdfb22):

1. **Durable source home** — `decomp/tools/ae2run-blood/`:
   `main.blood`, `probe.blood`, `package.blood`, `shim.c`
   copied byte-identical from OD's scratch package
   (md5s 840c6bb6…, de7fef99…, 3449b1dc…, 2dab790d…), plus
   `build.sh` (below). Production no longer depends on
   NZ scratch for the daemon's source.
2. **`ae2run-blood/build.sh`** — pins Blood 0.0.28
   (durable install under ~/workspace/tools; any other
   version stops the build), harvests the vendored
   x86-64-v2 Unicorn set from the chain's own
   `tools/ae2run/build.sh --v2` output with md5 checks
   (libunicorn_static.a a331cde7…, libarm-softmmu.a
   0e029d5c…, libunicorn-common.a 96824a90…; only these
   three — OD's stray `libunicorn.a` was harvest residue
   and is not used), builds, and **refuses to install a
   binary whose md5 differs from the canonical
   49a1eb8e8a109655f680bd8d696bbef8**. Installs to
   `tools/ae2run/target-blood/release/ae2run` and stamps
   it `v2` (its true ISA requirement: the linked Unicorn
   is the v2 set; required flags pni/ssse3/sse4_1/sse4_2/
   popcnt).
3. **Resolver switch** — `ae2run_host.py`: new
   `BLOOD_BIN` / `BLOOD_CRATE` constants and a `flavour()`
   selector. Default flavour **blood**: `ensure_binary()`
   serves only BLOOD_BIN — usable + admitted, else an
   on-host rebuild via `ae2run-blood/build.sh` + admission,
   else RuntimeError naming the failure. **No Rust
   candidate is ever substituted.** Flavour **rust** is
   the deliberate rollback/verifier switch
   (`AE2RUN_DAEMON=rust`, see Rollback): it restores the
   original native → v2 → `--pgo`/`--v2` rebuild order
   verbatim. Any other `AE2RUN_DAEMON` value raises.
   `AE2RUN_HOST_OFF=1` (harness/build use) returns
   BLOOD_BIN under blood flavour, NATIVE_BIN under rust.
4. **`ae2run_client.py`** — `_CANONICAL_BIN` now the
   Blood path (it must equal `ae2run_host.BLOOD_BIN`: the
   managed-vs-pinned test compares against it). Pinned
   `AE2RUN_BIN` spawns are unchanged (harness property).
5. **`ae2run_probe.py`** — the default (unpinned) spawn
   now resolves through `ae2run_client._resolve_bin()`,
   closing the stamp/admission bypass; pinned BIN spawns
   as before.
6. `.gitignore` — `target-v2/`, `target-blood/`,
   `admitted.json`, `.recover.lock` under
   `decomp/tools/ae2run/` are now ignored (pre-existing
   gap for target-v2, noted by the inventory).

Binary hashes: production before = Rust daemon (on this
host the served variant is x86-64-v2, md5
`c5e6a0ff64a81e9cc23ff500632632c8` — the oh-wt build,
identical to OD's Rust reference). Production after =
Blood daemon, md5 `49a1eb8e8a109655f680bd8d696bbef8`,
sha256 `d15e53daee54ab13afc300a43c6977cbeefceac33fcd0c4a4606400b09ea08af`,
1,995,904 B.

## Verification — before the switch took effect

Rebuild identity (two independent rebuilds): OH-SRC
rebuilt OD's scratch sources in a different directory →
byte-identical to canonical (cmp clean). The durable-home
`build.sh` in oh-wt then reproduced the same md5 at the
production path. Blood 0.0.28 `--release` is deterministic
for this package (no build-id, no embedded paths/dates).
The build script's first run failed closed on a wrong
harvest path pattern — nothing was installed; the fix is
commit db9d9b21e.

Legs (OH-VERIFY / OH-VERIFY2; artefacts
~/workspace/airreps/oh-verify/ and oh-verify2/):

- **A. Host checks — PASS.** `env -i <blood> < /dev/null`
  exit 0; `ldd` = libm/libc only (Unicorn statically
  linked, the v2 set — no AVX512-VBMI content, so the
  host's mid-OD VBMI loss cannot SIGILL it); P2B smoke
  job under `env -i` replies identical to the recorded
  Blood/Rust replies (modulo elapsed_ms).
- **E. Admission gate — PASS (both binaries).**
  `gv_admit.py <blood>` exit 0: parity sample 8/8 records
  ok, fail probe 36 comparisons / 0 mismatches, ADMITTED.
  Rust v2 control: exit 0 identically.
- **B. Sanity control — PASS (both).** `fn_diff_test.py
  0x0834615c --corpora a` → `IDENTICAL [a:35]` for the
  Blood binary (exercising resolver → admission → daemon)
  and for the Rust v2 control.
- **C. NZ synthetic workload parity — PASS.** nz5 stream
  (5 jobs; 474,071,360 guest insns per pass) driven to
  both oh-wt binaries: 5/5 replies raw-identical,
  `RESULT: ALL EQUAL` (elapsed_ms stripped per P2B's
  compare rules; the reply files differ only there).
- **D. Fresh real-traffic shadow — PASS, 94/94.**
  P3A's stream (init + 94 jobs built by the production
  harness's own construction: default 22, cover 22,
  pair 22, pair_batch 22, probe 6, over 22 records)
  replayed fresh-daemon-per-job to both binaries:
  94/94 replies identical, 0 divergent, 0 retries, 0
  failed records. Rust ran in OD's parity configuration
  (AE2RUN_POOL=0, AE2RUN_JOBS_PAR=0).

One stop-and-fix on the way (fail-closed working as
designed): the first verification run failed legs B/E
because a fresh worktree lacks the untracked corpora
(`decomp/cwork/fp-band1/`, `fv/`) that gv_admit's parity
sample is built from — the gate rejected **every** binary,
Rust control included ("parity sample too small (2)").
The corpora were provisioned from the integration tree
(the standing MS-E/MS-G route; they stay untracked and
are never committed), the sample rebuilt to the full 8
records, and all legs re-ran green. At no point was
admission bypassed, and no verdict was taken from a
killed or ungated run.

## Verification — after the switch (committed state)

All through the normal production entry points in oh-wt,
no AE2RUN_BIN pin:

- `ae2run_host.py ensure` → returns
  `.../tools/ae2run/target-blood/release/ae2run` (0.019 s
  warm; admission cached).
- `fn_diff_test.py 0x0834615c --corpora a` (no pin) →
  `IDENTICAL [a:35]`, served by the Blood daemon through
  the resolver.
- **Self-heal:** with the Blood binary and its stamp
  hidden, `ensure` rebuilt via `ae2run-blood/build.sh`,
  re-ran admission, and returned the Blood binary at the
  canonical md5 — 156.6 s end to end (build + one-time
  admission). `admitted.json` afterwards holds both the
  Blood entry (49a1eb8e…) and the Rust v2 entry
  (c5e6a0ff…) under the current host signature.
- **Fail-closed on misconfiguration:**
  `AE2RUN_DAEMON=bogus` → RuntimeError naming the bad
  value, before any resolution.

## Rollback — deliberate, documented

The Rust daemon, its stamps and its admission entries are
untouched by this switch. Two routes, both deliberate
operator acts (never automatic):

1. **Per-run / per-shell:** `AE2RUN_DAEMON=rust` — the
   resolver then applies the original order (native →
   v2 → on-host rebuilds). Proven in this task:
   `AE2RUN_DAEMON=rust ae2run_host.py ensure` returned
   the Rust v2 binary after its resolver admission
   (109.8 s one-time; warm afterwards).
2. **Permanent:** revert commits f43cdfb22 (+ db9d9b21e /
   38e4c84f0 if the durable home is also to go) — the
   pre-switch tree resolves exactly as before, with the
   Rust admission still warm (same md5 + host signature).

Emergency per-run pinning (`AE2RUN_BIN=<rust path>`)
still exists as before; as always it bypasses stamp and
admission by design and is a harness/operator override,
not a gated production mode.

## Inventory fact the parent asked for: cand_addr

Relocated-candidate gating needs two daemon capabilities
at once: `cand_addr` (execute a candidate at a relocated
address) and OC's tail-exec runner repair. Pinned down
for the record:

- **The Blood port does NOT support cand_addr.** Zero
  references in `main.blood` / `probe.blood`; every job
  handler reads only `addr` (main.blood lines 1400, 1508,
  1544, 1610). A job carrying `cand_addr` would execute
  the candidate at `addr` — in-place semantics, the
  relocation silently ignored.
- The production Rust daemon on main does not support it
  either (zero hits in `tools/ae2run/src/`). The
  capability exists only in the OA tree's daemon and in
  NX-OA's composed audit daemon (OA source + oc-fix
  runner.rs, md5 44506103fee29d3fa5b60304ab0f8e9c;
  RESULTS-NXOA.md). **The switch therefore removes no
  production capability** — relocated gating has never
  run through the production resolver. If it ever must,
  the Blood port first needs `cand_addr` added and the
  full verification battery re-run; until then relocated
  work keeps using purpose-built audit daemons, exactly
  as NX-OA did.

## Named residuals

- Host signature on this VM is not stable across runs
  (observed 999f08362a63de18, then ce3fd0536697590d —
  the first CPU's flag set varies). Admission is keyed
  by (md5, host signature), so a rotation costs one
  re-admission (~110 s). Pre-existing resolver behaviour,
  not introduced here.
- The Blood daemon is serial / fresh-instance by
  construction (OD's recorded substitutions): the ~1.4×
  CPU cost on the NZ job (3.7× on OD's mixed batch) is
  the accepted price of the switch, against ~1/15 the
  memory. Reply-byte differences vs Rust are confined to
  `elapsed_ms` values and bad-json/spawn error text
  (documented in RESULTS-OD).
- Blood the language remains pre-1.0 with a fast release
  cadence; the build pin (0.0.28 only, hash-pinned
  output) is the containment: a compiler upgrade is a
  deliberate re-verification event, not an accident.

# RESULTS-OJ — cand_addr (+ tail-exec) ported to the Blood ae2run daemon: EQUIVALENT on every leg

Task OJ, 2026-12-31. Trial only: production was not switched or modified.
Branch `oj-blood-candaddr`. Artefacts: `decomp/cwork/oj/` (the patch,
BUILD-A.md, STATE-B.md). Working artefacts and raw comparison output:
`~/workspace/airreps/oj-scratch/` (`blood-candaddr/`, `blood-pristine/`,
`diff/`).

## Verdict

**EQUIVALENT.** A Blood ae2run daemon with cand_addr and the OC tail-exec
repair added reproduces the composed audit daemon's replies on every
differential leg run: the NZ workload (5/5), a 94-job real-traffic shadow
batch (94/94), and the decisive relocated-gate sample (7/7, including both
convicted records failing identically under both daemons). A future
production update could adopt this port, subject to the maintainer's
decision and a full OH-style re-verification at switch time (new canonical
md5, fresh admission, resolver pin change). Nothing about production
changed in this task.

## 1. Capability delta, as found (evidence cited)

| daemon | cand_addr | tail-exec | evidence |
|---|---|---|---|
| OA-tree Rust (`oa-wt/decomp/tools/ae2run/`) | YES, pair + pair_batch only | NO | `src/main.rs:336-339, 364, 381, 413-416, 458, 465`; `src/formed.rs:36, 55, 80, 103`; `grep -c tail_exec src/runner.rs` = 0 |
| Composed audit daemon (`nxoa-daemon-src/`, binary md5 `44506103fee29d3fa5b60304ab0f8e9c`) | YES, identical to OA | YES, identical to oc-fix | cand_addr at the same main.rs/formed.rs lines as OA; tail_exec in `src/runner.rs` at 290, 519, 525, 539-550, 929, 1004, 1368 |
| oc-fix Rust (branch `oc-fix`) | NO | YES | cand_addr grep over `src/` = 0; tail_exec sites as above; semantics per RESULTS-OC-P0 |
| Production Rust on main (`decomp/tools/ae2run/`) | NO | NO | both greps 0; its runner.rs differs from oc-fix's by exactly the OC repair and nothing else |
| Production Blood (OH, canonical md5 `49a1eb8e…`) | NO | NO | 0 hits in main.blood + probe.blood for both; `hook_code_vma` (main.blood:818-854) abstracts every out-of-span arrival unconditionally |

Why the composed daemon has both: OC's repair touched only runner.rs,
while cand_addr lives in main.rs/formed.rs, which oc-fix never touched.
NX-OA's composition (OA-tree source + oc-fix runner.rs) is the only
existing daemon with the pair.

cand_addr semantics (OA, followed exactly): an optional top-level JSON
integer on `pair`/`pair_batch` jobs only. Rust reads
`job.get("cand_addr")` as u32, defaulting to `addr` when absent; a present
value is honoured verbatim, 0 included. Client side:
`decomp/tools/gl/ae2run_formed.py` (`run_case_rs` / `run_cases_rs(...,
cand_addr=None)`; sets `job["cand_addr"]` when given). In the daemon,
formed.rs passes cand_addr as the `addr` argument of the candidate's
run_vma only, so it drives span, code placement over the stock image and
entry PC together. `lo` applies to the original side only; demand-mapping
and hooks are unchanged (the full stock image is resident in the image
window).

tail-exec semantics (OC Phase 0): out-of-span arrivals are classified by
the previous instruction. A CALL arrival keeps the old callee abstraction;
a non-call arrival (tail branch, fallthrough, or no previous instruction)
sets the tail_exec flag and executes the target body from the resident
stock image. The flag is bookkeeping: the decision is the classification
alone. Instruction counting stays in-span only.

Blood verdict before the port, by code: at main.blood:852 a sentinel check,
then an unconditional `abstract_call` at :853. No previous-instruction
classification, no tail state in the ctx layout. The Blood port lacked
BOTH capabilities, not just cand_addr.

## 2. What was added (both capabilities, main.blood only)

Patch: `decomp/cwork/oj/blood-candaddr.patch` (5 hunks, main.blood only;
probe.blood and shim.c untouched). The coordinator verified mechanically
that applying this patch to the pristine production main.blood reproduces
the built source byte-for-byte.

- cand_addr: `run_pair_job` and `run_pair_batch_job` parse it with the
  file's existing optional-field pattern (`opt_u64` + is_some), so a
  present value is honoured verbatim including 0 and an absent one
  defaults to `addr` (a plain unsigned read would collapse absent to 0).
  `run_pair` gains a `cand_addr: u32` parameter; the candidate call
  becomes `run_vma(image, cand, cand_addr, …)` while the original keeps
  `addr`. No runner change was needed: run_vma already derives span,
  code write and entry PC from that parameter. The default and cover job
  paths are untouched, matching OA's scope.
- tail-exec: in `hook_code_vma` only (the cover hook is untouched, as in
  OC). One u32 flag at offset 152 of the existing C-owned ctx header
  buffer (shim.c `ctx_alloc`); no shim change and no pointer into a Blood
  allocation, per OD's standing rule (Blood Vec storage relocates across
  allocations; C callbacks get C-owned memory only). In-span execution
  clears the flag, the sentinel path clears it, and `build_ctx`
  initialises it to 0 (Blood builds a fresh ctx per run, which covers
  OC's pooled/fresh resets). Out-of-span: the arrival is classified with
  the existing `is_call_arrival` helper against the stored previous
  address; a non-call arrival sets the flag, stores `prev = addr` and
  returns so the body executes from the resident image with no counting;
  a call arrival falls through to the unchanged `abstract_call`. The
  in-span declared-callee fall-through still reaches abstraction through
  the new classification, because its previous instruction is the call
  itself.

## 3. Build record

Build route: the OH route (Blood 0.0.28 at `~/workspace/tools/blood-0.0.28`,
the chain's x86-64-v2 Unicorn set, static link). Command:
`~/workspace/tools/blood-0.0.28/blood build --release` in the copied tree.

- OJ daemon: `~/workspace/airreps/oj-scratch/blood-candaddr/ae2run`,
  1,996,480 B, md5 `3244bc5e4d067de62ddc5fd1552c4347`,
  sha256 `b1540270ab5ca28ea19ad962c0e3012c55519f81d8e6928a57c764b4773e95b6`.
  Compiled clean on the first build after the patch was applied.
  `env -i ./ae2run < /dev/null` exits 0. `ldd`: linux-vdso, libm, libc,
  ld-linux only (statically linked v2 Unicorn, no AVX512 exposure on this
  host). Smoke: an in-place pair job and a relocated pair job
  (cand_addr = 0x0832641e) both returned well-formed `pass` replies.
- Route-faithfulness control: the UNMODIFIED production Blood sources,
  rebuilt by the same route in `oj-scratch/blood-pristine/`, reproduce the
  canonical production binary exactly: md5
  `49a1eb8e8a109655f680bd8d696bbef8`, sha256
  `d15e53daee54ab13afc300a43c6977cbeefceac33fcd0c4a4606400b09ea08af`,
  1,995,904 B. The route is faithful, so the OJ binary's different md5 is
  attributable to the patch alone.
- Reference daemon: `nxoa-daemon-src/target-v2/release/ae2run` verified
  on disk at md5 `44506103fee29d3fa5b60304ab0f8e9c` before any leg ran.
  No rebuild was needed.

## 4. Differential legs (OJ Blood vs composed Rust, raw-compared)

All artefacts under `~/workspace/airreps/oj-scratch/diff/`.

1. **NZ workload** (474,071,360 guest insns/pass, OD's `compare.py`):
   5/5 passes ALL EQUAL. Raw bytes differ only in `elapsed_ms` values;
   elapsed-normalised replies are identical 5/5. That field is the
   documented OD/OH exception surface, not a behavioural difference.
2. **Real-traffic shadow batch**: OD P3A's `real-stream.jsonl` (init +
   94 real gate jobs: default 22, cover 22, pair 22, pair_batch 22,
   probe 6; 22 records; the production harness's own job construction per
   RESULTS-OD-P3A), driven fresh-daemon-per-job to both daemons. First
   run: 88/94 identical; the 6 probe jobs differed only in spawn-error
   text (`llvm-nm` absent from the driver PATH): Rust "No such file or
   directory (os error 2)" vs Blood "io error". Proven pre-existing and
   daemon-independent: the unmodified pristine Blood binary returns the
   identical "io error" text on the same job, and the class is the
   documented RESULTS-OD/OH exception. Re-run with `llvm-nm` on PATH:
   probe 6/6 EQUAL, raw-identical. Net substantive result: **94/94
   identical, 0 divergent.**
3. **Relocated gates** (the decisive leg): OA's gate driver and tier1
   manifest, daemon swapped via `AE2RUN_BIN` only, original twins as
   NX-OA gated them (sources located in oa-wt at branch `oa` `683f45692`;
   their md5s match nxoa-wt's pre-OI git blobs exactly). Per-record
   accounts (`diff/gates/account-rust-oa.json`,
   `account-blood-oa.json`) are identical in every field:

   | record | composed Rust | OJ Blood | match |
   |---|---|---|---|
   | 0x081ddc9c (validated) | C-semantic, comparable 35, fail 0, blocks 5/5 | identical | yes |
   | 0x081ecfe8 (validated) | C-semantic, comparable 29, fail 0, blocks 11/11 | identical | yes |
   | 0x08202fd0 (validated) | C-semantic, comparable 103, fail 0, blocks 4/4 | identical | yes |
   | 0x0820ebcc (validated) | C-semantic, comparable 87, fail 0, blocks 5/5 | identical | yes |
   | 0x0821283c (convicted) | FAIL, comparable 79, fail 24, "case all-one: memory writes differ (['win_00000000'])" | FAIL, comparable 79, fail 24, same detail | yes |
   | 0x08298d18 (convicted) | FAIL, comparable 0, fail 18, "case all-one: r0 differs" | FAIL, comparable 0, fail 18, same detail | yes |
   | 0x0834615c (control) | fn_diff IDENTICAL [a:35] | fn_diff IDENTICAL [a:35] | yes |

   Both convicted tallies reproduce RESULTS-NXOA §3 exactly under both
   daemons: the ported tail-exec works, and the daemon does not pass
   everything. **Leg 3: 7/7 match.** (A parallel run against nxoa-wt's
   current manifest sources, which are OI's fixed twins, also matched
   7/7 with both daemons passing; it is recorded in
   `diff/gates-nxoifix/` but is not the conviction leg and is not counted
   above.)

   One discarded attempt: the first gate run died on
   `ModuleNotFoundError: capstone` (bare python3 lacks the PYTHONPATH
   the chain's own build.sh sets). Environment only, no verdict taken
   from it; the leg was re-run from scratch.

## 5. Provenance and process honesty

- Worker A's session was cut mid-task by a tool-access interruption.
  Its DELTA-A.md and STATE-A.md never landed on disk, and its patch,
  although written, had not been applied to the working copy when
  Worker B picked the task up (the copy's main.blood was still
  byte-identical to pristine). Section 1 above rests on Worker A's
  delivered report; its load-bearing claims were independently
  spot-verified by the coordinator (cand_addr sites in the OA crate,
  tail_exec sites in the oc-fix runner, the three daemon md5s, the
  patch-to-source identity, and both gate account JSONs read in full).
  Worker B applied the patch to the scratch copy only; the built sources
  match the patch exactly, so no patch regeneration was needed and no
  semantics changed at build time.
- The shadow batch is a fresh replay of P3A's existing 94-job stream
  (the same precedent OH's fresh shadow used), not a newly constructed
  job set. Its provenance is stated, not hidden.
- The relocated sample is 4 validated + 2 convicted + 1 control, not
  all 48 rescued records. The verdict is equivalence on the legs run,
  stated at that scope.

## 6. Boundaries

- Production untouched by this task: the resolver, every tree's
  `decomp/tools/ae2run-blood/`, the canonical production binary and its
  admission were never written; `ledger.json` untouched; nothing built
  into any package; nothing flashed. All OJ work lives in
  `~/workspace/airreps/oj-scratch/` and this branch. Tracked files in
  oa-wt and nxoa-wt were verified clean after the gate legs.
- One observation outside OJ's writes, flagged rather than touched: the
  oh-wt working tree shows modifications and two deletions (RESULTS-OH.md,
  ae2run-blood/.gitignore) timestamped 2026-12-31 11:15:13 UTC, during
  OJ's window but attributable to neither worker's brief or artefacts.
  Committed origin/main content at `2e444ad9a` is intact, proven by this
  branch's clean checkout from it. Restoring that working tree is one
  checkout command for its owner; OJ did not write there to fix it,
  because oh-wt is a production tree outside this task's boundary.

## 7. What adoption would take (not done here)

A switch of the production default to this port is a separate decision
for the maintainer, and at switch time it needs the full OH treatment:
the new binary (md5 `3244bc5e…`) becomes the canonical pin, its build.sh
refusal updated to the new md5, fresh gv_admit admission, and the
after-switch entry-point proofs re-run. The gain, if adopted: relocated
gating (the NX-OA/OI/NX-OI line) could run on the production daemon
instead of purpose-built audit daemons, and the tail-exec repair would
cover production pair jobs as well, which today's production Blood daemon
provably lacks (Section 1). The standing cost from OH stands: the Blood
daemon's roughly 1.4x CPU cost against roughly 1/15 the memory, already
accepted for the production switch.

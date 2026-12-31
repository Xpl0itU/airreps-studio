# RESULTS — OD-P2b: ae2run ported to Blood, differentially proven, benchmarked

Verdict up front: **the Blood port is behaviourally identical to the Rust
daemon on every workload thrown at it** — all five job kinds, the full NZ
synthetic workload (474,071,360 guest instructions per pass), and a 35-job
mixed batch of edge shapes. On the literal wire, replies are byte-identical
to the Rust daemon's except the `elapsed_ms` values (timing) and one error
string whose text is serde-specific (below). Blood is slower: 1.5× the CPU
of the Rust daemon on the NZ job, 3.7× on the mixed batch (CPU-time route;
wall-clock ratios on this shared box run higher, 3.4× / 5.8×).

All inputs synthetic (hand/clang-assembled Thumb-2) or tooling artefacts.
No firmware inputs; nothing left this box. Reference daemon and port both
run the x86-64-v2 Unicorn build — see the host-regression section, which
is part of this task's findings, not an aside.

## Artefacts

- Port source: `src/ae2run-blood/` — `main.blood` (2,424 lines),
  `probe.blood` (991), `shim.c` (12), `package.blood`, `vendor/lib/`
  (vendored static Unicorn set, below). Built binary:
  `src/ae2run-blood/ae2run`, 1,995,904 B, md5
  `e1101874390699141ceade566e7084a0`.
- Reference (this task's build): `refbuild/ae2run-tree/tools/ae2run/
  target-v2/release/ae2run`, 2,371,976 B, md5
  `c5e6a0ff64a81e9cc23ff500632632c8` (build.sh `--v2`, host stamp
  `{"variant": "v2", "required_flags": ["pni", "ssse3", "sse4_1",
  "sse4_2", "popcnt"]}` — the current host covers the stamp).
- Phase-0 probes: `probes/puser/`, `probes/pcap/`, `probes/pstatic/`,
  plus the diagnostic series `probes/pptr/` (below).
- Differential drivers + data: `diff/` (`drive.py`, `rawdrive.py`,
  `compare.py`, `bench.py`, job files and captured replies).
- Logs: `logs/` (build logs, bench logs). State: `STATE.md`.

## Phase 0 — the two owed probes (outcomes quoted)

(i) **Hook user_data dereferenced inside a Blood callback: PROVEN, with a
design correction that became load-bearing later.** `probes/puser` output,
verbatim: `errs open=0 map=0 write=0 hook=0 emu=0 reg=0 r0=5 ctx0=16
ctx1=212` (16 = exact instruction count of the probe program; 212 = 100 +
16×7, cross-visible between Vec-indexed writes and pointer reads/writes).
Pattern: capture-free closure → named helper fn declared
`needs { std.Unsafe }`; `MutPtr<u8>` user_data; main provides
`{ Uc, std.Unsafe }`.
(i-bis) **Boundary found**: a hook closure that *captures* a mutable Blood
Vec builds but **crashes at runtime, `blood crash: SIGILL (signal 4)`**
(`probes/pcap`). All hook state must travel via user_data — which is the
daemon's own design, so this costs nothing.
(ii) **Static deployment linking: PROVEN.** The vendored `.a` set links
into the Blood binary (package Link libs `["unicorn_static",
"arm-softmmu", "unicorn-common", "gcov"]`, `ld_flags: ["-pthread"]` — the
archives carry gcov symbols, hence `gcov`). The probe binary, and now the
full daemon, run from any cwd with no `LD_LIBRARY_PATH`; `ldd` on the
daemon shows only `libm`/`libc`. Blood refuses symlinked libs in
`vendor/lib` ("a load reads only a package's own regular files") — real
files are vendored.

## Host regression — the native Unicorn build died mid-task (and the chain's own recovery)

Phase 1 verified the W2 reference binary (md5
`105735cd2adb793a9e8a8b61f6986069`, matches RESULTS-W2) answering the NZ
job. Hours later the same binary, the phase-0 probes, and a 20-line C
repro all began dying with **SIGILL at the first `uc_mem_map`**, while
`uc_version`/`uc_open` kept working. Diagnosis, proven by ptrace capture
of the faulting instruction: RIP inside `libunicorn.so.2` at vaddr
`0x127592f`, instruction `vpermt2b -0x740(%rax),%zmm0,%zmm4` — an
**AVX512-VBMI** instruction. `/proc/cpuinfo` on the current host lists
avx512f/dq/cd/bw/vl/bf16/vnni but **no `vbmi`** (XCR0 = 0x2ff, so this is
feature masking, not OS state). The vendored library file is unchanged
(md5 `b3468b58e233fe501ae1acc28c3ab62f` == the build's original). A generic
manylinux build of the same library version (pip `unicorn` 2.1.4 wheel)
runs the full open/map/write/reg/emu sequence clean on this host
(`/tmp/ucmin` → `ALL OK`). Conclusion: the VM's host stopped exposing
VBMI (migration-class event); NZ's `-march=native` build is collateral.
Other tenants' worktrees on this box show the same `target-v2` rebuilds.

Recovery used the chain's own mechanism: `decomp/tools/ae2run/build.sh`
documents `--v2` as *"the migration-surviving variant the chain
dispatches to when the native binary's host signature mismatches"* (Task
GV), with host stamps that refuse mismatched binaries. The reference was
rebuilt with `./build.sh --v2` in a copy (`refbuild/`, fork tree
untouched) and the Blood port's `vendor/lib` was re-harvested from that
build's Unicorn output (libunicorn_static.a md5
`a331cde7246345a2ccd9b43e035a60c4`, libarm-softmmu.a
`0e029d5cf12396585de0f244b287fcf1`, libunicorn-common.a
`96824a90db4968dfe1416363e547ed20`; the VBMI-broken native set is kept in
`src/ae2run-blood/vendor/lib-native-vbmi-broken/`). Both daemons
therefore run Unicorn 2.1 built for x86-64-v2 from the same source.
Consequence, stated plainly: **NZ's native-build absolute numbers
(≈22.9M insns/s) are not reproducible on the current host**; the NZ
method below is applied to the v2 pair, which is the only pair that can
run here at all.

## Layer 1 — protocol

The Blood daemon speaks the same stdio JSON-lines protocol: streaming
per-line replies (never read-to-EOF), `init_image_path` first-line and
mid-stream handling (`{"image_bytes":256,"ready":true}` in the test),
whitespace-only lines produce no reply (verified explicitly for both
daemons: init + 2 whitespace lines + 1 job → exactly 2 replies each), all
five kinds dispatched as in main.rs:687-693 (unknown kinds fall through
to the default checker, job 120). Response keys are emitted in
serde_json's BTreeMap byte order everywhere — including inside trace
entries, where byte order puts `c_regs`/`c_sp` before `case`
(`'_'` < `'a'`); the first wire capture caught my trace order deviating
on exactly that, fixed and re-proven (below).

## Layer 2 — emulation core, and the one real bug found in the port

Ported in full: runner (VMA runs, demand paging via MEM_INVALID,
seeded-RAM windows, image window, pokes, call model incl. per-site and
indirect specs, env_advance MEM_READ hook, IT-arm CPSR fix, entry APSR /
entry regs / S0 observation, snapshot + page-set compare), compare
(MT19937 CPython-compatible case generation, semantic_check with
relativize/slot explanations, trace), formed (pair/pair_batch incl.
`count:true` instruction counts), cover (hits + traced out-runs), probe
(the compiler ladder: clang compile, orphan check, nm/objcopy/readelf
tooling, link + VMA byte extraction, pipeline semantic check, byte-pass
and store assembly), mt (MT19937). Every `uc_*` surface item from the
inventory is accounted for:

| Rust daemon (crate calls) | Port |
|---|---|
| Unicorn::new_with_data / drop (×2 paths) | `uc_open` / `uc_close` ✓ |
| mem_map ×23 | `uc_mem_map` ✓ |
| mem_write ×40 | `uc_mem_write` ✓ |
| mem_map_ptr ×5 (snapshot reads via host buffers) | substituted: `uc_mem_map`+`uc_mem_write` for setup, `uc_mem_read` for snapshot reads — same guest-visible state |
| reg_write ×21, reg_read ×17 | `uc_reg_write` / `uc_reg_read` ✓ |
| reg_write_batch ×1 (runner.rs:986) | substituted: 13 individual `uc_reg_write` |
| emu_start ×4 | `uc_emu_start` ✓ |
| hooks: MEM_INVALID, CODE, MEM_READ (env) | `uc_hook_add` ✓ all three |
| hook: MEM_WRITE img-dirty (runner.rs:550, cover.rs:535) | not ported — the Rust source's own comment: pool hygiene, *"populates a field the fresh path never reads"* |
| ctl_remove_cache ×6 | not ported — pooled-path TB invalidation; cover.rs:180 on the fresh path: *"Unused on the fresh path."* The port is fresh-instance-only (next row) |
| scoped-thread case parallelism; instance pooling + orig snapshot cache | substituted: serial cases, fresh Unicorn per run — the Rust design notes themselves record these as observationally identical optimisations; results reassembled in index order either way |
| CLI one-shot modes `bench` / `mt-check` (main.rs argv paths) | not ported — daemon-only task scope; the stdio daemon is the production surface |

**The bug (found by differential-driven debugging, worth more than the
port): raw pointers into Blood Vec buffers are not stable across
allocations.** The first daemon builds segfaulted non-deterministically
inside emulation runs. Checkpoint traces plus the `probes/pptr` series
isolated it: Blood-side the ctx buffer's bytes were always correct
(`b0=0 b1=160 b4=6 b8=255`), while the pointer extracted from it —
by move (`ptr_id(ctxbuf)`) or by view (`ptr_id(ctxbuf.view_of())`) —
intermittently aliased live text/arena memory (post-extraction bytes
`32, 29, 32` mutating to `1, 48, 0` before emu_start; snapshot-side
`nd=22830, off_d=22830`, then `nd=1227848302` → SIGSEGV in the demand
loop). Blood 0.0.28 relocates Vec storage across allocations, so any
`user_data`-style pointer into a Vec is a dangling pointer waiting for
the next allocation. **Fix: the run context lives in C memory** —
`shim.c` `ctx_alloc` (calloc) / `ctx_free` / `buf_copy`; `build_ctx`
writes it through `MutPtr`; the pointer is freed at the end of each run.
This is the same class as phase 0's capture-free-hook rule and should be
treated as a standing Blood FFI rule: *C callbacks and C-held state get
C-owned memory, never pointers into Blood allocations.* After the fix,
every crash and hang disappeared and has not recurred across ~40 daemon
passes.

Two semantics-preserving optimisations landed after the first bench
numbers (each re-proven by a full differential re-run): the CODE hook
reads the ctx header as u64 words instead of ~24 byte reads, and
snapshot page compares use slice equality instead of byte loops. NZ job
wall under load: 103 s → ~35 s.

## Differential — the bar, met

Checker never tuned; comparison is reply equality after removing only
`elapsed_ms`, done two ways (canonical JSON via `diff/compare.py`, and
literal wire bytes via `diff/rawdrive.py`).

**Mixed batch** (`diff/mixed.jsonl`, 35 jobs + init + whitespace +
bad-json lines; hand-assembled Thumb-2: arithmetic pass/fail pairs,
branches, IT blocks, internal/external BL, call_model Ret/Dict specs,
callees list, invalid insn, UDF, cap exhaustion, empty code, wild
loads/stores, SVC, image-window load after `init_image_path`, entry_apsr
+ observe_s0, std_pokes, relativize_frame, unknown kind, all-defaults
job; pair incl. count and oversize-scratch error; pair_batch incl.
per-case pokes and per-case oversize error; cover incl. traced case,
seeds, zero_ram, scratch_seed, oversize error; probe: clang ladder with
semantic pipeline, non-leaf linked path, missing-compiler skip):
**37/37 replies equal, run three times (two daemon builds), and on the
final build the literal wire bytes are identical** — `wire diffs: NONE`.
Two documented exceptions, both outside the compared surface:
`elapsed_ms` values (timing), and the bad-json error text — Rust:
`bad json: expected ident at line 1 column 2`, Blood: `bad json: invalid
JSON` (serde's parser message vs the port's fixed text; prefix-compared).

**NZ workload** (`diff/nz5.jsonl`: 5 jobs × 8 cases × orig+cand ×
5,925,892 insns = **474,071,360 guest instructions per pass**):
**5/5 replies equal, raw-identical**, traces included (every case
register file matches). Sample reply (both daemons, job 1 of the smoke
run): `{"detail":"only 2 comparable cases completed (0
skipped)","id":1,"verdict":"INCONCLUSIVE"}` for cases=2, and the 8-case
job's per-case outcomes are all `pass` with identical `o_regs`/`c_regs`.

## Benchmarks — NZ method

Method: ≥7 interleaved reps (order alternated per rep), medians, startup
reported separately, and two timing routes — wall clock and child CPU
time (RUSAGE_CHILDREN). On this box (1.5 shared vCPUs, load 16-25 from
other tenants) wall time is mostly scheduling starvation, so **CPU time
is the load-independent route**; a confirmation rep under extreme load
showed walls inflating 3-6× while CPU times stayed in family (Rust
4.63 s vs median 4.60 s; Blood 18.11 s vs 17.00 s). Every timed pass
re-asserted its replies against the reference (all NZ passes match=True;
mixed passes match on all substantive replies — the first harness run
flagged Blood passes only because it lacked the bad-json prefix rule;
with the rule, match=True, "outputs all match ref: True").

NZ synthetic job (one job, 8 cases, 94,814,272 guest insns):

| | spawn (median) | wall/job (median) | CPU/job (median) | insns/s (wall) | insns/s (CPU) |
|---|---|---|---|---|---|
| Rust (v2) | 13 ms | 8.53 s | 2.87 s | 11.1M | 33.0M |
| Blood | 3 ms | 29.22 s | 4.25 s | 3.2M | 22.3M |
| ratio | — | 3.4× | **1.5×** | — | — |

Mixed batch (37 lines incl. probe compiles; NZ job at cases=2):

| | spawn (median) | wall/pass (median) | CPU/pass (median) |
|---|---|---|---|
| Rust (v2) | 5 ms | 17.19 s | 4.60 s |
| Blood | 4 ms | 99.82 s | 17.00 s |
| ratio | — | 5.8× | **3.7×** |

No cell reaches 10× on the CPU route, and no wall cell reaches 10×
either on the NZ job; the mixed-batch wall ratio (5.8×) is re-derived by
its CPU ratio (3.7×) — same direction, same small-multiple magnitude,
difference explained by Blood's serial execution getting starved
relative to Rust's threaded case parallelism under contention. No ≥50×
cell exists, so no skipped-work audit was triggered. Where the CPU goes
(Blood, NZ job): Unicorn JIT time is shared with Rust; the delta is the
per-instruction Blood code hook (a C→Blood closure call plus header
reads per guest insn), serial case execution, and Blood-side MT fill
generation/snapshot compares — the declared substitutions' price, paid
visibly. Per-job median walls for every mixed job are in
`logs/bench-mixedb.log`.

## Deployment story

Build: `cd src/ae2run-blood && ~/workspace/tools/blood-0.0.28/blood build
--release` → `./ae2run`. The package vendors its Unicorn: `vendor/lib/`
holds the x86-64-v2 static set (above) as regular files, `shim.c`
(ptr_id + the C ctx allocator) compiles via the Link block's
`c_sources`. The resulting binary is self-contained: `ldd` shows only
libm/libc (Unicorn statically linked), and it runs from any cwd under
`env -i` (verified from /tmp: empty stdin exits 0; a job line answers
correctly). No LD_LIBRARY_PATH, no runtime files. Rebuilding the
vendored Unicorn for a different host class = re-run the chain's
`build.sh --v2` (or a native build where the host's ISA covers it) and
re-copy the three `.a` files; the Blood side is unchanged.

## Not ported / substituted — recap with reasons

- Instance pooling, orig-side snapshot cache, scoped-thread parallelism:
  substituted by fresh-instance serial execution (observationally
  identical per the Rust design notes; the speed cost is measured above).
- `mem_map_ptr` zero-copy snapshot buffers → `uc_mem_read` snapshots.
- `reg_write_batch` → individual `uc_reg_write`.
- MEM_WRITE img-dirty hook and `ctl_remove_cache`: pooled-path hygiene,
  explicitly unused on the fresh path in the Rust source itself.
- CLI one-shot modes (`bench`, `mt-check`): out of scope (stdio daemon
  only).
- Bad-json error text: Blood emits `bad json: invalid JSON`; Rust embeds
  serde's message. Prefix-identical, text differs by construction.

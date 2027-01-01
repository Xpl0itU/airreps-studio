# RESULTS-PO — mimalloc evaluation and adoption trial

Task PO, 2027-01-01. Coordinator-assembled from three worker shards: `~/workspace/airreps/po-scratch/SHARD-P0.md` (Phase 0), `SHARD-P1.md` (Phase 1), `SHARD-P2.md` (Phase 2). Worktree `~/workspace/airreps/po-wt`, branch `po-mimalloc`, Phase 1 base origin/main `193fe2378`.

**Headline verdicts:**
- **Host (Phase 1): REJECT — do not adopt mimalloc in the Rust ae2run daemon.** The candidate fails fresh admission, and the benchmark shows it slower on the steady gate workload. Its one consistent win (~9% lower peak RSS) does not carry the case. Detail and the crucial baseline control in §2.
- **Firmware (Phase 2): NOT IMPLEMENTABLE — and not needed.** The ports allocate nothing (0 of 674 files), the idiom standard mandates "core-only, no allocator", and mimalloc's minimum arena alone (8 MiB on 32-bit) is ~10× the target's total RAM (~809 KiB). Full evidence in §3.
- Nothing was deleted; Blood sources, the production pin, the resolver default, the ledger and all packages are untouched; nothing flashed. The production pin switch was NOT performed by this task (it rides with the separate Blood-cleanup operation — and after this verdict there is no mimalloc candidate to switch to).

---

## 1. Phase 0 — source truth on the crate, and the programme's Rust surfaces

### 1.1 The crate: two generations, do not conflate

| | Old crate (purpleprotocol) | Current crate (microsoft) |
|---|---|---|
| Repo | github.com/purpleprotocol/mimalloc_rust | github.com/microsoft/mimalloc, Rust in `contrib/rust/` (branch `main3`) |
| Version | 0.1.52 (raw Cargo.toml, master) | **3.7.3** (docs.rs/crate/mimalloc; `contrib/rust/Cargo.toml` + `contrib/rust/sys/Cargo.toml`, both `version = "3.7.3"`) |
| Bundled C library | mimalloc v3 by default, v2 via `v2` feature; exact C patch version UNKNOWN from sources read | mimalloc C v3.7.3 (2026-12-22); sys constant `MI_MALLOC_VERSION = 30703` |
| Succession | — | "Version 3 of the `mimalloc` and `libmimalloc-sys` crates is maintained in the mimalloc repository and succeeds the 0.1 versions from mimalloc_rust" (docs.rs 3.7.3, "Migrating from mimalloc 0.1") |

Usage (docs.rs, both generations):
```toml
[dependencies]
mimalloc = "3"
```
```rust
use mimalloc::MiMalloc;
#[global_allocator]
static GLOBAL: MiMalloc = MiMalloc;
```

### 1.2 What 3.7.3 provides
- Split: `libmimalloc-sys` "builds and links the C library and has the raw C API"; `mimalloc` is "the global allocator, heaps, and safe helpers (with the raw API re-exported as `mimalloc::sys`)".
- `MiMalloc`: zero-sized unit struct, `unsafe impl GlobalAlloc` forwarding to `mi_malloc`/`mi_zalloc*`/`mi_free*`/`mi_realloc*`. Also `MiMallocExcess`, first-class `Heap`, `Arena` + `ReserveOptions` + `ExternalMemory` (`Arena::reserve_from_os`, `from_static_memory`, `from_external_memory`), free helpers (`collect`, `good_size`, `option_get/set`, `stats_print`/`stats_json`, `version()`).
- Arenas are never removed; minimum size 32 MiB / minimum alignment 256 MiB on 64-bit (64 KiB alignment with `secure`/`secure_checked`).
- `Allocator` trait impls need Rust 1.100+ or the `nightly` feature.

### 1.3 Features (3.7.3, default = none)
`secure` (MI_SECURE=4), `secure_basic` (=1), `secure_checked` (=2; highest wins), `override` (MI_MALLOC_OVERRIDE; overrides malloc/free in the final binary), `debug`, `debug_in_debug`, `local_dynamic_tls` (`-ftls-model=local-dynamic` instead of `initial-exec`; also forced for musl), `no_thp`, `opt_arch`, `mte`/`pac` (aarch64 + Linux/Android/Apple only), `win_direct_tls` (Windows), `profile`, `nightly`. Compat no-ops: `extended`, `arena`, `v2`, `nightly_allocator_api`. No `etw` Cargo feature exists (ETW is a C-library CMake option only). Other C defines can be passed via env `MIMALLOC_DEFINES`.

### 1.4 Platform requirements and build
- OS memory: the C library "uses only safe OS calls (`mmap` and `VirtualAlloc`)" (microsoft/mimalloc readme). TLS: default model `initial-exec` in the sys build.rs; `local_dynamic_tls`/musl switches to `local-dynamic`. Links: Windows `psapi, shell32, user32, advapi32, bcrypt`; 32-bit arm/riscv Linux links `atomic` (or `MIMALLOC_ATOMIC_LIB`). No general libc crate dependency in either Rust manifest; whether the C library needs a hosted libc at runtime beyond those link libs is UNKNOWN from sources read. No explicit supported-target list in the manifests (UNKNOWN).
- Build: **cc, not cmake** — `libmimalloc-sys` build.rs uses `cc = "1.2"`, compiles exactly one translation unit `src/static.c` (unity include), sets defines from features. Source from `MIMALLOC_SRC_DIR`, else the vendored `mimalloc/` dir, else repo root. A C compiler is required. (The standalone C library's own build is CMake; the Rust sys crate does not use it.) Cross-compilation implication (fact): the `cc` crate drives the target C compiler Cargo selects; cross builds need a working target C toolchain and the build.rs's `CARGO_CFG_TARGET_*`-driven defines/TLS model.
- MSRV: `rust-version = "1.65"`, edition 2021 (both 3.7.3 crates). Licence: MIT for both crates and the C library.
- no_std facts (verdict in §3): both 3.7.3 crates declare `#![no_std]` and use only `core::` in the wrapper — but the build still requires a C compiler, links OS libs, sets an OS TLS model, and the C allocator obtains memory from the OS and reserves arenas of at least 32 MiB. No bare-metal/no-OS target support is claimed in any manifest or readme read.

### 1.5 The programme's Rust surfaces (inventory; fork-rewrite main tree at `a0f239b24` unless noted)
- **(a) ae2run Rust daemon** — `decomp/tools/ae2run/`, 5,255 lines (`main.rs` 706, `runner.rs` 1,702, `probe.rs` 1,000, `cover.rs` 747, `compare.rs` 626, `formed.rs` 166, `mt.rs` 308). Deps: `unicorn-engine 2.1` (arch_arm), `serde_json 1`; release opt 3, fat LTO, codegen-units 1, panic=abort. Long-running stdin/stdout JSON-lines daemon driven by `decomp/tools/gl/ae2run_client.py`. Build: `decomp/tools/ae2run/build.sh` (native / `--pgo` / `--v2` portable x86-64-v2 → `target-v2/release/ae2run`); every mode cargo-cleans the package first, verifies the cc wrapper reached the sys build, prints md5, stamps `<binary>.hostsig.json`.
- **Resolver/pin** — `decomp/tools/gl/ae2run_host.py::ensure_binary()`: binary exists, stamp exists, stamp md5 == file md5, stamp ISA flags ⊆ host cpuinfo, md5 admitted in `decomp/tools/ae2run/admitted.json` for the current hostsig. Rust flavour order: native → v2 → on-host rebuild → on-host v2, flock-serialised; total failure raises (Python adjudication is banned). Flavour: `AE2RUN_DAEMON` env, default `"blood"` since Task OH; `AE2RUN_DAEMON=rust` is the deliberate switch to the Rust line. (Phase 1, on origin/main `193fe2378`, found production = the OS-adopted OJ Blood build, md5 `3244bc5e…` — see §2; the fork-rewrite working tree W1 inventoried predates that landing, and W1 records the main-tree pin documents it found, incl. RESULTS-OK's rejection of `3244bc5e` at that time. The two statements are about different tree states and are both recorded as found.)
- **Admission (`gv_admit`)** — `decomp/tools/gl/gv_admit.py`, run by `ae2run_host.admit()` (3600 s timeout; success cached in `admitted.json` by (md5, hostsig); 19 entries at inventory). Two legs, forced fresh, exit 0 admitted / 2 rejected: (1) mini-parity — 8 records × 128 cases, daemon verdict + detail must equal the Python ground truth (`ae2_probe.semantic_check_vma`) on every record; (2) GM fail probe — `tools/gm/formed_failprobe.py`, every comparison MATCH (36 comparisons).
- **(b) Other Rust host tools** (all standalone crates under `decomp/tools/`, edition 2021, opt 3/LTO/CGU 1; no workspace): `xtensa-rs` (7,723 lines; TS Xtensa DSP0 core port, batch CLI, own admitted.json + host wrapper), `fw-opt` (1,014; per-record C-conversion iteration harness), `fw-opt-iw` (1,037; opt-in variant), `size-ledger` (1,173; per-function size accounting), `trace-prof` (915; hot-path ranking). All short/batch CLIs; ae2run is the only daemon. `ctab-tool` is NOT in the main tree (it lives on the pg-tranche/pn-wt line; §2 step 6 compile-checked a scratch copy from pn-wt). Other build tooling is Python; the emulator is TypeScript.
- **(c) Firmware Rust ports** — `decomp/src/rust/`: 673 top-level entries plus `shared/` and `magicpairing/`, ~3.3 MB, NO Cargo.toml — compiled per-record by `decomp/tools/build_segment.py::rust_port_entries()` invoking rustc directly (`--edition 2021 --crate-type lib --emit obj --target thumbv7em-none-eabi`/`eabihf`, `-C target-cpu=cortex-m4`, panic=abort, overflow-checks=off), then audited: exactly one defined text symbol; every undefined symbol must match `ext_<addr>`/`fn_<addr>` shapes; no allocated section besides `.text.<entry>` — failures refused by name. Standing rule, `docs/rust-idiom-standard.md` §0: "One `extern "C"` entry per record, over caller buffers and fixed state blocks, `core`-only, no allocator, built with the recorded configuration". No Cargo dependency mechanism exists in this pipeline at all, so "no new dependencies" is structural as well as ruled.
- x86-64-v2 discipline documentation: lives in `build.sh`'s header/`--v2` mode and `ae2run_host.py`'s `V2_REQUIRED = ["pni", "ssse3", "sse4_1", "sse4_2", "popcnt"]`; no single consolidated in-tree document states it for all host tools (UNKNOWN as a standalone doc).

---

## 2. Phase 1 — host trial: REJECT

Setup followed the standing machinery exactly (RESULTS-OS.md): production daemon = Blood `3244bc5e4d067de62ddc5fd1552c4347` (1,996,480 B; os-wt/oz-wt copies md5-identical); build path `build.sh --v2`; po-wt's `ae2_probe.py` verified byte-identical to os-wt's OS-repaired mirror; the 8 canonical parity-sample candidate sources (untracked in every fresh worktree — the OS-documented gap) were copied byte-identical from fork-rewrite (md5 spot-checked both sides) so `build_sample(2)` returns the canonical 8 addresses. A first gv_admit attempt before that copy failed with `parity sample too small (2)` — discarded, not evidence. Candidate binaries live at non-canonical scratch paths under `po-wt/scratch/`; the resolver default was never pointed at them.

### Step 1 — baseline build (no mimalloc)
`./build.sh --v2`, exit 0. Binary 2,371,976 B, md5 `c5e6a0ff64a81e9cc23ff500632632c8`, sha256 `72235ebab7fef169087ef22888053da5c3f6cb2494c19081afdfa531f50d81c6`; stamp variant v2, hostsig `ce3fd0536697590d`.

### Step 2 — mimalloc build
Cargo resolved exactly mimalloc **3.7.3** (`libmimalloc-sys 3.7.3`). Integration diff in full (38 insertions across 3 files incl. Cargo.lock):
```diff
# Cargo.toml
+mimalloc = "3.7"
# src/main.rs
+// SAFETY: MiMalloc is the documented #[global_allocator] type of the
+// mimalloc crate (docs.rs mimalloc 3.7.3, "Usage"): a zero-sized type
+// whose GlobalAlloc impl forwards to the mimalloc C allocator, which
+// satisfies the GlobalAlloc contract (valid, aligned, non-overlapping
+// allocations; dealloc with the same layout). No other unsafe surface
+// is introduced by this integration; the static is the crate's own
+// intended use, exactly as its documentation prescribes.
+#[global_allocator]
+static GLOBAL: mimalloc::MiMalloc = mimalloc::MiMalloc;
```
Same build path, exit 0. Binary 2,635,864 B, md5 `c773273a09f52bae71c906ef70ee0fa8`, stamp v2 / hostsig `ce3fd0536697590d`. **Size delta: +263,888 B (+11.12%).**

### Step 3 — admission (decisive): REJECTED
`python3 gv_admit.py scratch/mimalloc/ae2run`, exit 2, verbatim:
```
parity 0x0828e88e ok
parity 0x082ba8f8 ok
gv_admit: REJECTED /home/hatch/workspace/airreps/po-wt/scratch/mimalloc/ae2run: parity mismatch at 0x081cb500: py=('FAIL', 'case 1: r0 differs (orig r0=0x0600048B cand r0=0x0000007A)') rs=('PASS', '128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)')
```
Gate stopped at leg 1 record 3; the fail probe was never reached. No workaround attempted; the gate was not weakened.

**Baseline control (same gate, the step-1 baseline binary), exit 2 — the identical rejection**, only the binary path differs:
```
parity 0x0828e88e ok
parity 0x082ba8f8 ok
gv_admit: REJECTED /home/hatch/workspace/airreps/po-wt/scratch/baseline/ae2run: parity mismatch at 0x081cb500: py=('FAIL', 'case 1: r0 differs (orig r0=0x0600048B cand r0=0x0000007A)') rs=('PASS', '128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)')
```
This reproduces RESULTS-OS proof (ii) exactly: under the OS-repaired Python mirror, the tail-blind Rust daemon is rejected at 0x081cb500 with this same text, while the tail-exec Blood daemon is admitted (8/8 parity, fail probe 36/0). **The rejection is the Rust runner's tail abstraction, not the allocator. Mimalloc neither causes it nor fixes it.** Per the task's rule, a daemon that cannot pass fresh admission is not a candidate, full stop — so the candidate is rejected regardless of the cause's address.

### Step 4 — shadow equivalence vs current production daemon
Workload: the standing `gr_bench.py` gate workload (parity-sample records 1–6: `semantic_check_vma_rs` 128 cases + `block_coverage_rs` per record, plus formed-pair adjudication of 0x081cba16; 112 run_case calls), binary pinned per run.

| record | production Blood | mimalloc | baseline |
|---|---|---|---|
| 0x0828e88e | PASS | PASS | PASS |
| 0x082ba8f8 | PASS | PASS | PASS |
| 0x081cb500 | **FAIL** | PASS | PASS |
| 0x081cba16 | PASS | PASS | PASS |
| 0x081cb512 | PASS | PASS | PASS |
| 0x081cbca4 | PASS | PASS | PASS |

- mimalloc vs production: 5/6 verdicts identical; the single divergence is 0x081cb500, the known tail-exec record.
- baseline vs production: 5/6, the identical divergence — it pre-exists mimalloc, word for word.
- **mimalloc vs baseline: 6/6 verdicts identical**, block-coverage tuples identical on all 6 records in every run ((3,0,126), (1,0,128), (3,0,127), (6,1,128), (5,0,127), (5,0,37)). The allocator changes no verdict anywhere.
- Named limit: the OS nz5 / 94-job shadow streams were not re-run — admission had already rejected the candidate and the task's stop rule applies; the gr_bench workload used is a real gate batch (semantic + coverage + formed), not a synthetic toy.

### Step 5 — benchmark: mimalloc vs baseline (same gr_bench workload)
Each side ≥2 runs (mimalloc 3; its run-1 total-wall field was lost to a missing `bc` in the wrapper — fixed, not reconstructed). Peak RSS = daemon VmHWM sampled every 0.2 s by the wrapper, same method all sides.

| metric | mimalloc run 1 | mimalloc run 2 | (mim run 3) | baseline run 1 | baseline run 2 |
|---|---|---|---|---|---|
| steady sem+cov total, records 2–6 (s) | 19.46 | 12.99 | 13.52 | 15.67 | 11.17 |
| sem ms per run | 8.40 | 5.54 | 6.28 | 7.05 | 5.30 |
| formed pair ms/case (112 cases) | 143.84 | 118.83 | 117.52 | 209.31 | 128.21 |
| total wall (s) | — (lost) | 47.28 | 50.61 | 65.84 | 44.78 |
| peak daemon RSS (kB) | 2,054,348 | 2,037,796 | 2,041,440 | 2,256,564 | 2,259,372 |

Direction, plainly:
- **Steady semantic+coverage workload: mimalloc SLOWER in both paired runs** (+24.2% run 1, +16.3% run 2 on the steady total; +19.1% / +4.5% per semantic run). No speedup to claim.
- Formed-pair ms/case: mimalloc faster both runs (−31.3%, −7.3%), but that leg rides through the Python harness and swings with contention (baseline itself swings 209 → 128 ms/case); it does not outweigh the steady result.
- Total wall: split — no direction.
- **Peak RSS: mimalloc consistently ~9% lower** (−202,216 kB run 1; −221,576 kB run 2; ~2.04 GB vs ~2.26 GB). The one consistent win.
- Price of that win: +263,888 B binary (+11.12%) and a new C dependency in the build.

### Step 6 — ctab-tool follow-on signal (compile-check only)
A scratch copy of ctab-tool (from pn-wt; the original untouched) with the same integration passes `cargo check --release`, exit 0, mimalloc 3.7.3 compiled. The one-line integration compiles for the other Rust host tool too — buildability was never the obstacle anywhere; admission and speed were.

### Phase 1 recommendation: REJECT
Three independent grounds, all from the numbers above: (1) the candidate cannot pass fresh admission — the decisive gate — and adoption into a non-admissible daemon is moot (the failure is the Rust runner's tail blindness, which mimalloc neither causes nor fixes; the tail-exec fix is the OJ work, already in production via the Blood daemon this task was forbidden to touch); (2) on the steady gate workload mimalloc is slower, not faster, in both paired runs; (3) its one real win, ~9% peak RSS, does not justify +11% binary size and a new C dependency for a daemon that is not the production daemon. If the Rust daemon ever gains tail-exec and re-enters production consideration, a mimalloc re-trial is cheap and the RSS figure is the reason to run it — the integration is proven buildable and behaviour-identical to baseline (6/6 shadow vs baseline, admission behaviour unchanged).

---

## 3. Phase 2 — firmware feasibility: NOT IMPLEMENTABLE

Sources: the fork-rewrite tree (read-only, untouched); mimalloc upstream cloned read-only to `po-scratch/p2-spike/` (microsoft/mimalloc v3.7.3; purpleprotocol legacy line); docs.rs. **Named unrun leg:** a compiled-size spike for the C library was NOT run — the cloned third-party sources were flagged by an execution-risk check prohibiting building/running their content without the maintainer's approval; per the task's fallback, the library's own size claims are cited as claims. No other leg was substituted silently.

### Q1 — Do the ports allocate at all? NO. Zero demand.
Corpus: `decomp/src/rust` = 674 `.rs` files; 671 carry `#![no_std]`; no `Cargo.toml` anywhere in the tree. Grep over all 674 files, per-pattern file counts: `extern crate alloc` / `use alloc` / `alloc::` = 0/0/0; `Vec<`/`Vec::`/`Vec` = 0; `Box<`/`Box::` = 0; `vec!`, `#[global_allocator]`, `allocator_api`, `GlobalAlloc`, `alloc_zeroed` = 0 each; `heapless`, `mimalloc`, `MiMalloc` = 0 each. `\bString\b` = 1 hit, a comment ("String slot offsets within the record."). `\balloc\b` = 8 hits in 2 files, none of them Rust allocation (a local variable holding a stock extern callee's return; a doc comment about the stock A2DP allocator dispatcher).
Nuance, stated: allocation exists in the *stock firmware being ported* — 5 files named `alloc_*.rs` are ports of stock allocator functions over fixed pools/tables, and ports call the stock allocator only as an `ext_<addr>` callee, like any other stock function. No port allocates through Rust/`alloc`.
Rules: idiom standard §0 (verbatim): "One `extern "C"` entry per record, over caller buffers and fixed state blocks, `core`-only, no allocator, built with the recorded configuration…". The IX table (23 rows: 7 REFUSED / 14 COMPATIBLE / 2 WITH-CARE) contains zero rows mentioning allocation/alloc/Vec/Box/String/collections/heap — allocation is not refused-by-row, it is outside the table entirely, and by the standard's own rule ("A construct with no table row does not enter new code until it has one") it cannot enter new code until probed — with no consumer to probe it for.

### Q2 — What mimalloc requires vs what the target has
From the v3.7.3 sources:
1. **OS page allocation.** The portability contract is `include/mimalloc/prim/prim.h`: a host must implement `_mi_prim_alloc`, `_mi_prim_free`, `_mi_prim_commit`, `_mi_prim_decommit`, `_mi_prim_reset`, `_mi_prim_guard`, `_mi_prim_protect`, `_mi_prim_remap_move`, `_mi_prim_alloc_huge_os_pages`, plus NUMA/clock/process-info/getenv/random/thread functions. `mi_os_mem_config_t` assumes an MMU OS (`has_overcommit`, `has_partial_free`, `has_virtual_reserve`, `has_reset`).
2. **A custom-memory hook exists but has a floor.** `mi_manage_os_memory(...)` (`include/mimalloc.h:376`; Rust `Arena::from_static_memory`/`from_external_memory`). But `src/arena/arena.c:704-705` refuses memory below `MI_ARENA_MIN_SIZE` — **8 MiB on 32-bit** (`include/mimalloc/types.h:593`); the default first reserve is 4× that = 32 MiB on 32-bit (`arena.c:323`).
3. **Geometry.** 32-bit: slice 32 KiB, small page 32 KiB, medium page 256 KiB, large page 1 MiB (`include/mimalloc/config.h`). The readme's stats example shows a 1.0 GiB arena reservation as normal operation; docs.rs describes arenas as "usually 1GiB+".
4. **TLS + threads.** Per-thread heaps ("thread local theaps"); TLS models are Win32 TlsAlloc, pthread keys, or `__thread` initial-exec. The arm32 thread-pointer fast path explicitly excludes M-profile (`__ARM_ARCH_PROFILE == 'M'` carved out of `include/mimalloc/prim/prim-tls.h`), leaving a portable fallback that itself needs a TLS runtime. One documented escape, `MI_TLS_MODEL_FIXED` with a hand-defined `MI_PRIM_THREAD_POINTER()`, is hand work (Q3).
5. **Atomics + libc surface.** C11 `_Atomic` throughout; the internal libc shim is small but the prim layer still needs getenv, stderr output, strong randomness (`_mi_prim_random_buf`), and a clock.

Target (AB1571AM / S865; in-tree `decomp/s865-app-map.md`, proven): CM4 app flash XIP `0x081CA000–0x08367000` (1,691,648 B); CM4 SRAM `0x04000000–0x04030000` = **192 KiB**; second RAM window `0x14200000–~0x1429A300` ≈ **617 KiB**, most already scatter-loaded data/BSS. **Total RAM ≈ 809 KiB, nearly all owned by stock state.** Startup is bare scatter-copy/zero + pre-main; no mmap/VirtualAlloc service exists anywhere in the image; no ThreadX or any RTOS is identified in the held decomp docs (grep over `decomp/` + `docs/`: no hits — RTOS identity UNKNOWN-from-held-evidence; OS page service proven absent).
Per requirement: OS page allocation — **lacks**. Custom static arena — **has the hook, lacks the size** (8 MiB minimum ≈ 10× total RAM, before any code). TLS — **lacks** (no `__thread`/pthread/TLS-slot mechanism on Cortex-M profile). Threads — **unknown/partial** (interrupt + stock scheduler contexts exist; no thread-local storage mechanism in evidence). Atomics — **has** the hardware basis (Cortex-M4 LDREX/STREX; not a blocker by itself). Hosted libc — **lacks** (only `__aeabi_*` RTABI helpers in-image).

### Q3 — Any supported no_std/embedded path? NO. Only a named hand port.
- Rust crate: the legacy shim is `#![no_std]` at the Rust layer only (a `GlobalAlloc` impl forwarding to `mi_*`); the v3 crate lists category `no-std`, but `libmimalloc-sys` compiles the C library with a C compiler + build script for a hosted target. no_std Rust ≠ no-OS C. No feature in either crate addresses bare metal.
- C library: the platform ports in-tree are exactly `src/prim/{unix,windows,wasi,emscripten,osx}/prim.c` — every one an OS/wasm host. CMake options contain no freestanding/embedded/no-libc switch (only `MI_LIBC_MUSL`). No embedded port, guide, or example in readme/docs/doc.
- The only path is porting the OS layer yourself. Named work, from `src/prim/readme.md` + `prim.h`: write a new `src/prim/<target>/prim.c` implementing the full `_mi_prim_*` backend list above, `src/prim/prim-tls.c` under `MI_TLS_MODEL_FIXED` with a hand-defined `MI_PRIM_THREAD_POINTER()`, satisfy the semantics `src/prim/os.c` expects (reserve vs commit, page alignment, page-size config) — and then defeat the geometry: re-tune `MI_ARENA_SLICE_SHIFT`/arena minimums in `include/mimalloc/config.h` below upstream's floor, which is unsupported territory with no upstream evidence it works at KiB scale. That is a new allocator port + validation programme, not an integration.

### Q4 — What integration would even mean here
Placement budget (JV4: `RESULTS-JV4.md` + `placed-a.json` joined to `census-s865.json`): 170 placed records; census span sizes min 4 B, **median 54 B**, mean 125.9 B, p90 134 B, max 5,912 B. Relocated route: 54 caves of 38–104 B (median 62 B, total 3,440 B). Free space is already the binding constraint: 46 validated records unplaced (42 REFUSED-NO-CAVE, 4 cave-too-small); total free fragments at rescue 6,815 B in 181 fragments, largest 118 B.
Footprint against that: mimalloc core is, by its own readme claim, "about 12k LOC" (clone count: 37,650 lines across `src/`+`include/`); even a minimal compiled build is a multi-KiB-to-tens-of-KiB single object (compiled size unmeasured — spike blocked, see the named unrun leg above) plus static state (process struct, page map, theap/TLD structures) plus its arena. Code alone exceeds the largest cave (118 B) by ≥2 orders of magnitude and the median span (54 B) by ≥3; its minimum RAM arena (8 MiB) exceeds total target RAM (~809 KiB) by ~10×. It fits no budget line: not in-span, not relocated, not Tier-2 extension (132 B).
Singleton problem: `#[global_allocator]` is one per linked image, and the crate's usage is exactly one static. Ports are compiled per-record: the chain extracts one entry's `.text` and refuses any undefined symbol that is not an `ext_<addr>`/registered name/self-call, and refuses relocations to other text in the same object. An allocator cannot be per-record (54 copies of a global allocator is a contradiction; its symbols would be refused at adjudication in every record). The only coherent shape would be one allocator instance linked once into the whole segment build — a new segment-level subsystem with its own placement, init-order (it must init before any user, but ports are leaf transcriptions of stock entries with stock init), and contained-entry-guard audit surface — to serve a consumer population of zero (Q1).

### Phase 2 verdict: NOT IMPLEMENTABLE (and not needed)
Exact blockers: (1) zero consumers — the idiom standard forbids allocator use and no port allocates; (2) `MI_ARENA_MIN_SIZE` 8 MiB (32-bit) > all target RAM combined (~809 KiB); (3) no `_mi_prim_*` OS layer exists for a no-MMU, no-mmap target and none is provided upstream; (4) the TLS model has no Cortex-M-profile path; (5) chain refusal rules + singleton semantics bar per-record inclusion. No proof spike was built: Q1–Q3 close the path before a spike could prove anything (and the C-source build was additionally blocked by the execution-risk flag named above).

---

## 4. Adoption recommendation (whole task)

- **Rust ae2run daemon: REJECT mimalloc.** Fails fresh admission (as does the unmodified Rust daemon — the tail-blindness, not the allocator), slower on the steady gate workload in both paired benchmark runs, +11.12% binary size; sole win ~9% peak RSS. The integration itself is proven trivial (one dependency line + the documented static) and behaviour-identical to baseline (6/6 shadow), so a re-trial costs almost nothing **if** the Rust daemon ever gains tail-exec and re-enters production consideration.
- **Other Rust host tools: no adoption work warranted.** The same one-line integration compile-checks clean on ctab-tool, but every other host tool is a short/batch CLI where the daemon's RSS argument does not apply and no measurement was taken; adopting without a measured need would be exactly the addition nobody asked for. Follow-on only if a specific tool shows allocator-bound memory pressure.
- **Firmware: NOT IMPLEMENTABLE** (§3 blockers). No chartered follow-up is proposed; the question is closed with evidence unless the target's memory facts or the ports' allocation behaviour change — neither is on any current horizon.
- **Production pin: untouched by this task**, as chartered. The Blood-cleanup operation proceeds (or not) on its own plan; this task's only input to it is that the Rust daemon it would fall back to is currently non-admissible for a pre-existing, allocator-independent reason (tail blindness vs the repaired mirror) — which the parent should make sure that operation's plan states plainly.

## 5. Boundaries kept and proof legs not run
Kept: nothing deleted; Blood sources untouched; production pin and resolver default untouched; OZ's worktree and the daemon it resolves undisturbed; ledger untouched; no package built; nothing flashed; all candidate binaries at non-canonical scratch paths (`po-wt/scratch/`); Phase 2 tree read-only.
Not run, named: (i) the Phase 2 compiled-size spike for the mimalloc C library — blocked by an execution-risk flag on the cloned third-party sources (maintainer approval would be needed to compile them at all); the library's own size claims were cited as claims instead, and the verdict does not depend on the number (the 8 MiB arena floor alone is decisive). (ii) The Phase 1 nz5/94-job shadow streams — stopped per the task's stop rule after the admission rejection; the gr_bench gate batch was run instead and is reported in full. (iii) Phase 0's full supported-target matrix for the crate — not stated in the sources read; recorded UNKNOWN.

Artefacts: `po-wt/scratch/` (baseline/ + mimalloc/ binaries + stamps, admit-mimalloc.log, admit-baseline.log, bench logs, `po_bench.sh`, ctab-tool-check/); shards in `~/workspace/airreps/po-scratch/` (SHARD-P0.md, SHARD-P1.md, SHARD-P2.md, STATE-PO-COORD.md); Phase 1 state `decomp/cwork/po/STATE-PO.md` on branch `po-mimalloc`.

Token-savers: rtk 17 calls, ctx 6 calls (workers' reported counts: W1 rtk 9/ctx 0, W2 rtk 1/ctx 0, W3 rtk 7/ctx 6; coordinator shell work was small direct exec only. Parent spot-audit over the task window read USAGE OK.)

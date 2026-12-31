# ae2run surface inventory (OD-P2a §1)

Source: `~/workspace/airreps/fork-rewrite/decomp/tools/ae2run/` — src/{main,runner,cover,compare,formed,mt,probe}.rs
5,255 lines Rust in src/ per task brief (wc: main 706, runner 1702, probe 1000, cover 747, compare 626, mt 308, formed 166 = 5,255) + examples/{copybench,cowtest,hookbench,mtbench}.rs.
Cargo.toml: sole deps `unicorn-engine = 2.1 (default-features=false, features=["arch_arm"])` and `serde_json = 1`.
Release profile: opt-level 3, lto fat, codegen-units 1, panic abort. build.sh: CC/CXX wrappers in build-flags/ apply -march=native (or x86-64-v2 for target-v2, or PGO) to the unicorn-engine-sys C core; plain `cargo build --release` yields baseline -O3/-march=x86-64 C core.

## Job protocol (the daemon's IPC — plain stdio, no sockets/mmap/shm)
- main.rs:5: "on stdin, one JSON line per job on stdout".
- main.rs:646-649: `BufReader::new(stdin.lock()).lines()` in, `BufWriter::new(stdout.lock())` out; one response line per job, flushed per job (main.rs:697-698).
- Optional first line `{"init_image_path": "<path>"}` → daemon `std::fs::read`s the firmware image itself, replies `{"ready":true,"image_bytes":N}` (main.rs:652-668); same line accepted mid-stream (main.rs:678-685).
- Dispatch on job `"kind"` (main.rs:687-693): `"cover"`→run_cover_job, `"pair"`→run_pair_job, `"pair_batch"`→run_pair_batch_job, `"probe"`→probe::run_probe_job, anything else→run_job (single VMA run). Bad JSON → `{"error":"bad json: …"}` line, loop continues (main.rs:672-677).
- CLI one-shot modes, not daemon: `ae2run bench <image> <addr>` (main.rs:626-642), `ae2run mt-check <path>` (main.rs:643-645, exits with mt_check code).
- Jobs/results are serde_json `Value` (untyped JSON): fields parsed ad hoc per kind (hex-string addresses via `u32::from_str_radix(...,16)`, main.rs:109-126, 492). No schema/struct types cross the wire.
- No Unix sockets, no TCP, no mmap, no shared memory anywhere in src/ (grep: zero hits for socket/mmap/shm). Probe (e) therefore targets stdio line protocol + pipes only.

## Unicorn surface (via the unicorn-engine Rust crate — ae2run's own code contains NO raw `uc_*` FFI)
Construction:
- `Unicorn::new(Arch::ARM, Mode::THUMB|Mode::MCLASS)` — probe.rs:429.
- `Unicorn::new_with_data(Arch::ARM, Mode::THUMB|Mode::MCLASS, ctx)` — runner.rs:837, runner.rs:1274, cover.rs:302, cover.rs:708. The `Ctx`/`CCtx` user-data struct is mutated from inside hooks via `uc.get_data()/get_data_mut()` — the port must reproduce user-data-carrying instances.
Call counts across src/ (grep): mem_write ×40, mem_map ×23, reg_write ×21, reg_read ×17, mem_read_as* ×8, mem_map_ptr ×5, emu_start ×4, reg_write_batch ×1; plus ctl_remove_cache (runner.rs:951,1093,1115; cover.rs:372,443,456), mem_read_as_vec (runner.rs hook code).
- `emu_start((addr|1) as u64, VMA_SENTINEL as u64, timeout=0, count=cap)` — runner.rs:997-1000, 1342; cover.rs:676 (count 40000); probe.rs:463 (count 20000).
- `mem_map_ptr(addr, size, Prot::ALL, host_ptr)` — runner.rs:120,127,134,136,143: guest regions backed directly by host allocations (zero-copy page pools; runner.rs:51-54 comment "uc_mem_map_ptr (Task GS item 3)"). The backing store is a custom unsafe allocator: runner.rs:68 `alloc_zeroed`, :74/:78 `slice::from_raw_parts{,_mut}`, :90 `dealloc`.
- Registers: RegisterARM::{R0..R12,SP,LR,PC,CPSR,APSR + M-class BASEPRI/PRIMASK etc. reset list} read/written inside hooks and around emu_start.

Hooks registered (all closures capturing nothing — state via get_data_mut()):
- runner.rs:391-429 `add_mem_hook(HookType::MEM_INVALID, 1, 0, …)` — demand paging: on unmapped access, mem_map+mem_write a filled page, returns bool (true=retry). Mutates Ctx demand ledger.
- runner.rs:429 `add_code_hook(1, 0, …)` — per-instruction: IT-block CPSR masking (reg_read/reg_write CPSR inside the hook), instruction counting (`insns += 1`), callee abstraction (reads call model HashMaps, writes R0/PC/LR, mem_writes modelled writes, emu control by PC←LR).
- runner.rs:525 `add_mem_hook(HookType::MEM_READ, 1, 0, …)` (env_advance: mem_read_as_vec + mem_write from inside a read hook).
- runner.rs:550-551 `add_mem_hook(HookType::MEM_WRITE, IMG_WINDOW.0, IMG_WINDOW.0+IMG_WINDOW.1-1, …)` — ranged write tracking.
- cover.rs:535 MEM_WRITE, cover.rs:554 MEM_INVALID, cover.rs:587 code hook (coverage hits/trace in CCtx).
- probe.rs: own Unicorn::new instance + hooks for the semantic-check path.
Hook semantics a port needs: code hook at every instruction (begin=1,end=0 = all), mem hooks with address ranges, invalid-mem hook returning bool, hooks that themselves call mem_map/mem_write/reg_read/reg_write/ctl_remove_cache re-entrantly, and per-instance mutable user data shared with hooks.

## Threading model
- No long-lived worker pool, no channels (mpsc: zero hits). Parallelism = scoped threads per job:
  - mt.rs:238,278 `std::thread::scope` + `s.spawn` — run_indexed (mt.rs:228-256: indexed chunks, results reassembled in index order, `GEN_SERIAL: AtomicBool` mt.rs:202-203 suppresses nesting) and seeded_window_into page-parallel generation (mt.rs:266-308). Worker count: `available_parallelism` capped 4, env `AE2RUN_JOBS_PAR` override (mt.rs:208-221).
  - probe.rs:766-777: Mutex<Vec<TaskOut>> results + Mutex<Option<String>> crash + AtomicUsize next-index + AtomicBool stop, scoped spawns pulling work items.
- Shared state: `std::sync::Mutex<HashMap<…>>` behind `OnceLock` statics — cover.rs:81 CACHE, :91 USE_TICK (+AtomicU64 TICK :92), :137 ZEROS; runner.rs:1662-1694 ORIG_CACHE; `Arc<Vec<u8>>` shared fill buffers passed across workers (compare.rs:354, runner.rs:719+). IMAGE_TAG AtomicU64 runner.rs:1506.

## Counting / bookkeeping
- HashMap<CallKey,u32> call counts, HashSet<u32> hits/callees/it_arms, HashMap<u32,Vec<CallSpec>> call model by_addr/by_site (runner.rs:168-245), per-page demand ledger Vec<(u32,kind)>, instruction counter in Ctx, cover.rs:166-170 calls/hits. BTreeMap<String,BTreeMap<String,Vec<u8>>> candidate store probe.rs:810. All in-process, exact-integer, insertion/iteration only where sorted output is produced downstream in Python.

## File IO / subprocess / timing
- Binary file read: `std::fs::read(image_path)` main.rs:627,656,681 (firmware image, ~1.6 MB class; windows of 12 MB generated, mt.rs comment); probe.rs:96 fs::read, :107 create_dir_all, :280 fs::write (object files).
- probe.rs:56-78,110-118: spawns external compilers via `std::process::Command` (argv built from job config: cc + flags + `-c src -o obj`), captures Output; compiler configs named gcc13/llvm-et/gcc15/clang-sys (probe.rs:941), `nm` symbol reads (:851).
- Timing: `std::time::Instant` only (main.rs:29,141,329,400,465,635; probe.rs:682; runner.rs:1479) — monotonic elapsed for bench/report fields. No wall clock, no sleep.
- Case generation: mt.rs PyRandom = CPython-compatible MT19937 reimplementation in Rust (seed_int/randbytes_into) — pure compute, no IO.

## libunicorn actually linked
- NOT a system library: no libunicorn in /usr/lib, /usr/local/lib or ldconfig. unicorn-engine-sys 2.x builds the bundled Unicorn C core from the crate source with CMake at cargo-build time into `target/release/build/unicorn-engine-sys/<hash>/out/` — verified on this box: `.../087c1cd0ea45bc46/out/build/{libunicorn.a,libunicorn_static.a,libarm-softmmu.a,libunicorn-common.a}`, plus a shared build at `.../out/lib/libunicorn.so.2` and headers at `.../out/include/unicorn/unicorn.h` (`uc_version` at unicorn.h:712; symbol `T uc_version` present in libunicorn_static.a). The daemon binary is statically linked against it. Any Blood port must therefore either link that same built static archive (or a shared build of it) or rebuild Unicorn itself.

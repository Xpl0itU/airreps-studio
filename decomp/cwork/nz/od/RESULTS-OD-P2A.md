# RESULTS-OD-P2A — ae2run capability probes for a Blood port

Worker shard of Task OD phase 2. All probes on **Blood 0.0.28**. Synthetic inputs only; no firmware bytes read or executed (the one real binary artefact touched is the programme's own built `libunicorn.so.2`, linked and called, exactly as the brief's probe (b) requires).

## 0. Blood 0.0.28 — verified and installed

- Release record: github.com/anomalyco/blood/releases/tag/v0.0.28, "Blood 0.0.28", published 2026-12-30 (browser search result 0, corroborated by gitnova.dev + ossradar.net trackers).
- Downloaded `blood-0.0.28-linux-x86_64.tar.gz` + `SHA256SUMS.txt` from that release (copies in `dl/`):
  - computed: `6722f48ec0407017595c0539682077132385607710f1657e3766884a6483365b`
  - SHA256SUMS.txt: `6722f48ec0407017595c0539682077132385607710f1657e3766884a6483365b  blood-0.0.28-linux-x86_64.tar.gz` — MATCH.
- Installed to `~/workspace/tools/blood-0.0.28/` (0.0.27 at `~/workspace/tools/blood` untouched). `blood --version` → `blood 0.0.28 (#de7e0ab5, store vintage #b6a0044a)`.
- Install quirk (recorded for sibling shards): the extraction is group-writable under this workspace's setgid dirs, and Blood refuses it — `error: cannot open installed guide directory …: untrusted owner or group/other-writable permissions`. Fix applied: `chmod -R go-w ~/workspace/tools/blood-0.0.28`. After that `blood guide list/ffi/concurrency/std/perf` all work (copies in `logs/guide-*.txt`).
- Note: sibling shard p1b's `dl/blood-0.0.28-linux-x86_64.tar.gz` is a truncated download (sha256 `fbeb0b3e…`, tar EOF error) — do not use it; p2a's `dl/` copy is the verified one.

## 1. Surface inventory

Full inventory with file:line citations: **INVENTORY.md** (same directory). Headlines:

- **Job protocol = plain stdio JSON lines.** stdin `BufReader.lines()`, one JSON line per job, one response line per job on stdout, flushed per job (main.rs:646-698). Optional `init_image_path` line loads the firmware image by path (main.rs:652-685). Dispatch on `"kind"`: cover/pair/pair_batch/probe/default (main.rs:687-693). Jobs are untyped serde_json `Value`. **No sockets, no mmap, no shared memory, no channels anywhere in the daemon** — probe (e) therefore targets stdio/pipes only.
- **Unicorn surface is the unicorn-engine Rust crate 2.1, not raw `uc_*`** in ae2run's own code: `Unicorn::new` / `new_with_data(Arch::ARM, Mode::THUMB|MCLASS, ctx)` (runner.rs:837,1274; cover.rs:302,708; probe.rs:429); mem_write ×40, mem_map ×23, reg_write ×21, reg_read ×17, mem_read_as* ×8, mem_map_ptr ×5, emu_start ×4, reg_write_batch ×1, ctl_remove_cache (runner.rs:951,1093,1115; cover.rs:372,443,456). emu_start(addr|1, VMA_SENTINEL, timeout 0, count=cap).
- **Hooks (the hard surface):** code hook (1,0) per instruction; MEM_INVALID hook returning bool that itself mem_maps+mem_writes (demand paging, runner.rs:391); MEM_READ hook (runner.rs:525); ranged MEM_WRITE hook (runner.rs:550); cover.rs:535/554/587 equivalents. All hooks mutate per-instance user data (`Unicorn<Ctx>`, `get_data_mut()`) and call engine APIs re-entrantly (reg_read/reg_write CPSR inside the code hook).
- **Zero-copy:** `mem_map_ptr` backs guest regions with host allocations from a custom unsafe allocator (runner.rs:51-143, 68-90).
- **Threading:** no pool, no mpsc. Scoped threads per job — mt.rs:238,278 (`thread::scope`/`spawn`, indexed chunks, results in index order, `GEN_SERIAL: AtomicBool`), probe.rs:766-777 (Mutex results + AtomicUsize work index). Shared caches: `OnceLock<Mutex<HashMap>>` statics (cover.rs:81,91,137; runner.rs:1662-1694), `Arc<Vec<u8>>` fills, AtomicU64 counters.
- **Bookkeeping:** HashMap<CallKey,u32>, HashSet<u32>, HashMap<u32,Vec<CallSpec>>, demand-page ledger, instruction counter (runner.rs:168-245; cover.rs:166-170); BTreeMap store (probe.rs:810).
- **File IO / subprocess / timing:** `fs::read` of the image (main.rs:627,656,681), fs::write of objects (probe.rs:280), `process::Command` spawning compilers with captured output (probe.rs:56-118; configs gcc13/llvm-et/gcc15/clang-sys), `Instant` monotonic timing only. Case generation is a pure-compute CPython MT19937 clone (mt.rs).
- **libunicorn linked:** none system-wide (nothing in ldconfig). unicorn-engine-sys builds the bundled C core at cargo time; verified on this box at `decomp/tools/ae2run/target/release/build/unicorn-engine-sys/087c1cd0ea45bc46/out/` — `build/{libunicorn.a, libunicorn_static.a, libarm-softmmu.a, libunicorn-common.a}`, shared `lib/libunicorn.so.2`, headers `include/unicorn/unicorn.h`. This Unicorn exports generic `uc_ctl` only (no `uc_ctl_remove_cache` symbol — the Rust crate wraps `uc_ctl`; ControlType::TB_REMOVE_CACHE = 9, IO_WRITE = 1<<30, both read out of the generated bindings.rs / crate source).

## 2. Probes (all in `probes/<name>/`, sources + `logs/*-{build,run}.log`)

Build pattern per package: `blood build --release` in the package dir → binary named after the package. FFI packages carry `ffi: Ffi { symbols: […], linux: Link { libs: […], lib_dirs: ["vendor/lib"] } }` in package.blood and `provide { <ExternService> }` in main (the compiler refuses an extern service in the entry's `needs` — first pa build log shows the refusal and its hint).

### (a) extern "C" into a trivial local .so — PROVEN
`probes/pa/`: C `int add42(int)` → `libtrivial.so` in vendor/lib; Blood `extern service Triv { fn add42(x: i32) -> i32 = "add42" }`.
Run output, verbatim (`logs/pa-run.log`):
```
add42(0)=42
```

### (b) extern "C" into the real libunicorn — PROVEN
`probes/pb/`: links the daemon's own built `libunicorn.so.2` (copied into vendor/lib); `uc_version(mut major, mut minor)` — scalar out-params via Blood `mut` params.
Run output, verbatim (`logs/pb-run.log`):
```
uc_version combined=33621247 major=2 minor=1
```
Unicorn 2.1, matching the crate version ae2run builds against.

### (c) Blood function as a C callback, actually invoked by C — PROVEN (3 variants)
`probes/pc/`: C stub stores and calls the pointer. Blood fn passed as a plain `fn(i32) -> i32` parameter of an extern op.
```
call_cb(bump,41)=42 call_saved(41)=42
```
Direct call and stored-pointer call (separate C invocations) both reach the Blood fn.
`probes/pc2/`: capturing closure, parameter written in the `(i32) -> i32` form:
```
capturing closure via C: 141
```
(41 + captured 100 — captures survive the C round-trip.)
`probes/pc3/`: callback that itself calls back through the FFI (re-entrancy):
```
reentrant callback result=41
```
(40 + `inc_counter()` called from inside the callback while C was inside `call_cb2`.)

### (c+) The gate probe: a real Unicorn code hook — PROVEN
`probes/puc/`: full engine leg against the real libunicorn — uc_open(ARM, THUMB|MCLASS=48), mem_map, mem_write of an 8-byte Thumb loop (counted to 5), `uc_hook_add` UC_HOOK_CODE with a Blood closure that re-enters the FFI (`inc_counter`) on every instruction, emu_start, reg_read R0 (id 66), uc_close.
Run output, verbatim (`logs/puc-run.log`):
```
errs open=0 map=0 write=0 hook=0 emu=0 reg=0 r0=5 hook_count=16
```
Every uc_err = 0; R0 = 5 as programmed; hook_count = 16 = the exact instruction count of the program (1 + 5×3) — the code hook fired per instruction, during emulation, and its FFI re-entry worked.
`probes/puc2/`: MEM_INVALID demand-paging — ae2run's core pattern. Guest loads from an unmapped page; the Blood hook (bool-returning, type 0x70) itself calls uc_mem_map + uc_mem_write re-entrantly and returns true.
```
errs open=0 map=0 write=0 hook=0 emu=0 reg=0 r0=2880154539 invalid_hook_fires=1
```
R0 = 2880154539 = 0xABABABAB, the hook's fill — fired exactly once, retry succeeded.
`probes/pj/`: `uc_mem_map_ptr` zero-copy + `uc_ctl`. Guest stores 0x11223344 into a host-backed region; Blood reads its own buffer afterwards; TB-cache removal via the variadic `uc_ctl` declared at fixed arity (control = 1073741833 = 9 | 1<<30).
```
errs open=0 map=0 write=0 map_ptr=0 emu=0 ctl_rm_cache=0 backing[0..4]=68,51,34,17
```
backing bytes 68,51,34,17 = 0x44,0x33,0x22,0x11 — the guest's store, visible in Blood memory with no copy.

**BOUNDARY found inside (c+)** (`probes/puc0/`, logs/puc0-run.log): passing `std.ffi.Ptr.null()` as the hook's user_data argument traps before the call —
```
blood trap: assertion_failed in puc0:puc0.main at main.blood:24
```
Blood refuses a NULL `Ptr` on FFI entry. Workaround proven in puc: type pointer params as `std.ffi.MutPtr<u8>` (the engine pointer itself is carried that way, starting from `MutPtr.null()` as an out-param). This is a naming/typing rule for the port, not a blocker.

Also recorded: a first pj build failed at link with `ld.lld: error: undefined symbol: uc_ctl_remove_cache` (logs/pj-build.log, first attempt since overwritten — the error text is quoted here from that run) because this Unicorn build exports only `uc_ctl`; the fixed-arity declaration above is the working form.

### (d) Threads + shared mutable state — PROVEN
`probes/pd/`: PoolTasks; `par_map` (ae2run's `run_indexed` analogue); 4 scoped forks × 250 increments against a `Shared<Mutex<u64>>` and a `Shared<Atomic<u64>>`.
```
par_map_sum=328350 mutex=1000 atomic=1000 width=4
```
328350 = Σ i² for i in 0..100 (order-preserving map, exact); mutex and atomic both exactly 1000 (no lost updates); width=4 = real OS threads.
Porting notes proven by failed first attempts (logs/pd-build.log history in RESULTS narrative): a bare `Mutex` is linear and cannot cross a `fork` — shared state must be `std.sync.Shared.new_mutex/new_atomic`, shares must be created inside the fork and released (`release_mutex/release_atomic`), and `fork` handles are linear `Task`s that must be collected and joined. All mechanical, all satisfiable.

### (e) The daemon's actual IPC: stdio lines — PROVEN
Inventory found stdio only (no sockets/mmap/shm in ae2run). `probes/pe/`: reads stdin to EOF, answers one JSON line per input line.
Input: `{"kind":"pair","addr":"0x1000"}` / `{"kind":"cover"}` →
```
{"job":1,"len":31}
{"job":2,"len":16}
```
Line lengths exact. (Stdio is chunk-read via `std.sys.Stdio.read_in`; line framing is the program's own buffer work, same split of labour as Rust's BufReader.)

### (f) Binary file IO at daemon scale — PROVEN
`probes/pf/`: builds a 4 MiB pattern buffer, `std.sys.Fs.write`, `Fs.read` back, FNV-1a checksum over the whole buffer both sides.
```
bytes=4194304 checksum_match=true checksum=17377177457763704544
```
File on disk is exactly 4,194,304 B (ls in the run log session). Multi-MB byte buffers and binary IO are unremarkable.

### (g) Monotonic clock — PROVEN
`probes/pg/`: `std.perf.now_ns()` around a 20M-iteration loop.
```
elapsed_ns=304885141 monotonic=true acc=10000000
```
Positive elapsed, non-decreasing successive reads. (`Instant`-style elapsed reporting is all ae2run needs.)

### Extra legs the inventory required
- **Dynamic JSON** (the daemon's wire format is untyped Value) — `probes/pi/`: `std.json.Value.parse/get/encode`, field extraction:
  ```
  kind=pair n=3 resp={"ok":true}
  ```
  Note: `std.json.Number` is a text wrapper; numeric fields need `std.num.parse_*` on `.text` (done in the probe). PROVEN.
- **Subprocess spawn with captured output** (probe.rs spawns compilers) — `probes/ph/`: `std.sys.Process.run(std.sys.command("/bin/echo") …)`:
  ```
  child_stdout=hello-from-subprocess
  ```
  PROVEN.

## 3. Per-capability verdicts

| Capability (inventory source) | Verdict | Evidence |
|---|---|---|
| extern "C" call, trivial .so (a) | PROVEN | pa: `add42(0)=42` |
| extern "C" call, real libunicorn (b) | PROVEN | pb: uc_version → 2.1, out-params work |
| Blood fn as C callback (c) | PROVEN | pc 42/42; pc2 capturing closure 141; pc3 re-entrant 41 |
| Unicorn code hook per-instruction + FFI re-entry | PROVEN | puc: hook_count=16 exact, all errs 0 |
| MEM_INVALID hook, hook maps/writes, bool retry | PROVEN | puc2: 1 fire, 0xABABABAB read back |
| uc_mem_map_ptr host-backed guest memory | PROVEN | pj: guest store visible in Blood buffer |
| uc_ctl (variadic; TB_REMOVE_CACHE) | PROVEN | pj: fixed-arity decl, err 0 |
| NULL `Ptr` argument | BOUNDARY (worked around) | puc0 trap assertion_failed; use MutPtr |
| Threads: scoped forks, par_map (d) | PROVEN | pd: exact sums, width=4 |
| Shared Mutex/Atomic across threads (d) | PROVEN | pd: 1000/1000 via Shared wrappers |
| Stdio line protocol (e) | PROVEN | pe: per-line JSON answers, exact lengths |
| Binary file IO, 4 MiB buffers (f) | PROVEN | pf: checksum match, exact size |
| Monotonic timing (g) | PROVEN | pg: now_ns elapsed + monotonic |
| Dynamic JSON (protocol layer) | PROVEN | pi: parse/get/encode |
| Subprocess + captured output | PROVEN | ph: child stdout captured |

No capability is declared impossible; the only failing probe is the NULL-Ptr variant, and its workaround is proven in the same family (puc).

## 4. Portability map for ae2run (for OD-P2b)

- **Job protocol layer — CLEARED.** Stdio lines (pe), dynamic JSON (pi), image file read (pf), subprocess compilers (ph), Instant-style timing (pg). Nothing in this layer needs sockets/mmap (the daemon has none).
- **Counting / bookkeeping layer — CLEARED.** std Map/Set + the pd-proven Shared<Mutex>/Shared<Atomic> + par_map/scoped-fork pattern cover HashMap/HashSet counts, OnceLock-style caches (as Shared state built at startup), demand ledgers and indexed parallel case runs. The MT19937 case generator is pure compute of the kind NZ already ported. Linear-type discipline (Shared shares released, Task handles joined) is the one style cost; it is mechanical.
- **Emulation core layer — CLEARED at the FFI level.** puc/puc2/pj exercise, against the real libunicorn 2.1 the daemon links: open, mem_map, mem_map_ptr, mem_write, hook_add for CODE and MEM_INVALID hooks with re-entrant engine calls from inside hooks, emu_start, reg_read, uc_ctl cache removal, close. Two named design risks remain for P2b's first day (neither is a failing probe; both are unprobed sub-legs, stated plainly):
  1. **Hook user-data state.** ae2run's hooks mutate a rich per-instance Ctx through `get_data_mut()`. The probes carried hook state via FFI-side counters and the engine pointer, not by dereferencing the user_data pointer inside a Blood callback. Blood's route for that is `std.ffi.MutPtr` read/write under a `std.Unsafe` provide (guide ffi.md) — plausible, documented, **not probed here**. P2b should probe it first; fallback if it fights back: keep Ctx in a C-side struct allocated by a small C shim, or in Blood state reached through FFI accessor calls (pc3/puc prove that path works, at a call per access).
  2. **Deployment linking.** Blood's Linux rpath is restricted to system dirs and `$ORIGIN` is refused (guide ffi.md), so a Blood ae2run binary linking the shared libunicorn needs LD_LIBRARY_PATH, a system lib dir, or a static link. All probes ran with `LD_LIBRARY_PATH=<pkg>/vendor/lib`. The static route (vendor the `.a` set: libunicorn_static + libarm-softmmu + libunicorn-common) is unprobed.
- Overall: **no layer is blocked by a failing probe.** The port's centre of gravity is exactly where the Rust original's is — hook state management — and Blood's answer to it is the one sub-leg still owed a probe.

## 5. Friction / observations
- Box load was high throughout (load avg ~19-25, sibling shards + builds); several `blood build --release` runs took 1-3 min wall. No timing claims are made from probe builds.
- `blood guide`/`map` require running inside a package dir (map) and a non-group-writable install tree (guide) — both hit and fixed/recorded above.
- NZ's synthetic workload shape (for P2b benchmarks, from RESULTS-W2 §ae2run + `nz-scratch/w2/synth_loop.s`): 18-byte Thumb-2 function, 3-instruction loop × 1,975,296 iterations, 5,925,892 insns/run by construction; NZ daemon figure 474,071,360 guest insns at ≈22.9M insns/s end-to-end. Not re-run here — P2a is capability, not speed.

Artefacts: `INVENTORY.md`, `probes/{pa,pb,pc,pc2,pc3,puc,puc0,puc2,pd,pe,pf,pg,ph,pi,pj}/` (sources, C stubs, built binaries, vendor libs), `logs/` (guide dumps + per-probe build/run logs), `dl/` (verified 0.0.28 tar + SHA256SUMS), `STATE.md`.

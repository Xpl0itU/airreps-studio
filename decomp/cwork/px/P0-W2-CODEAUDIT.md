# Task PX Phase 0 W2 — ae2run code audit (allocations)

Source only, no runs. Files: `decomp/tools/ae2run/src/{main,runner,formed,cover,compare,probe,mt}.rs`,
`decomp/tools/gl/ae2run_{client,host,formed,cover,probe}.py`, `decomp/tools/ae2run/Cargo.toml`.
Correction to brief premise: resident image file is 2,715,648 B = 2.59 MiB
(`~/workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw`, `cprobe.py:54`);
16 MiB is the guest image *window*, not the file. Segment/code blobs per job are small
(record-sized); the big per-job bytes are RAM fills (12.02 MiB) and scratch (64 KiB).

## 1. Process model

- Daemon, not per-job: JSON lines on stdin, one reply line per job, loop for process
  lifetime. `main.rs:629-706` (`main`, `handle` closure `main.rs:668`); kinds dispatched
  `main.rs:686-692`: default=semantic (`run_job`), `cover`, `pair`, `pair_batch`, `probe`.
  Subcommands `bench`/`mt-check` exit (`main.rs:632-648`).
- Resident state across jobs:
  - Image: `main.rs:657` `image: Vec<u8>`, loaded once from `init_image_path`
    (`main.rs:658-665`, re-load replaces it `main.rs:679-685`), passed by `&[u8]` to every job.
    2.59 MiB, daemon lifetime. `runner::set_image_tag` = FNV hash only (`runner.rs:1699-1705`).
  - Pooled Unicorn instances, **thread-local**: `runner.rs:1220-1222`
    `VMA_POOLS: RefCell<[Option<VmaPool>; 2]>` (slot 0 plain, slot 1 env-advance,
    `runner.rs:1244`); `cover.rs:466-468` `COV_POOL: RefCell<Option<CovPool>>`.
    Per worker thread ⇒ multiplied by parallelism (§4). Pool build: `runner.rs:910`
    `build_vma_pool`, `cover.rs:288` `build_cov_pool`. Recycle: dirty after Fault /
    pool failure / **8192 runs** (`runner.rs:1214-1217`, `cover.rs:460-463`), or image-tag change.
  - `wincache` seeded-fill cache, process-global (§6 #1). `ORIG_CACHE`, process-global (§6 #2).
  - Probe job: no pool; fresh Unicorn per pipeline run (`probe.rs:429`), compiler
    subprocesses per ladder task (`probe.rs:56-72`).
- Fresh fallback: `AE2RUN_POOL=0` or pool failure ⇒ one Unicorn per run, dropped at end
  (`runner.rs:1330+` `run_vma_fresh`, `cover.rs:690+` `run_cov_fresh`). Pooling default ON
  (`runner.rs:894-897`).
- Freed at job end (pooled path): demand/extra pages unmapped (`runner.rs:1191-1207`),
  dirty image pages restored + `ctl_remove_cache` (`runner.rs:1181-1190`), RAM dirty pages
  restored from snapshot diff (`runner.rs:1155-1173`), Ctx vectors `take`n/cleared per run
  (`runner.rs:986-1005`). **Not freed**: pool instances + their maps + `PoolBufs`,
  wincache fills, `ORIG_CACHE` entries, Unicorn TB cache (except removed ranges, §3),
  allocator arenas (no `malloc_trim`/jemalloc anywhere; stock glibc allocator).
  Per-job transients (job `String`, `serde_json::Value`, decoded `Vec`s, `Snap`s) drop at
  reply, but RSS stays at high-water mark.

## 2. Memory maps

Constants: `runner.rs:27-29` `IMG_WINDOW=(0x0800_0000, 0x100_0000)` 16 MiB;
`RAM_WINDOWS=[(0,0x4000) 16 KiB, (0x0400_0000,0x80_0000) 8 MiB, (0x1400_0000,0x40_0000) 4 MiB]`;
`runner.rs:44-46` stack `0x2000_0000`, scratch `0x3000_0000`, sentinel `0x7000_0000`, `PAGE=0x1000`.

Per VMA/cover instance, largest-first (`runner.rs:34-43`, issue #2523):

| call | addr | size | perms | backing |
|---|---|---|---|---|
| `mem_map` `runner.rs:933` / `cover.rs:304` | 0x0800_0000 | 16 MiB | ALL | Unicorn/QEMU RAM, API-mapped; image written in (`mem_write FLASH_OF_RAW0`, `runner.rs:944`) |
| `mem_map_ptr` `runner.rs:120-127` (win1) | 0x0400_0000 | 8 MiB | ALL | host `AlignedBuf` (pool-owned) |
| `mem_map_ptr` `runner.rs:127-133` (win2) | 0x1400_0000 | 4 MiB | ALL | host `AlignedBuf` |
| `mem_map_ptr` `runner.rs:134` | 0x2000_0000 | 64 KiB | ALL | host `AlignedBuf` stack |
| `mem_map_ptr` `runner.rs:136-141` | 0x3000_0000 | 64 KiB | ALL | host `AlignedBuf` scratch |
| `mem_map_ptr` `runner.rs:143-149` (win0) | 0x0000_0000 | 16 KiB | ALL | host `AlignedBuf` |
| `mem_map` `runner.rs:940` / `cover.rs:309` | 0x7000_0000 | 4 KiB | ALL | Unicorn/QEMU RAM, stub page |

Mapped span/instance = 16+8+4+0.0625+0.0625+0.0156+0.0039 = **28.14 MiB** (VSZ, not RSS:
QEMU RAM faults in as touched; image window only has 2.59 MiB written at build, grows as
overlay/demand/dirty pages are touched over pool life).
Fresh path: same set, all API `mem_map` (`runner.rs:1381-1396`, `cover.rs:718-728`) —
no `mem_map_ptr`. Extra per-run: entry-regs page 4 KiB (`runner.rs:1068`, fresh `1453`),
demand pages 4 KiB each from MEM_INVALID hook (`runner.rs:480`, `cover.rs:515,573`),
poke-fallback pages (`runner.rs:762`). Probe pipeline: 3× `mem_map` 64 KiB at
0x1000_0000/0x2000_0000/0x3000_0000 (`probe.rs:432-434`), fresh per run, no sentinel map
(sentinel is address 0xFFF0 inside unmapped page 0 — return by PC compare).

Image/segment copies per job (2.59 MiB file):
- Daemon resident: 1 (`main.rs:657`).
- Pooled VMA pool, retained: **2 more per pool** — `Ctx.image: image.to_vec()`
  (`runner.rs:923`) + `VmaPool.image: image.to_vec()` (`runner.rs:948`). Cover pool: 1
  (`cover.rs:317`, CCtx holds none). Per thread retained in pools: 2 VMA pools×2 + 1 cover×1
  = 5 copies = 12.95 MiB, + guest image-window contents inside each Unicorn (2.59 MiB written
  of 16 MiB map) ×3 pools.
- Fresh run: 1 transient `Ctx.image: image.to_vec()` per run (`runner.rs:1362`), × up to
  4 concurrent worker threads.
- No `fs::read`/mmap of image inside jobs; no file mapping anywhere (`std::fs::read`
  only at init `main.rs:661,681` and `mt-check`/`bench`). Fills are generated, not read (§6 #1).
- Formed/semantic: orig/cand are job hex, decoded once per job (`main.rs:37-48,330,425`),
  not per case. No formed-variant image copies; both sides run against the same resident image.

## 3. Unicorn configuration

- Crate: `Cargo.toml:11` `unicorn-engine = { version="2.1", default-features=false,
  features=["arch_arm"] }`; lockfile resolves **2.1.5**. Mode `THUMB|MCLASS` everywhere
  (`runner.rs:931`, `cover.rs:302`, probe plain `Unicorn::new` `probe.rs:429`).
- ctl: **only `ctl_remove_cache`** — overlay range (`runner.rs:1046`, `cover.rs:372`),
  each dirty/host image page (`runner.rs:1188`, `cover.rs:443`), sentinel (`runner.rs:1210`,
  `cover.rs:456`). Verified by grep: no `ctl_set_tb_cache_size`, no `ctl_request_cache`,
  no page-size ctl, no timeout ctl ⇒ QEMU TB cache is Unicorn default, per instance,
  retained across pooled runs except the removed ranges above; TBs for tail-exec /
  demand / stub pages are never explicitly evicted.
- `emu_start(begin, until=sentinel, timeout=0, count=cap)`: pooled `runner.rs:1092-1097`,
  fresh `runner.rs:1438`; cap default 40000 (`main.rs:262,472`), timeout 0 = none.
  Cover hardcodes count 40000 (`cover.rs:676`); probe pipeline 20000 (`probe.rs:463`).
- Hooks — **code hooks, no block hooks** (grep: zero `add_block_hook`):
  - runner `install_vma_hooks` (`runner.rs:451`): MEM_INVALID demand-fill (`:453`),
    **CODE hook range 1..0 = every instruction** (`:491`), MEM_READ only if env model
    (`:618`), MEM_WRITE ranged to image window only (`:643-650`). Code hook retains no
    trace: only `prev`, counters, `insns: u64` if `count` (`runner.rs:283-289`).
  - cover `install_cov_hooks` (`cover.rs:533`): MEM_INVALID (`:535`), MEM_WRITE image
    window (`:554`), **CODE hook 1..0** (`:587`) — inserts every in-span PC into
    `hits: HashSet<u32>` (`cover.rs:593`) and **pushes `(addr,lr,pc,sp)` 16 B to
    `out_trace: Vec` on every out-of-span firing** (`cover.rs:654-658`), even for
    non-traced jobs (taken/discarded in `cov_tail`, `cover.rs:678-679`).
  - probe pipeline: no hooks at all.

## 4. Per-job allocations scaling with execution / input

- RAM fills: 12.02 MiB generated per distinct `(case,zero_ram)` — `seeded_window`
  (`mt.rs:235-239`, alloc per window) via wincache (§6 #1). Per run, fills are `Arc`
  clones only (`runner.rs:967-973`); pooled copy-in 12.02 MiB memcpy only on key change
  (`runner.rs:1010-1018`); fresh path `mem_write`s all 12.02 MiB every run (`runner.rs:1410-1423`).
- Scratch: 64 KiB per case — generated (`compare.rs:256-267`, `cover.rs:216-231`),
  hex-carried for pair/pair_batch/cover-with-scratch (`main.rs:159-175,351`), or
  seed-derived in-daemon for cover (`main.rs:176-177`).
- `Snap` per run (`runner.rs:229-247`): scratch 64 KiB `to_vec` + stack 16 KiB `to_vec`
  (`runner.rs:1525-1536`) + one 4 KiB `Vec` per differing RAM page + per demand page.
  Semantic job keeps **all cases' outcomes alive simultaneously**: `compare.rs:387-412`
  `run_indexed` over `opts.cases` (default 32) ⇒ 32 cases × (orig+cand Snap) ≈
  64 × ≥80 KiB ≈ ≥5.1 MiB + `inputs` 32×64 KiB = 2 MiB, before the replay loop clones
  Snaps again (`compare.rs:415,439` `s.clone()`).
- Diff paths materialise full windows: `compare.rs:47-59` `win_bytes` = 12.02 MiB per
  Snap; `mem_entries` (`compare.rs:65-75`) clones scratch + 3 full windows ≈ 12.1 MiB per
  call, called repeatedly on FAIL/frame-relativize/trace paths (`compare.rs:79,135-136,336-337,507-518`).
  Transient, but × parallel workers.
- Unbounded-during-a-run Vecs (bounded only by the instruction cap):
  cover `out_trace` ≤ cap 40000 × 16 B = 640 KiB/case; runner `demand` Vec + `host_img`/
  `img_dirty` Vecs with linear `contains` dedup (`runner.rs:296-314,659-665`) ≤ 4096
  image pages + demand pages; cover `hits` ≤ span size/2 entries; `calls: HashMap`
  ≤ call-model size. No Vec grows past one run except caches in §6.
- Serialisation: reply is one `json!` Value + line (`main.rs:696-697`); semantic replies
  small unless `trace` (per-case regs/keys, `main.rs:559-579`). Probe reply is the fat
  one: `cand_store` hex for **every compiler×opt candidate** retained in a `BTreeMap`
  then hex-encoded again (`probe.rs:848-859,925-935`) — 2× candidate bytes as hex
  strings (4× bytes total in memory: bytes + hex), small for record-sized code.
- Parallelism multiplier: `mt.rs:208-218` `jobs_par()` = `AE2RUN_JOBS_PAR` or
  `available_parallelism` capped 4; `run_indexed` (`mt.rs:226`) spawns scoped threads.
  **Pools, PoolBufs and fresh Ctx are thread-local/per-thread, so §6 #3 scales × threads
  actually used** (semantic, pair_batch, non-traced cover; pair/semantic-serial paths use 1).

## 5. Python side

- `ae2run_client.py`: one daemon per Python process, module-global (`:31-32,69-79`);
  spawn sends **path only**, once: `{"init_image_path": str(cprobe.IMAGE)}` (`:56-62`).
  Image bytes never cross the wire. Per job: `run_job` (`:96-113`) `json.dumps(job)` —
  one full string copy of the job (orig+cand hex = 2× code bytes as text; semantic job
  carries **no scratch**, cases are daemon-generated) + `readline` reply string +
  `json.loads` tree. Dead daemon ⇒ respawn + retry once (`:102-113`).
- `ae2run_formed.py`: pair job carries scratch as hex: 64 KiB ⇒ 128 KiB text per case
  (`:42`); `run_cases_rs` puts **all cases' scratches in one job line**
  (`:97-105`): N cases ⇒ N×128 KiB in the `dict`, again in `json.dumps`, again in the
  daemon's line `String` + `Value` + parsed `Vec<Vec<u8>>` (`main.rs:438-455` holds all
  parsed scratches for the whole batch). Reply: status/detail only (`:125-131`).
- `ae2run_cover.py`: cases carry `scratch_seed` (int) normally (`:78-84`), scratch hex
  only if caller supplies bytes (`:23-25`); 128 cases per `block_coverage_rs` job;
  reply hits lists converted to Python `set`s (`:53-54`) — small.
- `ae2run_probe.py`: **second, independent daemon** in the same Python process
  (own `_daemon`/`_spawn`, `:67-95`) — a driver using probe + client holds **2 daemon
  processes**. `probe_fn_rs` does read the full image Python-side per call
  (`:153` `cprobe.IMAGE.read_bytes()`, 2.59 MiB transient, only `orig` slice kept) and
  rebuilds `cand_store` from hex (`:190-192`). Job itself carries source *path* + orig hex.
- `ae2run_host.py`: no job memory; binary resolution/admission only (md5 streams the
  binary in 1 MiB chunks, `:95-100`). It does not spawn or size daemons — **no
  concurrency cap anywhere in the Python layer**: each driver process spawns its own
  daemon(s), unbounded by anything in these files.
- Daemon protocol copies per job (Rust side): line `String` (BufReader, `main.rs:652`) →
  `serde_json::Value` (hex strings retained in the tree) → `hex_decode` `Vec`s
  (`main.rs:37`) → per-kind parsed case Vecs. Peak ≈ 3-4× wire size, freed at reply
  (arena high-water retained).

## 6. Ranked suspects

Arithmetic uses: fills set = 16 KiB+8 MiB+4 MiB = 12.02 MiB; PoolBufs = fills + 64 KiB
stack + 64 KiB scratch = 12.14 MiB (`runner.rs:100-112`); image = 2.59 MiB.

1. **(c) wincache seeded fills — `cover.rs:81,93,116-127`.** Daemon-lifetime
   `HashMap<(wbase,case), Arc<Vec<u8>>>`, bound `MAX_SETS=144` *case sets*, LRU evicts
   **one** set only when a new case arrives at the bound. Worst: 144 × 12.02 MiB =
   **1.69 GiB** (source comment itself says "~1.8 GB worst case", `cover.rs:69-79`).
   Realistic mixed session (std cases 0..127 share ≤128 seeds but formed uses
   case≈1000+, cover uses seed=idx): 27 sets ≈ 325 MiB, 68 sets ≈ 818 MiB, 92 sets ≈
   1.08 GiB — **matches the observed 330 MB–1.1 GB band on its own.** Zero windows are
   separate/shared (`cover.rs:136-143`, ≤12.02 MiB total).
   Fix: cap by bytes (e.g. 4 sets = 48 MiB) not 144 sets; or regenerate per job and drop the cache.
2. **(c) ORIG_CACHE — `runner.rs:1757-1797`.** `HashMap<u64,(key,Snap)>`, clears only
   when `len > 2048` at insert. Per entry: key = code + 64 KiB scratch + ~256 B
   (`runner.rs:1713-1723`) + Snap ≥ 64 KiB scratch + 16 KiB stack + diff pages ≈
   ≥146 KiB ⇒ 2048 × 146 KiB ≈ **292 MiB worst**, ~73 MiB at 500 entries. Accumulates
   across jobs until the cliff clear.
   Fix: byte-bounded LRU (e.g. 128 entries ≈ 19 MiB) or exclude the 64 KiB scratch from key+Snap retention.
3. **(a)×threads pooled instances — `runner.rs:910-955,1220-1222`; `cover.rs:288-330,466-468`.**
   Per thread: 3 pools × (PoolBufs 12.14 MiB + Unicorn guest RAM: 16 MiB image window
   faulting in toward full + TB cache default/unbounded-by-code + image copies
   5×2.59=12.95 MiB per thread, §2). Host-owned floor/thread ≈ 3×12.14 + 12.95 =
   **49.4 MiB**, ×4 worker threads ≈ **197 MiB**, before QEMU RAM/TB growth; a pool is
   built lazily per thread×kind, so long sessions converge to this. Recycle every
   8192 runs returns it to allocator arenas, not necessarily to the OS.
   Fix: share one pool set behind a Mutex instead of thread-local, or cap `jobs_par` at 1-2; set Unicorn TB-cache ctl at build.
4. **(a) Unicorn/QEMU internal per instance.** 28.14 MiB guest span (§2) + JIT TB cache
   with **no size ctl** (§3) per pooled instance; ×3 pools ×4 threads = 12 instances.
   VSZ ~3.5 GB is mostly this + QEMU reservations (not RSS); RSS share unmeasurable
   from source — Phase 0 profiling must split it (smaps). Not code-attributable beyond:
   no ctl call ever bounds it.
   Fix: `ctl` TB-cache size at pool build (one call per build site, `runner.rs:931`/`cover.rs:302`).
5. **(b) Fresh-path churn — `runner.rs:1330-1470`, `cover.rs:690-747`.** Per run: new
   Unicorn + 28.14 MiB maps + 12.02 MiB fill `mem_write` + 2.59 MiB `Ctx.image` clone.
   Transient, but under `AE2RUN_POOL=0`, pool failure, or probe-pipeline adjacency it
   keeps allocator high-water at peak concurrency (×4 threads ≈ 4×(12-40 MiB) spikes).
   Fix: none needed if pooling stays on; delete the per-run `image.to_vec()` (borrow + tag check) as a cheap win.
6. **(b) Diff-path full-window materialisation — `compare.rs:47-75`.** 12.1 MiB per
   `mem_entries` call, several calls per failing/trace case, × workers. Explains spikes
   on FAIL-heavy batches, not idle RSS.
   Fix: compare sparse page lists only; materialise windows once per case, not per call.
7. **(b) Wire/parse copies — `main.rs:652,668-697`; `ae2run_formed.py:97-105`.**
   pair_batch with N cases: N×64 KiB parsed + N×128 KiB hex in line + same in `Value`
   ≈ N×320 KiB transient (128 cases ≈ 40 MiB). Semantic/cover-seeded jobs: negligible.
   Fix: send `scratch_seed` for formed like cover does, or stream-parse and drop the `Value` hex after decode.
8. **(d) Shared/file-backed.** Image file is page-cache, not RSS (read once, `main.rs:661`).
   Daemon binary + Unicorn `.so` text: shared, small. Python drivers (~0.7 GB / 5 in the
   charter measurement) are **outside** this daemon: per-process daemon spawn (§5) with
   no cap is the multiplier — 5 drivers × (suspects 1-4, each daemon accumulating its
   own wincache) is the system-level explanation; per-daemon fixes 1-3 plus a driver
   cap (Phase 2) are both required.
9. **(b, minor) Cover `out_trace`** — 640 KiB/case worst, allocated even untraced (§3).
   Fix: push only when tracing (pass a flag into `CCtx`).
10. **(b, minor) Probe cand_store hex duplication** — §4; record-sized, KiB-scale.
    Fix: skip `cand_store` hex for candidates already byte-failed.

Smallest Phase 1 attacks, in order: wincache byte cap (one constant + eviction loop,
`cover.rs:93,116`); ORIG_CACHE entry cap 2048→128 (`runner.rs:1792`); TB-cache ctl at
the two pool builds; thread-local pools → `jobs_par` default 1 for gate drivers
(`mt.rs:208`); `out_trace` gated on trace flag (`cover.rs:587`).

Not found in source (do not chase): no `mem_map_ptr` outside `PoolBufs::map_all`; no
leak/`mem::forget`/`Box::leak`; no block hooks; no per-instruction trace buffer in the
runner; no image mmap; no second image read per job.

# Task PY Phase 0 W1 — Linux kernel idea mine for ae2run optimisation

Source read, no runs. Kernel = inspiration only: mechanisms described in
own words, no GPL code copied, only identifier names cited.

## Kernel source obtained

- No usable tree existed on the box (checked `~/workspace/tools/src/`,
  `~/workspace/`, `/usr/src` — none).
- Route: shallow sparse clone of torvalds/linux into
  `~/workspace/tools/src/linux` under `batch-run`:
  `git clone --depth 1 --filter=blob:none --sparse`, then
  `sparse-checkout set mm kernel include/linux Documentation`.
  185 MB on disk.
- Version: Makefile `VERSION=7 PATCHLEVEL=4 SUBLEVEL=0` (Linux 7.4.0),
  HEAD `4282ca89` (drm-fixes merge, 2027-01-01).

## ae2run problems (from RESULTS-PX.md, branch px-mem)

| # | Problem | Number |
|---|---|---|
| A | Per-instance RSS, control job peak (after PX caps) | 103,884 kB; 40-job ceiling 147,396 kB |
| B | Residual creep, unbounded Unicorn TB cache + thread-local pools | ~1–2 MB per distinct job, no plateau bound in code |
| C | Caches/arenas only grow within a session | wincache + ORIG_CACHE capped by PX, but pool recycle (8192 runs) and glibc arenas return memory to the allocator, not the OS; no `malloc_trim` anywhere (P0-W2 §1) |
| D | Python driver footprint | ~115 MB RSS per driver instance; probe driver spawns a 2nd daemon outside the cap |
| E | Instance churn every few seconds in production | per spawn: image load 2.59 MiB, lazy pool build per thread×kind, Unicorn build + 28.14 MiB guest maps per pool |
| F | Same guest blocks re-translated in every instance | TB cache is per Unicorn engine; up to 3 pools × 4 worker threads = 12 engines per daemon, plus one set per daemon process |

ae2run grounding (P0-W2-CODEAUDIT.md): pools thread-local
(`runner.rs:1220` `VMA_POOLS`, `cover.rs:466` `COV_POOL`); per-thread
retained floor ~49.4 MiB (PoolBufs 12.14 MiB ×3 + image copies
5×2.59 MiB); image held as owned `Vec<u8>` (`main.rs:657`), copied
`to_vec()` into each pool (`runner.rs:923,948`, `cover.rs:317`) and per
fresh run (`runner.rs:1362`); only TB ctl ever called is
`ctl_remove_cache` — no `ctl_set_tb_cache_size` (`runner.rs:931`,
`cover.rs:302` build sites); fills are pure/deterministic
(`mt.rs:183-194`), so any cache eviction is recompute-safe.

## Inventory

| # | Kernel mechanism (file, key identifier) | What it does | ae2run problem | Verdict |
|---|---|---|---|---|
| 1 | Shrinker API — `mm/shrinker.c` (moved out of `vmscan.c` in this tree): `struct shrinker` with `count_objects`/`scan_objects` (`include/linux/shrinker.h:82-85`), `shrinker_alloc`/`shrinker_register` (`shrinker.c:697,758`), `do_shrink_slab` (`shrinker.c:386`, calls count at :398, scan at :452), driven from `shrink_slab` in `mm/vmscan.c` | Every cache registers two callbacks: report how much is freeable, then release a pressure-proportional batch on demand. Reclaim asks all caches fairly instead of each cache guessing its own limit. Deferred counts carry unmet pressure forward. | B, C | **Promising** — daemon-internal shrinker registry: wincache, ORIG_CACHE, pool recycle and TB-cache flush each implement count (bytes held) + scan (evict LRU to a byte budget); one pressure trigger (see #9) calls scan on all. Replaces PX's independent fixed caps with one proportional policy. |
| 2 | SLUB per-CPU sheaves — `mm/slub.c`: `struct slub_percpu_sheaves` (:464, `main` + `spare` sheaf), `struct slab_sheaf` (:448), `struct node_barn` (:439, per-node shared store balancing CPUs), fast path `slab_alloc_node` (:5066) | Allocation fast path is a small, fixed-capacity per-CPU bundle (one active + one spare). Refills/returns move whole bundles to a shared per-node barn; excess is freed to the page allocator, not hoarded per CPU. Capacity is bounded by construction. | B, C, F | **Promising** — cap each thread's Unicorn pools as a sheaf: 1 active + 1 spare pool per kind, hard bound; surplus pools destroyed, not retained. The barn maps to PX-audit's own suggestion: one shared pool set behind a lock that threads borrow from, so total pools stop scaling ×threads. |
| 3 | Fork + copy-on-write — `kernel/fork.c` `dup_mmap` (:1560) calling `copy_page_range` (`mm/memory.c:1570`); `mm/memory.c` `do_wp_page` (:4489), `wp_page_copy` (:4086), `wp_page_reuse` (:4001, reuse in place when refcount says sole owner) | Parent and child share every page read-only at fork (near-zero copy cost); a page is copied only when actually written, and not even then if the sharer count is 1. Sharing is the default, copying is the exception paid per dirty page. | E, F, A | **Promising** — load the firmware image with `mmap(MAP_PRIVATE)` of the file instead of `fs::read` into an owned `Vec`, and stop `to_vec()`-ing it per pool: pools borrow the mapping, page-cache pages are shared across all daemon processes (PSS ≈ RSS today, PX §0: "nothing shared"), writes COW privately. Daemon already does the userspace twin for RAM (snapshot-diff restore, `runner.rs:1155`). |
| 4 | KSM dedup — `mm/ksm.c`: `cmp_and_merge_page`, `try_to_merge_one_page` (:1544), stable tree of `ksm_stable_node` (:162), background scanner thread | A background scanner hashes/compares anonymous pages across *different processes*, merges identical ones into a single write-protected shared page, splits on write (COW again). Trades scanner CPU for cross-process dedup. | F, A | **Weak** — identical bytes across daemons are mostly the image (2.59 MiB, better fixed by #3 for free) and zero windows (already shared in-process, `cover.rs:136`). Host-side only: marking PoolBufs `MADV_MERGEABLE` + enabling ksmd is a zero-code experiment, but scanner CPU on a contended host and small identical-page yield cap the payoff. Measure only if #3 lands and PSS still ≈ RSS. |
| 5 | madvise contracts — `mm/madvise.c` `madvise_vma_behavior` (:1408): `MADV_DONTNEED` (:1429, zap now, refault as zero), `MADV_FREE` (:1428, lazy: pages reclaimable under pressure, contents survive if not reclaimed), `MADV_COLD` (:1424) / `MADV_PAGEOUT` (:1426) | Three explicit release contracts with different urgency: immediate RSS drop, lazy drop that costs nothing if pressure never comes, and deactivation of cold ranges. The caller states intent; the kernel picks timing. | C, A | **Promising** — the 40-job ceiling (147 MB) vs control peak (104 MB) gap is partly arena high-water from transients (12.1 MiB diff materialisations, `compare.rs:47`). Cheapest forms: `malloc_trim` after big jobs / pool recycle (DONTNEED semantics for the heap), or allocate PoolBufs in own mappings and `MADV_FREE` them when a pool goes idle — deterministic fills/snapshots make even content loss safe (recompute/regenerate). |
| 6 | Transparent huge pages — `mm/huge_memory.c` `do_huge_pmd_anonymous_page` (:1564); `mm/khugepaged.c` background collapse | Back large aligned anonymous ranges with 2 MiB pages: fewer faults, fewer TLB entries, cheaper bulk copies; a background thread collapses existing base pages. Risk: a partially-used huge page still counts fully in RSS. | A (CPU side) | **Weak** — PoolBufs windows (8+4 MiB, page-aligned host buffers) are textbook THP candidates and fill copy-in / guest execution could speed up, but this is a CPU lever with an RSS-bloat failure mode on a memory-first task. Test-only via `MADV_HUGEPAGE` on PoolBufs, keep only on measured win with no RSS rise. |
| 7 | Page cache + readahead — `mm/filemap.c` `__filemap_get_folio_mpol` (:1997); `mm/readahead.c` `page_cache_ra_order` (:481), `ondemand_readahead`, `readahead_expand` (:790) | File pages live once in a shared cache indexed by (file, offset); a fault brings the page in for every process at once. Sequential-access detection reads ahead of the fault so startup rarely waits on storage. | D, E | **Promising (image half)** — same move as #3: mmap makes the image a page-cache resident shared by all daemons and warm across churn (a respawned daemon faults in pages already cached by its predecessor). Readahead half is weak: a 2.59 MiB file is one trivial read; `MADV_WILLNEED` at spawn is the only piece worth borrowing, and only if spawn latency profiling (W2) shows faults on the critical path. |
| 8 | Workqueue — `kernel/workqueue.c`: per-CPU `struct worker_pool` (:201, `cpu_worker_pools` :532), `process_one_work`, managed concurrency + idle-worker timeout that destroys surplus workers | Work is queued onto a persistent, bounded worker pool instead of spawning threads per task. Pool size is managed: workers are created under load and *culled after an idle timeout*, taking their per-worker state with them. | B, E | **Promising** — `mt.rs:208` spawns scoped threads per job (`jobs_par` ≤4) and pools are thread-local, so pool state is rebuilt per thread and never culled. A persistent daemon worker pool with an idle timeout gives both halves: warm pools across the seconds-scale churn (no rebuild per job) and a cull that destroys idle threads' pools, bounding B's per-thread floor by live workers, not by history. |
| 9 | PSI — `kernel/sched/psi.c`: `struct psi_group` (:175 `psi_system`), `record_times` (:759), `update_triggers` (:463); userspace contract `/proc/pressure/memory` (some/full averages + pollable triggers) | The kernel accumulates time tasks stall waiting on memory (some = any task stalled, full = all non-idle time stalled) per cgroup and system-wide, and lets userspace *poll a pressure file* to be woken at a stall threshold. Pressure becomes a signal, not a guess. | A, D (system level) | **Promising** — PX's daemon cap is a static flock N=3. Driver-side: read `/proc/pressure/memory` before spawn and scale the slot count (3 → 1 as `some avg10` rises); daemon-side: a PSI trigger (or periodic avg read) is the natural caller for the #1 shrinker scan. Cheap, driver-only first cut. Note: this host already runs a PSI supervisor — consume the same signal, do not add a second poller war. |
| 10 | ftrace / perf — `kernel/trace/ftrace.c` (function tracing), `kernel/events/core.c` `perf_event_create_kernel_counter` (:14596) | Near-zero-cost in-kernel tracing and hardware counters answer "where does time actually go" before anyone optimises: call graphs, scheduler events, per-symbol sampling. | E, and CPU half of the PY charter | **Promising (as method)** — userspace twin for the daemon: `perf record`/`perf stat` on the admitted PX binary running the formed gate, plus `/proc/<pid>/smaps_rollup` splits, before touching hot code. ftrace itself does not reach userspace Rust; the borrowable idea is the discipline — profile first (feeds P0-W2), never guess. |
| 11 | Workingset / refault accounting — `mm/workingset.c`, MGLRU in `mm/vmscan.c` (`lru_gen_*`, e.g. :877) | Eviction is not blind: the kernel remembers recently evicted pages (shadow entries) and measures refaults — an evicted item being needed again — to judge whether a cache is sized too small, and protects the true working set. | B, C | **Promising (as tuning method)** — PX's caps (48 MiB wincache, 128 ORIG_CACHE entries) are unmeasured constants. Add hit/refault counters per cache (evicted key requested again = refault); size each cache where refault rate flattens. Turns #1's budgets from guesses into measured values, same proof style as PX. |
| 12 | memcg reclaim/limits — `mm/memcontrol.c` (cgroup v2 memory controller: `memory.max`, `memory.current`, reclaim inside the group) | Put a process tree in a group, give it a byte budget; the kernel enforces it and reclaims inside the group first. Enforcement by construction, not by counting processes. | A, D | **Not applicable on this box** — proven host constraint (host-controls record, 2027-01-01): this cell's cgroup v2 tree has no memory controller delegated, no `memory.max` exists anywhere, so per-daemon cgroup budgets cannot be enforced here. The flock cap + PSI (#9) is the available substitute. Revisit only if the host changes. |
| 13 | DAMON — `mm/damon/core.c` (region access monitoring + action schemes) | Periodically samples address-space access, builds hot/cold region pictures, and applies schemes (page out cold regions, hugepage hot ones) automatically. | C | **Weak** — could in theory find cold PoolBufs pages, but PX's `/proc` profile + source audit already located the bytes, sampling adds overhead/complexity, and #5 gives the same release action directly with no monitor. |
| 14 | zswap — `mm/zswap.c` (compressed cache for reclaimed anonymous pages) | Pages pushed out under pressure are compressed into a RAM pool instead of written to swap; decompression is paid on refault. Trades CPU for effective capacity. | A | **Not applicable** — host-level knob, not daemon code; the daemon's resident set is hot working set (compressing it taxes the CPU half of this charter), and the contended host has no spare cycles to sell. Nothing in ae2run can or should drive it. |

## Top 5, ranked by expected payoff

1. **Bound the TB cache + stop pool multiplication** (#2 sheaf/barn
   shape): set Unicorn's TB-cache size ctl at both pool build sites
   (`runner.rs:931`, `cover.rs:302` — the call PX never made) and cap
   pools at 1 active + 1 spare per kind with a shared borrow pool.
   Attacks the only named unbounded residual (B, 1–2 MB/job creep) and
   the ×12-engine duplication behind F. Expected: creep → ~0, 40-job
   ceiling falls toward the 104 MB control peak.
2. **Shrinker registry over all daemon caches** (#1, tuned by #11):
   count/scan callbacks for wincache, ORIG_CACHE, pools and TB flush,
   one scan triggered on RSS watermark or PSI (#9). Converts PX's
   static per-cache caps into one pressure-proportional policy;
   expected: long-session RSS bounded by a budget, not by session
   length — the exact failure PX left open.
3. **mmap the image, kill the copies** (#3 + #7): `MAP_PRIVATE` file
   mapping, pools borrow instead of `to_vec()` (5 copies/thread,
   12.95 MiB, plus 2.59 MiB per fresh run). Expected: per-thread floor
   −~13 MiB, image PSS shared across the ≤3 capped daemons, cheaper
   respawn under churn (E).
4. **Return arena/transient memory to the OS** (#5): `malloc_trim`
   after large jobs and pool recycle; `MADV_FREE` for idle PoolBufs
   if trim is insufficient. Expected: closes much of the 147 → 104 MB
   ceiling-vs-control gap (C) at near-zero risk — all affected bytes
   are deterministic or dead.
5. **PSI-adaptive daemon cap** (#9): driver reads
   `/proc/pressure/memory` at spawn, scales slots 3 → 1 under
   pressure. No per-instance RSS win, but it protects the 2 GB host
   budget dynamically where the static cap cannot; driver-only change,
   smallest diff of the five.

Skipped on purpose: a per-mechanism deep dive beyond the cited
functions, and any kernel build/run — reading only, per charter.

Token-savers: rtk 7 calls, ctx 0 calls

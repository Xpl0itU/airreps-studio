//! run_cov: a behaviour-identical port of
//! verify_band._run_cov — the coverage runner (one side,
//! PC-hit set, callee abstraction with the optional Task
//! DZ/FZ call model and pokes).
//!
//! The environment is _run_cov's EXACT map set, pre-mapped
//! and pre-filled like the Python model: image window with
//! the real image, RAM windows with the seeded (or zero)
//! fills, stack, scratch, sentinel. This is not a style
//! choice — the demand-filled variant (runner::run_vma's
//! shape) observably diverges, convicted on 0x082a099c
//! cases 11/35: when a run takes a MEM_INVALID write-fault
//! retry (there: a wide conditional store inside an IT
//! block, strbne.w in an itt block, writing a demand-mapped
//! RAM page), a LATER callee abstraction leaks — the code
//! hook fires at the callee entry and writes PC := LR, yet
//! the callee's first instruction (a push) still executes,
//! corrupting SP so the run never completes. The Python
//! original, which pre-maps everything, is immune; a
//! Python demand-fill variant of _run_cov reproduces the
//! leak exactly, so the trigger is the fault retry, not
//! the language binding. emu_stop in the hook does not
//! save it either (the stop lands after the leaked
//! instruction). With the windows pre-mapped, faults
//! survive only for out-of-window accesses — exactly the
//! exposure the Python model itself has. The seeded fills
//! are generated natively, which is where the speed is.
//!
//! The code hook is _run_cov's, not _run_vma's: no IT
//! guard, no arrival tracker, no callees set — an in-span
//! PC is recorded as a hit, the sentinel page is ignored,
//! and every other PC is abstracted (modelled value/writes
//! if a call model names it, then PC := LR). The run's
//! result is (completed, hits): completed is
//! PC == VMA_SENTINEL after the run, whatever error
//! Unicorn reported — _run_cov swallows UcError the
//! same way.
//!
//! Note: runner::run_vma originally demand-filled its
//! windows, carrying the same latent shape; Task GN
//! pre-mapped it the same way (RESULTS-GN §1).

use std::collections::{HashMap, HashSet};

use unicorn_engine::unicorn_const::{Arch, HookType, MemType, Mode, Prot};
use unicorn_engine::{RegisterARM, Unicorn};

use crate::mt::{seeded_page, seeded_window, PyRandom};
use crate::runner::{
    stub_page, CallKey, CallModel, CallSpec, FLASH_OF_RAW0, IMG_WINDOW,
    PAGE, RAM_WINDOWS, REG_IDS, VMA_SCRATCH, VMA_SENTINEL, VMA_STACK,
};

/// Seeded-window fills. GN lever 3, measured verdict: the
/// GM file cache (3.2 GB on disk) reads at ~400 ms per
/// window set on this box whenever anything else churns
/// memory -- it made the pre-mapped run_vma (GN S1) slower
/// than Python. In-daemon generation with the CPython-exact
/// MT19937 costs ~35 ms per 12 MB (lighter contention) and
/// is contention-shaped like the rest of the daemon: pure
/// CPU, no storage variance. The file cache is gone; with
/// no cache there is no cache-corruption surface.
pub(crate) mod wincache {
    use super::seeded_window;
    use std::collections::HashMap;
    use std::sync::{Arc, Mutex, OnceLock};

    /// The seeded window bytes for (wbase, case). A fill is
    /// a pure function of (wbase, case), and the tranche
    /// drivers sweep the same case indices for every record,
    /// so generated fills are kept in a daemon-lifetime
    /// in-memory cache (bounded by total cached fill
    /// bytes, MAX_BYTES below -- Task PX). Cache or not,
    /// the bytes are the seeded_window bytes.
    ///
    /// Task GS item 2: the cache hands out Arc handles --
    /// the old API cloned the whole window (up to 12 MB)
    /// on every hit, once per case in the check driver and
    /// again inside the pools.
    static CACHE: OnceLock<Mutex<HashMap<(u32, u32), Arc<Vec<u8>>>>> = OnceLock::new();
    /// Task HF: per-case last-use ticks for LRU eviction.
    /// LRU evicts only the coldest set; the bytes served
    /// are the same pure function of (wbase, case) either
    /// way.
    /// Task PX: the bound is now total cached fill bytes,
    /// not a set count — the old 144-set bound allowed
    /// ~1.69 GiB worst case. Eviction only forces
    /// deterministic regeneration. Task PY W3: the byte
    /// cap is 576 MiB (working-set sized, see MAX_BYTES).
    static USE_TICK: OnceLock<Mutex<HashMap<u32, u64>>> = OnceLock::new();
    static TICK: std::sync::atomic::AtomicU64 = std::sync::atomic::AtomicU64::new(0);
    // Task PY W3: 48 MiB (PX) sat far below the session40
    // working set (~48 sets x 12.02 MiB) and thrashed: any
    // cap < ~576 MiB paid the full recompute cost. Sized to
    // the measured working set; see P1-W3-RESULTS.
    const MAX_BYTES: usize = 576 * 1024 * 1024;

    /// Task PY W3: cap is env-tunable for A/B measurement
    /// (AE2RUN_WINCACHE_MIB, MiB); unset = MAX_BYTES.
    fn max_bytes() -> usize {
        static CAP: OnceLock<usize> = OnceLock::new();
        *CAP.get_or_init(|| {
            std::env::var("AE2RUN_WINCACHE_MIB")
                .ok()
                .and_then(|s| s.parse::<usize>().ok())
                .filter(|m| *m > 0)
                .map(|m| m * 1024 * 1024)
                .unwrap_or(MAX_BYTES)
        })
    }

    // Task PY W5: pressure-adaptive cap (kernel shrinker
    // adaptation, P0-W1 #2/#9). Nominal cap is MAX_BYTES;
    // the effective cap drops to LOW_BYTES (the PX cap)
    // under pressure. The cache is a pure memo -- shrinking
    // it only forces deterministic regeneration, never
    // different bytes.
    // AE2RUN_WINCACHE_MODE=high|low|auto (default auto)
    // forces a mode for measurement.
    //
    // Task PZ S1: the auto signal is now AirReps' OWN
    // headroom, not global pressure alone (the host sits
    // chronically low on MemAvailable because of other
    // tenants, so the PY signal rarely engaged HIGH even
    // with AirReps idle). HIGH iff both hold:
    //   own_pop_rss + DAEMON_ALLOWANCE <= TOTAL_BUDGET
    //   MemAvailable >= AVAIL_FLOOR (emergency floor: a
    //   genuine host collapse still forces LOW even when
    //   our own population is small)
    // Floor derivation: the N=2 low-gear footprint is
    // 2 x (135 MB measured low session peak + 115 MB
    // driver) = 500 MB; 512 MiB is that footprint rounded
    // up -- below it the host cannot even guarantee the
    // low gear's own working set, so LOW is mandatory.
    // Fail-safe: if the own-population signal (or meminfo)
    // is unreadable, fail to LOW and log once. This
    // reverses PY's fail-HIGH for meminfo: for the OWN
    // signal, uncertainty means we cannot prove headroom
    // exists, and memory is the resource the cap protects
    // (fail-closed for memory). AE2RUN_PROC_ROOT (default
    // /proc) indirects the proc root so the fail-safe is
    // exercisable in tests.
    const LOW_BYTES: usize = 48 * 1024 * 1024;
    const TOTAL_BUDGET_KB: u64 = 2_000 * 1024;
    const DAEMON_ALLOWANCE_KB: u64 = 652 * 1024;
    const AVAIL_FLOOR_KB: u64 = 512 * 1024;

    struct Adapt {
        inserts: u64,
        last: std::time::Instant,
        cap: usize,
        seen: bool,
        logged_fail: bool,
    }

    static ADAPT: OnceLock<Mutex<Adapt>> = OnceLock::new();

    fn proc_root() -> String {
        std::env::var("AE2RUN_PROC_ROOT")
            .ok()
            .filter(|s| !s.is_empty())
            .unwrap_or_else(|| "/proc".to_string())
    }

    fn mem_available_kb(root: &str) -> Option<u64> {
        let text = std::fs::read_to_string(format!("{root}/meminfo")).ok()?;
        for line in text.lines() {
            if let Some(rest) = line.strip_prefix("MemAvailable:") {
                return rest
                    .split_whitespace()
                    .next()
                    .and_then(|n| n.parse::<u64>().ok());
            }
        }
        None
    }

    /// AirReps' own population RSS (kB): daemon processes
    /// (exe basename starts with "ae2run") plus client
    /// driver processes (cmdline mentions fn_diff_test.py,
    /// ae2run_client or capture.py). None iff the proc
    /// root itself is unreadable; vanished processes
    /// mid-scan are skipped, not failures. No cgroup
    /// memory signal is used: this cell delegates no
    /// memory controller (verified PZ survey: no
    /// memory.current/max, empty cgroup.controllers).
    fn own_population_kb(root: &str) -> Option<u64> {
        let mut total: u64 = 0;
        for entry in std::fs::read_dir(root).ok()? {
            let Ok(entry) = entry else { continue };
            let name = entry.file_name();
            let Some(name) = name.to_str() else { continue };
            if name.is_empty() || !name.bytes().all(|b| b.is_ascii_digit()) {
                continue;
            }
            let dir = entry.path();
            let is_daemon = std::fs::read_link(dir.join("exe"))
                .ok()
                .and_then(|p| p.file_name().and_then(|n| n.to_str()).map(|n| n.starts_with("ae2run")))
                .unwrap_or(false);
            let is_driver = if is_daemon {
                false
            } else {
                std::fs::read(dir.join("cmdline"))
                    .map(|c| {
                        let c = String::from_utf8_lossy(&c);
                        c.contains("fn_diff_test.py")
                            || c.contains("ae2run_client")
                            || c.contains("capture.py")
                    })
                    .unwrap_or(false)
            };
            if !is_daemon && !is_driver {
                continue;
            }
            if let Ok(status) = std::fs::read_to_string(dir.join("status")) {
                for line in status.lines() {
                    if let Some(rest) = line.strip_prefix("VmRSS:") {
                        if let Some(n) = rest.split_whitespace().next().and_then(|n| n.parse::<u64>().ok()) {
                            total += n;
                        }
                        break;
                    }
                }
            }
        }
        Some(total)
    }

    /// Effective byte cap for this insert. In auto mode the
    /// signals are re-read at most once per 1,024 inserts
    /// or 5 s, whichever comes first.
    fn effective_cap() -> usize {
        match std::env::var("AE2RUN_WINCACHE_MODE").ok().as_deref() {
            Some("high") => return max_bytes(),
            Some("low") => return LOW_BYTES.min(max_bytes()),
            _ => {}
        }
        let st = ADAPT.get_or_init(|| {
            Mutex::new(Adapt {
                inserts: 0,
                last: std::time::Instant::now(),
                cap: max_bytes(),
                seen: false,
                logged_fail: false,
            })
        });
        let mut st = st.lock().unwrap();
        st.inserts += 1;
        if st.seen && st.inserts < 1024 && st.last.elapsed().as_secs() < 5 {
            return st.cap;
        }
        st.inserts = 0;
        st.last = std::time::Instant::now();
        let root = proc_root();
        let signal = own_population_kb(&root).zip(mem_available_kb(&root));
        let new = match signal {
            Some((own_kb, avail_kb)) => {
                let budget_ok = own_kb + DAEMON_ALLOWANCE_KB <= TOTAL_BUDGET_KB;
                let floor_ok = avail_kb >= AVAIL_FLOOR_KB;
                let cap = if budget_ok && floor_ok {
                    max_bytes()
                } else {
                    LOW_BYTES.min(max_bytes())
                };
                if !st.seen || cap != st.cap {
                    eprintln!(
                        "[ae2run] wincache cap {} MiB (auto, own_pop={} MiB, avail={} MiB, budget_ok={}, floor_ok={})",
                        cap / (1024 * 1024),
                        own_kb / 1024,
                        avail_kb / 1024,
                        budget_ok,
                        floor_ok
                    );
                }
                cap
            }
            None => {
                if !st.logged_fail {
                    st.logged_fail = true;
                    eprintln!(
                        "[ae2run] wincache cap {} MiB (auto, own-pop signal unreadable, failing to LOW)",
                        LOW_BYTES.min(max_bytes()) / (1024 * 1024)
                    );
                }
                LOW_BYTES.min(max_bytes())
            }
        };
        st.cap = new;
        st.seen = true;
        st.cap
    }

    fn touch(case: u32) {
        let ticks = USE_TICK.get_or_init(|| Mutex::new(HashMap::new()));
        let t = TICK.fetch_add(1, std::sync::atomic::Ordering::Relaxed);
        ticks.lock().unwrap().insert(case, t);
    }

    pub fn window(wbase: u32, wsize: u32, case: u32) -> Arc<Vec<u8>> {
        let cache = CACHE.get_or_init(|| Mutex::new(HashMap::new()));
        {
            let map = cache.lock().unwrap();
            if let Some(v) = map.get(&(wbase, case)) {
                let v = v.clone();
                drop(map);
                touch(case);
                return v;
            }
        }
        let v = Arc::new(seeded_window(wbase, wsize, case));
        let cap = effective_cap();
        let mut map = cache.lock().unwrap();
        // Evict whole LRU sets (never the inserting case)
        // until the new fill fits under the byte cap.
        loop {
            let total: usize = map.values().map(|a| a.len()).sum();
            if total + v.len() <= cap {
                break;
            }
            let sets: std::collections::HashSet<u32> =
                map.keys().map(|k| k.1).filter(|c| *c != case).collect();
            if sets.is_empty() {
                break;
            }
            let ticks = USE_TICK.get_or_init(|| Mutex::new(HashMap::new()));
            let ticks = ticks.lock().unwrap();
            let coldest = sets
                .iter()
                .min_by_key(|c| ticks.get(c).copied().unwrap_or(0))
                .copied();
            drop(ticks);
            match coldest {
                Some(cold) => map.retain(|k, _| k.1 != cold),
                None => break,
            }
        }
        map.insert((wbase, case), v.clone());
        drop(map);
        touch(case);
        v
    }

    /// The shared all-zero fill for a window size (the
    /// zero_ram fill), as an Arc so zero_ram runs take the
    /// same handle path as seeded runs.
    pub fn zero_window(wsize: u32) -> Arc<Vec<u8>> {
        static ZEROS: OnceLock<Mutex<HashMap<u32, Arc<Vec<u8>>>>> = OnceLock::new();
        let cache = ZEROS.get_or_init(|| Mutex::new(HashMap::new()));
        let mut map = cache.lock().unwrap();
        map.entry(wsize)
            .or_insert_with(|| Arc::new(vec![0u8; wsize as usize]))
            .clone()
    }
}

pub struct CovCase {
    pub regs: [u32; 13],
    pub scratch: Vec<u8>,
    /// The `case` argument of _run_cov: seeds the RAM-window
    /// fills and the demand-mapped data pages.
    pub seed: u32,
    pub zero_ram: bool,
}

#[derive(Default)]
pub struct CovOpts {
    pub lo: Option<u32>,
    pub pokes: Vec<(u32, Vec<u8>)>,
    pub call_model: Option<CallModel>,
}

struct CCtx {
    span_lo: u32,
    span_hi: u32,
    call_model: Option<CallModel>,
    calls: HashMap<CallKey, u32>,
    /// Last in-span address executed (the call instruction
    /// when the abstraction fires) — Task GW (M1) site key.
    prev: Option<u32>,
    hits: HashSet<u32>,
    out_trace: Vec<(u32, u32, u32, u32)>, // (addr, LR, PC after, SP)
    case: u32,
    /// Pages this case mapped (invalid-memory hook + poke
    /// fallback). The GQ item-2 pool unmaps them at the end
    /// of the case; unused on the fresh path.
    mapped: Vec<u32>,
    /// Image-window pages a host-side write touched this
    /// case (pokes, call-model writes): the pool restores
    /// their pristine bytes at the end of the case and
    /// ctl_remove_cache's them. Unused on the fresh path.
    host_img: Vec<u32>,
    /// Image-window pages the GUEST wrote this case
    /// (tracked by a MEM_WRITE hook over the image
    /// window). The pool restores their pristine bytes at
    /// the end of the case. Unused on the fresh path.
    img_dirty: Vec<u32>,
}

/// Record the image-window pages covered by a host-side
/// write of `len` bytes at `addr` (see CCtx::host_img).
fn note_host_write_cov(ctx: &mut CCtx, addr: u32, len: usize) {
    if len == 0 {
        return;
    }
    let (lo, size) = IMG_WINDOW;
    let hi = lo + size;
    let end = (addr as u64).saturating_add(len as u64);
    if (addr as u64) < hi as u64 && end > lo as u64 {
        let first = addr.max(lo) & !(PAGE - 1);
        let last = ((end.min(hi as u64) - 1) as u32) & !(PAGE - 1);
        let mut p = first;
        loop {
            if !ctx.host_img.contains(&p) {
                ctx.host_img.push(p);
            }
            if p >= last {
                break;
            }
            p += PAGE;
        }
    }
}

/// block_coverage's scratch image: all-zero for zero_ram
/// cases, else Random(idx * 7919 + addr) randrange(256)
/// bytes over the first 4096 bytes, zeros after.
pub fn scratch_from_seed(seed: u64, zero_ram: bool) -> Vec<u8> {
    if zero_ram {
        return vec![0u8; 0x10000];
    }
    let mut rng = PyRandom::seed_int(seed);
    let mut s = Vec::with_capacity(0x10000);
    for _ in 0..4096 {
        s.push(rng.randrange(256) as u8);
    }
    s.resize(0x10000, 0);
    s
}

/// run_cov_traced dispatch: the GQ item-2 pooled runner
/// first (unless AE2RUN_POOL=0 or the pool cannot serve
/// this case), the fresh-instance implementation as the
/// fallback.
pub fn run_cov_traced(
    image: &[u8],
    code: &[u8],
    addr: u32,
    case: &CovCase,
    opts: &CovOpts,
) -> ((bool, HashSet<u32>), Vec<(u32, u32, u32, u32)>) {
    if crate::runner::pooling_enabled() {
        if let Some(r) = run_cov_pooled(image, code, addr, case, opts) {
            return r;
        }
    }
    run_cov_fresh(image, code, addr, case, opts)
}

// ---- instance pooling for coverage (Task GQ item 2) ----
//
// Same manual reset discipline as runner's VMA pool (see
// the design note there — including why Unicorn's CoW
// contexts are NOT used: context_restore segfaults on
// this Unicorn version after runs whose MEM_INVALID hook
// mapped pages mid-execution). One instance, the
// canonical largest-first layout, the image loaded once;
// per case: registers reset to the captured fresh state,
// RAM windows rewritten with the case's fills (zero_ram
// included), stack re-zeroed, scratch rewritten, the code
// overlay rewritten + ctl_remove_cache'd; after the run,
// image-window pages dirtied by the guest (MEM_WRITE
// hook) or by host-side writes are restored to pristine
// bytes + ctl_remove_cache'd, the case's extra mappings
// are unmapped, and the return stub is rewritten. The
// instance is recycled after an emu_start error, after
// any pool-internal failure, and every 8192 cases; a
// pool-internal failure before the verdict falls back to
// the fresh path for that case.

struct CovPool {
    uc: Unicorn<'static, CCtx>,
    reset_regs: Vec<(RegisterARM, u64)>,
    image: Vec<u8>,
    tag: u64,
    dirty: bool,
    runs: u32,
    /// Task GS item 3: the ptr-backed regions (see
    /// runner::PoolBufs).
    bufs: crate::runner::PoolBufs,
    /// The (seed, zero_ram) whose fills the buffers hold
    /// pristine (dirty pages restored at cleanup by
    /// content compare -- coverage produces no snapshot
    /// diff to reuse). None = contents unknown.
    cur_key: Option<(u32, bool)>,
    cur_fills: Option<[std::sync::Arc<Vec<u8>>; 3]>,
}

fn build_cov_pool(image: &[u8], tag: u64) -> Option<CovPool> {
    let ctx = CCtx {
        span_lo: 0,
        span_hi: 0,
        call_model: None,
        calls: HashMap::new(),
        prev: None,
        hits: HashSet::new(),
        out_trace: Vec::new(),
        case: 0,
        mapped: Vec::new(),
        host_img: Vec::new(),
        img_dirty: Vec::new(),
    };
    let mut uc = Unicorn::new_with_data(Arch::ARM, Mode::THUMB | Mode::MCLASS, ctx).ok()?;
    install_cov_hooks(&mut uc);
    uc.mem_map(IMG_WINDOW.0 as u64, IMG_WINDOW.1 as u64, Prot::ALL)
        .ok()?;
    // Task GS item 3: ptr-backed RAM windows/stack/scratch.
    let bufs = crate::runner::PoolBufs::new();
    bufs.map_all(&mut uc).ok()?;
    uc.mem_map(VMA_SENTINEL as u64, PAGE as u64, Prot::ALL)
        .ok()?;
    uc.mem_write(FLASH_OF_RAW0 as u64, image).ok()?;
    uc.mem_write(VMA_SENTINEL as u64, &stub_page()).ok()?;
    let reset_regs = crate::runner::capture_reset_regs(&uc);
    Some(CovPool {
        uc,
        reset_regs,
        image: image.to_vec(),
        tag,
        dirty: false,
        runs: 0,
        bufs,
        cur_key: None,
        cur_fills: None,
    })
}

impl CovPool {
    /// One pooled case. None = a pool-internal failure
    /// before the verdict existed; the caller falls back
    /// to the fresh path for this case.
    fn run(
        &mut self,
        code: &[u8],
        addr: u32,
        case: &CovCase,
        opts: &CovOpts,
    ) -> Option<((bool, HashSet<u32>), Vec<(u32, u32, u32, u32)>)> {
        crate::runner::write_reset_regs(&mut self.uc, &self.reset_regs);
        {
            let d = self.uc.get_data_mut();
            d.span_lo = opts.lo.unwrap_or(addr);
            d.span_hi = addr + code.len() as u32;
            d.call_model = opts.call_model.clone();
            d.calls.clear();
            d.prev = None;
            d.hits.clear();
            d.out_trace.clear();
            d.case = case.seed;
            d.mapped.clear();
            d.host_img.clear();
            d.img_dirty.clear();
        }
        // code overlay: restore the pristine image pages
        // first (see runner's VmaPool::run — a previous
        // job's longer code must not leak past this job's
        // code end), then the code, then evict TBs over
        // the whole touched pages.
        if !code.is_empty() {
            let first_page = addr & !(PAGE - 1);
            let last_page = (addr + code.len() as u32 - 1) & !(PAGE - 1);
            let mut page = first_page;
            loop {
                let pristine = crate::runner::image_page(&self.image, page);
                self.uc.mem_write(page as u64, &pristine).ok();
                if page >= last_page {
                    break;
                }
                page += PAGE;
            }
            self.uc.mem_write(addr as u64, code).ok();
            self.uc
                .ctl_remove_cache(first_page as u64, (last_page + PAGE) as u64)
                .ok();
        }
        // Task GS items 2+3: fills into the ptr-backed
        // buffers on a (seed, zero_ram) change only; a
        // repeat case finds pristine buffers (dirty pages
        // were restored at the previous cleanup).
        {
            let key = (case.seed, case.zero_ram);
            if self.cur_key != Some(key) {
                let fills: [std::sync::Arc<Vec<u8>>; 3] = if case.zero_ram {
                    RAM_WINDOWS.map(|(_, ws)| wincache::zero_window(ws))
                } else {
                    RAM_WINDOWS.map(|(wb, ws)| wincache::window(wb, ws, case.seed))
                };
                for wi in 0..3 {
                    self.bufs.wins[wi]
                        .as_mut_slice()
                        .copy_from_slice(&fills[wi]);
                }
                self.cur_key = Some(key);
                self.cur_fills = Some(fills);
            }
        }
        self.bufs.stack.as_mut_slice().fill(0);
        {
            let sbuf = self.bufs.scratch.as_mut_slice();
            sbuf[..case.scratch.len()].copy_from_slice(&case.scratch);
            sbuf[case.scratch.len()..].fill(0);
        }
        apply_cov_pokes(&mut self.uc, opts, case.seed);
        let (result, emu_err) = cov_tail(&mut self.uc, addr, &case.regs);
        // Restore the pages this case dirtied (content
        // compare against the loaded fill; coverage has no
        // snapshot diff to reuse). On an emu error the pool
        // is recycled anyway; drop the key with it.
        if !emu_err {
            if let Some(fills) = &self.cur_fills {
                for wi in 0..3 {
                    let buf = self.bufs.wins[wi].as_mut_slice();
                    for (off, chunk) in buf.chunks_exact_mut(PAGE as usize).enumerate() {
                        let fill =
                            &fills[wi][off * PAGE as usize..(off + 1) * PAGE as usize];
                        if chunk != fill {
                            chunk.copy_from_slice(fill);
                        }
                    }
                }
            }
        } else {
            self.cur_key = None;
            self.cur_fills = None;
        }
        let (mapped, host_img, img_dirty) = {
            let d = self.uc.get_data_mut();
            (
                std::mem::take(&mut d.mapped),
                std::mem::take(&mut d.host_img),
                std::mem::take(&mut d.img_dirty),
            )
        };
        let mut img_pages: Vec<u32> = img_dirty;
        for p in &host_img {
            if !img_pages.contains(p) {
                img_pages.push(*p);
            }
        }
        for page in &img_pages {
            let pristine = crate::runner::image_page(&self.image, *page);
            self.uc.mem_write(*page as u64, &pristine).ok();
            self.uc
                .ctl_remove_cache(*page as u64, (*page + PAGE) as u64)
                .ok();
        }
        let mut broken = false;
        for page in &mapped {
            if self.uc.mem_unmap(*page as u64, PAGE as u64).is_err() {
                broken = true;
            }
        }
        self.uc
            .mem_write(VMA_SENTINEL as u64, &stub_page())
            .ok();
        self.uc
            .ctl_remove_cache(VMA_SENTINEL as u64, (VMA_SENTINEL + PAGE) as u64)
            .ok();
        self.runs += 1;
        let tbfe = crate::runner::tb_flush_every();
        if tbfe > 0 && self.runs % tbfe == 0 {
            self.uc.ctl_flush_tb().ok();
        }
        if broken || emu_err || self.runs >= 8192 {
            self.dirty = true;
        }
        Some(result)
    }
}

std::thread_local! {
    static COV_POOL: std::cell::RefCell<Option<CovPool>> =
        std::cell::RefCell::new(None);
}

fn run_cov_pooled(
    image: &[u8],
    code: &[u8],
    addr: u32,
    case: &CovCase,
    opts: &CovOpts,
) -> Option<((bool, HashSet<u32>), Vec<(u32, u32, u32, u32)>)> {
    // Keyed to the daemon's resident image like the VMA
    // pools (see runner::run_vma_pooled).
    let tag = crate::runner::IMAGE_TAG.load(std::sync::atomic::Ordering::Relaxed);
    if tag == 0 {
        return None;
    }
    COV_POOL.with(|cell| {
        let mut cell = cell.borrow_mut();
        let stale = match &*cell {
            None => true,
            Some(p) => p.dirty || p.tag != tag,
        };
        if stale {
            *cell = build_cov_pool(image, tag);
        }
        cell.as_mut()?.run(code, addr, case, opts)
    })
}

pub fn run_cov(
    image: &[u8],
    code: &[u8],
    addr: u32,
    case: &CovCase,
    opts: &CovOpts,
) -> (bool, HashSet<u32>) {
    run_cov_traced(image, code, addr, case, opts).0
}

/// Apply the declared pokes (shared by the fresh path and
/// the GQ item-2 pool): direct writes, with the
/// map-and-seed fallback for unmapped targets.
fn apply_cov_pokes(uc: &mut Unicorn<CCtx>, opts: &CovOpts, seed: u32) {
    for (paddr, data) in &opts.pokes {
        note_host_write_cov(uc.get_data_mut(), *paddr, data.len());
        if uc.mem_write(*paddr as u64, data).is_err() {
            let page = paddr & !(PAGE - 1);
            if uc.mem_map(page as u64, PAGE as u64, Prot::ALL).is_ok() {
                uc.get_data_mut().mapped.push(page);
                uc.mem_write(page as u64, &seeded_page(page, seed)).ok();
                uc.mem_write(*paddr as u64, data).ok();
            }
        }
    }
}

/// Install _run_cov's hooks on an instance (shared by the
/// fresh path and the GQ item-2 pool: the closures read
/// everything from the instance's CCtx).
fn install_cov_hooks(uc: &mut Unicorn<CCtx>) {
    install_cov_mem_hook(uc);
    install_cov_code_hook(uc);
    // Image-window write tracking (pool hygiene, as in
    // runner::install_vma_hooks): records the image-window
    // pages the guest writes so a pooled instance can
    // restore their pristine bytes at the end of the case.
    // Populates a field the fresh path never reads.
    uc.add_mem_hook(
        HookType::MEM_WRITE,
        IMG_WINDOW.0 as u64,
        (IMG_WINDOW.0 + IMG_WINDOW.1) as u64 - 1,
        |uc, _mem_type, address, _size, _value| {
            let page = (address as u32) & !(PAGE - 1);
            let d = uc.get_data_mut();
            if !d.img_dirty.contains(&page) {
                d.img_dirty.push(page);
            }
            true
        },
    )
    .ok();
}

fn install_cov_mem_hook(uc: &mut Unicorn<CCtx>) {
    // ---- invalid-memory hook: _run_cov's, verbatim ----
    // (reachable only outside the pre-mapped windows)
    uc.add_mem_hook(
        HookType::MEM_INVALID,
        1,
        0,
        |uc, mem_type, address, _size, _value| {
            let page = (address as u32) & !(PAGE - 1);
            if page as u64 + PAGE as u64 >= 0x1_0000_0000 {
                return false; // FO: never map the wrapping top page
            }
            let fill = if mem_type == MemType::FETCH_UNMAPPED {
                stub_page()
            } else if matches!(
                mem_type,
                MemType::READ_UNMAPPED | MemType::WRITE_UNMAPPED
            ) {
                seeded_page(page, uc.get_data().case)
            } else {
                return false;
            };
            if uc.mem_map(page as u64, PAGE as u64, Prot::ALL).is_err() {
                return false;
            }
            uc.get_data_mut().mapped.push(page);
            uc.mem_write(page as u64, &fill).ok();
            true
        },
    )
    .ok();

}

fn install_cov_code_hook(uc: &mut Unicorn<CCtx>) {
    // ---- code hook: hit recording + callee abstraction ----
    uc.add_code_hook(1, 0, |uc, address, _size| {
        let address = address as u32;
        {
            let d = uc.get_data();
            if d.span_lo <= address && address < d.span_hi {
                let d = uc.get_data_mut();
                d.hits.insert(address);
                d.prev = Some(address);
                return;
            }
        }
        if VMA_SENTINEL <= address && address < VMA_SENTINEL + PAGE {
            return;
        }
        let mut spec_hit: Option<CallSpec> = None;
        {
            let d = uc.get_data_mut();
            if let Some(model) = &d.call_model {
                // Task GW (M1): per-callsite entry (prev)
                // wins over the per-target entry, as in
                // runner.rs.
                let mut resolved: Option<(CallKey, &Vec<CallSpec>)> = None;
                if let Some(site) = d.prev {
                    if let Some(v) = model.by_site.get(&site) {
                        resolved = Some((CallKey::Site(site), v));
                    }
                }
                if resolved.is_none() {
                    if let Some(v) = model.by_addr.get(&address) {
                        resolved = Some((CallKey::Target(address), v));
                    } else if let Some(v) = &model.indirect {
                        resolved = Some((CallKey::Indirect, v));
                    }
                }
                if let Some((key, vals)) = resolved {
                    let n = *d.calls.get(&key).unwrap_or(&0);
                    d.calls.insert(key, n + 1);
                    spec_hit = Some(vals[(n as usize).min(vals.len() - 1)].clone());
                }
            }
        }
        if let Some(spec) = spec_hit {
            match spec {
                CallSpec::Ret(v) => {
                    uc.reg_write(RegisterARM::R0, v as u64).ok();
                }
                CallSpec::Dict {
                    ret,
                    writes,
                    abs_writes,
                } => {
                    for (regidx, off, data) in &writes {
                        let basev = uc.reg_read(REG_IDS[*regidx]).unwrap_or(0) as u32;
                        let target = basev.wrapping_add(*off);
                        note_host_write_cov(uc.get_data_mut(), target, data.len());
                        uc.mem_write(target as u64, data).ok();
                    }
                    for (aaddr, data) in &abs_writes {
                        note_host_write_cov(uc.get_data_mut(), *aaddr, data.len());
                        uc.mem_write(*aaddr as u64, data).ok();
                    }
                    uc.reg_write(RegisterARM::R0, ret as u64).ok();
                }
            }
        }
        let lr = uc.reg_read(RegisterARM::LR).unwrap_or(0) as u32;
        uc.reg_write(RegisterARM::PC, lr as u64).ok();
        let pc_after = uc.reg_read(RegisterARM::PC).unwrap_or(0) as u32;
        let sp = uc.reg_read(RegisterARM::SP).unwrap_or(0) as u32;
        uc.get_data_mut()
            .out_trace
            .push((address, lr, pc_after, sp));
    })
    .ok();
}

/// Register setup + the run itself + result extraction
/// (shared by the fresh path and the GQ item-2 pool).
/// Returns the result and whether emu_start errored.
fn cov_tail(
    uc: &mut Unicorn<CCtx>,
    addr: u32,
    regs: &[u32; 13],
) -> (((bool, HashSet<u32>), Vec<(u32, u32, u32, u32)>), bool) {
    for (i, rid) in REG_IDS.iter().enumerate() {
        uc.reg_write(*rid, regs[i] as u64).ok();
    }
    uc.reg_write(RegisterARM::SP, (VMA_STACK + 0x8000) as u64).ok();
    uc.reg_write(RegisterARM::LR, (VMA_SENTINEL | 1) as u64).ok();
    let emu = uc.emu_start((addr | 1) as u64, VMA_SENTINEL as u64, 0, 40000);
    let pc = uc.reg_read(RegisterARM::PC).unwrap_or(0) as u32;
    let hits = std::mem::take(&mut uc.get_data_mut().hits);
    let out = std::mem::take(&mut uc.get_data_mut().out_trace);
    (((pc == VMA_SENTINEL, hits), out), emu.is_err())
}

/// The fresh-instance implementation behind
/// run_cov_traced: one new Unicorn instance per case,
/// discarded after. As run_cov, plus the out-of-span hook
/// trace (the abstraction points, in order) for parity
/// debugging.
fn run_cov_fresh(
    image: &[u8],
    code: &[u8],
    addr: u32,
    case: &CovCase,
    opts: &CovOpts,
) -> ((bool, HashSet<u32>), Vec<(u32, u32, u32, u32)>) {
    let ctx = CCtx {
        span_lo: opts.lo.unwrap_or(addr),
        span_hi: addr + code.len() as u32,
        call_model: opts.call_model.clone(),
        calls: HashMap::new(),
        prev: None,
        hits: HashSet::new(),
        out_trace: Vec::new(),
        case: case.seed,
        mapped: Vec::new(),
        host_img: Vec::new(),
        img_dirty: Vec::new(),
    };
    let mut uc = match Unicorn::new_with_data(Arch::ARM, Mode::THUMB | Mode::MCLASS, ctx) {
        Ok(u) => u,
        Err(_) => return ((false, HashSet::new()), Vec::new()),
    };
    // _run_cov's map SET (image window + image + code
    // overlay, RAM windows with their fills, stack, scratch,
    // sentinel), mapped strictly largest-first, identical
    // for every run (Task GQ item 1, issue #2523 — see
    // runner::RAM_WINDOWS note); the regions do not overlap,
    // so map order is not guest-visible.
    uc.mem_map(IMG_WINDOW.0 as u64, IMG_WINDOW.1 as u64, Prot::ALL)
        .ok();
    for wi in [1usize, 2] {
        let (wbase, wsize) = RAM_WINDOWS[wi];
        uc.mem_map(wbase as u64, wsize as u64, Prot::ALL).ok();
    }
    uc.mem_map(VMA_STACK as u64, 0x10000, Prot::ALL).ok();
    uc.mem_map(VMA_SCRATCH as u64, 0x10000, Prot::ALL).ok();
    uc.mem_map(RAM_WINDOWS[0].0 as u64, RAM_WINDOWS[0].1 as u64, Prot::ALL)
        .ok();
    uc.mem_map(VMA_SENTINEL as u64, PAGE as u64, Prot::ALL).ok();
    uc.mem_write(FLASH_OF_RAW0 as u64, image).ok();
    uc.mem_write(addr as u64, code).ok();
    for (wbase, wsize) in RAM_WINDOWS {
        if case.zero_ram {
            uc.mem_write(wbase as u64, &vec![0u8; wsize as usize]).ok();
        } else {
            uc.mem_write(wbase as u64, &wincache::window(wbase, wsize, case.seed))
                .ok();
        }

    }
    uc.mem_write(VMA_SCRATCH as u64, &case.scratch).ok();
    uc.mem_write(VMA_SENTINEL as u64, &stub_page()).ok();
    apply_cov_pokes(&mut uc, opts, case.seed);

    install_cov_hooks(&mut uc);

    cov_tail(&mut uc, addr, &case.regs).0
}

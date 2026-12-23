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
//! Note: runner::run_vma demand-fills its windows, so the
//! same latent leak shape may live there; GM flags it in
//! RESULTS-GM §1 rather than changing GL's runner.

use std::collections::{HashMap, HashSet};

use unicorn_engine::unicorn_const::{Arch, HookType, MemType, Mode, Prot};
use unicorn_engine::{RegisterARM, Unicorn};

use crate::mt::{seeded_page, seeded_window, PyRandom};
use crate::runner::{
    stub_page, CallModel, CallSpec, FLASH_OF_RAW0, IMG_WINDOW, PAGE,
    RAM_WINDOWS, REG_IDS, VMA_SCRATCH, VMA_SENTINEL, VMA_STACK,
};

/// Seeded-window file cache. A window depends only on
/// (wbase, case) — the same 128 case indices recur for
/// every record in a tranche — so the daemon materialises
/// all of them once into a file (native MT generation is
/// ~35 ms per 12 MB; paying it per run dominated the cover
/// port's first build) and serves later runs with pread.
/// The bytes are the seeded_window bytes, unchanged; the
/// cache is a pure source swap. File layout: for each case
/// 0..128, the three RAM windows in order. A short or
/// missing file is regenerated (temp file + rename, so a
/// concurrent daemon's identical bytes are harmless).
mod wincache {
    use std::io::Write;
    use std::os::unix::fs::FileExt;
    use std::sync::OnceLock;

    use super::{seeded_window, RAM_WINDOWS};

    /// Case indices served from the file (the std coverage
    /// set is 0..128). Higher seeds — fq_steer's 10000+ grid,
    /// the formed chains' 1000+ indices — generate directly;
    /// they are per-call, not 128-batches.
    const CASES: u32 = 256;
    static FILE: OnceLock<Option<std::fs::File>> = OnceLock::new();

    fn total() -> u64 {
        RAM_WINDOWS.iter().map(|w| w.1 as u64).sum()
    }

    fn expected_len() -> u64 {
        total() * CASES as u64
    }

    fn cache_path() -> Option<std::path::PathBuf> {
        // Beside the crate's target dir (gitignored, on the
        // home disk — /tmp is a 512 MB tmpfs here).
        let exe = std::env::current_exe().ok()?;
        Some(exe.parent()?.parent()?.join("windows-cache-v1.bin"))
    }

    fn open() -> Option<&'static std::fs::File> {
        FILE.get_or_init(|| {
            let path = cache_path()?;
            if let Ok(m) = std::fs::metadata(&path) {
                if m.len() == expected_len() {
                    return std::fs::File::open(&path).ok();
                }
            }
            let tmp = path.with_extension(format!("tmp{}", std::process::id()));
            let mut f = std::fs::File::create(&tmp).ok()?;
            for case in 0..CASES {
                for (wbase, wsize) in RAM_WINDOWS {
                    if f.write_all(&seeded_window(wbase, wsize, case)).is_err() {
                        return None;
                    }
                }
            }
            drop(f);
            if std::fs::rename(&tmp, &path).is_err() {
                let _ = std::fs::remove_file(&tmp);
                if !matches!(std::fs::metadata(&path),
                             Ok(m) if m.len() == expected_len()) {
                    return None;
                }
            }
            std::fs::File::open(&path).ok()
        })
        .as_ref()
    }

    /// The seeded window bytes for (wbase, case), from the
    /// cache file when available, generated directly
    /// otherwise (identical bytes either way).
    pub fn window(wbase: u32, wsize: u32, case: u32) -> Vec<u8> {
        if case < CASES {
            if let Some(f) = open() {
                let wi = RAM_WINDOWS
                    .iter()
                    .position(|w| w.0 == wbase && w.1 == wsize);
                if let Some(wi) = wi {
                    let prefix: u64 = RAM_WINDOWS[..wi]
                        .iter()
                        .map(|w| w.1 as u64)
                        .sum();
                    let off = case as u64 * total() + prefix;
                    let mut buf = vec![0u8; wsize as usize];
                    if f.read_exact_at(&mut buf, off).is_ok() {
                        return buf;
                    }
                }
            }
        }
        seeded_window(wbase, wsize, case)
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
    calls: HashMap<Option<u32>, u32>,
    hits: HashSet<u32>,
    out_trace: Vec<(u32, u32, u32, u32)>, // (addr, LR, PC after, SP)
    case: u32,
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

pub fn run_cov(
    image: &[u8],
    code: &[u8],
    addr: u32,
    case: &CovCase,
    opts: &CovOpts,
) -> (bool, HashSet<u32>) {
    run_cov_traced(image, code, addr, case, opts).0
}

/// As run_cov, plus the out-of-span hook trace (the
/// abstraction points, in order) for parity debugging.
pub fn run_cov_traced(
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
        hits: HashSet::new(),
        out_trace: Vec::new(),
        case: case.seed,
    };
    let mut uc = match Unicorn::new_with_data(Arch::ARM, Mode::THUMB | Mode::MCLASS, ctx) {
        Ok(u) => u,
        Err(_) => return ((false, HashSet::new()), Vec::new()),
    };
    // _run_cov's map set, in its order: image window +
    // image + code overlay, RAM windows with their fills,
    // stack, scratch, sentinel.
    uc.mem_map(IMG_WINDOW.0 as u64, IMG_WINDOW.1 as u64, Prot::ALL)
        .ok();
    uc.mem_write(FLASH_OF_RAW0 as u64, image).ok();
    uc.mem_write(addr as u64, code).ok();
    for (wbase, wsize) in RAM_WINDOWS {
        uc.mem_map(wbase as u64, wsize as u64, Prot::ALL).ok();
        if case.zero_ram {
            uc.mem_write(wbase as u64, &vec![0u8; wsize as usize]).ok();
        } else {
            uc.mem_write(wbase as u64, &wincache::window(wbase, wsize, case.seed))
                .ok();
        }
    }
    uc.mem_map(VMA_STACK as u64, 0x10000, Prot::ALL).ok();
    uc.mem_map(VMA_SCRATCH as u64, 0x10000, Prot::ALL).ok();
    uc.mem_write(VMA_SCRATCH as u64, &case.scratch).ok();
    uc.mem_map(VMA_SENTINEL as u64, PAGE as u64, Prot::ALL).ok();
    uc.mem_write(VMA_SENTINEL as u64, &stub_page()).ok();
    for (paddr, data) in &opts.pokes {
        if uc.mem_write(*paddr as u64, data).is_err() {
            let page = paddr & !(PAGE - 1);
            if uc.mem_map(page as u64, PAGE as u64, Prot::ALL).is_ok() {
                uc.mem_write(page as u64, &seeded_page(page, case.seed))
                    .ok();
                uc.mem_write(*paddr as u64, data).ok();
            }
        }
    }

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
            uc.mem_write(page as u64, &fill).ok();
            true
        },
    )
    .ok();

    // ---- code hook: hit recording + callee abstraction ----
    uc.add_code_hook(1, 0, |uc, address, _size| {
        let address = address as u32;
        {
            let d = uc.get_data();
            if d.span_lo <= address && address < d.span_hi {
                uc.get_data_mut().hits.insert(address);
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
                let (key, vals) = if let Some(v) = model.by_addr.get(&address) {
                    (Some(address), Some(v))
                } else if let Some(v) = &model.indirect {
                    (None, Some(v))
                } else {
                    (None, None)
                };
                if let Some(vals) = vals {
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
                        uc.mem_write(basev.wrapping_add(*off) as u64, data).ok();
                    }
                    for (aaddr, data) in &abs_writes {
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

    for (i, rid) in REG_IDS.iter().enumerate() {
        uc.reg_write(*rid, case.regs[i] as u64).ok();
    }
    uc.reg_write(RegisterARM::SP, (VMA_STACK + 0x8000) as u64).ok();
    uc.reg_write(RegisterARM::LR, (VMA_SENTINEL | 1) as u64).ok();
    let _ = uc.emu_start((addr | 1) as u64, VMA_SENTINEL as u64, 0, 40000);
    let pc = uc.reg_read(RegisterARM::PC).unwrap_or(0) as u32;
    let hits = std::mem::take(&mut uc.get_data_mut().hits);
    let out = std::mem::take(&mut uc.get_data_mut().out_trace);
    ((pc == VMA_SENTINEL, hits), out)
}

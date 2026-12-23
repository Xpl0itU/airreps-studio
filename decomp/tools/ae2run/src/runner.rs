//! run_vma: a behaviour-identical port of ae2_probe._run_vma's
//! environment model (default + declared models), minus the
//! fault_page model (only fault_check_vma uses it; out of scope
//! for the semantic_check_vma contract — see RESULTS-GL).
//!
//! Performance shape (GL profiling): the Python runner pays
//! ~43 ms per run writing the full flash image + 12 MB of
//! seeded RAM into a fresh Unicorn instance and ~90–200 ms
//! generating the seeded windows. Here the image window and
//! the RAM windows are DEMAND-FILLED by the invalid-memory
//! hook with exactly the bytes the Python model pre-writes
//! (image bytes / seeded pages), so a run materialises only
//! the pages the code actually touches. Observable semantics
//! are unchanged: every read returns the same bytes, writes
//! land on the same pages, and the snapshot reconstructs the
//! same regions (untouched window pages hold their seeded
//! fill by construction).

use std::collections::{HashMap, HashSet};

use unicorn_engine::unicorn_const::{Arch, HookType, MemType, Mode, Prot};
use unicorn_engine::{RegisterARM, Unicorn};

use crate::mt::{seeded_page, seeded_window};

pub const FLASH_OF_RAW0: u32 = 0x0812_2000;
pub const IMG_WINDOW: (u32, u32) = (0x0800_0000, 0x100_0000);
pub const RAM_WINDOWS: [(u32, u32); 3] =
    [(0x0000_0000, 0x4000), (0x0400_0000, 0x80_0000), (0x1400_0000, 0x40_0000)];
pub const VMA_STACK: u32 = 0x2000_0000;
pub const VMA_SCRATCH: u32 = 0x3000_0000;
pub const VMA_SENTINEL: u32 = 0x7000_0000;
pub const PAGE: u32 = 0x1000;
const IT_MASK: u32 = (0x3 << 25) | (0x3F << 10);

#[derive(Clone, Debug)]
pub enum CallSpec {
    Ret(u32),
    Dict {
        ret: u32,
        writes: Vec<(usize, u32, Vec<u8>)>,
        abs_writes: Vec<(u32, Vec<u8>)>,
    },
}

#[derive(Clone, Debug, Default)]
pub struct CallModel {
    pub by_addr: HashMap<u32, Vec<CallSpec>>,
    pub indirect: Option<Vec<CallSpec>>,
}

#[derive(Clone, Debug, Default)]
pub struct RunOpts {
    pub cap: u64,
    pub lo: Option<u32>,
    pub call_model: Option<CallModel>,
    pub env_advance: Option<(usize, u32, u32)>,
    pub callees: Vec<u32>,
    pub pokes: Vec<(u32, Vec<u8>)>,
    pub sp_shift: i64,
    pub entry_apsr: Option<u32>,
    pub observe_s0: bool,
    pub entry_regs_addr: Option<u32>,
    pub it_arms: HashSet<u32>,
}

#[derive(Clone, Debug)]
pub struct Snap {
    pub regs: [u32; 13],
    pub sp: u32,
    pub s0: Option<u32>,
    pub scratch: Vec<u8>,
    pub stack: Vec<u8>,
    /// Sparse RAM-window state: per window, the touched pages
    /// whose content differs from the seeded fill (or from the
    /// zero fill for zero_ram runs). All other pages hold the
    /// fill by construction.
    pub wins: [Vec<(u32, Vec<u8>)>; 3],
    /// Written demand pages outside every window, first-touch
    /// order (the Python mem dict's page_* entries).
    pub pages: Vec<(u32, Vec<u8>)>,
    pub case: u32,
    pub zero_ram: bool,
}

#[derive(Clone, Debug)]
pub enum RunErr {
    Fault(String),
    DidNotReturn,
}

// demand page kinds
const K_STUB: u8 = 0;
const K_DATA: u8 = 1; // outside-window data page (seeded fill)
const K_CONTENT: u8 = 2; // image/RAM-window content page

struct Ctx {
    span_lo: u32,
    span_hi: u32,
    callees: HashSet<u32>,
    it_arms: HashSet<u32>,
    call_model: Option<CallModel>,
    calls: HashMap<Option<u32>, u32>,
    demand: Vec<(u32, u8)>, // (page, kind), first-touch order
    prev: Option<u32>,
    case: u32,
    zero_ram: bool,
    env_advance: Option<(u32, u32)>, // (waddr, step)
    image: Vec<u8>,
}

/// The fill bytes for an image-window page: image bytes where
/// the image covers the page, zeros elsewhere in the window
/// (the Python model mem_maps the window zero-filled and
/// writes the image at FLASH_OF_RAW0).
pub(crate) fn image_page(image: &[u8], page: u32) -> Vec<u8> {
    let mut out = vec![0u8; PAGE as usize];
    let start = page as i64 - FLASH_OF_RAW0 as i64;
    let end = start + PAGE as i64;
    let lo = start.max(0);
    let hi = end.min(image.len() as i64);
    if lo < hi {
        out[(lo - start) as usize..(hi - start) as usize]
            .copy_from_slice(&image[lo as usize..hi as usize]);
    }
    out
}

pub(crate) fn in_window(page: u32, win: (u32, u32)) -> bool {
    win.0 <= page && page < win.0 + win.1
}

pub(crate) fn stub_page() -> Vec<u8> {
    let mut v = Vec::with_capacity(PAGE as usize);
    for _ in 0..PAGE / 2 {
        v.extend_from_slice(&[0x70, 0x47]);
    }
    v
}

/// Mini Thumb decode for the ArrivalTracker: is the instruction
/// at `prev` a BL / BLX-immediate to `address`, a BLX-register,
/// or neither? Mirrors itstate_fix.ArrivalTracker.is_call_arrival
/// (capstone decode of the 4 bytes at prev & ~1).
fn is_call_arrival(uc: &mut Unicorn<Ctx>, prev: u32, address: u32) -> bool {
    let base = prev & !1;
    let raw = match uc.mem_read_as_vec(base as u64, 4) {
        Ok(r) => r,
        Err(_) => return true, // undecodable: old behaviour
    };
    let hw1 = u16::from_le_bytes([raw[0], raw[1]]) as u32;
    let hw2 = u16::from_le_bytes([raw[2], raw[3]]) as u32;
    if hw1 & 0xF800 == 0xF000 {
        let is_bl = hw2 & 0xF800 == 0xF800;
        let is_blx = hw2 & 0xF800 == 0xE800;
        if is_bl || is_blx {
            let s = (hw1 >> 10) & 1;
            let imm10 = hw1 & 0x3FF;
            let j1 = (hw2 >> 13) & 1;
            let j2 = (hw2 >> 11) & 1;
            let imm11 = hw2 & 0x7FF;
            let i1 = 1 ^ j1 ^ s;
            let i2 = 1 ^ j2 ^ s;
            let off25 = (s << 24) | (i1 << 23) | (i2 << 22) | (imm10 << 12) | (imm11 << 1);
            let off = if off25 & (1 << 24) != 0 {
                (off25 | 0xFE00_0000) as i32
            } else {
                off25 as i32
            };
            let mut target = (base as i64 + 4 + off as i64) as u32;
            if is_blx {
                target &= !3;
            }
            return (target & !1) == address;
        }
        return false;
    }
    if hw1 & 0xFF87 == 0x4780 {
        return address != base + 2;
    }
    false
}

fn upsert_demand(ctx: &mut Ctx, page: u32, kind: u8) {
    if let Some(e) = ctx.demand.iter_mut().find(|(p, _)| *p == page) {
        e.1 = kind;
    } else {
        ctx.demand.push((page, kind));
    }
}

pub fn run_vma(
    image: &[u8],
    code: &[u8],
    addr: u32,
    regs_in: &[u32; 13],
    scratch_in: &[u8],
    case: u32,
    zero_ram: bool,
    opts: &RunOpts,
) -> Result<Snap, RunErr> {
    let ctx = Ctx {
        span_lo: opts.lo.unwrap_or(addr),
        span_hi: addr + code.len() as u32,
        callees: opts.callees.iter().cloned().collect(),
        it_arms: opts.it_arms.clone(),
        call_model: opts.call_model.clone(),
        calls: HashMap::new(),
        demand: Vec::new(),
        prev: None,
        case,
        zero_ram,
        env_advance: opts
            .env_advance
            .map(|(r, off, step)| (regs_in[r].wrapping_add(off), step)),
        image: image.to_vec(),
    };
    let mut uc = Unicorn::new_with_data(Arch::ARM, Mode::THUMB | Mode::MCLASS, ctx)
        .map_err(|e| RunErr::Fault(err_str(&e)))?;

    // Pre-mapped regions: stack, scratch (with input), sentinel,
    // and the code's own pages (image fill + code overlay). The
    // image window and RAM windows are demand-filled by the
    // hook below.
    uc.mem_map(VMA_STACK as u64, 0x10000, Prot::ALL)
        .map_err(|e| RunErr::Fault(err_str(&e)))?;
    uc.mem_map(VMA_SCRATCH as u64, 0x10000, Prot::ALL)
        .map_err(|e| RunErr::Fault(err_str(&e)))?;
    uc.mem_write(VMA_SCRATCH as u64, scratch_in).ok();
    uc.mem_map(VMA_SENTINEL as u64, PAGE as u64, Prot::ALL)
        .map_err(|e| RunErr::Fault(err_str(&e)))?;
    uc.mem_write(VMA_SENTINEL as u64, &stub_page()).ok();
    {
        let first = addr & !(PAGE - 1);
        let last = (addr + code.len() as u32 - 1) & !(PAGE - 1);
        let mut p = first;
        loop {
            uc.mem_map(p as u64, PAGE as u64, Prot::ALL).ok();
            uc.mem_write(p as u64, &image_page(image, p)).ok();
            // pages materialised here hold image content; the
            // snapshot never reads the image window back.
            if p == last {
                break;
            }
            p += PAGE;
        }
        uc.mem_write(addr as u64, code).ok();
    }
    for (paddr, data) in &opts.pokes {
        if uc.mem_write(*paddr as u64, data).is_err() {
            let page = paddr & !(PAGE - 1);
            if uc.mem_map(page as u64, PAGE as u64, Prot::ALL).is_ok() {
                let fill = if in_window(page, IMG_WINDOW) {
                    image_page(image, page)
                } else if RAM_WINDOWS.iter().any(|w| in_window(page, *w)) {
                    if zero_ram {
                        vec![0u8; PAGE as usize]
                    } else {
                        seeded_page(page, case)
                    }
                } else {
                    seeded_page(page, case)
                };
                uc.mem_write(page as u64, &fill).ok();
                uc.mem_write(*paddr as u64, data).ok();
                // GM fix (RESULTS-GM S2): a page materialised
                // by the poke fallback must enter the demand
                // ledger, or the snapshot never reads it back
                // and function writes to that page are lost —
                // the Python model pre-maps the windows and
                // snapshots them whole. Convicted on
                // 0x081e54ec: a poke at 0x0402464c, the orig
                // stores 0x01 over it, the Rust snapshot
                // reported the window unchanged.
                if RAM_WINDOWS.iter().any(|w| in_window(page, *w)) {
                    upsert_demand(uc.get_data_mut(), page, K_CONTENT);
                } else if !in_window(page, IMG_WINDOW) {
                    upsert_demand(uc.get_data_mut(), page, K_DATA);
                }
            }
        }
    }
    if let Some(er_addr) = opts.entry_regs_addr {
        let mut page = Vec::with_capacity(40);
        for v in &regs_in[4..13] {
            page.extend_from_slice(&v.to_le_bytes());
        }
        page.extend_from_slice(&(VMA_SENTINEL | 1).to_le_bytes());
        uc.mem_map(er_addr as u64, PAGE as u64, Prot::ALL).ok();
        uc.mem_write(er_addr as u64, &page).ok();
    }

    // ---- invalid-memory hook: demand fill ----
    uc.add_mem_hook(
        HookType::MEM_INVALID,
        1,
        0,
        |uc, mem_type, address, _size, _value| {
            let page = (address as u32) & !(PAGE - 1);
            if page as u64 + PAGE as u64 >= 0x1_0000_0000 {
                return false; // FO: never map the wrapping top page
            }
            let (fill, kind) = {
                let d = uc.get_data();
                if in_window(page, IMG_WINDOW) {
                    (image_page(&d.image, page), K_CONTENT)
                } else if RAM_WINDOWS.iter().any(|w| in_window(page, *w)) {
                    if d.zero_ram {
                        (vec![0u8; PAGE as usize], K_CONTENT)
                    } else {
                        (seeded_page(page, d.case), K_CONTENT)
                    }
                } else if mem_type == MemType::FETCH_UNMAPPED {
                    (stub_page(), K_STUB)
                } else if matches!(mem_type, MemType::READ_UNMAPPED | MemType::WRITE_UNMAPPED) {
                    (seeded_page(page, d.case), K_DATA)
                } else {
                    return false;
                }
            };
            if uc.mem_map(page as u64, PAGE as u64, Prot::ALL).is_err() {
                return false;
            }
            uc.mem_write(page as u64, &fill).ok();
            upsert_demand(uc.get_data_mut(), page, kind);
            true
        },
    )
    .map_err(|e| RunErr::Fault(err_str(&e)))?;

    // ---- code hook: IT guard + arrival + callee abstraction ----
    uc.add_code_hook(1, 0, |uc, address, _size| {
        let address = address as u32;
        let (span_lo, span_hi) = {
            let d = uc.get_data();
            (d.span_lo, d.span_hi)
        };
        if span_lo <= address && address < span_hi {
            let in_callees = uc.get_data().callees.contains(&address);
            let arrival = match uc.get_data().prev {
                Some(p) if in_callees => is_call_arrival(uc, p, address),
                _ => false,
            };
            if !in_callees || !arrival {
                if !uc.get_data().it_arms.is_empty()
                    && !uc.get_data().it_arms.contains(&address)
                {
                    if let Ok(cpsr) = uc.reg_read(RegisterARM::CPSR) {
                        if cpsr as u32 & IT_MASK != 0 {
                            uc.reg_write(RegisterARM::CPSR, (cpsr as u32 & !IT_MASK) as u64)
                                .ok();
                        }
                    }
                }
                uc.get_data_mut().prev = Some(address);
                return;
            }
        }
        if VMA_SENTINEL <= address && address < VMA_SENTINEL + PAGE {
            return;
        }
        // callee abstraction, with the optional call model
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
                        let basev = uc.reg_read(reg_id(*regidx)).unwrap_or(0) as u32;
                        uc.mem_write(basev.wrapping_add(*off) as u64, data).ok();
                    }
                    for (aaddr, data) in &abs_writes {
                        uc.mem_write(*aaddr as u64, data).ok();
                    }
                    uc.reg_write(RegisterARM::R0, ret as u64).ok();
                }
            }
        }
        let lr = uc.reg_read(RegisterARM::LR).unwrap_or(0);
        uc.reg_write(RegisterARM::PC, lr).ok();
    })
    .map_err(|e| RunErr::Fault(err_str(&e)))?;

    // ---- env_advance read hook ----
    if opts.env_advance.is_some() {
        uc.add_mem_hook(HookType::MEM_READ, 1, 0, |uc, _t, address, size, _v| {
            if let Some((waddr, wstep)) = uc.get_data().env_advance {
                let address = address as u32;
                if (address <= waddr && waddr + 4 <= address + size as u32)
                    || address == waddr
                {
                    if let Ok(cur) = uc.mem_read_as_vec(waddr as u64, 4) {
                        let cur = u32::from_le_bytes([cur[0], cur[1], cur[2], cur[3]]);
                        uc.mem_write(waddr as u64, &cur.wrapping_add(wstep).to_le_bytes())
                            .ok();
                    }
                }
            }
            true
        })
        .map_err(|e| RunErr::Fault(err_str(&e)))?;
    }

    for (i, rid) in REG_IDS.iter().enumerate() {
        uc.reg_write(*rid, regs_in[i] as u64).ok();
    }
    let sp0 = (VMA_STACK + 0x8000) as i64;
    uc.reg_write(RegisterARM::SP, (sp0 + opts.sp_shift) as u64).ok();
    uc.reg_write(RegisterARM::LR, (VMA_SENTINEL | 1) as u64).ok();
    if let Some(apsr) = opts.entry_apsr {
        uc.reg_write(RegisterARM::APSR, apsr as u64).ok();
    }

    let emu = uc.emu_start((addr | 1) as u64, VMA_SENTINEL as u64, 0, opts.cap as usize);
    let pc = uc.reg_read(RegisterARM::PC).unwrap_or(0) as u32;
    if let Err(e) = emu {
        if pc != VMA_SENTINEL {
            return Err(RunErr::Fault(err_str(&e)));
        }
    }
    if pc != VMA_SENTINEL {
        return Err(RunErr::DidNotReturn);
    }

    // ---- snapshot ----
    let mut regs = [0u32; 13];
    for (i, rid) in REG_IDS.iter().enumerate() {
        regs[i] = uc.reg_read(*rid).unwrap_or(0) as u32;
    }
    let s0 = if opts.observe_s0 {
        Some(uc.reg_read(RegisterARM::S0).unwrap_or(0) as u32)
    } else {
        None
    };
    let sp = uc.reg_read(RegisterARM::SP).unwrap_or(0) as u32;
    let scratch = uc
        .mem_read_as_vec(VMA_SCRATCH as u64, 0x10000)
        .unwrap_or_default();
    let stack = uc
        .mem_read_as_vec((VMA_STACK + 0x4000) as u64, 0x4000)
        .unwrap_or_default();
    let demand: Vec<(u32, u8)> = uc.get_data().demand.clone();
    let mut wins: [Vec<(u32, Vec<u8>)>; 3] = [Vec::new(), Vec::new(), Vec::new()];
    let mut pages: Vec<(u32, Vec<u8>)> = Vec::new();
    for (page, kind) in &demand {
        match *kind {
            K_CONTENT => {
                for (wi, w) in RAM_WINDOWS.iter().enumerate() {
                    if in_window(*page, *w) {
                        let content = uc
                            .mem_read_as_vec(*page as u64, PAGE as usize)
                            .unwrap_or_default();
                        let fill = if zero_ram {
                            vec![0u8; PAGE as usize]
                        } else {
                            seeded_page(*page, case)
                        };
                        if content != fill {
                            wins[wi].push((*page, content));
                        }
                    }
                }
            }
            K_DATA => {
                let content = uc
                    .mem_read_as_vec(*page as u64, PAGE as usize)
                    .unwrap_or_default();
                if content != seeded_page(*page, case) {
                    pages.push((*page, content));
                }
            }
            _ => {}
        }
    }
    Ok(Snap {
        regs,
        sp,
        s0,
        scratch,
        stack,
        wins,
        pages,
        case,
        zero_ram,
    })
}

pub const REG_IDS: [RegisterARM; 13] = [
    RegisterARM::R0,
    RegisterARM::R1,
    RegisterARM::R2,
    RegisterARM::R3,
    RegisterARM::R4,
    RegisterARM::R5,
    RegisterARM::R6,
    RegisterARM::R7,
    RegisterARM::R8,
    RegisterARM::R9,
    RegisterARM::R10,
    RegisterARM::R11,
    RegisterARM::R12,
];

fn reg_id(i: usize) -> RegisterARM {
    REG_IDS[i]
}

/// uc_strerror text, matching CPython unicorn's UcError str
/// (unicorn-engine's Display renders the same string).
pub fn err_str(e: &unicorn_engine::unicorn_const::uc_error) -> String {
    format!("{e}")
}

/// Full seeded window (kept for the GL bench subcommand).
pub fn bench_seeded() {
    use std::time::Instant;
    let t = Instant::now();
    for c in 0..20u32 {
        let _ = seeded_window(0x0400_0000, 0x80_0000, c);
        let _ = seeded_window(0x1400_0000, 0x40_0000, c);
    }
    println!(
        "seeded windows (12MB) avg: {:.2} ms",
        t.elapsed().as_secs_f64() * 1000.0 / 20.0
    );
}

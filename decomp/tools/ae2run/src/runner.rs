//! run_vma: a behaviour-identical port of ae2_probe._run_vma's
//! environment model (default + declared models), minus the
//! fault_page model (only fault_check_vma uses it; out of scope
//! for the semantic_check_vma contract — see RESULTS-GL).
//!
//! Environment shape (Task GN, closing the GM S1 flag): the
//! image window and the RAM windows are PRE-MAPPED and
//! PRE-FILLED exactly like the Python model (seeded fills
//! served by the cover job's window cache). GL's original
//! demand-fill shape was faster, but it is observably unsafe
//! in this Unicorn: a MEM_INVALID write-fault retry mid-run
//! (a wide conditional store inside an IT block) leaves state
//! in which a later code-hook callee redirect is not honoured
//! for the target's first instruction -- convicted on the
//! coverage runner, 0x082a099c cases 11/35 (RESULTS-GM S1).
//! With the windows pre-mapped, in-window faults cannot
//! occur; the invalid-memory hook survives only for
//! out-of-window accesses, exactly the Python model's own
//! exposure. The snapshot reads the windows back whole and
//! reports the pages differing from the fill, as _snap does.

use std::collections::{HashMap, HashSet};

use unicorn_engine::unicorn_const::{Arch, HookType, MemType, Mode, Prot};
use unicorn_engine::{RegisterARM, Unicorn};

use crate::mt::{seeded_page, seeded_window};

pub const FLASH_OF_RAW0: u32 = 0x0812_2000;
pub const IMG_WINDOW: (u32, u32) = (0x0800_0000, 0x100_0000);
pub const RAM_WINDOWS: [(u32, u32); 3] =
    [(0x0000_0000, 0x4000), (0x0400_0000, 0x80_0000), (0x1400_0000, 0x40_0000)];
/// Region map order (Task GQ item 1): strictly descending
/// size, identical for every run — the workaround for
/// Unicorn issue #2523 (2.1.4): a larger region mapped after
/// a smaller one can be assigned a ram_addr range overlapping
/// the smaller region's, after which guest stores to the data
/// region invalidate the code region's TBs (reporter: 549k
/// spurious invalidations/100 s; zero with largest-first).
/// The full sequence in both runners: image window 16 MB,
/// RAM 8 MB, RAM 4 MB, stack 64 KB, scratch 64 KB, RAM 16 KB,
/// sentinel 4 KB; per-run extras (entry-regs / demand /
/// poke-fallback pages, all 4 KB) come last.

pub const VMA_STACK: u32 = 0x2000_0000;
pub const VMA_SCRATCH: u32 = 0x3000_0000;
pub const VMA_SENTINEL: u32 = 0x7000_0000;
pub const PAGE: u32 = 0x1000;

/// A page-aligned host buffer backing one guest region via
/// uc_mem_map_ptr (Task GS item 3). The pools own these for
/// the RAM windows, the stack and the scratch: guest reads
/// and writes land in the buffer directly, so fills and the
/// snapshot move bytes in Rust instead of traversing
/// libunicorn's flatview read/write paths per call (the
/// profile's 18.9% + 10.9% leaf shares, RESULTS-GR §3).
/// The API-mapped path remains for every other region and
/// for the fresh-instance fallback.
pub(crate) struct AlignedBuf {
    ptr: *mut u8,
    len: usize,
}

impl AlignedBuf {
    pub fn new(len: usize) -> Self {
        let layout = std::alloc::Layout::from_size_align(len, PAGE as usize)
            .expect("region layout");
        let ptr = unsafe { std::alloc::alloc_zeroed(layout) };
        assert!(!ptr.is_null(), "region allocation failed");
        AlignedBuf { ptr, len }
    }

    pub fn as_slice(&self) -> &[u8] {
        unsafe { std::slice::from_raw_parts(self.ptr, self.len) }
    }

    pub fn as_mut_slice(&mut self) -> &mut [u8] {
        unsafe { std::slice::from_raw_parts_mut(self.ptr, self.len) }
    }

    fn map_ptr(&self) -> *mut std::ffi::c_void {
        self.ptr as *mut std::ffi::c_void
    }
}

impl Drop for AlignedBuf {
    fn drop(&mut self) {
        let layout = std::alloc::Layout::from_size_align(self.len, PAGE as usize)
            .expect("region layout");
        unsafe { std::alloc::dealloc(self.ptr, layout) }
    }
}

/// The ptr-backed regions of one pooled instance, in
/// RAM_WINDOWS order plus stack and scratch.
pub(crate) struct PoolBufs {
    pub wins: [AlignedBuf; 3],
    pub stack: AlignedBuf,
    pub scratch: AlignedBuf,
}

impl PoolBufs {
    pub(crate) fn new() -> Self {
        PoolBufs {
            wins: [
                AlignedBuf::new(RAM_WINDOWS[0].1 as usize),
                AlignedBuf::new(RAM_WINDOWS[1].1 as usize),
                AlignedBuf::new(RAM_WINDOWS[2].1 as usize),
            ],
            stack: AlignedBuf::new(0x10000),
            scratch: AlignedBuf::new(0x10000),
        }
    }

    /// Map every buffer as its guest region (largest-first
    /// order, as everywhere: image is mapped by the caller
    /// before this, then 8 MB, 4 MB, stack, scratch, 16 KB).
    pub(crate) fn map_all<D>(&self, uc: &mut Unicorn<D>) -> Result<(), RunErr> {
        unsafe {
            uc.mem_map_ptr(
                RAM_WINDOWS[1].0 as u64,
                RAM_WINDOWS[1].1 as u64,
                Prot::ALL,
                self.wins[1].map_ptr(),
            )
            .map_err(|e| RunErr::Fault(err_str(&e)))?;
            uc.mem_map_ptr(
                RAM_WINDOWS[2].0 as u64,
                RAM_WINDOWS[2].1 as u64,
                Prot::ALL,
                self.wins[2].map_ptr(),
            )
            .map_err(|e| RunErr::Fault(err_str(&e)))?;
            uc.mem_map_ptr(VMA_STACK as u64, 0x10000, Prot::ALL, self.stack.map_ptr())
                .map_err(|e| RunErr::Fault(err_str(&e)))?;
            uc.mem_map_ptr(
                VMA_SCRATCH as u64,
                0x10000,
                Prot::ALL,
                self.scratch.map_ptr(),
            )
            .map_err(|e| RunErr::Fault(err_str(&e)))?;
            uc.mem_map_ptr(
                RAM_WINDOWS[0].0 as u64,
                RAM_WINDOWS[0].1 as u64,
                Prot::ALL,
                self.wins[0].map_ptr(),
            )
            .map_err(|e| RunErr::Fault(err_str(&e)))?;
        }
        Ok(())
    }
}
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
    /// Task GW (M1): per-callsite specs, keyed by the address
    /// of the call instruction. At an abstracted call a site
    /// entry for the last in-span instruction executed (the
    /// call instruction) wins over the per-target entry,
    /// which wins over the indirect entry. Empty = the
    /// pre-GW contract, bit-identical.
    pub by_site: HashMap<u32, Vec<CallSpec>>,
}

/// Counter key for one resolved call-model entry (Task GW:
/// site entries count separately from target entries).
#[derive(Clone, Copy, PartialEq, Eq, Hash)]
pub enum CallKey {
    Target(u32),
    Site(u32),
    Indirect,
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
    /// Task IU: count instructions executed at in-span
    /// addresses (see Ctx::insns). Default false; only the
    /// "pair"/"pair_batch" jobs' opt-in "count" flag sets
    /// it, via formed::run_pair_counted. No other job kind
    /// is affected.
    pub count: bool,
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
    calls: HashMap<CallKey, u32>,
    demand: Vec<(u32, u8)>, // (page, kind), first-touch order
    prev: Option<u32>,
    case: u32,
    zero_ram: bool,
    env_advance: Option<(u32, u32)>, // (waddr, step)
    image: Vec<u8>,
    /// Pages this run mapped outside the baseline regions
    /// (the entry-regs page). Pooled runs unmap them at the
    /// end of the run; demand pages are tracked in `demand`.
    /// Unused on the fresh path. (Task GQ item 2.)
    extra_maps: Vec<u32>,
    /// Image-window pages a HOST-side write touched this run
    /// (pokes, call-model writes, env-advance write). Host
    /// writes do not invalidate TBs, so a pooled instance must
    /// ctl_remove_cache these pages once it has restored
    /// their pristine bytes. Unused on the fresh path.
    host_img: Vec<u32>,
    /// Image-window pages the GUEST wrote this run (tracked
    /// by a MEM_WRITE hook over the image window). A pooled
    /// instance restores their pristine bytes at the end of
    /// the run. Unused on the fresh path.
    img_dirty: Vec<u32>,
    /// Task IU: instruction counting (only when RunOpts::
    /// count). insns increments once per code-hook firing
    /// that the hook itself classifies as an executed
    /// in-span instruction (the in-span branch that sets
    /// `prev`): abstracted callee targets, the return
    /// sentinel, out-of-span stub pages and tail-executed
    /// bodies never reach that branch, so the metric is
    /// exactly "instructions executed at addresses inside
    /// [span_lo, span_hi)". Observational only.
    count: bool,
    insns: u64,
    /// Task OC phase 0 (NX §1.1): true while the run is
    /// executing an out-of-span body reached by a NON-call
    /// arrival (tail branch / fallthrough span exit). The
    /// pre-OC hook abstracted every out-of-span arrival —
    /// call or tail — so a tail callee's real effects never
    /// materialised and a candidate that simply returned
    /// produced the same observable. While this is set,
    /// out-of-span instructions execute from the image;
    /// only CALL arrivals are still abstracted. Cleared
    /// when execution returns into the span or reaches
    /// the sentinel page; reset per run like `prev`.
    tail_exec: bool,
}

/// Record the image-window pages covered by a host-side
/// write of `len` bytes at `addr` (see Ctx::host_img).
fn note_host_write(ctx: &mut Ctx, addr: u32, len: usize) {
    if len == 0 {
        return;
    }
    let (lo, hi) = IMG_WINDOW;
    let end = (addr as u64).saturating_add(len as u64);
    if (addr as u64) < lo as u64 + hi as u64 && end > lo as u64 {
        let first = addr.max(lo) & !(PAGE - 1);
        let last = ((end.min((lo + hi) as u64) - 1) as u32) & !(PAGE - 1);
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
    call_arrival_decode(hw1, hw2, base, address)
}

/// The pure decode behind is_call_arrival (split out so the
/// arrival classification is unit-testable without a
/// Unicorn instance): true iff the instruction (hw1, hw2)
/// at `base` is a call whose target is `address`. Tail
/// forms — B.W / B / BX register — decode false, which is
/// what lets the code hook execute them instead of
/// abstracting them (Task OC phase 0, NX §1.1).
fn call_arrival_decode(hw1: u32, hw2: u32, base: u32, address: u32) -> bool {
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

#[cfg(test)]
mod arrival_tests {
    use super::call_arrival_decode;

    // Real stock bytes (dossier-verified): BL at
    // 0x082110e6 to 0x08212ec4 is a call arrival at its
    // target, not at any other address.
    #[test]
    fn bl_wide_is_call_at_target_only() {
        assert!(call_arrival_decode(0xF001, 0xFEED, 0x0821_10E6, 0x0821_2EC4));
        assert!(!call_arrival_decode(0xF001, 0xFEED, 0x0821_10E6, 0x0821_2EC6));
    }

    // Real stock bytes: the B.W tail at 0x081dbfbe to
    // 0x081dbaa0 (NX R1 F5's dropped callee) is NOT a
    // call arrival — it must execute, not abstract.
    #[test]
    fn b_wide_is_not_call() {
        assert!(!call_arrival_decode(0xF7FF, 0xBD6F, 0x081D_BFBE, 0x081D_BAA0));
    }

    // BLX r3 (0x4798): a call to anywhere but the
    // fallthrough; BX r3 (0x4718): the tail form, not a
    // call.
    #[test]
    fn blx_reg_is_call_bx_reg_is_tail() {
        assert!(call_arrival_decode(0x4798, 0, 0x1000, 0x2000));
        assert!(!call_arrival_decode(0x4798, 0, 0x1000, 0x1002));
        assert!(!call_arrival_decode(0x4718, 0, 0x1000, 0x2000));
    }

    // An ordinary in-body instruction (movs r0, #0) is
    // neither.
    #[test]
    fn plain_insn_is_not_call() {
        assert!(!call_arrival_decode(0x2000, 0, 0x1000, 0x2000));
    }
}

fn upsert_demand(ctx: &mut Ctx, page: u32, kind: u8) {
    if let Some(e) = ctx.demand.iter_mut().find(|(p, _)| *p == page) {
        e.1 = kind;
    } else {
        ctx.demand.push((page, kind));
    }
}

/// Install run_vma's hooks on an instance (shared by the
/// fresh path and the GQ item-2 pool: the closures read
/// everything from the instance's Ctx, so one installation
/// serves every run of a pooled instance).
fn install_vma_hooks(uc: &mut Unicorn<Ctx>, with_env: bool) -> Result<(), RunErr> {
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
                if uc.get_data().count {
                    uc.get_data_mut().insns += 1;
                }
                // Back in the span: any tail execution is
                // over (Task OC phase 0).
                uc.get_data_mut().tail_exec = false;
                uc.get_data_mut().prev = Some(address);
                return;
            }
        }
        if VMA_SENTINEL <= address && address < VMA_SENTINEL + PAGE {
            uc.get_data_mut().tail_exec = false;
            return;
        }
        // Out-of-span arrival (Task OC phase 0, NX §1.1):
        // classify by the last executed instruction. A CALL
        // arrival (BL/BLX) falls through to the callee
        // abstraction below, exactly as before — including
        // from inside a tail-executed body, where the
        // abstraction's PC=LR returns into that body (prev
        // still names the call instruction there, and the
        // return address does not decode as its target, so
        // the next firing executes normally). A NON-call
        // arrival (tail branch / fallthrough span exit)
        // EXECUTES the target body from the image instead:
        // set tail_exec and keep prev updated per
        // instruction so nested arrivals classify the same
        // way. No instruction counting here — the count
        // stays in-span only.
        {
            let call_arrival = match uc.get_data().prev {
                Some(p) => is_call_arrival(uc, p, address),
                None => false,
            };
            if !call_arrival {
                let d = uc.get_data_mut();
                d.tail_exec = true;
                d.prev = Some(address);
                return;
            }
        }
        // callee abstraction, with the optional call model.
        // Task GW (M1): a per-callsite entry (keyed by prev,
        // the last in-span instruction executed — the call
        // instruction) wins over the per-target entry.
        let mut spec_hit: Option<CallSpec> = None;
        {
            let d = uc.get_data_mut();
            if let Some(model) = &d.call_model {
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
                let (key, vals) = match resolved {
                    Some((k, v)) => (Some(k), Some(v)),
                    None => (None, None),
                };
                if let (Some(key), Some(vals)) = (key, vals) {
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
                        let target = basev.wrapping_add(*off);
                        note_host_write(uc.get_data_mut(), target, data.len());
                        uc.mem_write(target as u64, data).ok();
                    }
                    for (aaddr, data) in &abs_writes {
                        note_host_write(uc.get_data_mut(), *aaddr, data.len());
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
    if with_env {
        uc.add_mem_hook(HookType::MEM_READ, 1, 0, |uc, _t, address, size, _v| {
            if let Some((waddr, wstep)) = uc.get_data().env_advance {
                let address = address as u32;
                if (address <= waddr && waddr + 4 <= address + size as u32)
                    || address == waddr
                {
                    if let Ok(cur) = uc.mem_read_as_vec(waddr as u64, 4) {
                        let cur = u32::from_le_bytes([cur[0], cur[1], cur[2], cur[3]]);
                        note_host_write(uc.get_data_mut(), waddr, 4);
                        uc.mem_write(waddr as u64, &cur.wrapping_add(wstep).to_le_bytes())
                            .ok();
                    }
                }
            }
            true
        })
        .map_err(|e| RunErr::Fault(err_str(&e)))?;
    }

    // ---- image-window write tracking (pool hygiene) ----
    // Records the image-window pages the guest writes, so a
    // pooled instance can restore their pristine bytes at
    // the end of the run. Ranged to the image window, so
    // RAM/stack/scratch writes never dispatch it. Populates
    // a field the fresh path never reads.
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
    .map_err(|e| RunErr::Fault(err_str(&e)))?;
    Ok(())
}

/// The register set a pooled instance resets between runs:
/// everything run_vma's entry writes do not cover, captured
/// from the fresh instance at pool build (CPSR/APSR last —
/// APSR is the flags view of CPSR, so it is written after
/// CPSR to land the captured flag bits). Entry writes
/// (R0–R12, SP, LR, APSR-when-given) are applied after the
/// reset, exactly as on a fresh instance. Task HG: the
/// M-class special registers a guest can write via MSR
/// (BASEPRI / BASEPRI_MAX / PRIMASK / FAULTMASK / CONTROL)
/// close the list — an interrupt-mask helper that executes
/// `msr basepri` left BASEPRI set in the pooled instance,
/// and the next run's `mrs basepri_max` read the residue
/// instead of the fresh 0 (0x08342dd8 / 0x08342ea8: the
/// pooled daemon diverged from the fresh/Python run on
/// every case after the first).
pub(crate) const RESET_REGS: &[RegisterARM] = &[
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
    RegisterARM::SP,
    RegisterARM::LR,
    RegisterARM::PC,
    RegisterARM::S0,
    RegisterARM::S1,
    RegisterARM::S2,
    RegisterARM::S3,
    RegisterARM::S4,
    RegisterARM::S5,
    RegisterARM::S6,
    RegisterARM::S7,
    RegisterARM::S8,
    RegisterARM::S9,
    RegisterARM::S10,
    RegisterARM::S11,
    RegisterARM::S12,
    RegisterARM::S13,
    RegisterARM::S14,
    RegisterARM::S15,
    RegisterARM::S16,
    RegisterARM::S17,
    RegisterARM::S18,
    RegisterARM::S19,
    RegisterARM::S20,
    RegisterARM::S21,
    RegisterARM::S22,
    RegisterARM::S23,
    RegisterARM::S24,
    RegisterARM::S25,
    RegisterARM::S26,
    RegisterARM::S27,
    RegisterARM::S28,
    RegisterARM::S29,
    RegisterARM::S30,
    RegisterARM::S31,
    RegisterARM::FPSCR,
    RegisterARM::FPEXC,
    RegisterARM::CPSR,
    RegisterARM::APSR,
    RegisterARM::BASEPRI,
    RegisterARM::BASEPRI_MAX,
    RegisterARM::PRIMASK,
    RegisterARM::FAULTMASK,
    RegisterARM::CONTROL,
];

pub(crate) fn capture_reset_regs<D>(uc: &Unicorn<D>) -> Vec<(RegisterARM, u64)> {
    RESET_REGS
        .iter()
        .map(|r| (*r, uc.reg_read(*r).unwrap_or(0)))
        .collect()
}

pub(crate) fn write_reset_regs<D>(uc: &mut Unicorn<D>, reset: &[(RegisterARM, u64)]) {
    for (r, v) in reset {
        uc.reg_write(*r, *v).ok();
    }
}

/// Apply the declared entry pokes (shared by the fresh path
/// and the GQ item-2 pool): direct writes, with the
/// map-and-fill fallback for unmapped targets.
fn apply_pokes(
    uc: &mut Unicorn<Ctx>,
    image: &[u8],
    opts: &RunOpts,
    zero_ram: bool,
    case: u32,
) {
    for (paddr, data) in &opts.pokes {
        note_host_write(uc.get_data_mut(), *paddr, data.len());
        if uc.mem_write(*paddr as u64, data).is_err() {
            let page = paddr & !(PAGE - 1);
            if uc.mem_map(page as u64, PAGE as u64, Prot::ALL).is_ok() {
                uc.get_data_mut().extra_maps.push(page);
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
}

/// run_vma_filled dispatch: the GQ item-2 pooled runner
/// first (unless AE2RUN_POOL=0 or the pool cannot serve
/// this run), the fresh-instance implementation as the
/// fallback. The fills contract is unchanged: fills_in,
/// when passed, carries exactly the canonical fills for
/// (case, zero_ram).
#[allow(clippy::too_many_arguments)]
pub fn run_vma_filled(
    image: &[u8],
    code: &[u8],
    addr: u32,
    regs_in: &[u32; 13],
    scratch_in: &[u8],
    case: u32,
    zero_ram: bool,
    opts: &RunOpts,
    fills_in: Option<&[std::sync::Arc<Vec<u8>>; 3]>,
) -> Result<Snap, RunErr> {
    if pooling_enabled() {
        if let Some(r) = run_vma_pooled(
            image,
            code,
            addr,
            regs_in,
            scratch_in,
            case,
            zero_ram,
            opts,
            fills_in,
        ) {
            return r;
        }
    }
    run_vma_fresh(
        image, code, addr, regs_in, scratch_in, case, zero_ram, opts, fills_in,
    )
}

// ---- instance pooling (Task GQ item 2) ----
//
// GN deferred instance reuse pending its own parity
// campaign; this is that campaign's design. One pooled
// instance per hook shape (plain / env-advance), created
// once with the canonical largest-first layout, the code
// image loaded, the hooks installed once; per run the
// state a fresh instance would have is re-established
// explicitly:
//
// - registers: the reset set captured at build is written
//   back (RESET_REGS), then the run's entry writes land
//   exactly as on a fresh instance;
// - RAM windows: rewritten with the case's fills (a pure
//   function of (case, zero_ram)), zero_ram included — the
//   previous run's dirt is overwritten wholesale;
// - stack: re-zeroed (64 KB); scratch: rewritten with the
//   run's input plus a zero tail;
// - image window: pages the guest wrote (MEM_WRITE hook,
//   Ctx::img_dirty) or a host-side write touched
//   (Ctx::host_img) are restored to their pristine bytes
//   and ctl_remove_cache'd (host writes do not invalidate
//   TBs; guest writes are SMC-handled by Unicorn itself,
//   the remove_cache there is belt-and-braces);
// - the code overlay is rewritten per run and its range
//   ctl_remove_cache'd before running (research 3.1 rule
//   2: a host rewrite in a live instance);
// - pages mapped during the run (demand ledger +
//   poke-fallback/entry-regs pages in extra_maps) are
//   unmapped again, returning the region set to baseline;
// - the sentinel page is rewritten with the return stub.
//
// Why not Unicorn's CoW contexts (the research's first
// design): on the pinned 2.1.4, context_restore after
// runs whose MEM_INVALID hook mapped pages mid-execution
// segfaults the daemon (bisection in RESULTS-GQ section
// 2: hooks off -> survives; MEM_INVALID hook only ->
// segfaults within a few cases; a context cycle without
// hooks survives). The manual discipline above avoids
// uc_context entirely; every element is an operation the
// fresh path already performs. The instance is recycled
// after a Fault-classified run, after any pool-internal
// failure, and every 8192 runs; a pool-internal failure
// before the verdict falls back to the fresh path for
// that run instead of inventing a verdict.
//
// Soundness rests on the reset checklist above being
// complete; the gate is the parity campaign in
// RESULTS-GQ section 2 (GL parity + GM fail probe + GN
// mutation battery, all green on the pooled build).
// AE2RUN_POOL=0 disables pooling.

pub(crate) fn pooling_enabled() -> bool {
    static ON: std::sync::OnceLock<bool> = std::sync::OnceLock::new();
    *ON.get_or_init(|| std::env::var("AE2RUN_POOL").map(|v| v != "0").unwrap_or(true))
}

struct VmaPool {
    uc: Unicorn<'static, Ctx>,
    reset_regs: Vec<(RegisterARM, u64)>,
    image: Vec<u8>,
    tag: u64,
    dirty: bool,
    runs: u32,
    /// Task GS item 3: the ptr-backed regions.
    bufs: PoolBufs,
    /// The (case, zero_ram) whose fills the buffers
    /// currently hold in pristine form (dirty pages are
    /// restored at cleanup, so between runs the buffers
    /// are always pristine for cur_key). None = contents
    /// unknown (build, or a run that produced no snapshot):
    /// the next run reloads the fills wholesale.
    cur_key: Option<(u32, bool)>,
    cur_fills: Option<[std::sync::Arc<Vec<u8>>; 3]>,
}

fn build_vma_pool(image: &[u8], with_env: bool, tag: u64) -> Option<VmaPool> {
    let ctx = Ctx {
        span_lo: 0,
        span_hi: 0,
        callees: HashSet::new(),
        it_arms: HashSet::new(),
        call_model: None,
        calls: HashMap::new(),
        demand: Vec::new(),
        prev: None,
        case: 0,
        zero_ram: false,
        env_advance: None,
        image: image.to_vec(),
        extra_maps: Vec::new(),
        host_img: Vec::new(),
        img_dirty: Vec::new(),
        count: false,
        insns: 0,
        tail_exec: false,
    };
    let mut uc = Unicorn::new_with_data(Arch::ARM, Mode::THUMB | Mode::MCLASS, ctx).ok()?;
    install_vma_hooks(&mut uc, with_env).ok()?;
    uc.mem_map(IMG_WINDOW.0 as u64, IMG_WINDOW.1 as u64, Prot::ALL)
        .ok()?;
    // Task GS item 3: RAM windows, stack and scratch are
    // ptr-backed by the pool's own buffers; the image
    // window and the sentinel stay API-mapped.
    let bufs = PoolBufs::new();
    bufs.map_all(&mut uc).ok()?;
    uc.mem_map(VMA_SENTINEL as u64, PAGE as u64, Prot::ALL)
        .ok()?;
    uc.mem_write(FLASH_OF_RAW0 as u64, image).ok()?;
    uc.mem_write(VMA_SENTINEL as u64, &stub_page()).ok()?;
    let reset_regs = capture_reset_regs(&uc);
    Some(VmaPool {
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

impl VmaPool {
    /// One pooled run. None = a pool-internal failure
    /// before the verdict existed; the caller falls back
    /// to the fresh path for this run.
    #[allow(clippy::too_many_arguments)]
    fn run(
        &mut self,
        image: &[u8],
        code: &[u8],
        addr: u32,
        regs_in: &[u32; 13],
        scratch_in: &[u8],
        case: u32,
        zero_ram: bool,
        opts: &RunOpts,
        fills_in: Option<&[std::sync::Arc<Vec<u8>>; 3]>,
    ) -> Option<Result<Snap, RunErr>> {
        let fills: [std::sync::Arc<Vec<u8>>; 3] = if zero_ram {
            RAM_WINDOWS.map(|(_, ws)| crate::cover::wincache::zero_window(ws))
        } else if let Some(f) = fills_in {
            [f[0].clone(), f[1].clone(), f[2].clone()]
        } else {
            RAM_WINDOWS.map(|(wb, ws)| crate::cover::wincache::window(wb, ws, case))
        };
        // registers back to the fresh-instance state
        write_reset_regs(&mut self.uc, &self.reset_regs);
        {
            let d = self.uc.get_data_mut();
            d.span_lo = opts.lo.unwrap_or(addr);
            d.span_hi = addr + code.len() as u32;
            d.callees = opts.callees.iter().cloned().collect();
            d.it_arms = opts.it_arms.clone();
            d.call_model = opts.call_model.clone();
            d.calls.clear();
            d.demand.clear();
            d.prev = None;
            d.case = case;
            d.zero_ram = zero_ram;
            d.env_advance = opts
                .env_advance
                .map(|(r, off, step)| (regs_in[r].wrapping_add(off), step));
            d.extra_maps.clear();
            d.host_img.clear();
            d.img_dirty.clear();
            d.count = opts.count;
            d.insns = 0;
            d.tail_exec = false;
        }
        // RAM windows (Task GS items 2+3): the buffers ARE
        // the guest windows. On a (case, zero_ram) change
        // the new fills are copied in wholesale (one memcpy
        // per window, no flatview traversal); on a repeat
        // the buffers already hold the pristine fills --
        // the previous run's dirty pages were restored at
        // its cleanup from its own snapshot diff.
        if self.cur_key != Some((case, zero_ram)) {
            for wi in 0..3 {
                self.bufs.wins[wi]
                    .as_mut_slice()
                    .copy_from_slice(&fills[wi]);
            }
            self.cur_key = Some((case, zero_ram));
            self.cur_fills = Some(fills.clone());
        }
        // code overlay: restore the pristine image pages
        // first — a previous run's longer code must not
        // leak past this run's code end (the bytes beyond
        // are read as literal pools and fallthrough; the
        // parity campaign convicted exactly this on
        // 0x081cf1f4 case 21) — then write the code and
        // evict TBs over the whole touched pages (a host
        // rewrite inside a live instance).
        let mut overlay_pages: Vec<u32> = Vec::new();
        if !code.is_empty() {
            let first_page = addr & !(PAGE - 1);
            let last_page = (addr + code.len() as u32 - 1) & !(PAGE - 1);
            let mut page = first_page;
            loop {
                let pristine = image_page(&self.image, page);
                self.uc.mem_write(page as u64, &pristine).ok();
                overlay_pages.push(page);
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
        // stack re-zeroed; scratch rewritten (+ zero tail:
        // a previous run's longer scratch must not leak
        // past this run's input) -- straight into the
        // ptr-backed buffers (Task GS item 3).
        self.bufs.stack.as_mut_slice().fill(0);
        {
            let sbuf = self.bufs.scratch.as_mut_slice();
            sbuf[..scratch_in.len()].copy_from_slice(scratch_in);
            sbuf[scratch_in.len()..].fill(0);
        }
        apply_pokes(&mut self.uc, image, opts, zero_ram, case);
        if let Some(er_addr) = opts.entry_regs_addr {
            let mut page = Vec::with_capacity(40);
            for v in &regs_in[4..13] {
                page.extend_from_slice(&v.to_le_bytes());
            }
            page.extend_from_slice(&(VMA_SENTINEL | 1).to_le_bytes());
            if self
                .uc
                .mem_map(er_addr as u64, PAGE as u64, Prot::ALL)
                .is_ok()
            {
                self.uc.get_data_mut().extra_maps.push(er_addr);
            }
            // If the target page was already mapped (e.g.
            // inside the image window), the write lands in
            // persistent memory: track it for the cleanup
            // restore like every other host write.
            note_host_write(self.uc.get_data_mut(), er_addr, page.len());
            self.uc.mem_write(er_addr as u64, &page).ok();
        }
        let vals: [u64; 13] = regs_in.map(|r| r as u64);
        self.uc.reg_write_batch(&REG_IDS, &vals, 13).ok();
        let sp0 = (VMA_STACK + 0x8000) as i64;
        self.uc
            .reg_write(RegisterARM::SP, (sp0 + opts.sp_shift) as u64)
            .ok();
        self.uc
            .reg_write(RegisterARM::LR, (VMA_SENTINEL | 1) as u64)
            .ok();
        if let Some(apsr) = opts.entry_apsr {
            self.uc.reg_write(RegisterARM::APSR, apsr as u64).ok();
        }
        let emu = self.uc.emu_start(
            (addr | 1) as u64,
            VMA_SENTINEL as u64,
            0,
            opts.cap as usize,
        );
        let pc = self.uc.reg_read(RegisterARM::PC).unwrap_or(0) as u32;
        let fault = match &emu {
            Err(e) if pc != VMA_SENTINEL => Some(err_str(e)),
            _ => None,
        };
        let result = if let Some(m) = fault {
            Err(RunErr::Fault(m))
        } else if pc != VMA_SENTINEL {
            Err(RunErr::DidNotReturn)
        } else {
            Ok(take_snapshot(
                &mut self.uc,
                &fills,
                case,
                zero_ram,
                opts.observe_s0,
                Some(&self.bufs),
            ))
        };
        if opts.count {
            LAST_COUNT.with(|c| c.set(Some(self.uc.get_data().insns)));
        }
        // Task GS item 4 (write-tracked reset): restore
        // exactly the pages the snapshot diffed against the
        // fill -- the run's whole dirty set, host-side
        // writes included, since the diff is content-based.
        // The buffers then hold pristine fills for cur_key
        // again. A run with no snapshot leaves the contents
        // unknown: cur_key is dropped and the next run
        // reloads wholesale.
        match &result {
            Ok(snap) => {
                for wi in 0..3 {
                    let (wbase, _) = RAM_WINDOWS[wi];
                    for (page, _) in &snap.wins[wi] {
                        let off = (page - wbase) as usize;
                        self.bufs.wins[wi].as_mut_slice()
                            [off..off + PAGE as usize]
                            .copy_from_slice(
                                &fills[wi][off..off + PAGE as usize],
                            );
                    }
                }
            }
            Err(_) => {
                self.cur_key = None;
                self.cur_fills = None;
            }
        }
        // Cleanup: restore the image-window pages this run
        // dirtied (guest or host side) to their pristine
        // bytes and evict their TBs; unmap the pages this
        // run mapped; rewrite the return stub.
        let (demand, extra, host_img, img_dirty) = {
            let d = self.uc.get_data_mut();
            (
                std::mem::take(&mut d.demand),
                std::mem::take(&mut d.extra_maps),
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
        // Task HG: the code overlay's pages join the
        // restore set. The start-of-run restore above only
        // covers the NEXT run's own code pages, so a longer
        // candidate overlay left its tail bytes in image
        // pages past a shorter original's span — and the
        // original's literal pool can live in exactly that
        // page (0x082d4fac: pool word at 0x082d5000, one
        // page past its 74-byte span; the pooled original
        // read the previous candidate's bytes there and
        // diverged from the fresh/Python run). Restoring
        // the overlay pages at cleanup makes "the image
        // window is pristine between runs" a pool
        // invariant, not a per-run hope.
        for p in &overlay_pages {
            if !img_pages.contains(p) {
                img_pages.push(*p);
            }
        }
        for page in &img_pages {
            let pristine = image_page(&self.image, *page);
            self.uc.mem_write(*page as u64, &pristine).ok();
            self.uc
                .ctl_remove_cache(*page as u64, (*page + PAGE) as u64)
                .ok();
        }
        let mut broken = false;
        let demand_pages: HashSet<u32> = demand.iter().map(|(p, _)| *p).collect();
        for page in &demand_pages {
            if self.uc.mem_unmap(*page as u64, PAGE as u64).is_err() {
                broken = true;
            }
        }
        for page in &extra {
            if demand_pages.contains(page) {
                continue;
            }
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
        let tbfe = tb_flush_every();
        if tbfe > 0 && self.runs % tbfe == 0 {
            self.uc.ctl_flush_tb().ok();
        }
        if broken || matches!(result, Err(RunErr::Fault(_))) || self.runs >= 8192 {
            self.dirty = true;
        }
        Some(result)
    }
}

std::thread_local! {
    static VMA_POOLS: std::cell::RefCell<[Option<VmaPool>; 2]> =
        std::cell::RefCell::new([None, None]);
}

#[allow(clippy::too_many_arguments)]
fn run_vma_pooled(
    image: &[u8],
    code: &[u8],
    addr: u32,
    regs_in: &[u32; 13],
    scratch_in: &[u8],
    case: u32,
    zero_ram: bool,
    opts: &RunOpts,
    fills_in: Option<&[std::sync::Arc<Vec<u8>>; 3]>,
) -> Option<Result<Snap, RunErr>> {
    // The pools are keyed to the daemon's resident image:
    // set_image_tag runs on every image load, so a tag
    // change rebuilds them. No tag (tag == 0) means no
    // image was ever declared — stay on the fresh path.
    let tag = IMAGE_TAG.load(std::sync::atomic::Ordering::Relaxed);
    if tag == 0 {
        return None;
    }
    let slot = if opts.env_advance.is_some() { 1 } else { 0 };
    VMA_POOLS.with(|cell| {
        let mut cell = cell.borrow_mut();
        let stale = match &cell[slot] {
            None => true,
            Some(p) => p.dirty || p.tag != tag,
        };
        if stale {
            cell[slot] = build_vma_pool(image, slot == 1, tag);
        }
        cell[slot].as_mut()?.run(
            image,
            code,
            addr,
            regs_in,
            scratch_in,
            case,
            zero_ram,
            opts,
            fills_in,
        )
    })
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
    run_vma_filled(image, code, addr, regs_in, scratch_in, case,
                   zero_ram, opts, None)
}

std::thread_local! {
    /// Task IU: the in-span instruction count of the most
    /// recent counted run ON THIS THREAD, set by the pooled
    /// and fresh paths at the end of a run whose opts.count
    /// was set. run_vma_counted clears it before the run
    /// and reads it immediately after, on the same thread,
    /// so parallel pair_batch workers never cross-read.
    static LAST_COUNT: std::cell::Cell<Option<u64>> =
        const { std::cell::Cell::new(None) };
}

/// run_vma_filled with instruction counting forced on:
/// returns the run's result and its in-span executed-
/// instruction count (None when the run produced no
/// snapshot — an errored side has no meaningful total).
/// The original-side cache is deliberately NOT used here:
/// a cached snapshot carries no execution to count, and
/// re-execution is deterministic, so the snapshot (and
/// therefore every verdict built on it) is the same one
/// the cached path returns.
#[allow(clippy::too_many_arguments)]
pub fn run_vma_counted(
    image: &[u8],
    code: &[u8],
    addr: u32,
    regs_in: &[u32; 13],
    scratch_in: &[u8],
    case: u32,
    zero_ram: bool,
    opts: &RunOpts,
    fills_in: Option<&[std::sync::Arc<Vec<u8>>; 3]>,
) -> (Result<Snap, RunErr>, Option<u64>) {
    let mut o = opts.clone();
    o.count = true;
    LAST_COUNT.with(|c| c.set(None));
    let res = run_vma_filled(image, code, addr, regs_in, scratch_in,
                             case, zero_ram, &o, fills_in);
    let n = if res.is_ok() {
        LAST_COUNT.with(|c| c.get())
    } else {
        None
    };
    (res, n)
}

/// The fresh-instance implementation behind run_vma_filled:
/// one new Unicorn instance per run, discarded after. As
/// run_vma, with the RAM-window fills supplied by the
/// caller. The fills are a pure function of (case,
/// zero_ram); a differential's two sides share one case, so
/// the caller generates them once instead of per run
/// (GN lever 3: generation is the pre-mapped shape's main
/// per-run cost).
#[allow(clippy::too_many_arguments)]
fn run_vma_fresh(
    image: &[u8],
    code: &[u8],
    addr: u32,
    regs_in: &[u32; 13],
    scratch_in: &[u8],
    case: u32,
    zero_ram: bool,
    opts: &RunOpts,
    fills_in: Option<&[std::sync::Arc<Vec<u8>>; 3]>,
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
        extra_maps: Vec::new(),
        host_img: Vec::new(),
        img_dirty: Vec::new(),
        count: opts.count,
        insns: 0,
        tail_exec: false,
    };
    let mut uc = Unicorn::new_with_data(Arch::ARM, Mode::THUMB | Mode::MCLASS, ctx)
        .map_err(|e| RunErr::Fault(err_str(&e)))?;

    // Pre-mapped regions: the same map SET as _run_vma
    // (image window + image + code overlay, RAM windows with
    // their seeded (or zero) fills, stack, scratch with
    // input, sentinel), but mapped strictly largest-first
    // (RAM_MAP_ORDER, issue #2523) and identical for every
    // run; the regions do not overlap, so map order is not
    // guest-visible. The fills are kept for the snapshot's
    // page diff.
    uc.mem_map(IMG_WINDOW.0 as u64, IMG_WINDOW.1 as u64, Prot::ALL)
        .map_err(|e| RunErr::Fault(err_str(&e)))?;
    for wi in [1usize, 2] {
        let (wbase, wsize) = RAM_WINDOWS[wi];
        uc.mem_map(wbase as u64, wsize as u64, Prot::ALL)
            .map_err(|e| RunErr::Fault(err_str(&e)))?;
    }
    uc.mem_map(VMA_STACK as u64, 0x10000, Prot::ALL)
        .map_err(|e| RunErr::Fault(err_str(&e)))?;
    uc.mem_map(VMA_SCRATCH as u64, 0x10000, Prot::ALL)
        .map_err(|e| RunErr::Fault(err_str(&e)))?;
    uc.mem_map(RAM_WINDOWS[0].0 as u64, RAM_WINDOWS[0].1 as u64, Prot::ALL)
        .map_err(|e| RunErr::Fault(err_str(&e)))?;
    uc.mem_map(VMA_SENTINEL as u64, PAGE as u64, Prot::ALL)
        .map_err(|e| RunErr::Fault(err_str(&e)))?;
    uc.mem_write(FLASH_OF_RAW0 as u64, image).ok();
    uc.mem_write(addr as u64, code).ok();
    let mut fills: [std::sync::Arc<Vec<u8>>; 3] = [
        std::sync::Arc::new(Vec::new()),
        std::sync::Arc::new(Vec::new()),
        std::sync::Arc::new(Vec::new()),
    ];
    for (wi, (wbase, wsize)) in RAM_WINDOWS.iter().enumerate() {
        fills[wi] = if let Some(f) = fills_in {
            f[wi].clone()
        } else if zero_ram {
            crate::cover::wincache::zero_window(*wsize)
        } else {
            crate::cover::wincache::window(*wbase, *wsize, case)
        };
        uc.mem_write(*wbase as u64, &fills[wi]).ok();
    }
    uc.mem_write(VMA_SCRATCH as u64, scratch_in).ok();
    uc.mem_write(VMA_SENTINEL as u64, &stub_page()).ok();
    apply_pokes(&mut uc, image, opts, zero_ram, case);
    if let Some(er_addr) = opts.entry_regs_addr {
        let mut page = Vec::with_capacity(40);
        for v in &regs_in[4..13] {
            page.extend_from_slice(&v.to_le_bytes());
        }
        page.extend_from_slice(&(VMA_SENTINEL | 1).to_le_bytes());
        uc.mem_map(er_addr as u64, PAGE as u64, Prot::ALL).ok();
        uc.mem_write(er_addr as u64, &page).ok();
    }

    install_vma_hooks(&mut uc, opts.env_advance.is_some())?;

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
    if opts.count {
        LAST_COUNT.with(|c| c.set(Some(uc.get_data().insns)));
    }

    Ok(take_snapshot(&mut uc, &fills, case, zero_ram, opts.observe_s0, None))
}

/// The post-run snapshot (shared by the fresh path and the
/// GQ item-2 pool): registers, scratch/stack readback, and
/// the window diff against the fills.
fn take_snapshot(
    uc: &mut Unicorn<Ctx>,
    fills: &[std::sync::Arc<Vec<u8>>; 3],
    case: u32,
    zero_ram: bool,
    observe_s0: bool,
    bufs: Option<&PoolBufs>,
) -> Snap {
    // ---- snapshot ----
    let mut regs = [0u32; 13];
    for (i, rid) in REG_IDS.iter().enumerate() {
        regs[i] = uc.reg_read(*rid).unwrap_or(0) as u32;
    }
    let s0 = if observe_s0 {
        Some(uc.reg_read(RegisterARM::S0).unwrap_or(0) as u32)
    } else {
        None
    };
    let sp = uc.reg_read(RegisterARM::SP).unwrap_or(0) as u32;
    // Task GS item 4: with ptr-backed regions the snapshot
    // reads the host buffers directly -- no 12 MB of
    // uc_mem_read through the flatview path, and the only
    // window bytes copied out are the pages that differ
    // from the fill (the sparse diff below, as before).
    let scratch = match bufs {
        Some(b) => b.scratch.as_slice().to_vec(),
        None => uc
            .mem_read_as_vec(VMA_SCRATCH as u64, 0x10000)
            .unwrap_or_default(),
    };
    let stack = match bufs {
        Some(b) => b.stack.as_slice()[0x4000..0x8000].to_vec(),
        None => uc
            .mem_read_as_vec((VMA_STACK + 0x4000) as u64, 0x4000)
            .unwrap_or_default(),
    };
    let demand: Vec<(u32, u8)> = uc.get_data().demand.clone();
    let mut wins: [Vec<(u32, Vec<u8>)>; 3] = [Vec::new(), Vec::new(), Vec::new()];
    let mut pages: Vec<(u32, Vec<u8>)> = Vec::new();
    // Window snapshot: read each RAM window back whole (as
    // _snap does) and report the pages differing from the
    // fill. The demand ledger now only carries out-of-window
    // pages (K_DATA); in-window pages can no longer appear
    // in it, and the poke fallback's K_CONTENT upserts land
    // on pre-mapped pages this readback already covers.
    for (wi, (wbase, wsize)) in RAM_WINDOWS.iter().enumerate() {
        let owned;
        let content: &[u8] = match bufs {
            Some(b) => b.wins[wi].as_slice(),
            None => {
                owned = uc
                    .mem_read_as_vec(*wbase as u64, *wsize as usize)
                    .unwrap_or_default();
                &owned
            }
        };
        for (off, chunk) in content.chunks(PAGE as usize).enumerate() {
            let fill = &fills[wi][off * PAGE as usize..(off + 1) * PAGE as usize];
            if chunk != fill {
                wins[wi].push((wbase + (off as u32) * PAGE, chunk.to_vec()));
            }
        }
    }
    for (page, kind) in &demand {
        match *kind {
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
    Snap {
        regs,
        sp,
        s0,
        scratch,
        stack,
        wins,
        pages,
        case,
        zero_ram,
    }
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

// ---- original-side memoisation (Task GN lever 1) ----
//
// For a fixed record + case + declared model options, the
// ORIGINAL's exit state is candidate-independent, and the
// steering / formed drivers re-run the same record against
// many candidates. The cache key serialises EVERYTHING
// run_vma reads for the run (image tag, code bytes, entry
// registers, the full scratch image, case, zero_ram, and
// every RunOpts field incl. the call model and pokes), and
// a hit is accepted only on a full key-material match --
// the hash is a bucket index, never the proof. Only Ok
// results are cached (faults are recomputed, as Python
// does). Bounded: the map clears itself past 2048 entries
// rather than growing without bound in a long session.

pub(crate) static IMAGE_TAG: std::sync::atomic::AtomicU64 = std::sync::atomic::AtomicU64::new(0);

fn fnv1a(bytes: &[u8]) -> u64 {
    let mut h: u64 = 0xcbf2_9ce4_8422_2325;
    for b in bytes {
        h ^= *b as u64;
        h = h.wrapping_mul(0x100_0000_01b3);
    }
    h
}

/// Called by the daemon when the resident image is (re)set;
/// part of every cache key, so a new image invalidates by
/// construction.
pub fn set_image_tag(image: &[u8]) {
    IMAGE_TAG.store(
        fnv1a(image) ^ (image.len() as u64).rotate_left(32),
        std::sync::atomic::Ordering::Relaxed,
    );
}

fn push_spec(out: &mut Vec<u8>, spec: &CallSpec) {
    match spec {
        CallSpec::Ret(v) => {
            out.push(0);
            out.extend_from_slice(&v.to_le_bytes());
        }
        CallSpec::Dict {
            ret,
            writes,
            abs_writes,
        } => {
            out.push(1);
            out.extend_from_slice(&ret.to_le_bytes());
            for (reg, off, data) in writes {
                out.extend_from_slice(&(*reg as u32).to_le_bytes());
                out.extend_from_slice(&off.to_le_bytes());
                out.extend_from_slice(&(data.len() as u32).to_le_bytes());
                out.extend_from_slice(data);
            }
            out.push(0xFE);
            for (a, data) in abs_writes {
                out.extend_from_slice(&a.to_le_bytes());
                out.extend_from_slice(&(data.len() as u32).to_le_bytes());
                out.extend_from_slice(data);
            }
            out.push(0xFF);
        }
    }
}

fn orig_key(
    code: &[u8],
    addr: u32,
    regs_in: &[u32; 13],
    scratch_in: &[u8],
    case: u32,
    zero_ram: bool,
    opts: &RunOpts,
) -> Vec<u8> {
    let mut k = Vec::with_capacity(code.len() + scratch_in.len() + 256);
    k.extend_from_slice(&IMAGE_TAG.load(std::sync::atomic::Ordering::Relaxed).to_le_bytes());
    k.extend_from_slice(&addr.to_le_bytes());
    k.extend_from_slice(&opts.cap.to_le_bytes());
    k.extend_from_slice(&opts.lo.unwrap_or(u32::MAX).to_le_bytes());
    k.extend_from_slice(&(code.len() as u32).to_le_bytes());
    k.extend_from_slice(code);
    for r in regs_in {
        k.extend_from_slice(&r.to_le_bytes());
    }
    k.extend_from_slice(&(scratch_in.len() as u32).to_le_bytes());
    k.extend_from_slice(scratch_in);
    k.extend_from_slice(&case.to_le_bytes());
    k.push(zero_ram as u8);
    k.extend_from_slice(&opts.sp_shift.to_le_bytes());
    k.push(opts.observe_s0 as u8);
    match opts.entry_apsr {
        Some(v) => {
            k.push(1);
            k.extend_from_slice(&v.to_le_bytes());
        }
        None => k.push(0),
    }
    match opts.entry_regs_addr {
        Some(v) => {
            k.push(1);
            k.extend_from_slice(&v.to_le_bytes());
        }
        None => k.push(0),
    }
    match &opts.env_advance {
        Some((r, off, step)) => {
            k.push(1);
            k.extend_from_slice(&(*r as u32).to_le_bytes());
            k.extend_from_slice(&off.to_le_bytes());
            k.extend_from_slice(&step.to_le_bytes());
        }
        None => k.push(0),
    }
    let mut callees: Vec<u32> = opts.callees.clone();
    callees.sort_unstable();
    for c in callees {
        k.extend_from_slice(&c.to_le_bytes());
    }
    k.push(0xFE);
    let mut arms: Vec<u32> = opts.it_arms.iter().cloned().collect();
    arms.sort_unstable();
    for a in arms {
        k.extend_from_slice(&a.to_le_bytes());
    }
    k.push(0xFE);
    let mut pokes: Vec<&(u32, Vec<u8>)> = opts.pokes.iter().collect();
    pokes.sort_by_key(|(a, _)| *a);
    for (a, data) in pokes {
        k.extend_from_slice(&a.to_le_bytes());
        k.extend_from_slice(&(data.len() as u32).to_le_bytes());
        k.extend_from_slice(data);
    }
    k.push(0xFE);
    match &opts.call_model {
        Some(m) => {
            k.push(1);
            let mut addrs: Vec<u32> = m.by_addr.keys().cloned().collect();
            addrs.sort_unstable();
            for a in addrs {
                k.extend_from_slice(&a.to_le_bytes());
                for spec in &m.by_addr[&a] {
                    push_spec(&mut k, spec);
                }
                k.push(0xFD);
            }
            if let Some(ind) = &m.indirect {
                k.push(0xFC);
                for spec in ind {
                    push_spec(&mut k, spec);
                }
            }
            if !m.by_site.is_empty() {
                k.push(0xFA);
                let mut sites: Vec<u32> = m.by_site.keys().cloned().collect();
                sites.sort_unstable();
                for s in sites {
                    k.extend_from_slice(&s.to_le_bytes());
                    for spec in &m.by_site[&s] {
                        push_spec(&mut k, spec);
                    }
                    k.push(0xFD);
                }
            }
        }
        None => k.push(0),
    }
    k
}

static ORIG_CACHE: std::sync::OnceLock<
    std::sync::Mutex<std::collections::HashMap<u64, (Vec<u8>, Snap)>>,
> = std::sync::OnceLock::new();

fn orig_bound() -> usize {
    static B: std::sync::OnceLock<usize> = std::sync::OnceLock::new();
    *B.get_or_init(|| {
        std::env::var("AE2RUN_ORIG_CACHE")
            .ok()
            .and_then(|s| s.parse::<usize>().ok())
            .filter(|n| *n > 0)
            .unwrap_or(128)
    })
}

/// Task PY W3: periodic Unicorn TB-cache flush interval
/// (per pooled run, AE2RUN_TB_FLUSH_EVERY); default 64.
/// The vendored unicorn-engine 2.1.5 bindings expose no
/// TB-cache size ctl — ctl_flush_tb is the only bound.
/// Measured: -12 MB session40 peak at no measurable CPU
/// cost (P1-W3-RESULTS).
pub fn tb_flush_every() -> u32 {
    static B: std::sync::OnceLock<u32> = std::sync::OnceLock::new();
    *B.get_or_init(|| {
        std::env::var("AE2RUN_TB_FLUSH_EVERY")
            .ok()
            .and_then(|s| s.parse::<u32>().ok())
            .unwrap_or(64)
    })
}

/// run_vma with the original-side cache. Sound only for the
/// ORIGINAL side of a differential (the candidate side is
/// never cached: it is the thing being tested).
#[allow(clippy::too_many_arguments)]
pub fn run_vma_orig_cached(
    image: &[u8],
    code: &[u8],
    addr: u32,
    regs_in: &[u32; 13],
    scratch_in: &[u8],
    case: u32,
    zero_ram: bool,
    opts: &RunOpts,
    fills_in: Option<&[std::sync::Arc<Vec<u8>>; 3]>,
) -> Result<Snap, RunErr> {
    let key = orig_key(code, addr, regs_in, scratch_in, case, zero_ram, opts);
    let bucket = fnv1a(&key);
    {
        let cache = ORIG_CACHE.get_or_init(|| std::sync::Mutex::new(HashMap::new()));
        let map = cache.lock().unwrap();
        if let Some((k, snap)) = map.get(&bucket) {
            if *k == key {
                return Ok(snap.clone());
            }
        }
    }
    let res = run_vma_filled(image, code, addr, regs_in, scratch_in,
                             case, zero_ram, opts, fills_in);
    if let Ok(snap) = &res {
        let cache = ORIG_CACHE.get_or_init(|| std::sync::Mutex::new(HashMap::new()));
        let mut map = cache.lock().unwrap();
        // Task PX: clear-at-bound at 128 entries (was a
        // 2048-entry cliff, ~292 MiB worst). An evicted
        // entry is recomputed identically by run_vma_filled.
        // Task PY W3: bound env-tunable for A/B measurement
        // (AE2RUN_ORIG_CACHE); unset = 128.
        if map.len() >= orig_bound() {
            map.clear();
        }
        map.insert(bucket, (key, snap.clone()));
    }
    res
}

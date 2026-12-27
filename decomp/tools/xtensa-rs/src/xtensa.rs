//! Route E Xtensa interpreter — Rust port of emulator/xtensa.ts
//! (Task IA). The TS core is the semantics of record; every decode
//! and execution rule here mirrors it line for line, including its
//! fail-faithful fault behaviour. See the TS module header for the
//! grading notes (firmware-proven vs modelled) that apply equally
//! to this port, and dsp-emu/docs/xtensa-execution.md.
//!
//! ASSUMPTION TRACK (emulator/xtensaAssumptions.ts, ported in
//! assumptions.rs): default OFF; with it off this core is
//! bit-identical to the verified TS core.

use crate::assumptions::{dens_extend, maddn_value, Assumptions};
use std::collections::{BTreeMap, HashMap};

// ---------------------------------------------------------------- faults

#[derive(Clone, Debug)]
pub struct Fault {
    /// "bus" | "usage" | "illegal" | "unimplemented" | "break"
    pub kind: &'static str,
    pub pc: u32,
    pub addr: Option<u32>,
    pub mnemonic: Option<String>,
    pub message: String,
}

impl Fault {
    fn new(kind: &'static str, pc: u32, message: String, addr: Option<u32>, mnemonic: Option<String>) -> Self {
        Fault { kind, pc, addr, mnemonic, message }
    }
    fn bus(pc: u32, message: String, addr: Option<u32>) -> Self {
        Fault::new("bus", pc, message, addr, None)
    }
}

type XResult<T> = Result<T, Fault>;

// ---------------------------------------------------------------- memory

pub const PAGE_BITS: u32 = 12;
pub const PAGE_SIZE: usize = 1 << PAGE_BITS;

/// Canonicalise a DSP virtual address to the physical address the
/// sparse store is keyed by (region 4 cached alias onto physical 0;
/// see the TS module for the firmware provenance).
pub fn canonical_address(addr: u32) -> u32 {
    if (0x8000_0000..0xa000_0000).contains(&addr) {
        addr - 0x8000_0000
    } else {
        addr
    }
}

#[derive(Clone, Copy, Debug)]
pub struct MmioAccess {
    pub write: bool,
    pub addr: u32,
    pub value: u32,
}

#[derive(Clone, Copy, Debug)]
pub struct FirstTouch {
    pub addr: u32,
    pub count: u64,
    pub write: bool,
    pub first_instruction: u64,
}

#[derive(Clone, Copy, PartialEq)]
enum ExtKind {
    Timer,
    Audio,
    CWindow,
    CGuard,
}

struct External {
    base: u32,
    size: u32,
    kind: ExtKind,
}

/// Sparse paged memory + the modelled MMIO windows. The MMIO state
/// lives here (the TS core keeps it in closure-captured maps); the
/// core syncs `cycles` / `instructions` / `clock_hz` into this
/// struct before every access so the timer model and the access
/// log see exactly the values the TS closures see.
pub struct Memory {
    pages: Vec<Option<Box<[u8; PAGE_SIZE]>>>,
    external: Vec<External>,
    pub cycles: u64,
    pub instructions: u64,
    pub clock_hz: u64,
    pub mmio_log: Vec<MmioAccess>,
    pub mmio_first_touch: HashMap<u32, FirstTouch>,
    pub mmio_first_touch_order: Vec<u32>,
    pub timer_store: BTreeMap<u32, u32>,
    pub audio_store: BTreeMap<u32, u32>,
    pub c_store: BTreeMap<u32, u32>,
}

impl Memory {
    pub fn new() -> Self {
        Memory {
            pages: vec![None; 1 << 20],
            external: Vec::new(),
            cycles: 0,
            instructions: 0,
            clock_hz: 416_000_000,
            mmio_log: Vec::new(),
            mmio_first_touch: HashMap::new(),
            mmio_first_touch_order: Vec::new(),
            timer_store: BTreeMap::new(),
            audio_store: BTreeMap::new(),
            c_store: BTreeMap::new(),
        }
    }

    /// Clear the MMIO logs/stores (TS reset() semantics; pages stay).
    pub fn reset_mmio(&mut self) {
        self.mmio_log.clear();
        self.mmio_first_touch.clear();
        self.mmio_first_touch_order.clear();
        self.timer_store.clear();
        self.audio_store.clear();
        self.c_store.clear();
    }

    fn add_external(&mut self, base: u32, size: u32, kind: ExtKind) {
        self.external.push(External { base: canonical_address(base), size, kind });
    }

    pub fn install_timer_mmio(&mut self) {
        self.add_external(0xa000_0000, 0x1000_0000, ExtKind::Timer);
    }

    pub fn install_audio_mmio(&mut self) {
        self.add_external(0xc901_0000, 0x2000, ExtKind::Audio);
    }

    pub fn install_c_mmio(&mut self) {
        self.add_external(0xc000_0000, 0x2000, ExtKind::CWindow);
        for base in [0xc900_0000, 0xc902_0000, 0xc903_0000, 0xc904_0000, 0xc905_0000] {
            self.add_external(base, 0x2000, ExtKind::CWindow);
        }
        self.add_external(0xc000_0000, 0x1_0000, ExtKind::CGuard);
        self.add_external(0xc900_0000, 0x10_0000, ExtKind::CGuard);
    }

    fn ext(&self, addr: u32) -> Option<ExtKind> {
        for e in &self.external {
            if addr >= e.base && addr < e.base.wrapping_add(e.size) {
                return Some(e.kind);
            }
        }
        None
    }

    fn log_mmio_access(&mut self, write: bool, addr: u32, value: u32) {
        if self.mmio_log.len() < 4096 {
            self.mmio_log.push(MmioAccess { write, addr, value });
        }
        let key = addr & !3;
        match self.mmio_first_touch.get_mut(&key) {
            Some(e) => e.count += 1,
            None => {
                self.mmio_first_touch.insert(
                    key,
                    FirstTouch { addr: key, count: 1, write, first_instruction: self.instructions },
                );
                self.mmio_first_touch_order.push(key);
            }
        }
    }

    fn page(&mut self, addr: u32, create: bool) -> Option<&mut [u8; PAGE_SIZE]> {
        let idx = (addr >> PAGE_BITS) as usize;
        if self.pages[idx].is_none() && create {
            self.pages[idx] = Some(Box::new([0u8; PAGE_SIZE]));
        }
        self.pages[idx].as_deref_mut()
    }

    fn page_ref(&self, addr: u32) -> Option<&[u8; PAGE_SIZE]> {
        self.pages[(addr >> PAGE_BITS) as usize].as_deref()
    }

    pub fn load_bytes(&mut self, base: u32, bytes: &[u8]) {
        let base = canonical_address(base);
        let mut i = 0usize;
        while i < bytes.len() {
            let addr = base + i as u32;
            let o = (addr as usize) & (PAGE_SIZE - 1);
            let n = std::cmp::min(PAGE_SIZE - o, bytes.len() - i);
            let p = self.page(addr, true).unwrap();
            p[o..o + n].copy_from_slice(&bytes[i..i + n]);
            i += n;
        }
    }

    pub fn map_zero(&mut self, base: u32, size: u32) {
        let base = canonical_address(base);
        let mut a = base;
        while a < base.wrapping_add(size) {
            self.page(a, true);
            a = a.wrapping_add(PAGE_SIZE as u32);
        }
    }

    fn byte_read(&self, addr: u32) -> XResult<u8> {
        match self.page_ref(addr) {
            Some(p) => Ok(p[(addr as usize) & (PAGE_SIZE - 1)]),
            None => Err(Fault::bus(
                0,
                format!("Xtensa read from unmapped address 0x{:x}", addr),
                Some(addr),
            )),
        }
    }

    fn byte_write(&mut self, addr: u32, v: u8) {
        let p = self.page(addr, true).unwrap();
        p[(addr as usize) & (PAGE_SIZE - 1)] = v;
    }

    fn extract(v: u32, addr: u32, size: u32) -> u32 {
        if size < 4 {
            (v >> (8 * (addr & 3))) & ((1u32 << (8 * size)) - 1)
        } else {
            v
        }
    }

    fn merge(store: &mut BTreeMap<u32, u32>, addr: u32, size: u32, value: u32) {
        let base = addr & !3;
        if size == 4 {
            store.insert(base, value);
        } else {
            let old = store.get(&base).copied().unwrap_or(0);
            let shift = 8 * (addr & 3);
            let mask = ((1u32 << (8 * size)) - 1) << shift;
            store.insert(base, (old & !mask) | ((value << shift) & mask));
        }
    }

    fn is_timer_counter(addr: u32) -> bool {
        (0xa213_0000..0xa213_0500).contains(&addr) && ((addr & !3) & 0xff) == 0x18
    }

    pub fn read(&mut self, addr: u32, size: u32) -> XResult<u32> {
        let addr = canonical_address(addr);
        match self.ext(addr) {
            Some(ExtKind::Timer) => {
                let v = if Self::is_timer_counter(addr) {
                    let ticks = ((self.cycles as f64 * 32_768.0) / (self.clock_hz.max(1) as f64)).floor();
                    // TS: Math.floor(...) >>> 0 — wrap mod 2^32, not saturate.
                    Self::extract((ticks as i64) as u32, addr, size)
                } else if addr == 0xa213_0c20 || addr == 0xa213_0c24 {
                    0
                } else {
                    let w = self.timer_store.get(&(addr & !3)).copied().unwrap_or(0);
                    Self::extract(w, addr, size)
                };
                self.log_mmio_access(false, addr, v);
                Ok(v)
            }
            Some(ExtKind::Audio) => {
                let w = self.audio_store.get(&(addr & !3)).copied().unwrap_or(0);
                let v = Self::extract(w, addr, size);
                self.log_mmio_access(false, addr, v);
                Ok(v)
            }
            Some(ExtKind::CWindow) => {
                let w = self.c_store.get(&(addr & !3)).copied().unwrap_or(0);
                let v = Self::extract(w, addr, size);
                self.log_mmio_access(false, addr, v);
                Ok(v)
            }
            Some(ExtKind::CGuard) => Err(Fault::bus(
                0,
                format!("Xtensa read from unmapped C-space address 0x{:x}", addr),
                Some(addr),
            )),
            None => {
                let o = (addr as usize) & (PAGE_SIZE - 1);
                if o + size as usize <= PAGE_SIZE {
                    if let Some(p) = self.page_ref(addr) {
                        let mut v: u32 = 0;
                        for i in 0..size as usize {
                            v |= (p[o + i] as u32) << (8 * i);
                        }
                        return Ok(v);
                    }
                }
                let mut v: u32 = 0;
                for i in 0..size {
                    v |= (self.byte_read(addr.wrapping_add(i))? as u32) << (8 * i);
                }
                Ok(v)
            }
        }
    }

    pub fn write(&mut self, addr: u32, size: u32, value: u32) -> XResult<()> {
        let addr = canonical_address(addr);
        match self.ext(addr) {
            Some(ExtKind::Timer) => {
                self.log_mmio_access(true, addr, value);
                if Self::is_timer_counter(addr) || addr == 0xa213_0c20 || addr == 0xa213_0c24 {
                    return Ok(()); // hardware-owned: writes cannot latch
                }
                Self::merge(&mut self.timer_store, addr, size, value);
                Ok(())
            }
            Some(ExtKind::Audio) => {
                self.log_mmio_access(true, addr, value);
                Self::merge(&mut self.audio_store, addr, size, value);
                Ok(())
            }
            Some(ExtKind::CWindow) => {
                self.log_mmio_access(true, addr, value);
                Self::merge(&mut self.c_store, addr, size, value);
                Ok(())
            }
            Some(ExtKind::CGuard) => Err(Fault::bus(
                0,
                format!("Xtensa write to unmapped C-space address 0x{:x}", addr),
                Some(addr),
            )),
            None => {
                let o = (addr as usize) & (PAGE_SIZE - 1);
                if o + size as usize <= PAGE_SIZE {
                    let p = self.page(addr, true).unwrap();
                    for i in 0..size as usize {
                        p[o + i] = (value >> (8 * i)) as u8;
                    }
                    return Ok(());
                }
                for i in 0..size {
                    self.byte_write(addr.wrapping_add(i), (value >> (8 * i)) as u8);
                }
                Ok(())
            }
        }
    }

    /// Raw byte dump for tests/harness diffs; faults on unmapped pages.
    pub fn read_bytes(&self, addr: u32, len: usize) -> XResult<Vec<u8>> {
        let addr = canonical_address(addr);
        let mut out = vec![0u8; len];
        let mut i = 0usize;
        while i < len {
            let a = addr + i as u32;
            let p = match self.page_ref(a) {
                Some(p) => p,
                None => {
                    return Err(Fault::bus(
                        0,
                        format!("Xtensa read from unmapped address 0x{:x}", a),
                        Some(a),
                    ))
                }
            };
            let o = (a as usize) & (PAGE_SIZE - 1);
            let n = std::cmp::min(PAGE_SIZE - o, len - i);
            out[i..i + n].copy_from_slice(&p[o..o + n]);
            i += n;
        }
        Ok(out)
    }

    /// Allocated page indices, ascending (digest support).
    pub fn page_indices(&self) -> impl Iterator<Item = u32> + '_ {
        self.pages
            .iter()
            .enumerate()
            .filter(|(_, p)| p.is_some())
            .map(|(i, _)| i as u32)
    }

    pub fn page_bytes(&self, idx: u32) -> &[u8; PAGE_SIZE] {
        self.pages[idx as usize].as_deref().unwrap()
    }
}

/// Load an Xtensa ELF module into memory at `bias + p_vaddr` for
/// each PT_LOAD segment (mirror of loadXtensaElf in the TS core).
pub fn load_xtensa_elf(mem: &mut Memory, elf: &[u8], bias: u32) {
    let rd16 = |o: usize| u16::from_le_bytes([elf[o], elf[o + 1]]);
    let rd32 = |o: usize| u32::from_le_bytes([elf[o], elf[o + 1], elf[o + 2], elf[o + 3]]);
    assert!(u32::from_be_bytes([elf[0], elf[1], elf[2], elf[3]]) == 0x7f454c46, "not an ELF file");
    let phoff = rd32(28) as usize;
    let phentsize = rd16(42) as usize;
    let phnum = rd16(44) as usize;
    for i in 0..phnum {
        let o = phoff + i * phentsize;
        if rd32(o) != 1 {
            continue; // PT_LOAD only
        }
        let off = rd32(o + 4) as usize;
        let vaddr = rd32(o + 8);
        let filesz = rd32(o + 16) as usize;
        let memsz = rd32(o + 20);
        mem.load_bytes(bias.wrapping_add(vaddr), &elf[off..off + filesz]);
        if memsz as usize > filesz {
            mem.map_zero(bias.wrapping_add(vaddr).wrapping_add(filesz as u32), memsz - filesz as u32);
        }
    }
}

// ---------------------------------------------------------------- cycles

/// MODELLED per-class cycle costs — see XTENSA_CYCLE_MODEL in the
/// TS core and docs/timing-model.md §5. Everything not listed
/// costs 1; the mul./mula./muls./umul. prefix family costs 2.
pub fn cycle_cost(mnemonic: &str) -> u32 {
    match mnemonic {
        "l32r" | "l8ui" | "l16ui" | "l16ui.n" | "l16si" | "l16si.n" | "l32i" | "l32i.n" | "l32ai"
        | "l32e" | "s8i" | "s16i" | "s16i.n" | "s32i" | "s32i.n" | "s32e" | "s32c1i" | "s32ri"
        | "lsi" | "lsiu" | "ssi" | "ssiu" | "lsx" | "lsxu" | "ssx" | "ssxu" | "ldinc" | "lddec" => 2,
        "mull" | "muluh" | "mulsh" | "mul16s" | "mul16u" => 2,
        "quou" | "quos" | "remu" | "rems" => 14,
        "entry" | "retw" | "retw.n" => 2,
        "add.s" | "sub.s" | "mul.s" | "madd.s" | "msub.s" | "mov.s" | "abs.s" | "neg.s"
        | "float.s" | "ufloat.s" | "round.s" | "trunc.s" | "floor.s" | "ceil.s" | "utrunc.s"
        | "oeq.s" | "ole.s" | "olt.s" | "ueq.s" | "ule.s" | "ult.s" | "un.s" | "moveqz.s"
        | "movnez.s" | "movltz.s" | "movgez.s" | "movf.s" | "movt.s" => 3,
        // ASSUMPTION TRACK only (unreachable on the verified track).
        "maddn.s" | "divn.s" => 3,
        "dens.r8" | "dens.r9" => 1,
        "mactie.ldinc" => 2,
        "tiea8" => 2,
        "tiefe.nop" => 2,
        "tiehook.nop" => 3,
        _ => {
            if mnemonic.starts_with("mul.")
                || mnemonic.starts_with("mula.")
                || mnemonic.starts_with("muls.")
                || mnemonic.starts_with("umul.")
            {
                2
            } else {
                1
            }
        }
    }
}

// ---------------------------------------------------------------- decode

#[derive(Clone, Copy, PartialEq, Debug)]
pub enum MacKind {
    Umul,
    Mul,
    Mula,
    Muls,
}

/// MAC16 family descriptor (the dynamically-named mnemonics
/// `kind.fam.suffix[.ldinc|.lddec]` in the TS core).
#[derive(Clone, Copy, PartialEq, Debug)]
pub struct MacInfo {
    pub kind: MacKind,
    /// Operand-family code (0 aa, 1 ad, 2 da, 3 dd) — TS ins.sr.
    pub fam: u32,
    /// op1 & 3 — selects the ll/hl/lh/hh halfword suffix.
    pub suffix: u32,
    /// Load post-adjust: +4 (.ldinc), -4 (.lddec), 0 — TS ins.literalAddress.
    pub ld: i32,
}

impl MacInfo {
    pub fn name(&self) -> String {
        let kind = match self.kind {
            MacKind::Umul => "umul",
            MacKind::Mul => "mul",
            MacKind::Mula => "mula",
            MacKind::Muls => "muls",
        };
        let fam = ["aa", "ad", "da", "dd"][self.fam as usize];
        let suffix = ["ll", "hl", "lh", "hh"][self.suffix as usize];
        let ld = if self.ld == 4 {
            ".ldinc"
        } else if self.ld == -4 {
            ".lddec"
        } else {
            ""
        };
        format!("{}.{}.{}{}", kind, fam, suffix, ld)
    }
}

#[derive(Clone, Copy)]
pub struct Ins {
    pub addr: u32,
    pub size: u32,
    pub raw: u32,
    /// Fixed mnemonic; empty when `mac` is Some (name is rendered).
    pub mnemonic: &'static str,
    pub mac: Option<MacInfo>,
    /// Destination / ar field (bits 12-15); MAC: load-destination M register.
    pub r: u32,
    /// Source / as field (bits 8-11).
    pub s: u32,
    /// Third operand / at field (bits 4-7).
    pub t: u32,
    /// Immediate (sign/width adjusted per the Sleigh operand rules).
    pub imm: i64,
    /// Absolute branch/call target for control instructions, else 0.
    pub target: u32,
    /// L32R: absolute literal-pool address. MAC: load post-adjust.
    pub literal_address: u32,
    /// SR number for rsr/wsr/xsr; MAC: operand-family code.
    pub sr: u32,
}

impl Ins {
    pub fn name(&self) -> String {
        match &self.mac {
            Some(m) => m.name(),
            None => self.mnemonic.to_string(),
        }
    }
}

fn sext(v: u32, bits: u32) -> i64 {
    let shift = 32 - bits;
    (((v << shift) as i32) >> shift) as i64
}

const B4CONST: [i64; 16] = [-1, 1, 2, 3, 4, 5, 6, 7, 8, 10, 12, 16, 32, 64, 128, 256];
const B4CONSTU: [i64; 16] = [0x8000, 0x1000, 2, 3, 4, 5, 6, 7, 8, 10, 12, 16, 32, 64, 128, 256];

fn is_cache_op(m: &str) -> bool {
    matches!(
        m,
        "dpfr" | "dpfw" | "dpfro" | "dpfwo" | "dpfl" | "dhwb" | "dhwbi" | "dhi" | "dii" | "dhu"
            | "diu" | "diwb" | "diwbi" | "ipf" | "ipfl" | "ihi" | "ihu" | "iiu" | "iii"
    )
}

fn is_sync_op(m: &str) -> bool {
    matches!(m, "isync" | "rsync" | "esync" | "dsync" | "memw" | "extw" | "excw")
}

fn is_fault_stub(m: &str) -> bool {
    matches!(
        m,
        "dens?" | "flix" | "cust0" | "cust1" | "unknown" | "ill" | "ill.n" | "divn.s" | "maddn.s"
            | "syscall" | "simcall" | "rfde" | "rfme"
    )
}

// SR numbers (Ghidra xtensaMain.sinc attach table).
pub mod sr {
    pub const LBEG: usize = 0;
    pub const LEND: usize = 1;
    pub const LCOUNT: usize = 2;
    pub const SAR: usize = 3;
    pub const BR: usize = 4;
    pub const SCOMPARE1: usize = 12;
    pub const ACCLO: usize = 16;
    pub const ACCHI: usize = 17;
    pub const M0: usize = 32;
    pub const WINDOWBASE: usize = 72;
    pub const WINDOWSTART: usize = 73;
    pub const EPC1: usize = 177;
    pub const EPS2: usize = 194;
    pub const PS: usize = 230;
    pub const VECBASE: usize = 231;
    pub const EXCCAUSE: usize = 232;
    pub const CCOUNT: usize = 234;
}

// PS fields used by the exception/window model.
pub const PS_INTLEVEL: u32 = 0x000f;
pub const PS_EXCM: u32 = 0x0010;
pub const PS_OWB_SHIFT: u32 = 8;
pub const PS_WOE: u32 = 0x40000;

/// Exception vector offsets from VECBASE for THIS core
/// configuration (firmware-proven layout; see the TS core).
pub const VEC_WINDOW_OVERFLOW: [u32; 13] = {
    let mut v = [0; 13];
    v[4] = 0x00;
    v[8] = 0x80;
    v[12] = 0x100;
    v
};
pub const VEC_WINDOW_UNDERFLOW: [u32; 13] = {
    let mut v = [0; 13];
    v[4] = 0x40;
    v[8] = 0xc0;
    v[12] = 0x140;
    v
};

// EXCCAUSE values for the window exceptions (Xtensa ISA).
pub const EXCCAUSE_WINDOW_OVERFLOW4: u32 = 0x10;
pub const EXCCAUSE_WINDOW_UNDERFLOW4: u32 = 0x13;

// ---------------------------------------------------------------- core

#[derive(Clone, Debug)]
pub struct CallRecord {
    pub target: u32,
    /// Address of the call instruction itself.
    pub from: u32,
    pub args: Vec<u32>,
    pub return_value: Option<u32>,
    pub stubbed: bool,
}

pub type CallStub = Box<dyn Fn(&mut Core, &[u32]) -> Option<u32>>;

#[derive(Clone, Debug)]
pub struct RunResult {
    pub status: String,
    pub return_value: Option<u32>,
    pub cycles: u64,
    pub instructions: u64,
    pub fault_info: Option<String>,
    pub calls: Vec<CallRecord>,
}

#[derive(Clone, Default)]
pub struct RunOptions {
    pub max_instructions: Option<u64>,
    pub stack_top: Option<u32>,
    pub return_trap: Option<u32>,
    pub call_mode_call0: bool,
}

#[derive(Clone, Copy, Default, Debug)]
pub struct AssumptionExecCounts {
    pub dens_r8: u64,
    pub dens_r9: u64,
    pub maddn_s: u64,
    pub divn_s: u64,
    pub mac_tie_ldinc: u64,
    pub fe_vendor: u64,
    pub trace_hook: u64,
}

#[derive(Clone, Debug)]
pub struct TlbWrite {
    pub side_i: bool,
    pub region: u32,
    pub pte: u32,
    pub pc: u32,
}

#[derive(Clone, Copy, Debug)]
pub struct ExternalRegAccess {
    pub write: bool,
    pub addr: u32,
    pub value: u32,
    pub pc: u32,
}

pub struct Core {
    pub clock_hz: u64,
    pub memory: Memory,
    /// Physical address registers (64 entries; logical aN = AR[(WB+N) mod 64]).
    pub ar_phys: [u32; 64],
    pub fr: [u32; 16],
    pub br: [u8; 16],
    pub sr: [u32; 256],
    pub ur: [u32; 256],
    pub pc: u32,
    pub cycles: u64,
    pub instructions: u64,
    pub halted: Option<String>,
    pub fault_info: Option<String>,
    pub last_fault: Option<Fault>,
    pub return_trap: u32,
    pub last_return_value: Option<u32>,
    pub call_stubs: HashMap<u32, CallStub>,
    pub call_log: Vec<CallRecord>,
    pub loop_armed: bool,
    pub loop_fall_next: Option<u32>,
    pub itlb: [Option<u32>; 8],
    pub dtlb: [Option<u32>; 8],
    pub tlb_write_log: Vec<TlbWrite>,
    pub external_regs: BTreeMap<u32, u32>,
    pub external_reg_log: Vec<ExternalRegAccess>,
    pub window_overflows: u64,
    pub window_underflows: u64,
    pub waiti_level: Option<u32>,
    /// ASSUMPTION TRACK switch: None = OFF (verified behaviour).
    pub assumptions: Option<Assumptions>,
    /// ASSUMPTION TRACK (Task IK): A7 candidate semantics for the
    /// FE vendor family, replacing A5's identity reading at the
    /// exec site when set. None = no override (the default; the
    /// verified and A1–A6 behaviours are bit-identical either way,
    /// and this field is never serialised into the drives record).
    pub fe_override: Option<crate::assumptions::FeSemantics>,
    /// Executions of the FE word under `fe_override`.
    pub fe_override_execs: u64,
    /// ASSUMPTION TRACK only (A8, Task IO): candidate semantics
    /// for the vendor-space word in export[2]'s MAC kernel —
    /// 0xFB842F as loaded (0x00842F in the unloaded segment;
    /// the genuine load path patches the third byte 0x00 ->
    /// 0xFB, measured in RESULTS-IO). Default None: the word
    /// keeps its `ill` decode.
    pub a8_override: Option<crate::assumptions::A8Semantics>,
    /// Executions of the word 0x00842F under `a8_override`.
    pub a8_execs: u64,
    /// ASSUMPTION TRACK only (A9, Task IP): candidate semantics
    /// for the second vendor word on export[2]'s executed path,
    /// 0x42FC24 at 0x04694622 (unassigned MAC16 slot). Default
    /// None: the word keeps its current decode (unassigned,
    /// faulting at exec).
    pub a9_override: Option<crate::assumptions::A9Semantics>,
    /// Executions of the word 0x42FC24 under `a9_override`.
    pub a9_execs: u64,
    /// Experiment support (Task IP): when Some, step_one halts
    /// with status "stopped" BEFORE executing the instruction
    /// at this PC (a breakpoint the io/ip drives use to end a
    /// period at export[2]'s Item-1 call site). None in every
    /// production path; the pinned drives never set it.
    pub stop_pc: Option<u32>,
    /// Store trace (Task IK experiment support): when Some, every
    /// successful core store appends (pc, addr, size, value).
    /// Capped; `store_log_truncated` records an overflow. None in
    /// every production path.
    pub store_log: Option<Vec<(u32, u32, u32, u32)>>,
    pub store_log_truncated: bool,
    /// Per-item execution counts, assumption track only.
    pub assumption_exec_counts: AssumptionExecCounts,
    /// trace-prof (Task ID): per-PC [instructions, cycles] histogram
    /// for the current drive window. None = profiling off (the
    /// production drives path); Some = step_one accumulates.
    pub prof_hist: Option<HashMap<u32, [u64; 2]>>,
    /// Completed (label, histogram) windows, in execution order.
    pub prof_windows: Vec<(String, HashMap<u32, [u64; 2]>)>,
    /// Per-window call-target counts, parallel to prof_windows:
    /// target -> [total calls, non-stubbed calls] recorded by
    /// the drives layer for the same window span.
    pub prof_window_calls: Vec<(String, std::collections::BTreeMap<u32, [u64; 2]>)>,
}

impl Core {
    pub fn new(clock_hz: u64, assumptions: Option<Assumptions>) -> Self {
        let mut memory = Memory::new();
        memory.clock_hz = clock_hz;
        memory.map_zero(0x0400_0000, 0x80_0000);
        memory.map_zero(0x0600_0000, 0x20_0000);
        memory.install_timer_mmio();
        memory.install_audio_mmio();
        memory.install_c_mmio();
        let mut core = Core {
            clock_hz,
            memory,
            ar_phys: [0; 64],
            fr: [0; 16],
            br: [0; 16],
            sr: [0; 256],
            ur: [0; 256],
            pc: 0,
            cycles: 0,
            instructions: 0,
            halted: None,
            fault_info: None,
            last_fault: None,
            return_trap: 0x0f00_0000,
            last_return_value: None,
            call_stubs: HashMap::new(),
            call_log: Vec::new(),
            loop_armed: false,
            loop_fall_next: None,
            itlb: [None; 8],
            dtlb: [None; 8],
            tlb_write_log: Vec::new(),
            external_regs: BTreeMap::new(),
            external_reg_log: Vec::new(),
            window_overflows: 0,
            window_underflows: 0,
            waiti_level: None,
            assumptions,
            fe_override: None,
            fe_override_execs: 0,
            a8_override: None,
            a8_execs: 0,
            a9_override: None,
            a9_execs: 0,
            stop_pc: None,
            store_log: None,
            store_log_truncated: false,
            assumption_exec_counts: AssumptionExecCounts::default(),
            prof_hist: None,
            prof_windows: Vec::new(),
            prof_window_calls: Vec::new(),
        };
        core.reset();
        core
    }

    /// Sync the counters the memory model reads (timer + MMIO log)
    /// so they match what the TS closures capture at access time.
    fn sync_mem(&mut self) {
        self.memory.cycles = self.cycles;
        self.memory.instructions = self.instructions;
        self.memory.clock_hz = self.clock_hz;
    }

    /// Host-side memory read (drive recipes): syncs counters first,
    /// exactly as a TS harness access through core.memory behaves.
    pub fn mem_read(&mut self, addr: u32, size: u32) -> XResult<u32> {
        self.sync_mem();
        self.memory.read(addr, size)
    }

    pub fn mem_write(&mut self, addr: u32, size: u32, value: u32) -> XResult<()> {
        self.sync_mem();
        self.memory.write(addr, size, value)
    }

    // ---- image loading --------------------------------------------

    /// Load the DSP0 segment at file-offset base 0 plus its XIP view.
    pub fn load_segment(&mut self, bytes: &[u8]) {
        self.memory.load_bytes(0, bytes);
        self.memory.load_bytes(0x0801_4000, bytes);
    }

    pub fn register_call_stub(&mut self, target: u32, stub: CallStub) {
        self.call_stubs.insert(target, stub);
    }

    // ---- register access -------------------------------------------

    fn phys(&self, i: u32) -> usize {
        ((self.sr[sr::WINDOWBASE] + i) & 63) as usize
    }

    pub fn a(&self, i: u32) -> u32 {
        self.ar_phys[self.phys(i)]
    }

    pub fn set_a(&mut self, i: u32, v: u32) {
        let p = self.phys(i);
        self.ar_phys[p] = v;
    }

    /// Logical a0..a15 snapshot in the current window.
    pub fn logical_registers(&self) -> [u32; 16] {
        let mut out = [0u32; 16];
        for i in 0..16 {
            out[i] = self.a(i as u32);
        }
        out
    }

    pub fn f(&self, i: u32) -> f64 {
        f32::from_bits(self.fr[(i & 15) as usize]) as f64
    }

    pub fn set_f(&mut self, i: u32, v: f64) {
        self.fr[(i & 15) as usize] = (v as f32).to_bits();
    }

    pub fn set_f_bits(&mut self, i: u32, bits: u32) {
        self.fr[(i & 15) as usize] = bits;
    }

    pub fn b(&self, i: u32) -> bool {
        self.br[(i & 15) as usize] != 0
    }

    pub fn set_b(&mut self, i: u32, v: bool) {
        self.br[(i & 15) as usize] = if v { 1 } else { 0 };
    }

    pub fn get_sr(&self, n: u32) -> u32 {
        let n = (n & 0xff) as usize;
        if n == sr::CCOUNT {
            return self.cycles as u32;
        }
        if n == sr::BR {
            let mut v = 0u32;
            for i in 0..16 {
                if self.br[i] != 0 {
                    v |= 1 << i;
                }
            }
            return v;
        }
        self.sr[n]
    }

    pub fn set_sr(&mut self, n: u32, v: u32) {
        let n = (n & 0xff) as usize;
        if n == sr::BR {
            for i in 0..16 {
                self.br[i] = ((v >> i) & 1) as u8;
            }
            return;
        }
        if n == sr::WINDOWBASE {
            self.sr[n] = v & 63;
            return;
        }
        self.sr[n] = v;
    }

    fn get_acc(&self) -> u64 {
        ((self.sr[sr::ACCHI] as u64) << 32) | self.sr[sr::ACCLO] as u64
    }

    fn set_acc(&mut self, v: u64) {
        self.sr[sr::ACCLO] = v as u32;
        self.sr[sr::ACCHI] = (v >> 32) as u32;
    }

    fn ps_call_inc(&self) -> u32 {
        (self.sr[sr::PS] >> 12) & 3
    }

    fn set_ps_call_inc(&mut self, ci: u32) {
        self.sr[sr::PS] = (self.sr[sr::PS] & !(3 << 12)) | ((ci & 3) << 12);
    }

    // ---- memory ------------------------------------------------------

    fn load(&mut self, addr: u32, size: u32) -> XResult<u32> {
        if size > 1 && addr % size != 0 {
            return Err(Fault::new(
                "usage",
                self.pc,
                format!("Unaligned {}-byte load at 0x{:x}", size, addr),
                Some(addr),
                None,
            ));
        }
        self.sync_mem();
        self.memory.read(addr, size)
    }

    fn store(&mut self, addr: u32, size: u32, v: u32) -> XResult<()> {
        if size > 1 && addr % size != 0 {
            return Err(Fault::new(
                "usage",
                self.pc,
                format!("Unaligned {}-byte store at 0x{:x}", size, addr),
                Some(addr),
                None,
            ));
        }
        self.sync_mem();
        let r = self.memory.write(addr, size, v);
        if r.is_ok() {
            if let Some(log) = &mut self.store_log {
                if log.len() < 4_000_000 {
                    log.push((self.pc, addr, size, v));
                } else {
                    self.store_log_truncated = true;
                }
            }
        }
        r
    }

    // ---- lifecycle ---------------------------------------------------

    pub fn reset(&mut self) {
        self.ar_phys = [0; 64];
        self.fr = [0; 16];
        self.br = [0; 16];
        self.sr = [0; 256];
        self.ur = [0; 256];
        self.sr[sr::PS] = PS_WOE;
        self.sr[sr::WINDOWSTART] = 1;
        self.pc = 0;
        self.cycles = 0;
        self.instructions = 0;
        self.halted = None;
        self.fault_info = None;
        self.last_fault = None;
        self.last_return_value = None;
        self.call_log.clear();
        self.loop_armed = false;
        self.loop_fall_next = None;
        self.itlb = [None; 8];
        self.dtlb = [None; 8];
        self.tlb_write_log.clear();
        self.external_regs.clear();
        self.external_reg_log.clear();
        self.window_overflows = 0;
        self.window_underflows = 0;
        self.assumption_exec_counts = AssumptionExecCounts::default();
        self.waiti_level = None;
        if let Some(h) = &mut self.prof_hist {
            h.clear();
        }
        self.prof_windows.clear();
        self.prof_window_calls.clear();
        self.memory.reset_mmio();
    }

    // ---- decode --------------------------------------------------------

    pub fn decode_at(&mut self, addr: u32) -> XResult<Ins> {
        self.sync_mem();
        let pc = addr;
        let w16 = self.memory.read(pc, 2)? as u32;
        let op0 = w16 & 0xf;
        let mut ins = Ins {
            addr: pc,
            size: 3,
            raw: w16,
            mnemonic: "unknown",
            mac: None,
            r: (w16 >> 12) & 15,
            s: (w16 >> 8) & 15,
            t: (w16 >> 4) & 15,
            imm: 0,
            target: 0,
            literal_address: 0,
            sr: 0,
        };

        // Narrow (density) instructions: op0 in 8..D, always 16-bit.
        if (0x8..=0xd).contains(&op0) {
            ins.size = 2;
            let (nr, ns, nt) = (ins.r, ins.s, ins.t);
            match op0 {
                0x8 => {
                    ins.mnemonic = "l32i.n";
                    ins.imm = (nr << 2) as i64;
                }
                0x9 => {
                    ins.mnemonic = "s32i.n";
                    ins.imm = (nr << 2) as i64;
                }
                0xa => ins.mnemonic = "add.n",
                0xb => {
                    ins.mnemonic = "addi.n";
                    ins.imm = if nt == 0 { -1 } else { nt as i64 };
                }
                0xc => {
                    let u2 = (w16 >> 6) & 3;
                    if (w16 >> 7) & 1 == 0 {
                        ins.mnemonic = "movi.n";
                        let s3 = (w16 >> 4) & 7;
                        let mut raw = ((s3 & 7) << 4) | (nr & 15);
                        if (s3 >> 2) & 1 == 1 && (s3 >> 1) & 1 == 1 {
                            raw |= 0x80;
                        }
                        ins.imm = sext(raw, 8);
                    } else if u2 == 2 || u2 == 3 {
                        ins.mnemonic = if u2 == 2 { "beqz.n" } else { "bnez.n" };
                        ins.target = pc.wrapping_add((((nt & 3) << 4) | nr) + 4);
                    } else {
                        ins.mnemonic = "dens?";
                    }
                }
                0xd => {
                    if nr == 0 {
                        ins.mnemonic = "mov.n";
                    } else if nr == 4 {
                        ins.mnemonic = "l16ui.n";
                    } else if nr == 2 {
                        ins.mnemonic = "l16si.n";
                    } else if nr == 6 {
                        ins.mnemonic = "s16i.n";
                    } else if nr == 3 {
                        ins.mnemonic = "l16si.n";
                        ins.imm = 2;
                    } else if nr == 7 {
                        ins.mnemonic = "s16i.n";
                        ins.imm = 2;
                    } else if (nr == 8 || nr == 9) && self.assumptions.is_some() {
                        ins.mnemonic = if nr == 8 { "dens.r8" } else { "dens.r9" };
                    } else if nr == 15 && nt == 2 {
                        ins.mnemonic = "break.n";
                        ins.imm = ns as i64;
                    } else if nr == 15 && ns == 0 {
                        ins.mnemonic = match nt {
                            0 => "ret.n",
                            1 => "retw.n",
                            3 => "nop.n",
                            6 => "ill.n",
                            _ => "dens?",
                        };
                    } else {
                        ins.mnemonic = "dens?";
                    }
                }
                _ => unreachable!(),
            }
            return Ok(ins);
        }

        if op0 == 0xe {
            ins.mnemonic = "flix";
            return Ok(ins);
        }
        if op0 == 0xf {
            // ASSUMPTION TRACK only (A8, Task IO): the vendor-space
            // word 0xFB842F as loaded in export[2]'s MAC kernel.
            // With no override set the decode is unchanged (`ill`).
            if self.a8_override.is_some() {
                let b2 = self.memory.read(pc.wrapping_add(2), 1)?;
                if (b2 << 16) | w16 == 0xfb84_2f {
                    ins.mnemonic = "tiea8";
                    ins.raw = 0xfb84_2f;
                    return Ok(ins);
                }
            }
            // ASSUMPTION TRACK only (A5): FE82/FE86 vendor family.
            if self.assumptions.map_or(false, |a| a.fe_vendor)
                && ins.r == 8
                && ins.t == 0
                && self.memory.read(pc.wrapping_add(2), 1)? == 0xfe
            {
                ins.mnemonic = "tiefe.nop";
                ins.raw = (0xfe << 16) | w16;
                return Ok(ins);
            }
            ins.mnemonic = "ill";
            return Ok(ins);
        }

        let w = w16 | (self.memory.read(pc.wrapping_add(2), 1)? << 16);
        ins.raw = w;
        let r = (w >> 12) & 15;
        let s = (w >> 8) & 15;
        let t = (w >> 4) & 15;
        let op1 = (w >> 16) & 15;
        let op2 = (w >> 20) & 15;
        let imm8u = (w >> 16) & 0xff;
        let imm8s = sext(imm8u, 8);
        let imm12s = sext((w >> 12) & 0xfff, 12);
        let imm18s = sext((w >> 6) & 0x3ffff, 18);
        ins.r = r;
        ins.s = s;
        ins.t = t;

        match op0 {
            0x1 => {
                // L32R
                ins.mnemonic = "l32r";
                let off = ((((w >> 8) & 0xffff) | 0xffff_0000) as i32) << 2;
                ins.literal_address = (pc.wrapping_add(3) & !3).wrapping_add(off as u32);
            }
            0x5 => {
                // CALLn direct
                let ci = (w >> 4) & 3;
                ins.mnemonic = ["call0", "call4", "call8", "call12"][ci as usize];
                ins.imm = (ci * 4) as i64;
                ins.target = (pc & !3).wrapping_add((imm18s << 2) as u32).wrapping_add(4);
            }
            0x6 => {
                let b45 = (w >> 4) & 3;
                let b67 = (w >> 6) & 3;
                if b45 == 3 && b67 == 0 {
                    ins.mnemonic = "entry";
                    ins.imm = (((w >> 12) & 0xfff) << 3) as i64;
                } else if b45 == 0 {
                    ins.mnemonic = "j";
                    ins.target = pc.wrapping_add(imm18s as u32).wrapping_add(4);
                } else if b45 == 1 {
                    ins.mnemonic = ["beqz", "bnez", "bltz", "bgez"][b67 as usize];
                    ins.target = pc.wrapping_add(imm12s as u32).wrapping_add(4);
                } else if b45 == 2 {
                    ins.mnemonic = ["beqi", "bnei", "blti", "bgei"][b67 as usize];
                    ins.imm = B4CONST[r as usize];
                    ins.target = pc.wrapping_add(imm8s as u32).wrapping_add(4);
                } else {
                    // b45 == 3, b67 != 0: loops / boolean / unsigned-imm branches
                    if t == 7 && (r == 8 || r == 9 || r == 10) {
                        ins.mnemonic = if r == 8 {
                            "loop"
                        } else if r == 9 {
                            "loopnez"
                        } else {
                            "loopgtz"
                        };
                        ins.target = pc.wrapping_add(imm8u).wrapping_add(4);
                    } else if t == 7 && r == 0 {
                        ins.mnemonic = "bf";
                        ins.target = pc.wrapping_add(imm8s as u32).wrapping_add(4);
                    } else if t == 7 && r == 1 {
                        ins.mnemonic = "bt";
                        ins.target = pc.wrapping_add(imm8s as u32).wrapping_add(4);
                    } else if b67 == 2 {
                        ins.mnemonic = "bltui";
                        ins.imm = B4CONSTU[r as usize];
                        ins.target = pc.wrapping_add(imm8s as u32).wrapping_add(4);
                    } else if b67 == 3 {
                        ins.mnemonic = "bgeui";
                        ins.imm = B4CONSTU[r as usize];
                        ins.target = pc.wrapping_add(imm8s as u32).wrapping_add(4);
                    }
                }
            }
            0x7 => {
                // register branches, 8-bit offset
                ins.target = pc.wrapping_add(imm8s as u32).wrapping_add(4);
                let hi3 = (w >> 13) & 7;
                if hi3 == 3 {
                    ins.mnemonic = "bbci";
                    ins.imm = ((((w >> 12) & 1) << 4) | t) as i64;
                } else if hi3 == 7 {
                    ins.mnemonic = "bbsi";
                    ins.imm = ((((w >> 12) & 1) << 4) | t) as i64;
                } else {
                    ins.mnemonic = match r {
                        0 => "bnone",
                        1 => "beq",
                        2 => "blt",
                        3 => "bltu",
                        4 => "ball",
                        5 => "bbc",
                        8 => "bany",
                        9 => "bne",
                        10 => "bge",
                        11 => "bgeu",
                        12 => "bnall",
                        13 => "bbs",
                        _ => "unknown",
                    };
                }
            }
            0x2 => {
                // RRI8 loads/stores/movi/addi
                match r {
                    0 => {
                        ins.mnemonic = "l8ui";
                        ins.imm = imm8u as i64;
                    }
                    1 => {
                        ins.mnemonic = "l16ui";
                        ins.imm = (imm8u << 1) as i64;
                    }
                    2 => {
                        ins.mnemonic = "l32i";
                        ins.imm = (imm8u << 2) as i64;
                    }
                    4 => {
                        ins.mnemonic = "s8i";
                        ins.imm = imm8u as i64;
                    }
                    5 => {
                        ins.mnemonic = "s16i";
                        ins.imm = (imm8u << 1) as i64;
                    }
                    6 => {
                        ins.mnemonic = "s32i";
                        ins.imm = (imm8u << 2) as i64;
                    }
                    7 => {
                        let o1 = (w >> 16) & 15;
                        ins.mnemonic = if t == 8 {
                            match o1 {
                                0 => "dpfl",
                                2 => "dhu",
                                3 => "diu",
                                4 => "diwb",
                                5 => "diwbi",
                                _ => "unknown",
                            }
                        } else if t == 13 {
                            match o1 {
                                0 => "ipfl",
                                2 => "ihu",
                                3 => "iiu",
                                _ => "unknown",
                            }
                        } else {
                            match t {
                                0 => "dpfr",
                                1 => "dpfw",
                                2 => "dpfro",
                                3 => "dpfwo",
                                4 => "dhwb",
                                5 => "dhwbi",
                                6 => "dhi",
                                7 => "dii",
                                12 => "ipf",
                                14 => "ihi",
                                15 => "iii",
                                _ => "unknown",
                            }
                        };
                        ins.imm = (imm8u << 2) as i64;
                    }
                    9 => {
                        ins.mnemonic = "l16si";
                        ins.imm = (imm8u << 1) as i64;
                    }
                    10 => {
                        ins.mnemonic = "movi";
                        ins.imm = sext((((w >> 8) & 15) << 8) | imm8u, 12);
                    }
                    11 => {
                        ins.mnemonic = "l32ai";
                        ins.imm = (imm8u << 2) as i64;
                    }
                    12 => {
                        ins.mnemonic = "addi";
                        ins.imm = imm8s;
                    }
                    13 => {
                        ins.mnemonic = "addmi";
                        ins.imm = imm8s << 8;
                    }
                    14 => {
                        ins.mnemonic = "s32c1i";
                        ins.imm = (imm8u << 2) as i64;
                    }
                    15 => {
                        ins.mnemonic = "s32ri";
                        ins.imm = (imm8u << 2) as i64;
                    }
                    _ => {}
                }
            }
            0x3 => {
                // FP immediate load/store (dest/src FR is the at field)
                ins.imm = (imm8u << 2) as i64;
                if r == 0 {
                    ins.mnemonic = "lsi";
                } else if r == 8 {
                    ins.mnemonic = "lsiu";
                } else if r == 4 {
                    ins.mnemonic = "ssi";
                } else if r == 12 {
                    ins.mnemonic = "ssiu";
                }
            }
            0x4 => {
                // ASSUMPTION TRACK only (A9, Task IP): the vendor
                // word 0x42FC24 on export[2]'s executed path.
                // With no override set the decode below is
                // unchanged (unassigned MAC16 slot).
                if self.a9_override.is_some() && w == 0x42fc_24 {
                    match self.a9_override.unwrap() {
                        crate::assumptions::A9Semantics::UmulLdinc => {
                            // The MacInfo the decoder builds for a
                            // documented word of this shape: kind
                            // from the op1 slot (0..=3 = Umul),
                            // fam from op2 (4 = DA), suffix op1&3,
                            // ldinc from op2=4, imm bits as in the
                            // documented construction for op1=2.
                            ins.mac = Some(MacInfo { kind: MacKind::Umul, fam: 2, suffix: op1 & 3, ld: 4 });
                            ins.sr = 2;
                            ins.imm = (2 | ((op1 & 1) << 4) | (((op1 >> 1) & 1) << 5)) as i64;
                            ins.literal_address = 4;
                            ins.r = (w >> 12) & 3;
                        }
                        crate::assumptions::A9Semantics::Nop => {
                            ins.mnemonic = "tiea9.nop";
                        }
                    }
                    return Ok(ins);
                }
                // MAC16
                if op1 == 0 && ((w >> 14) & 3) == 0 && t == 0 && (op2 == 8 || op2 == 9) {
                    ins.mnemonic = if op2 == 8 { "ldinc" } else { "lddec" };
                } else if self.assumptions.map_or(false, |a| a.mac_tie_ldinc)
                    && ((op2 == 6 && (op1 == 0 || op1 == 2)) || (op2 == 4 && op1 == 0))
                {
                    // ASSUMPTION TRACK only: vendor TIE family (A4).
                    ins.mnemonic = "mactie.ldinc";
                    ins.literal_address = 4;
                } else if let Some(fam) = mac_family(op2) {
                    let kind = if op1 <= 3 {
                        if fam == 0 {
                            Some(MacKind::Umul)
                        } else {
                            None
                        }
                    } else if op1 <= 7 {
                        Some(MacKind::Mul)
                    } else if op1 <= 11 {
                        Some(MacKind::Mula)
                    } else {
                        Some(MacKind::Muls)
                    };
                    if let Some(kind) = kind {
                        let ld: i32 = if op2 == 4 || op2 == 0 {
                            4
                        } else if op2 == 5 || op2 == 1 {
                            -4
                        } else {
                            0
                        };
                        ins.mac = Some(MacInfo { kind, fam, suffix: op1 & 3, ld });
                        ins.sr = fam;
                        ins.imm = ((if kind == MacKind::Mula { 1 } else { 0 })
                            | (if kind == MacKind::Umul { 2 } else { 0 })
                            | (if kind == MacKind::Muls { 4 } else { 0 })
                            | ((op1 & 1) << 4)
                            | (((op1 >> 1) & 1) << 5)) as i64;
                        ins.literal_address = ld as u32;
                        ins.r = (w >> 12) & 3; // mw load-destination M register
                    }
                }
            }
            0x0 => {
                // RRR / system
                if ((w >> 17) & 7) == 2 {
                    // EXTUI: bits 17-19 = 0b010 overlaps the op1 field.
                    ins.mnemonic = "extui";
                    let shift = (((w >> 16) & 1) << 4) | ((w >> 8) & 15);
                    let width = ((w >> 20) & 15) + 1;
                    ins.imm = (shift | (width << 16)) as i64;
                } else if op1 == 6 {
                    ins.mnemonic = "cust0";
                } else if op1 == 7 {
                    ins.mnemonic = "cust1";
                } else if op1 == 3 && (op2 == 0 || op2 == 1 || op2 == 14 || op2 == 15) {
                    ins.sr = (w >> 8) & 0xff;
                    if op2 == 0 {
                        ins.mnemonic = "rsr";
                    } else if op2 == 1 {
                        ins.mnemonic = "wsr";
                    } else if op2 == 14 {
                        ins.mnemonic = "rur";
                        ins.imm = ((w >> 4) & 0xff) as i64;
                    } else {
                        ins.mnemonic = "wur";
                        ins.imm = ((w >> 4) & 0xff) as i64;
                    }
                } else if op1 == 1 {
                    if op2 == 6 {
                        ins.mnemonic = "xsr";
                        ins.sr = (w >> 8) & 0xff;
                    } else if op2 == 12 {
                        ins.mnemonic = "mul16u";
                    } else if op2 == 13 {
                        ins.mnemonic = "mul16s";
                    } else {
                        let hi = (w >> 21) & 7;
                        if hi == 0 {
                            ins.mnemonic = "slli";
                            ins.imm = ((32 - ((((w >> 20) & 1) << 4) | ((w >> 4) & 15))) & 31) as i64;
                        } else if hi == 1 {
                            ins.mnemonic = "srai";
                            ins.imm = ((((w >> 20) & 1) << 4) | ((w >> 8) & 15)) as i64;
                        } else if op2 == 4 {
                            ins.mnemonic = "srli";
                            ins.imm = ((w >> 8) & 15) as i64;
                        } else if op2 == 8 {
                            ins.mnemonic = "src";
                        } else if op2 == 9 {
                            ins.mnemonic = "srl";
                        } else if op2 == 10 {
                            ins.mnemonic = "sll";
                        } else if op2 == 11 {
                            ins.mnemonic = "sra";
                        }
                    }
                } else if op1 == 0 {
                    match op2 {
                        0 => {
                            let b67 = (w >> 6) & 3;
                            if r == 0 && s == 0 && t == 0 {
                                ins.mnemonic = "ill";
                            } else if r == 0 && b67 == 3 {
                                ins.mnemonic = ["callx0", "callx4", "callx8", "callx12"][(t & 3) as usize];
                            } else if r == 0 && b67 == 2 && (t & 3) == 2 {
                                ins.mnemonic = if s == 0 { "ret" } else { "jx" };
                            } else if r == 0 && s == 0 && b67 == 2 && (t & 3) == 0 {
                                ins.mnemonic = "ret";
                            } else if r == 1 {
                                ins.mnemonic = "movsp";
                            } else if r == 6 {
                                ins.mnemonic = "rsil";
                                ins.imm = s as i64;
                            } else if r == 2 && s == 0 {
                                ins.mnemonic = match t {
                                    0 => "isync",
                                    1 => "rsync",
                                    2 => "esync",
                                    3 => "dsync",
                                    8 => "excw",
                                    12 => "memw",
                                    13 => "extw",
                                    15 => "nop",
                                    _ => "unknown",
                                };
                            } else if r == 3 {
                                if t == 1 {
                                    ins.mnemonic = "rfi";
                                    ins.imm = s as i64;
                                } else if s == 0 && t == 0 {
                                    ins.mnemonic = "rfe";
                                } else if s == 2 && t == 0 {
                                    ins.mnemonic = "rfde";
                                } else if s == 1 && t == 0 {
                                    ins.mnemonic = "rfue";
                                } else if s == 4 && t == 0 {
                                    ins.mnemonic = "rfwo";
                                } else if s == 5 && t == 0 {
                                    ins.mnemonic = "rfwu";
                                } else if s == 0 && t == 2 {
                                    ins.mnemonic = "rfme";
                                }
                            } else if r == 4 {
                                ins.mnemonic = "break";
                                ins.imm = ((((w >> 8) & 15) << 4) | t) as i64;
                            } else if r == 5 && s == 1 && t == 0 {
                                ins.mnemonic = "simcall";
                            } else if r == 5 && s == 0 && t == 0 {
                                ins.mnemonic = "syscall";
                            } else if r == 7 && t == 0 {
                                ins.mnemonic = "waiti";
                                ins.imm = ((w >> 8) & 15) as i64;
                            } else if r == 8 {
                                ins.mnemonic = "any4";
                            } else if r == 9 {
                                ins.mnemonic = "all4";
                            } else if r == 10 {
                                ins.mnemonic = "any8";
                            } else if r == 11 {
                                ins.mnemonic = "all8";
                            }
                        }
                        1 => ins.mnemonic = "and",
                        2 => ins.mnemonic = "or",
                        3 => ins.mnemonic = "xor",
                        4 => {
                            ins.mnemonic = match r {
                                0 => "ssr",
                                1 => "ssl",
                                2 => "ssa8l",
                                3 => "ssa8b",
                                4 => "ssai",
                                6 => "rer",
                                7 => "wer",
                                8 => "rotw",
                                14 => "nsa",
                                15 => "nsau",
                                _ => "unknown",
                            };
                            if ins.mnemonic == "ssai" {
                                ins.imm = ((((w >> 4) & 1) << 4) | ((w >> 8) & 15)) as i64;
                            }
                            if ins.mnemonic == "rotw" {
                                ins.imm = sext(t, 4);
                            }
                        }
                        5 => {
                            ins.mnemonic = match r {
                                3 => "ritlb0",
                                4 => "iitlb",
                                5 => "pitlb",
                                6 => "witlb",
                                7 => "ritlb1",
                                11 => "rdtlb0",
                                12 => "idtlb",
                                13 => "pdtlb",
                                14 => "wdtlb",
                                15 => "rdtlb1",
                                _ => "unknown",
                            };
                        }
                        6 => {
                            ins.mnemonic = if s == 1 {
                                "abs"
                            } else if s == 0 {
                                "neg"
                            } else {
                                "unknown"
                            }
                        }
                        8 => ins.mnemonic = "add",
                        9 => ins.mnemonic = "addx2",
                        10 => ins.mnemonic = "addx4",
                        11 => ins.mnemonic = "addx8",
                        12 => ins.mnemonic = "sub",
                        13 => ins.mnemonic = "subx2",
                        14 => ins.mnemonic = "subx4",
                        15 => ins.mnemonic = "subx8",
                        _ => {}
                    }
                } else if op1 == 2 {
                    if op2 <= 4 {
                        ins.mnemonic = ["andb", "andbc", "orb", "orbc", "xorb"][op2 as usize];
                    } else if op2 == 6 || op2 == 7 {
                        ins.mnemonic = if op2 == 6 { "sltu" } else { "slt" };
                    } else {
                        ins.mnemonic = match op2 {
                            8 => "mull",
                            10 => "muluh",
                            11 => "mulsh",
                            12 => "quou",
                            13 => "quos",
                            14 => "remu",
                            15 => "rems",
                            _ => "unknown",
                        };
                    }
                } else if op1 == 3 {
                    ins.mnemonic = match op2 {
                        2 => "sext",
                        3 => "clamps",
                        4 => "min",
                        5 => "max",
                        6 => "minu",
                        7 => "maxu",
                        8 => "moveqz",
                        9 => "movnez",
                        10 => "movltz",
                        11 => "movgez",
                        12 => "movf",
                        13 => "movt",
                        _ => "unknown",
                    };
                    if ins.mnemonic == "sext" || ins.mnemonic == "clamps" {
                        ins.imm = (t + 7) as i64;
                    }
                } else if op1 == 8 {
                    ins.mnemonic = match op2 {
                        0 => "lsx",
                        1 => "lsxu",
                        4 => "ssx",
                        5 => "ssxu",
                        _ => "unknown",
                    };
                } else if op1 == 9 {
                    ins.mnemonic = if op2 == 0 {
                        "l32e"
                    } else if op2 == 4 {
                        "s32e"
                    } else {
                        "unknown"
                    };
                    ins.imm = ((r << 2) as i64) - 64;
                } else if op1 == 10 {
                    if op2 == 15 {
                        ins.mnemonic = match t {
                            0 => "mov.s",
                            1 => "abs.s",
                            4 => "rfr",
                            5 => "wfr",
                            6 => "neg.s",
                            _ => "unknown",
                        };
                    } else {
                        ins.mnemonic = match op2 {
                            0 => "add.s",
                            1 => "sub.s",
                            2 => "mul.s",
                            4 => "madd.s",
                            5 => "msub.s",
                            6 => "maddn.s",
                            7 => "divn.s",
                            8 => "round.s",
                            9 => "trunc.s",
                            10 => "floor.s",
                            11 => "ceil.s",
                            12 => "float.s",
                            13 => "ufloat.s",
                            14 => "utrunc.s",
                            _ => "unknown",
                        };
                    }
                } else if op1 == 11 {
                    if op2 == 14 && ins.r == 1 {
                        ins.mnemonic = "movra";
                    } else if op2 == 0 && self.assumptions.map_or(false, |a| a.trace_hook) {
                        // ASSUMPTION TRACK only (A6): trace-hook word.
                        ins.mnemonic = "tiehook.nop";
                    } else {
                        ins.mnemonic = match op2 {
                            1 => "un.s",
                            2 => "oeq.s",
                            3 => "ueq.s",
                            4 => "olt.s",
                            5 => "ult.s",
                            6 => "ole.s",
                            7 => "ule.s",
                            8 => "moveqz.s",
                            9 => "movnez.s",
                            10 => "movltz.s",
                            11 => "movgez.s",
                            12 => "movf.s",
                            13 => "movt.s",
                            _ => "unknown",
                        };
                    }
                }
            }
            _ => {}
        }
        Ok(ins)
    }
}

/// MAC16 operand family by op2 (TS famByOp2).
fn mac_family(op2: u32) -> Option<u32> {
    match op2 {
        7 => Some(0),
        3 => Some(1),
        6 | 4 | 5 => Some(2),
        2 | 0 | 1 => Some(3),
        _ => None,
    }
}

impl Core {
    // ---- execution -----------------------------------------------------

    fn set_fault(&mut self, e: Fault) {
        self.halted = Some(if e.kind == "break" { "breakpoint".to_string() } else { "fault".to_string() });
        self.fault_info = Some(e.message.clone());
        self.last_fault = Some(e);
    }

    fn do_call(&mut self, target: u32, callinc: u32, ins_addr: u32) {
        let ret_next = ins_addr.wrapping_add(3);
        if let Some(stub) = self.call_stubs.remove(&target) {
            let mut args = Vec::new();
            for i in 0..10u32 {
                let idx = callinc + 2 + i;
                if idx > 15 {
                    break;
                }
                args.push(self.a(idx));
            }
            let rv = stub(self, &args).unwrap_or(0);
            self.call_stubs.insert(target, stub);
            self.set_a(if callinc == 0 { 2 } else { callinc + 2 }, rv);
            self.call_log.push(CallRecord {
                target,
                from: ins_addr,
                args,
                return_value: Some(rv),
                stubbed: true,
            });
            self.pc = ret_next;
            return;
        }
        let mut args = Vec::new();
        for i in 0..6u32 {
            let idx = callinc + 2 + i;
            if idx > 15 {
                break;
            }
            args.push(self.a(idx));
        }
        self.call_log.push(CallRecord {
            target,
            from: ins_addr,
            args,
            return_value: None,
            stubbed: false,
        });
        if callinc == 0 {
            self.set_a(0, ret_next);
        } else {
            self.set_ps_call_inc(callinc / 4);
            self.set_a(callinc, (ins_addr.wrapping_add(3) & 0x3fff_ffff) | ((callinc / 4) << 30));
        }
        self.pc = target;
    }

    // ---- window exceptions / TLB ----------------------------------------

    fn window_live(&self, wb: u32) -> bool {
        ((self.sr[sr::WINDOWSTART] >> ((wb & 63) / 4)) & 1) != 0
    }

    fn set_window_live(&mut self, wb: u32, live: bool) {
        let bit = 1u32 << ((wb & 63) / 4);
        self.sr[sr::WINDOWSTART] = if live {
            self.sr[sr::WINDOWSTART] | bit
        } else {
            self.sr[sr::WINDOWSTART] & !bit
        };
    }

    fn enter_window_exception(&mut self, overflow: bool, size: u32, handler_wb: u32, ins_addr: u32) {
        let ps = self.sr[sr::PS];
        self.sr[sr::EPC1] = ins_addr;
        self.sr[sr::EXCCAUSE] =
            (if overflow { EXCCAUSE_WINDOW_OVERFLOW4 } else { EXCCAUSE_WINDOW_UNDERFLOW4 }) + (size / 4 - 1);
        self.sr[sr::PS] = (ps & !(0xf << PS_OWB_SHIFT))
            | (((self.sr[sr::WINDOWBASE] & 63) / 4) << PS_OWB_SHIFT)
            | PS_EXCM;
        self.sr[sr::WINDOWBASE] = handler_wb & 63;
        let offset = if overflow {
            VEC_WINDOW_OVERFLOW[size as usize]
        } else {
            VEC_WINDOW_UNDERFLOW[size as usize]
        };
        self.pc = self.sr[sr::VECBASE].wrapping_add(offset);
        if overflow {
            self.window_overflows += 1;
        } else {
            self.window_underflows += 1;
        }
    }

    fn entry_window_overflow(&mut self, new_wb: u32, ins_addr: u32) -> bool {
        if self.sr[sr::PS] & (PS_WOE | PS_EXCM) != PS_WOE {
            return false;
        }
        for off in [0u32, 4, 8, 12] {
            let f = (new_wb + off) & 63;
            if !self.window_live(f) {
                continue;
            }
            let mut size = 4u32;
            for d in [4u32, 8, 12] {
                if self.window_live((f + d) & 63) {
                    size = d;
                    break;
                }
                size = d;
            }
            self.enter_window_exception(true, size, f, ins_addr);
            return true;
        }
        false
    }

    fn write_tlb(&mut self, side_i: bool, pte: u32, as_: u32, ins_addr: u32) -> XResult<()> {
        let region = (as_ >> 29) & 7;
        let phys_base = pte & 0xe000_0000;
        let identity = phys_base == (region << 29);
        let cached_alias = region == 4 && phys_base == 0;
        if !identity && !cached_alias {
            let side = if side_i { "i" } else { "d" };
            return Err(Fault::new(
                "unimplemented",
                ins_addr,
                format!(
                    "Xtensa w{}tlb at 0x{:x}: region {} -> physical 0x{:x} is not a mapping the memory model can represent (identity / cached alias only)",
                    side, ins_addr, region, phys_base
                ),
                None,
                Some(format!("w{}tlb", side)),
            ));
        }
        if side_i {
            self.itlb[region as usize] = Some(pte);
        } else {
            self.dtlb[region as usize] = Some(pte);
        }
        self.tlb_write_log.push(TlbWrite { side_i, region, pte, pc: ins_addr });
        Ok(())
    }

    fn exec(&mut self, ins: &Ins) -> XResult<()> {
        let m = ins.mnemonic;
        let next = ins.addr.wrapping_add(ins.size);
        self.pc = next;

        // MAC16 family (mul./mula./muls./umul. with .ldinc/.lddec forms)
        if ins.mac.is_some() {
            // ASSUMPTION (A9a, Task IP): the only way a mac is
            // built for the word 0x42FC24 is the A9 override
            // branch in decode; count its executions.
            if ins.raw == 0x42fc_24 && self.a9_override.is_some() {
                self.a9_execs += 1;
            }
            let fam = ins.sr;
            let accumulate = (ins.imm & 1) != 0;
            let unsigned = (ins.imm & 2) != 0;
            let subtract = (ins.imm & 4) != 0;
            let a_high = (ins.imm & 16) != 0;
            let b_high = (ins.imm & 32) != 0;
            let bit14 = (ins.raw >> 14) & 1;
            let bit6 = (ins.raw >> 6) & 1;
            let (a_full, b_full) = match fam {
                0 => (self.a(ins.s), self.a(ins.t)),
                1 => (self.a(ins.s), self.sr[sr::M0 + 2 + bit6 as usize]),
                2 => (self.sr[sr::M0 + bit14 as usize], self.a(ins.t)),
                _ => (
                    self.sr[sr::M0 + bit14 as usize],
                    self.sr[sr::M0 + 2 + bit6 as usize],
                ),
            };
            let a_half = if a_high { (a_full >> 16) & 0xffff } else { a_full & 0xffff };
            let b_half = if b_high { (b_full >> 16) & 0xffff } else { b_full & 0xffff };
            let prod: i64 = if unsigned {
                (a_half as i64) * (b_half as i64)
            } else {
                (sext(a_half, 16)) * (sext(b_half, 16))
            };
            let acc = self.get_acc();
            self.set_acc(if accumulate {
                acc.wrapping_add(prod as u64)
            } else if subtract {
                acc.wrapping_sub(prod as u64)
            } else {
                prod as u64
            });
            self.sr[sr::M0 + 1] = a_half;
            self.sr[sr::M0 + 2] = b_half;
            if ins.literal_address != 0 {
                let new_addr = self.a(ins.s).wrapping_add(ins.literal_address);
                self.set_a(ins.s, new_addr);
                let v = self.load(new_addr, 4)?;
                self.sr[sr::M0 + (ins.r & 3) as usize] = v;
            }
            return Ok(());
        }

        // ASSUMPTION TRACK: maddn.s / divn.s execute their labelled
        // assumed semantics when the switch is on; with it off they
        // take the fault path exactly as before.
        let step_assumed = self.assumptions.is_some() && (m == "maddn.s" || m == "divn.s");
        if (is_fault_stub(m) && !step_assumed) || m == "break" || m == "break.n" {
            let kind = if m == "break" || m == "break.n" {
                "break"
            } else if m == "ill" || m == "ill.n" {
                "illegal"
            } else {
                "unimplemented"
            };
            let why = if m == "dens?" {
                "unidentified density encoding (length 2, semantics unknown)"
            } else if m == "divn.s" || m == "maddn.s" {
                "FP Newton-step instruction decoded (Capstone pattern) but Ghidra's language defines no semantics; refusing to guess"
            } else {
                "instruction is a documented faulting stub in phase 1"
            };
            return Err(Fault::new(
                kind,
                ins.addr,
                format!("Xtensa {} at 0x{:x}: {}", m, ins.addr, why),
                None,
                Some(m.to_string()),
            ));
        }
        if is_sync_op(m) || is_cache_op(m) || m == "nop" || m == "nop.n" {
            return Ok(());
        }

        let (r, s, t) = (ins.r, ins.s, ins.t);
        let imm = ins.imm;
        match m {
            // -- windowed ABI / control flow
            "entry" => {
                let call_sp = self.a(1);
                let rot = self.ps_call_inc() * 4;
                let new_wb = (self.sr[sr::WINDOWBASE] + rot) & 63;
                if rot != 0 && self.entry_window_overflow(new_wb, ins.addr) {
                    return Ok(());
                }
                self.sr[sr::WINDOWBASE] = new_wb;
                if rot != 0 {
                    self.set_window_live(new_wb, true);
                }
                self.set_a(s, call_sp.wrapping_sub(imm as u32));
                Ok(())
            }
            "retw" | "retw.n" => {
                let enc = self.a(0);
                let back = (enc >> 30) * 4;
                let target_wb = (self.sr[sr::WINDOWBASE] as i32 - back as i32) & 63;
                if back != 0
                    && self.sr[sr::PS] & (PS_WOE | PS_EXCM) == PS_WOE
                    && !self.window_live(target_wb as u32)
                {
                    self.enter_window_exception(false, back, target_wb as u32, ins.addr);
                    return Ok(());
                }
                self.last_return_value = Some(self.a(2));
                if back != 0 {
                    let wb = self.sr[sr::WINDOWBASE];
                    self.set_window_live(wb, false);
                }
                self.sr[sr::WINDOWBASE] = target_wb as u32;
                self.pc = (enc & 0x3fff_ffff) | (ins.addr & 0xc000_0000);
                Ok(())
            }
            "rfwo" | "rfwu" => {
                let wb = self.sr[sr::WINDOWBASE];
                self.set_window_live(wb, m == "rfwu");
                self.sr[sr::WINDOWBASE] = ((self.sr[sr::PS] >> PS_OWB_SHIFT) & 0xf) * 4;
                self.sr[sr::PS] &= !PS_EXCM;
                self.pc = self.sr[sr::EPC1];
                Ok(())
            }
            "rfe" | "rfue" => {
                self.sr[sr::PS] &= !PS_EXCM;
                self.pc = self.sr[sr::EPC1];
                Ok(())
            }
            "rfi" => {
                let level = (imm & 0xf) as u32;
                if (2..=7).contains(&level) {
                    self.sr[sr::PS] = self.sr[sr::EPS2 + (level - 2) as usize];
                    self.pc = self.sr[sr::EPC1 + (level - 1) as usize];
                    Ok(())
                } else {
                    Err(Fault::new(
                        "unimplemented",
                        ins.addr,
                        format!("Xtensa rfi {} at 0x{:x}: level outside 2-7", level, ins.addr),
                        None,
                        Some(m.to_string()),
                    ))
                }
            }
            "waiti" => {
                self.waiti_level = Some((imm & 0xf) as u32);
                self.sr[sr::PS] = (self.sr[sr::PS] & !PS_INTLEVEL) | self.waiti_level.unwrap();
                self.halted = Some("idle-waiti".to_string());
                Ok(())
            }
            // -- region TLB maintenance
            "witlb" => {
                let (at, as_) = (self.a(t), self.a(s));
                self.write_tlb(true, at, as_, ins.addr)
            }
            "wdtlb" => {
                let (at, as_) = (self.a(t), self.a(s));
                self.write_tlb(false, at, as_, ins.addr)
            }
            "iitlb" => {
                let idx = ((self.a(s) >> 29) & 7) as usize;
                self.itlb[idx] = None;
                Ok(())
            }
            "idtlb" => {
                let idx = ((self.a(s) >> 29) & 7) as usize;
                self.dtlb[idx] = None;
                Ok(())
            }
            "ritlb1" => {
                let idx = ((self.a(s) >> 29) & 7) as usize;
                let v = self.itlb[idx].unwrap_or(0);
                self.set_a(t, v);
                Ok(())
            }
            "rdtlb1" => {
                let idx = ((self.a(s) >> 29) & 7) as usize;
                let v = self.dtlb[idx].unwrap_or(0);
                self.set_a(t, v);
                Ok(())
            }
            "ritlb0" | "rdtlb0" => {
                let v = self.a(s) & 0xe000_0000;
                self.set_a(t, v);
                Ok(())
            }
            "pitlb" | "pdtlb" => {
                let region = ((self.a(s) >> 29) & 7) as usize;
                let hit = if m == "pitlb" {
                    self.itlb[region].is_some()
                } else {
                    self.dtlb[region].is_some()
                };
                self.set_a(t, if hit { region as u32 } else { 0xffff_ffff });
                Ok(())
            }
            // -- external registers (MODELLED register file)
            "rer" => {
                let addr = self.a(s);
                let value = self.external_regs.get(&addr).copied().unwrap_or(0);
                self.external_reg_log.push(ExternalRegAccess { write: false, addr, value, pc: ins.addr });
                self.set_a(t, value);
                Ok(())
            }
            "wer" => {
                let addr = self.a(s);
                let value = self.a(t);
                self.external_regs.insert(addr, value);
                self.external_reg_log.push(ExternalRegAccess { write: true, addr, value, pc: ins.addr });
                Ok(())
            }
            "ret" | "ret.n" => {
                self.last_return_value = Some(self.a(2));
                let target = self.a(0);
                self.pc = target;
                Ok(())
            }
            "jx" => {
                let target = self.a(s);
                self.pc = target;
                Ok(())
            }
            "j" => {
                self.pc = ins.target;
                Ok(())
            }
            "call0" | "call4" | "call8" | "call12" => {
                self.do_call(ins.target, imm as u32, ins.addr);
                Ok(())
            }
            "callx0" | "callx4" | "callx8" | "callx12" => {
                let ci = (m.as_bytes()[5] - b'0') as u32;
                let target = self.a(s);
                self.do_call(target, ci, ins.addr);
                Ok(())
            }
            "movsp" => {
                if self.sr[sr::WINDOWSTART] != 0 {
                    let v = self.a(s);
                    self.set_a(t, v);
                }
                Ok(())
            }
            "rotw" => {
                self.sr[sr::WINDOWBASE] = (self.sr[sr::WINDOWBASE] as i32 + imm as i32) as u32 & 63;
                Ok(())
            }
            // -- zero-overhead loops
            "loop" | "loopnez" | "loopgtz" => {
                let cnt = self.a(s);
                let skip = (m == "loopnez" && cnt == 0) || (m == "loopgtz" && (cnt as i32) <= 0);
                self.sr[sr::LBEG] = next;
                self.sr[sr::LEND] = ins.target;
                if skip {
                    self.sr[sr::LCOUNT] = 0;
                    self.loop_armed = false;
                    self.pc = ins.target;
                } else {
                    self.sr[sr::LCOUNT] = cnt.wrapping_sub(1);
                    self.loop_armed = true;
                }
                Ok(())
            }
            // -- branches
            "beqz" | "beqz.n" => {
                if self.a(s) == 0 {
                    self.pc = ins.target;
                }
                Ok(())
            }
            "bnez" | "bnez.n" => {
                if self.a(s) != 0 {
                    self.pc = ins.target;
                }
                Ok(())
            }
            "bltz" => {
                if (self.a(s) as i32) < 0 {
                    self.pc = ins.target;
                }
                Ok(())
            }
            "bgez" => {
                if (self.a(s) as i32) >= 0 {
                    self.pc = ins.target;
                }
                Ok(())
            }
            "beqi" => {
                if (self.a(s) as i32) == imm as i32 {
                    self.pc = ins.target;
                }
                Ok(())
            }
            "bnei" => {
                if (self.a(s) as i32) != imm as i32 {
                    self.pc = ins.target;
                }
                Ok(())
            }
            "blti" => {
                if (self.a(s) as i32) < imm as i32 {
                    self.pc = ins.target;
                }
                Ok(())
            }
            "bgei" => {
                if (self.a(s) as i32) >= imm as i32 {
                    self.pc = ins.target;
                }
                Ok(())
            }
            "bltui" => {
                if self.a(s) < imm as u32 {
                    self.pc = ins.target;
                }
                Ok(())
            }
            "bgeui" => {
                if self.a(s) >= imm as u32 {
                    self.pc = ins.target;
                }
                Ok(())
            }
            "beq" => {
                if self.a(s) == self.a(t) {
                    self.pc = ins.target;
                }
                Ok(())
            }
            "bne" => {
                if self.a(s) != self.a(t) {
                    self.pc = ins.target;
                }
                Ok(())
            }
            "blt" => {
                if (self.a(s) as i32) < (self.a(t) as i32) {
                    self.pc = ins.target;
                }
                Ok(())
            }
            "bge" => {
                if (self.a(s) as i32) >= (self.a(t) as i32) {
                    self.pc = ins.target;
                }
                Ok(())
            }
            "bltu" => {
                if self.a(s) < self.a(t) {
                    self.pc = ins.target;
                }
                Ok(())
            }
            "bgeu" => {
                if self.a(s) >= self.a(t) {
                    self.pc = ins.target;
                }
                Ok(())
            }
            "bbc" => {
                if ((self.a(s) >> (self.a(t) & 31)) & 1) == 0 {
                    self.pc = ins.target;
                }
                Ok(())
            }
            "bbs" => {
                if ((self.a(s) >> (self.a(t) & 31)) & 1) == 1 {
                    self.pc = ins.target;
                }
                Ok(())
            }
            "bbci" => {
                if ((self.a(s) >> (imm as u32)) & 1) == 0 {
                    self.pc = ins.target;
                }
                Ok(())
            }
            "bbsi" => {
                if ((self.a(s) >> (imm as u32)) & 1) == 1 {
                    self.pc = ins.target;
                }
                Ok(())
            }
            "ball" => {
                if (!self.a(s) & self.a(t)) == 0 {
                    self.pc = ins.target;
                }
                Ok(())
            }
            "bnall" => {
                if (!self.a(s) & self.a(t)) != 0 {
                    self.pc = ins.target;
                }
                Ok(())
            }
            "bany" => {
                if (self.a(s) & self.a(t)) != 0 {
                    self.pc = ins.target;
                }
                Ok(())
            }
            "bnone" => {
                if (self.a(s) & self.a(t)) == 0 {
                    self.pc = ins.target;
                }
                Ok(())
            }
            "bf" => {
                if !self.b(s) {
                    self.pc = ins.target;
                }
                Ok(())
            }
            "bt" => {
                if self.b(s) {
                    self.pc = ins.target;
                }
                Ok(())
            }
            // -- loads / stores
            "l32r" => {
                let v = self.load(ins.literal_address, 4)?;
                self.set_a(t, v);
                Ok(())
            }
            "l8ui" => {
                let v = self.load(self.a(s).wrapping_add(imm as u32), 1)?;
                self.set_a(t, v);
                Ok(())
            }
            "l16ui" | "l16ui.n" => {
                let v = self.load(self.a(s).wrapping_add(imm as u32), 2)?;
                self.set_a(t, v);
                Ok(())
            }
            "l16si" | "l16si.n" => {
                let v = self.load(self.a(s).wrapping_add(imm as u32), 2)?;
                self.set_a(t, sext(v, 16) as u32);
                Ok(())
            }
            "l32i" | "l32i.n" | "l32ai" | "l32e" => {
                let v = self.load(self.a(s).wrapping_add(imm as u32), 4)?;
                self.set_a(t, v);
                Ok(())
            }
            "s8i" => {
                let (addr, v) = (self.a(s).wrapping_add(imm as u32), self.a(t));
                self.store(addr, 1, v)
            }
            "s16i" | "s16i.n" => {
                let (addr, v) = (self.a(s).wrapping_add(imm as u32), self.a(t));
                self.store(addr, 2, v)
            }
            "s32i" | "s32i.n" | "s32ri" | "s32e" => {
                let (addr, v) = (self.a(s).wrapping_add(imm as u32), self.a(t));
                self.store(addr, 4, v)
            }
            "s32c1i" => {
                let addr = self.a(s).wrapping_add(imm as u32);
                let old = self.load(addr, 4)?;
                if old == self.sr[sr::SCOMPARE1] {
                    let v = self.a(t);
                    self.store(addr, 4, v)?;
                }
                self.set_a(t, old);
                Ok(())
            }
            "ldinc" | "lddec" => {
                let delta: i32 = if m == "ldinc" { 4 } else { -4 };
                let ptr = self.a(s).wrapping_add(delta as u32);
                let v = self.load(ptr, 4)?;
                self.sr[sr::M0 + (r & 3) as usize] = v;
                self.set_a(s, ptr);
                Ok(())
            }
            "mactie.ldinc" => {
                // ASSUMPTION (A4) — reachable only with the switch on;
                // with the item off the TS core breaks out of its
                // switch and the instruction completes as a no-op.
                if !self.assumptions.map_or(false, |a| a.mac_tie_ldinc) {
                    return Ok(());
                }
                let ptr = self.a(s).wrapping_add(4);
                let v = self.load(ptr, 4)?;
                self.sr[sr::M0 + (r & 3) as usize] = v;
                self.set_a(s, ptr);
                self.assumption_exec_counts.mac_tie_ldinc += 1;
                Ok(())
            }
            "tiea8" => {
                // ASSUMPTION (A8, Task IO): candidate semantics for
                // the vendor-space word 0x00842F in export[2]'s MAC
                // kernel. Reachable only with an override set (the
                // decode branch is gated on it); one implementation
                // per candidate, as written in assumptions.rs.
                let o = match self.a8_override {
                    Some(o) => o,
                    None => return Ok(()),
                };
                self.a8_execs += 1;
                use crate::assumptions::A8Semantics::*;
                match o {
                    RegS => {
                        let v = self.a(s);
                        self.set_a(r, v);
                    }
                    RegT => {
                        let v = self.a(t);
                        self.set_a(r, v);
                    }
                    RegAdd => {
                        let v = self.a(s).wrapping_add(self.a(t));
                        self.set_a(r, v);
                    }
                    IndexedLoad => {
                        let addr = self.a(s).wrapping_add(self.a(t) << 2);
                        let v = self.load(addr, 4)?;
                        self.set_a(r, v);
                    }
                    AccLo => {
                        let v = self.sr[sr::ACCLO];
                        self.set_a(r, v);
                    }
                    Nop => {}
                }
                Ok(())
            }
            "tiea9.nop" => {
                // ASSUMPTION (A9b, Task IP): candidate semantics
                // for the vendor word 0x42FC24 — no architectural
                // state change. Reachable only with the A9
                // override set (the decode branch is gated on it).
                if self.a9_override.is_some() {
                    self.a9_execs += 1;
                }
                Ok(())
            }
            "tiefe.nop" => {
                // ASSUMPTION (A5): no architectural state change.
                if !self.assumptions.map_or(false, |a| a.fe_vendor) {
                    return Ok(());
                }
                self.assumption_exec_counts.fe_vendor += 1;
                // ASSUMPTION (A7, Task IK): a candidate semantics
                // replaces the identity reading when an override
                // is set. One implementation per candidate, as
                // written in assumptions.rs; no tuning.
                if let Some(o) = self.fe_override {
                    use crate::assumptions::FeSemantics::*;
                    self.fe_override_execs += 1;
                    match o {
                        TrackLoad => {
                            let v = self.a((s + 15) % 16);
                            self.set_a(s, v);
                        }
                        TrackLoadPlus4 => {
                            let v = self.a((s + 15) % 16).wrapping_add(4);
                            self.set_a(s, v);
                        }
                        PortSweep => {
                            let base = self.a((s + 13) % 16);
                            let idx = 63u32.wrapping_sub(self.sr[sr::LCOUNT]);
                            self.set_a(s, base.wrapping_add(idx.wrapping_mul(4)));
                        }
                        WorkWindow => {
                            self.set_a(s, 0x0456_3020u32.wrapping_add(s << 8));
                        }
                        TableLoad => {
                            let base = self.a((s + 12) % 16);
                            let addr = base.wrapping_add(self.a(s) << 2);
                            let v = self.load(addr, 4)?;
                            self.set_a(s, v);
                        }
                    }
                }
                Ok(())
            }
            "tiehook.nop" => {
                // ASSUMPTION (A6): no-op.
                if !self.assumptions.map_or(false, |a| a.trace_hook) {
                    return Ok(());
                }
                self.assumption_exec_counts.trace_hook += 1;
                Ok(())
            }
            "dens.r8" | "dens.r9" => {
                // ASSUMPTION: density r=8/r=9 unary halfword extension.
                let a = match self.assumptions {
                    Some(a) => a,
                    None => return Ok(()), // TS: break out of switch (no-op)
                };
                let kind = if m == "dens.r8" { a.dens_r8 } else { a.dens_r9 };
                let v = dens_extend(kind, self.a(s));
                self.set_a(t, v);
                if m == "dens.r8" {
                    self.assumption_exec_counts.dens_r8 += 1;
                } else {
                    self.assumption_exec_counts.dens_r9 += 1;
                }
                Ok(())
            }
            // -- integer ALU
            "movi" => {
                self.set_a(t, imm as u32);
                Ok(())
            }
            "movi.n" => {
                self.set_a(s, imm as u32);
                Ok(())
            }
            "mov" | "mov.n" => {
                let v = self.a(s);
                self.set_a(t, v);
                Ok(())
            }
            "add" | "add.n" => {
                let v = self.a(s).wrapping_add(self.a(t));
                self.set_a(r, v);
                Ok(())
            }
            "sub" => {
                let v = self.a(s).wrapping_sub(self.a(t));
                self.set_a(r, v);
                Ok(())
            }
            "addx2" => {
                let v = (self.a(s) << 1).wrapping_add(self.a(t));
                self.set_a(r, v);
                Ok(())
            }
            "addx4" => {
                let v = (self.a(s) << 2).wrapping_add(self.a(t));
                self.set_a(r, v);
                Ok(())
            }
            "addx8" => {
                let v = (self.a(s) << 3).wrapping_add(self.a(t));
                self.set_a(r, v);
                Ok(())
            }
            "subx2" => {
                let v = (self.a(s) << 1).wrapping_sub(self.a(t));
                self.set_a(r, v);
                Ok(())
            }
            "subx4" => {
                let v = (self.a(s) << 2).wrapping_sub(self.a(t));
                self.set_a(r, v);
                Ok(())
            }
            "subx8" => {
                let v = (self.a(s) << 3).wrapping_sub(self.a(t));
                self.set_a(r, v);
                Ok(())
            }
            "and" => {
                let v = self.a(s) & self.a(t);
                self.set_a(r, v);
                Ok(())
            }
            "or" => {
                let v = self.a(s) | self.a(t);
                self.set_a(r, v);
                Ok(())
            }
            "xor" => {
                let v = self.a(s) ^ self.a(t);
                self.set_a(r, v);
                Ok(())
            }
            "addi" => {
                let v = self.a(s).wrapping_add(imm as u32);
                self.set_a(t, v);
                Ok(())
            }
            "addi.n" => {
                let v = self.a(s).wrapping_add(imm as u32);
                self.set_a(r, v);
                Ok(())
            }
            "addmi" => {
                let v = self.a(s).wrapping_add(imm as u32);
                self.set_a(t, v);
                Ok(())
            }
            "neg" => {
                let v = self.a(t).wrapping_neg();
                self.set_a(r, v);
                Ok(())
            }
            "abs" => {
                let v = self.a(t) as i32;
                let out = if v == i32::MIN { 0x8000_0000 } else { v.abs() as u32 };
                self.set_a(r, out);
                Ok(())
            }
            "min" => {
                let v = std::cmp::min(self.a(s) as i32, self.a(t) as i32);
                self.set_a(r, v as u32);
                Ok(())
            }
            "max" => {
                let v = std::cmp::max(self.a(s) as i32, self.a(t) as i32);
                self.set_a(r, v as u32);
                Ok(())
            }
            "minu" => {
                let v = std::cmp::min(self.a(s), self.a(t));
                self.set_a(r, v);
                Ok(())
            }
            "maxu" => {
                let v = std::cmp::max(self.a(s), self.a(t));
                self.set_a(r, v);
                Ok(())
            }
            "moveqz" => {
                if self.a(t) == 0 {
                    let v = self.a(s);
                    self.set_a(r, v);
                }
                Ok(())
            }
            "movnez" => {
                if self.a(t) != 0 {
                    let v = self.a(s);
                    self.set_a(r, v);
                }
                Ok(())
            }
            "movltz" => {
                if (self.a(t) as i32) < 0 {
                    let v = self.a(s);
                    self.set_a(r, v);
                }
                Ok(())
            }
            "movgez" => {
                if (self.a(t) as i32) >= 0 {
                    let v = self.a(s);
                    self.set_a(r, v);
                }
                Ok(())
            }
            "movf" => {
                if !self.b(t) {
                    let v = self.a(s);
                    self.set_a(r, v);
                }
                Ok(())
            }
            "movt" => {
                if self.b(t) {
                    let v = self.a(s);
                    self.set_a(r, v);
                }
                Ok(())
            }
            "sext" => {
                let bits = imm as u32;
                let masked = self.a(s) & ((1u64 << bits) as u32 - 1);
                // TS: (1 << bits) - 1 in JS numbers; bits = t+7 <= 22.
                let masked = if bits >= 32 { self.a(s) } else { masked };
                self.set_a(r, sext(masked, bits) as u32);
                Ok(())
            }
            "clamps" => {
                let lim: i32 = 1 << (imm as u32);
                let v = self.a(s) as i32;
                self.set_a(r, v.clamp(-lim, lim - 1) as u32);
                Ok(())
            }
            "extui" => {
                let shift = (imm & 0xffff) as u32;
                let width = ((imm >> 16) & 0xffff) as u32;
                let v = (self.a(t) >> shift) & ((1u32 << width) - 1);
                self.set_a(r, v);
                Ok(())
            }
            // -- shifts
            "slli" => {
                let v = self.a(s) << (imm as u32);
                self.set_a(r, v);
                Ok(())
            }
            "srli" => {
                let v = self.a(t) >> (imm as u32);
                self.set_a(r, v);
                Ok(())
            }
            "srai" => {
                let v = (self.a(t) as i32) >> (imm as u32);
                self.set_a(r, v as u32);
                Ok(())
            }
            "ssr" => {
                self.sr[sr::SAR] = self.a(s) & 31;
                Ok(())
            }
            "ssl" => {
                self.sr[sr::SAR] = 32 - (self.a(s) & 31);
                Ok(())
            }
            "ssa8l" => {
                self.sr[sr::SAR] = (self.a(s) & 3) * 8;
                Ok(())
            }
            "ssa8b" => {
                self.sr[sr::SAR] = 32 - (self.a(s) & 3) * 8;
                Ok(())
            }
            "ssai" => {
                self.sr[sr::SAR] = (imm as u32) & 31;
                Ok(())
            }
            "sll" => {
                let sa = 32i32 - self.sr[sr::SAR] as i32;
                let v = if sa >= 32 { 0 } else { self.a(s) << (sa as u32) };
                self.set_a(r, v);
                Ok(())
            }
            "srl" => {
                let v = self.a(t) >> (self.sr[sr::SAR] & 31);
                self.set_a(r, v);
                Ok(())
            }
            "sra" => {
                let v = (self.a(t) as i32) >> (self.sr[sr::SAR] & 31);
                self.set_a(r, v as u32);
                Ok(())
            }
            "src" => {
                let comb = ((self.a(s) as u64) << 32) | self.a(t) as u64;
                let v = (comb >> (self.sr[sr::SAR] & 31)) as u32;
                self.set_a(r, v);
                Ok(())
            }
            "nsa" | "nsau" => {
                let v = if m == "nsa" { !self.a(s) } else { self.a(s) };
                let mut n = 0u32;
                while n < 32 && ((v >> (31 - n)) & 1) == 0 {
                    n += 1;
                }
                self.set_a(t, n);
                Ok(())
            }
            // -- multiply / divide (32-bit)
            "mull" => {
                let v = (self.a(s) as i32).wrapping_mul(self.a(t) as i32);
                self.set_a(r, v as u32);
                Ok(())
            }
            "muluh" => {
                let v = ((self.a(s) as u64 * self.a(t) as u64) >> 32) as u32;
                self.set_a(r, v);
                Ok(())
            }
            "mulsh" => {
                let v = (((self.a(s) as i32 as i64) * (self.a(t) as i32 as i64)) >> 32) as u32;
                self.set_a(r, v);
                Ok(())
            }
            "sltu" => {
                let v = if self.a(s) < self.a(t) { 1 } else { 0 };
                self.set_a(r, v);
                Ok(())
            }
            "slt" => {
                let v = if (self.a(s) as i32) < (self.a(t) as i32) { 1 } else { 0 };
                self.set_a(r, v);
                Ok(())
            }
            "mul16s" => {
                let v = sext(self.a(s), 16) * sext(self.a(t), 16);
                self.set_a(r, v as u32);
                Ok(())
            }
            "mul16u" => {
                let v = (self.a(s) & 0xffff) * (self.a(t) & 0xffff);
                self.set_a(r, v);
                Ok(())
            }
            "quou" => {
                // TS computes in f64: Math.floor(A(s) / A(t)).
                let v = if self.a(t) == 0 {
                    0
                } else {
                    ((self.a(s) as f64 / self.a(t) as f64).floor() as u64) as u32
                };
                self.set_a(r, v);
                Ok(())
            }
            "quos" => {
                // TS: Math.trunc(s32 / s32) in f64, then >>> 0.
                let v = if self.a(t) == 0 {
                    0
                } else {
                    (((self.a(s) as i32 as f64) / (self.a(t) as i32 as f64)).trunc() as i64) as u32
                };
                self.set_a(r, v);
                Ok(())
            }
            "remu" => {
                let v = if self.a(t) == 0 { self.a(s) } else { self.a(s) % self.a(t) };
                self.set_a(r, v);
                Ok(())
            }
            "rems" => {
                let v = if self.a(t) == 0 {
                    self.a(s)
                } else {
                    (self.a(s) as i32).wrapping_rem(self.a(t) as i32) as u32
                };
                self.set_a(r, v);
                Ok(())
            }
            // -- boolean registers
            "andb" => {
                let v = self.b(s) && self.b(t);
                self.set_b(r, v);
                Ok(())
            }
            "andbc" => {
                let v = self.b(s) && !self.b(t);
                self.set_b(r, v);
                Ok(())
            }
            "orb" => {
                let v = self.b(s) || self.b(t);
                self.set_b(r, v);
                Ok(())
            }
            "orbc" => {
                let v = self.b(s) || !self.b(t);
                self.set_b(r, v);
                Ok(())
            }
            "xorb" => {
                let v = self.b(s) != self.b(t);
                self.set_b(r, v);
                Ok(())
            }
            "any4" | "all4" | "any8" | "all8" => {
                let n: u32 = if m.ends_with('4') { 4 } else { 8 };
                let all = m.starts_with("all");
                let mut acc = all;
                for i in 0..n {
                    let bv = self.b((s + i) & 15);
                    acc = if all { acc && bv } else { acc || bv };
                }
                self.set_b(t, acc);
                Ok(())
            }
            // -- special / user registers
            "rsr" => {
                let v = self.get_sr(ins.sr);
                self.set_a(t, v);
                Ok(())
            }
            "wsr" => {
                let v = self.a(t);
                self.set_sr(ins.sr, v);
                Ok(())
            }
            "xsr" => {
                let old = self.get_sr(ins.sr);
                let v = self.a(t);
                self.set_sr(ins.sr, v);
                self.set_a(t, old);
                Ok(())
            }
            "rsil" => {
                let old = self.sr[sr::PS];
                self.sr[sr::PS] = (old & !0xf) | ((imm as u32) & 0xf);
                self.set_a(t, old);
                Ok(())
            }
            "rur" => {
                let v = self.ur[(imm & 0xff) as usize];
                self.set_a(r, v);
                Ok(())
            }
            "wur" => {
                let v = self.a(t);
                self.ur[(imm & 0xff) as usize] = v;
                Ok(())
            }
            // -- FP load/store
            "lsi" => {
                let v = self.load(self.a(s).wrapping_add(imm as u32), 4)?;
                self.set_f_bits(t, v);
                Ok(())
            }
            "lsiu" => {
                let addr = self.a(s).wrapping_add(imm as u32);
                let v = self.load(addr, 4)?;
                self.set_f_bits(t, v);
                self.set_a(s, addr);
                Ok(())
            }
            "ssi" => {
                let addr = self.a(s).wrapping_add(imm as u32);
                let v = self.fr[t as usize];
                self.store(addr, 4, v)
            }
            "ssiu" => {
                let addr = self.a(s).wrapping_add(imm as u32);
                let v = self.fr[t as usize];
                self.store(addr, 4, v)?;
                self.set_a(s, addr);
                Ok(())
            }
            "lsx" => {
                let v = self.load(self.a(s).wrapping_add(self.a(t)), 4)?;
                self.set_f_bits(r, v);
                Ok(())
            }
            "lsxu" => {
                let addr = self.a(s).wrapping_add(self.a(t));
                let v = self.load(addr, 4)?;
                self.set_f_bits(r, v);
                self.set_a(s, addr);
                Ok(())
            }
            "ssx" => {
                let addr = self.a(s).wrapping_add(self.a(t));
                let v = self.fr[r as usize];
                self.store(addr, 4, v)
            }
            "ssxu" => {
                let addr = self.a(s).wrapping_add(self.a(t));
                let v = self.fr[r as usize];
                self.store(addr, 4, v)?;
                self.set_a(s, addr);
                Ok(())
            }
            // -- FP arithmetic / conversion / comparison
            "add.s" => {
                let v = self.f(s) + self.f(t);
                self.set_f(r, v);
                Ok(())
            }
            "sub.s" => {
                let v = self.f(s) - self.f(t);
                self.set_f(r, v);
                Ok(())
            }
            "mul.s" => {
                let v = self.f(s) * self.f(t);
                self.set_f(r, v);
                Ok(())
            }
            "madd.s" => {
                let v = self.f(r) + self.f(s) * self.f(t);
                self.set_f(r, v);
                Ok(())
            }
            "msub.s" => {
                let v = self.f(r) - self.f(s) * self.f(t);
                self.set_f(r, v);
                Ok(())
            }
            "maddn.s" => {
                // ASSUMPTION — reachable only with the switch on;
                // otherwise the fault-stub path above throws first.
                let a = match self.assumptions {
                    Some(a) => a,
                    None => return Ok(()),
                };
                let v = maddn_value(a.maddn_s, self.f(r), self.f(s), self.f(t));
                self.set_f(r, v);
                self.assumption_exec_counts.maddn_s += 1;
                Ok(())
            }
            "divn.s" => {
                // ASSUMPTION: no-op (QEMU sequence model).
                if !self.assumptions.map_or(false, |a| a.divn_s) {
                    return Ok(());
                }
                self.assumption_exec_counts.divn_s += 1;
                Ok(())
            }
            "mov.s" => {
                let v = self.fr[s as usize];
                self.set_f_bits(r, v);
                Ok(())
            }
            "abs.s" => {
                let v = self.f(s).abs();
                self.set_f(r, v);
                Ok(())
            }
            "neg.s" => {
                let v = -self.f(s);
                self.set_f(r, v);
                Ok(())
            }
            "rfr" => {
                let v = self.fr[s as usize];
                self.set_a(r, v);
                Ok(())
            }
            "wfr" => {
                let v = self.a(s);
                self.set_f_bits(r, v);
                Ok(())
            }
            "moveqz.s" => {
                if self.a(t) == 0 {
                    let v = self.fr[s as usize];
                    self.set_f_bits(r, v);
                }
                Ok(())
            }
            "movnez.s" => {
                if self.a(t) != 0 {
                    let v = self.fr[s as usize];
                    self.set_f_bits(r, v);
                }
                Ok(())
            }
            "movltz.s" => {
                if (self.a(t) as i32) < 0 {
                    let v = self.fr[s as usize];
                    self.set_f_bits(r, v);
                }
                Ok(())
            }
            "movgez.s" => {
                if (self.a(t) as i32) >= 0 {
                    let v = self.fr[s as usize];
                    self.set_f_bits(r, v);
                }
                Ok(())
            }
            "movf.s" => {
                if !self.b(t) {
                    let v = self.fr[s as usize];
                    self.set_f_bits(r, v);
                }
                Ok(())
            }
            "movt.s" => {
                if self.b(t) {
                    let v = self.fr[s as usize];
                    self.set_f_bits(r, v);
                }
                Ok(())
            }
            "movra" => {
                let v = (self.a(t) & 0x3fff_ffff) | ((self.a(s) & 3) << 30);
                self.set_a(t, v);
                Ok(())
            }
            "un.s" => {
                let v = self.f(s).is_nan() || self.f(t).is_nan();
                self.set_b(r, v);
                Ok(())
            }
            "oeq.s" => {
                let (x, y) = (self.f(s), self.f(t));
                self.set_b(r, !x.is_nan() && !y.is_nan() && x == y);
                Ok(())
            }
            "ueq.s" => {
                let (x, y) = (self.f(s), self.f(t));
                self.set_b(r, x.is_nan() || y.is_nan() || x == y);
                Ok(())
            }
            "olt.s" => {
                let (x, y) = (self.f(s), self.f(t));
                self.set_b(r, !x.is_nan() && !y.is_nan() && x < y);
                Ok(())
            }
            "ult.s" => {
                let (x, y) = (self.f(s), self.f(t));
                self.set_b(r, x.is_nan() || y.is_nan() || x < y);
                Ok(())
            }
            "ole.s" => {
                let (x, y) = (self.f(s), self.f(t));
                self.set_b(r, !x.is_nan() && !y.is_nan() && x <= y);
                Ok(())
            }
            "ule.s" => {
                let (x, y) = (self.f(s), self.f(t));
                self.set_b(r, x.is_nan() || y.is_nan() || x <= y);
                Ok(())
            }
            "float.s" => {
                let v = (self.a(s) as i32 as f64) / ((1i64 << t) as f64);
                self.set_f(r, v);
                Ok(())
            }
            "ufloat.s" => {
                let v = (self.a(s) as f64) / ((1i64 << t) as f64);
                self.set_f(r, v);
                Ok(())
            }
            "round.s" | "trunc.s" | "floor.s" | "ceil.s" => {
                let x = self.f(s) * ((1i64 << t) as f64);
                let v: i64 = if x.is_nan() {
                    if self.f(s) < 0.0 {
                        -2147483648
                    } else {
                        2147483647
                    }
                } else {
                    let f = match m {
                        // JS Math.round: half toward +infinity.
                        "round.s" => (x + 0.5).floor(),
                        "trunc.s" => x.trunc(),
                        "floor.s" => x.floor(),
                        _ => x.ceil(),
                    };
                    f.max(-2147483648.0).min(2147483647.0) as i64
                };
                self.set_a(r, v as u32);
                Ok(())
            }
            "utrunc.s" => {
                let x = self.f(s) * ((1i64 << t) as f64);
                let v: u32 = if x.is_nan() {
                    0xffff_ffff
                } else {
                    let tr = x.trunc();
                    if tr < 0.0 {
                        0x8000_0000
                    } else if tr > 4294967295.0 {
                        0xffff_ffff
                    } else {
                        (tr as u64) as u32
                    }
                };
                self.set_a(r, v);
                Ok(())
            }
            _ => Err(Fault::new(
                "unimplemented",
                ins.addr,
                format!(
                    "Xtensa instruction '{}' decoded but not implemented at 0x{:x}",
                    ins.name(),
                    ins.addr
                ),
                None,
                Some(ins.name()),
            )),
        }
    }

    /// trace-prof window control: begin() clears the live histogram
    /// (no-op when profiling is off); end(label) moves it into
    /// prof_windows and starts a fresh one.
    pub fn prof_begin(&mut self) {
        if let Some(h) = &mut self.prof_hist {
            h.clear();
        }
    }

    pub fn prof_end(&mut self, label: &str) {
        if let Some(h) = &mut self.prof_hist {
            let done = std::mem::take(h);
            self.prof_windows.push((label.to_string(), done));
        }
    }

    /// Execute one instruction; returns cycles consumed (0 when halted/faulted).
    pub fn step_one(&mut self) -> u32 {
        if self.halted.is_some() {
            return 0;
        }
        if self.stop_pc == Some(self.pc) {
            self.halted = Some("stopped".to_string());
            return 0;
        }
        if self.pc == self.return_trap {
            self.halted = Some("returned".to_string());
            return 0;
        }
        // Zero-overhead loop wrap: only on sequential fall-through
        // into LEND (see the TS core for the strchr proof).
        if self.loop_armed && self.pc == self.sr[sr::LEND] {
            if self.loop_fall_next == Some(self.pc) && self.sr[sr::LCOUNT] > 0 {
                self.sr[sr::LCOUNT] -= 1;
                self.pc = self.sr[sr::LBEG];
            } else {
                self.loop_armed = false;
            }
        }
        let ins = match self.decode_at(self.pc) {
            Ok(i) => i,
            Err(e) => {
                self.set_fault(e);
                return 0;
            }
        };
        if let Err(e) = self.exec(&ins) {
            self.set_fault(e);
            return 0;
        }
        let cost = cycle_cost(&ins.name());
        self.cycles += cost as u64;
        self.instructions += 1;
        if let Some(h) = &mut self.prof_hist {
            let e = h.entry(ins.addr).or_insert([0, 0]);
            e[0] += 1;
            e[1] += cost as u64;
        }
        self.loop_fall_next = Some(ins.addr.wrapping_add(ins.size));
        if self.pc == self.return_trap {
            self.halted = Some("returned".to_string());
        }
        cost
    }

    pub fn step(&mut self, budget_cycles: u64) -> u64 {
        let start = self.cycles;
        while self.halted.is_none() && self.cycles - start < budget_cycles {
            if self.step_one() == 0 {
                break;
            }
        }
        self.cycles - start
    }

    /// Boot from reset until halt/fault/idle or the instruction budget.
    pub fn boot(&mut self, max_instructions: u64) -> RunResult {
        self.reset();
        self.return_trap = 0x0f00_0000;
        self.pc = 0;
        let mut n = 0u64;
        while self.halted.is_none() && n < max_instructions {
            if self.step_one() == 0 && self.halted.is_none() {
                break;
            }
            n += 1;
        }
        if self.halted.is_none() && n >= max_instructions {
            self.halted = Some("instruction-limit".to_string());
        }
        RunResult {
            status: self.halted.clone().unwrap_or_else(|| "running".to_string()),
            return_value: self.last_return_value,
            cycles: self.cycles,
            instructions: self.instructions,
            fault_info: self.fault_info.clone(),
            calls: self.call_log.clone(),
        }
    }

    pub fn run_function(&mut self, entry: u32, args: &[u32], opts: &RunOptions) -> RunResult {
        let max = opts.max_instructions.unwrap_or(1_000_000);
        let stack_top = opts.stack_top.unwrap_or(0x045f_f000);
        self.reset();
        self.return_trap = opts.return_trap.unwrap_or(0x0f00_0000);
        if !opts.call_mode_call0 {
            self.set_ps_call_inc(2);
            self.set_a(1, stack_top);
            self.set_a(8, (self.return_trap & 0x3fff_ffff) | 0x8000_0000);
            for (i, v) in args.iter().enumerate() {
                if i < 6 {
                    self.set_a(10 + i as u32, *v);
                }
            }
        } else {
            self.set_a(0, self.return_trap);
            self.set_a(1, stack_top);
            for (i, v) in args.iter().enumerate() {
                if i < 6 {
                    self.set_a(2 + i as u32, *v);
                }
            }
        }
        self.pc = entry;
        let mut n = 0u64;
        while self.halted.is_none() && n < max {
            if self.step_one() == 0 && self.halted.is_none() {
                break;
            }
            n += 1;
        }
        if self.halted.is_none() && n >= max {
            self.halted = Some("instruction-limit".to_string());
        }
        RunResult {
            status: self.halted.clone().unwrap_or_else(|| "running".to_string()),
            return_value: self.last_return_value,
            cycles: self.cycles,
            instructions: self.instructions,
            fault_info: self.fault_info.clone(),
            calls: self.call_log.clone(),
        }
    }

    /// Invoke a firmware entry point on the LIVE (already booted)
    /// core, debugger-style — mirror of callLive in the TS core,
    /// including its control-state restore (not the register window).
    pub fn call_live(&mut self, entry: u32, args: &[u32], opts: &RunOptions) -> RunResult {
        let max = opts.max_instructions.unwrap_or(1_000_000);
        let stack_top = opts.stack_top.unwrap_or(0x045f_f000);
        let saved_pc = self.pc;
        let saved_ps = self.sr[sr::PS];
        let saved_window_base = self.sr[sr::WINDOWBASE];
        let saved_trap = self.return_trap;
        let saved_loop = self.loop_armed;
        let saved_loop_fall = self.loop_fall_next;
        self.return_trap = opts.return_trap.unwrap_or(0x0f00_0000);
        self.halted = None;
        self.fault_info = None;
        self.last_fault = None;
        self.last_return_value = None;
        self.set_ps_call_inc(2);
        self.set_a(1, stack_top);
        self.set_a(8, (self.return_trap & 0x3fff_ffff) | 0x8000_0000);
        for (i, v) in args.iter().enumerate() {
            if i < 6 {
                self.set_a(10 + i as u32, *v);
            }
        }
        self.pc = entry;
        let mut n = 0u64;
        while self.halted.is_none() && n < max {
            if self.step_one() == 0 && self.halted.is_none() {
                break;
            }
            n += 1;
        }
        if self.halted.is_none() && n >= max {
            self.halted = Some("instruction-limit".to_string());
        }
        let result = RunResult {
            status: self.halted.clone().unwrap_or_else(|| "running".to_string()),
            return_value: self.last_return_value,
            cycles: self.cycles,
            instructions: self.instructions,
            fault_info: self.fault_info.clone(),
            calls: self.call_log.clone(),
        };
        // Restore control state (not the register window).
        self.pc = saved_pc;
        self.sr[sr::PS] = saved_ps;
        self.sr[sr::WINDOWBASE] = saved_window_base;
        self.return_trap = saved_trap;
        self.loop_armed = saved_loop;
        self.loop_fall_next = saved_loop_fall;
        self.halted = None;
        self.fault_info = None;
        result
    }
}

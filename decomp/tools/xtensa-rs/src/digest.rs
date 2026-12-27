//! Full-state digest for the parity gate: FNV-1a-64 over a
//! canonical byte stream of everything observable about a core
//! after a drive path — registers, counters, logs, MMIO stores
//! and every allocated memory page. The TS parity script
//! (parity/parity-drives.ts) computes the identical stream from
//! the TS core; any divergence anywhere in the state makes the
//! digests differ. The stream layout is defined here and mirrored
//! line for line there.

use crate::xtensa::Core;

struct Hasher {
    h: u64,
}

impl Hasher {
    fn new() -> Self {
        Hasher { h: 0xcbf2_9ce4_8422_2325 }
    }
    fn byte(&mut self, b: u8) {
        self.h ^= b as u64;
        self.h = self.h.wrapping_mul(0x0000_0100_0000_01b3);
    }
    fn bytes(&mut self, bs: &[u8]) {
        for &b in bs {
            self.byte(b);
        }
    }
    fn u32le(&mut self, v: u32) {
        self.bytes(&v.to_le_bytes());
    }
    fn u64le(&mut self, v: u64) {
        self.bytes(&v.to_le_bytes());
    }
    fn tag_u32(&mut self, v: Option<u32>) {
        match v {
            None => self.byte(0),
            Some(x) => {
                self.byte(1);
                self.u32le(x);
            }
        }
    }
    fn opt_str(&mut self, v: &Option<String>) {
        match v {
            None => self.byte(0),
            Some(s) => {
                self.byte(1);
                self.u32le(s.len() as u32);
                self.bytes(s.as_bytes());
            }
        }
    }
}

/// Per-section digests for localising a parity divergence:
/// each section hashed with a fresh FNV state. The TS parity
/// script prints the identical table.
pub fn core_digest_sections(core: &Core) -> Vec<(&'static str, String)> {
    let full = core_digest(core);
    let mut out = Vec::new();
    // regs
    {
        let mut h = Hasher::new();
        for v in core.ar_phys { h.u32le(v); }
        for v in core.fr { h.u32le(v); }
        for v in core.br { h.byte(v); }
        for v in core.sr { h.u32le(v); }
        for v in core.ur { h.u32le(v); }
        out.push(("regs", format!("{:016x}", h.h)));
    }
    // scalars
    {
        let mut h = Hasher::new();
        h.u32le(core.pc);
        h.u64le(core.cycles);
        h.u64le(core.instructions);
        h.byte(core.loop_armed as u8);
        h.tag_u32(core.loop_fall_next);
        h.opt_str(&core.halted);
        h.tag_u32(core.last_return_value);
        h.u32le(core.return_trap);
        h.u64le(core.window_overflows);
        h.u64le(core.window_underflows);
        h.tag_u32(core.waiti_level);
        for e in core.itlb { h.tag_u32(e); }
        for e in core.dtlb { h.tag_u32(e); }
        let c = &core.assumption_exec_counts;
        for v in [c.dens_r8, c.dens_r9, c.maddn_s, c.divn_s, c.mac_tie_ldinc, c.fe_vendor, c.trace_hook] { h.u64le(v); }
        out.push(("scalars", format!("{:016x}", h.h)));
    }
    // callLog
    {
        let mut h = Hasher::new();
        h.u32le(core.call_log.len() as u32);
        for rec in &core.call_log {
            h.u32le(rec.target);
            h.u32le(rec.from);
            h.u32le(rec.args.len() as u32);
            for a in &rec.args { h.u32le(*a); }
            h.tag_u32(rec.return_value);
            h.byte(rec.stubbed as u8);
        }
        out.push(("callLog", format!("{:016x}", h.h)));
    }
    // logs (tlb + external regs + mmio + first touch)
    {
        let mut h = Hasher::new();
        h.u32le(core.tlb_write_log.len() as u32);
        for w in &core.tlb_write_log {
            h.byte(w.side_i as u8);
            h.u32le(w.region);
            h.u32le(w.pte);
            h.u32le(w.pc);
        }
        h.u32le(core.external_reg_log.len() as u32);
        for e in &core.external_reg_log {
            h.byte(e.write as u8);
            h.u32le(e.addr);
            h.u32le(e.value);
            h.u32le(e.pc);
        }
        h.u32le(core.external_regs.len() as u32);
        for (addr, value) in &core.external_regs {
            h.u32le(*addr);
            h.u32le(*value);
        }
        let mem = &core.memory;
        h.u32le(mem.mmio_log.len() as u32);
        for e in &mem.mmio_log {
            h.byte(e.write as u8);
            h.u32le(e.addr);
            h.u32le(e.value);
        }
        h.u32le(mem.mmio_first_touch_order.len() as u32);
        for addr in &mem.mmio_first_touch_order {
            let e = &mem.mmio_first_touch[addr];
            h.u32le(e.addr);
            h.u64le(e.count);
            h.byte(e.write as u8);
            h.u64le(e.first_instruction);
        }
        out.push(("logs", format!("{:016x}", h.h)));
    }
    // stores
    {
        let mut h = Hasher::new();
        let mem = &core.memory;
        for store in [&mem.timer_store, &mem.audio_store, &mem.c_store] {
            h.u32le(store.len() as u32);
            for (addr, value) in store.iter() {
                h.u32le(*addr);
                h.u32le(*value);
            }
        }
        out.push(("stores", format!("{:016x}", h.h)));
    }
    // pages
    {
        let mut h = Hasher::new();
        let mem = &core.memory;
        let indices: Vec<u32> = mem.page_indices().collect();
        h.u32le(indices.len() as u32);
        for idx in indices {
            h.u32le(idx);
            h.bytes(mem.page_bytes(idx));
        }
        out.push(("pages", format!("{:016x}", h.h)));
    }
    out.push(("full", full));
    out
}

pub fn core_digest(core: &Core) -> String {
    let mut h = Hasher::new();
    for v in core.ar_phys {
        h.u32le(v);
    }
    for v in core.fr {
        h.u32le(v);
    }
    for v in core.br {
        h.byte(v);
    }
    for v in core.sr {
        h.u32le(v);
    }
    for v in core.ur {
        h.u32le(v);
    }
    h.u32le(core.pc);
    h.u64le(core.cycles);
    h.u64le(core.instructions);
    h.byte(core.loop_armed as u8);
    h.tag_u32(core.loop_fall_next);
    h.opt_str(&core.halted);
    h.tag_u32(core.last_return_value);
    h.u32le(core.return_trap);
    h.u64le(core.window_overflows);
    h.u64le(core.window_underflows);
    h.tag_u32(core.waiti_level);
    for e in core.itlb {
        h.tag_u32(e);
    }
    for e in core.dtlb {
        h.tag_u32(e);
    }
    let c = &core.assumption_exec_counts;
    for v in [c.dens_r8, c.dens_r9, c.maddn_s, c.divn_s, c.mac_tie_ldinc, c.fe_vendor, c.trace_hook] {
        h.u64le(v);
    }
    h.u32le(core.call_log.len() as u32);
    for rec in &core.call_log {
        h.u32le(rec.target);
        h.u32le(rec.from);
        h.u32le(rec.args.len() as u32);
        for a in &rec.args {
            h.u32le(*a);
        }
        h.tag_u32(rec.return_value);
        h.byte(rec.stubbed as u8);
    }
    h.u32le(core.tlb_write_log.len() as u32);
    for w in &core.tlb_write_log {
        h.byte(w.side_i as u8);
        h.u32le(w.region);
        h.u32le(w.pte);
        h.u32le(w.pc);
    }
    h.u32le(core.external_reg_log.len() as u32);
    for e in &core.external_reg_log {
        h.byte(e.write as u8);
        h.u32le(e.addr);
        h.u32le(e.value);
        h.u32le(e.pc);
    }
    h.u32le(core.external_regs.len() as u32);
    for (addr, value) in &core.external_regs {
        h.u32le(*addr);
        h.u32le(*value);
    }
    let mem = &core.memory;
    h.u32le(mem.mmio_log.len() as u32);
    for e in &mem.mmio_log {
        h.byte(e.write as u8);
        h.u32le(e.addr);
        h.u32le(e.value);
    }
    h.u32le(mem.mmio_first_touch_order.len() as u32);
    for addr in &mem.mmio_first_touch_order {
        let e = &mem.mmio_first_touch[addr];
        h.u32le(e.addr);
        h.u64le(e.count);
        h.byte(e.write as u8);
        h.u64le(e.first_instruction);
    }
    for store in [&mem.timer_store, &mem.audio_store, &mem.c_store] {
        h.u32le(store.len() as u32);
        for (addr, value) in store.iter() {
            h.u32le(*addr);
            h.u32le(*value);
        }
    }
    let indices: Vec<u32> = mem.page_indices().collect();
    h.u32le(indices.len() as u32);
    for idx in indices {
        h.u32le(idx);
        h.bytes(mem.page_bytes(idx));
    }
    format!("{:016x}", h.h)
}

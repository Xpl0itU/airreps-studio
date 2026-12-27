//! Task IN experiment drives — ASSUMPTION TRACK ONLY.
//!
//! Everything produced here is assumption-track data: valid for
//! relative benchmarking only, never audit evidence, never a
//! D-claim (dsp-emu/docs/assumption-track.md).
//!
//! Task IM proved the process entry (0x08067608) does not
//! process signal: its kernel loop stores the call frame's
//! return address and its MAC product is discarded. This module
//! hunts the REAL per-frame audio path:
//!
//! - `in-static`: on the genuine stream-open core (the IM
//!   core-A recipe, drives::stream_path), characterise the
//!   seven exports the load callback installs at 0x045451F0 —
//!   CFG extent, callees, literal references, MAC/loop/FE
//!   content, early argument-register reads — plus the
//!   gain-apply fn 0x0804E9BC (the one place IM measured
//!   input-dependent stores), and scan the image for literal
//!   references and direct calls to all of them.
//! - `in-drive`: drive ONE export with ONE argument pattern on
//!   the genuine state. Each period first runs the process
//!   entry (so all staging state is firmware-written, exactly
//!   as in IM), then calls the export; the export call's store
//!   stream and the port/header/work-buffer captures are the
//!   raw record the TS runner (run-in.ts) evaluates against
//!   the pre-stated coupling criterion. Argument patterns are
//!   the module's own observed conventions: p0 = (), p1 =
//!   (header struct), p2 = (work buffer + 16, header struct)
//!   — p2 is export[2]'s observed call from the process entry.

use crate::assumptions::{Assumptions, FeSemantics};
use crate::drives;
use crate::ik;
use crate::xtensa::{Core, Ins};
use std::collections::{BTreeSet, HashMap, HashSet};

const EXPORT_TABLE: u32 = 0x0454_51f0;
const PROCESS: u32 = 0x0806_7608;
const GAIN_APPLY: u32 = 0x0804_e9bc;
const CTX: u32 = 0x0456_2800;
const HEADER: u32 = 0x0456_c6c0;
const HEADER_LEN: u32 = 0x340;
const WORKBUF: u32 = 0x0456_3020;
const WORKBUF_LEN: u32 = 0x969c;
const DSO_BASE: u32 = 0x0469_1fa0;
const DSO_LEN: u32 = 0x897c;
const PERIOD: usize = 64;

fn jnum(v: u32) -> String {
    v.to_string()
}

fn jarr(vals: &[u32]) -> String {
    let mut s = String::from("[");
    for (i, v) in vals.iter().enumerate() {
        if i > 0 {
            s.push(',');
        }
        s.push_str(&jnum(*v));
    }
    s.push(']');
    s
}

/* ---------------------------------------------------------- static */

struct Cfg {
    insns: Vec<Ins>,
    extent_lo: u32,
    extent_hi: u32,
    direct_calls: BTreeSet<u32>,
    callx: u32,
    literals: Vec<(u32, u32)>, // (literal pool addr, value)
    mac: u32,
    loops: u32,
    fe_words: u32,
    returns: u32,
}

fn is_return(m: &str) -> bool {
    matches!(m, "ret" | "ret.n" | "retw" | "retw.n")
}

fn is_uncond_jump(m: &str) -> bool {
    m == "j"
}

fn is_direct_call(m: &str) -> bool {
    matches!(m, "call0" | "call4" | "call8" | "call12")
}

fn is_callx(m: &str) -> bool {
    matches!(m, "callx0" | "callx4" | "callx8" | "callx12")
}

fn is_cond_branch(ins: &Ins) -> bool {
    let m = ins.mnemonic;
    ins.target != 0
        && (m.starts_with('b') || matches!(m, "loop" | "loopgtz" | "loopnez"))
        && !is_direct_call(m)
        && !is_callx(m)
}

/// Region a CFG walk may follow targets into: the DSO text
/// region for DSO exports, the segment XIP view for XIP
/// functions. A target outside the home region ends the path
/// (computed jumps into data otherwise fabricate extents).
fn home_region(entry: u32, seg_hi: u32) -> (u32, u32) {
    if (DSO_BASE..DSO_BASE + DSO_LEN).contains(&entry) {
        (DSO_BASE, DSO_BASE + DSO_LEN)
    } else {
        (0x0801_4000, seg_hi)
    }
}

fn cfg_walk(core: &mut Core, entry: u32, bound: usize, seg_hi: u32) -> Cfg {
    let (home_lo, home_hi) = home_region(entry, seg_hi);
    let mut visited: HashSet<u32> = HashSet::new();
    let mut work: Vec<u32> = vec![entry];
    let mut insns: Vec<Ins> = Vec::new();
    let mut direct_calls: BTreeSet<u32> = BTreeSet::new();
    let mut callx = 0u32;
    let mut literals: Vec<(u32, u32)> = Vec::new();
    let mut mac = 0u32;
    let mut loops = 0u32;
    let mut fe_words = 0u32;
    let mut returns = 0u32;
    let mut lo = entry;
    let mut hi = entry;
    while let Some(addr) = work.pop() {
        if visited.contains(&addr) || insns.len() >= bound {
            continue;
        }
        if addr != entry && !(home_lo..home_hi).contains(&addr) {
            continue;
        }
        let ins = match core.decode_at(addr) {
            Ok(i) => i,
            Err(_) => continue,
        };
        visited.insert(addr);
        lo = lo.min(ins.addr);
        hi = hi.max(ins.addr + ins.size);
        if ins.mac.is_some() {
            mac += 1;
        }
        if matches!(ins.mnemonic, "loop" | "loopgtz" | "loopnez") {
            loops += 1;
        }
        if ins.raw & 0x00ff_f00f == 0x00fe_800f {
            fe_words += 1;
        }
        if ins.name() == "l32r" {
            if let Ok(v) = core.mem_read(ins.literal_address, 4) {
                literals.push((ins.literal_address, v));
            }
        }
        insns.push(ins);
        let next = ins.addr + ins.size;
        let in_home = |a: u32| (home_lo..home_hi).contains(&a);
        if is_return(ins.mnemonic) {
            returns += 1;
        } else if is_uncond_jump(ins.mnemonic) {
            if ins.target != 0 && in_home(ins.target) {
                work.push(ins.target);
            }
        } else if is_direct_call(ins.mnemonic) {
            if ins.target != 0 {
                direct_calls.insert(ins.target);
            }
            work.push(next);
        } else if is_callx(ins.mnemonic) {
            callx += 1;
            work.push(next);
        } else if is_cond_branch(&ins) {
            if in_home(ins.target) {
                work.push(ins.target);
            }
            work.push(next);
        } else if ins.mnemonic == "jx" {
            // register jump: path ends here
        } else {
            work.push(next);
        }
    }
    insns.sort_by_key(|i| i.addr);
    Cfg { insns, extent_lo: lo, extent_hi: hi, direct_calls, callx, literals, mac, loops, fe_words, returns }
}

fn ins_json(ins: &Ins, core: &mut Core) -> String {
    let lit = if ins.name() == "l32r" {
        core.mem_read(ins.literal_address, 4).map(|v| v.to_string()).unwrap_or_else(|_| "null".into())
    } else {
        "null".to_string()
    };
    format!(
        "{{\"addr\":{},\"size\":{},\"raw\":{},\"name\":\"{}\",\"r\":{},\"s\":{},\"t\":{},\"imm\":{},\"target\":{},\"litAddr\":{},\"litVal\":{},\"sr\":{}}}",
        ins.addr, ins.size, ins.raw, ins.name(), ins.r, ins.s, ins.t, ins.imm, ins.target, ins.literal_address, lit, ins.sr
    )
}

fn cfg_json(core: &mut Core, cfg: &Cfg, listing: usize) -> String {
    let mut lits: Vec<u32> = cfg.literals.iter().map(|(_, v)| *v).collect();
    lits.sort_unstable();
    lits.dedup();
    let loads = cfg.insns.iter().filter(|i| i.mnemonic.starts_with('l') && i.mnemonic != "loop" && !i.mnemonic.starts_with("loop")).count();
    let stores = cfg.insns.iter().filter(|i| i.mnemonic.starts_with('s') && !i.mnemonic.starts_with("s32c1i")).count();
    // Zero-overhead loop bodies: for each loop insn, count the
    // loads / stores / MACs strictly between it and its target.
    let mut loop_bodies = String::from("[");
    let mut first_loop = true;
    for ins in cfg.insns.iter().filter(|i| matches!(i.mnemonic, "loop" | "loopgtz" | "loopnez")) {
        let (mut l, mut s, mut m) = (0u32, 0u32, 0u32);
        for b in cfg.insns.iter().filter(|b| b.addr > ins.addr && b.addr < ins.target) {
            if b.mnemonic.starts_with('l') && b.mnemonic != "loop" {
                l += 1;
            }
            if b.mnemonic.starts_with('s') {
                s += 1;
            }
            if b.mac.is_some() {
                m += 1;
            }
        }
        if !first_loop {
            loop_bodies.push(',');
        }
        first_loop = false;
        loop_bodies.push_str(&format!(
            "{{\"at\":{},\"end\":{},\"loads\":{},\"stores\":{},\"macs\":{}}}",
            ins.addr, ins.target, l, s, m
        ));
    }
    loop_bodies.push(']');
    let mut s = String::new();
    s.push_str(&format!(
        "{{\"extentLo\":{},\"extentHi\":{},\"extentBytes\":{},\"insnCount\":{},\"returns\":{},\"callx\":{},\"macCount\":{},\"loopCount\":{},\"feCount\":{},\"directCalls\":{},\"literalValues\":{}",
        cfg.extent_lo,
        cfg.extent_hi,
        cfg.extent_hi - cfg.extent_lo,
        cfg.insns.len(),
        cfg.returns,
        cfg.callx,
        cfg.mac,
        cfg.loops,
        cfg.fe_words,
        jarr(&cfg.direct_calls.iter().copied().collect::<Vec<_>>()),
        jarr(&lits),
    ));
    s.push_str(&format!(",\"loads\":{},\"stores\":{},\"loopBodies\":{}", loads, stores, loop_bodies));
    s.push_str(",\"listing\":[");
    for (i, ins) in cfg.insns.iter().take(listing).enumerate() {
        if i > 0 {
            s.push(',');
        }
        s.push_str(&ins_json(ins, core));
    }
    s.push_str("]}");
    s
}

/// Registers read (as s/t operand) before any write (r field) in
/// the first `n` instructions in address order — descriptive
/// argument-usage evidence only.
fn early_arg_reads(cfg: &Cfg, n: usize) -> Vec<u32> {
    let mut written: HashSet<u32> = HashSet::new();
    let mut read: Vec<u32> = Vec::new();
    for ins in cfg.insns.iter().take(n) {
        for reg in [ins.s, ins.t] {
            if reg >= 2 && reg <= 7 && !written.contains(&reg) && !read.contains(&reg) {
                read.push(reg);
            }
        }
        if ins.r >= 2 {
            written.insert(ins.r);
        }
    }
    read.sort_unstable();
    read
}

fn word_scan(core: &Core, targets: &[u32]) -> HashMap<u32, Vec<u32>> {
    let mut hits: HashMap<u32, Vec<u32>> = HashMap::new();
    let tset: HashSet<u32> = targets.iter().copied().collect();
    for idx in core.memory.page_indices() {
        let page = core.memory.page_bytes(idx);
        for w in 0..(4096 / 4) {
            let v = u32::from_le_bytes(page[w * 4..w * 4 + 4].try_into().unwrap());
            if tset.contains(&v) {
                let e = hits.entry(v).or_default();
                if e.len() < 256 {
                    e.push(idx * 4096 + (w * 4) as u32);
                }
            }
        }
    }
    hits
}

fn call_sweep(core: &mut Core, lo: u32, hi: u32, targets: &HashSet<u32>) -> Vec<(u32, u32)> {
    let mut out = Vec::new();
    let mut addr = lo;
    while addr < hi {
        match core.decode_at(addr) {
            Ok(ins) => {
                if is_direct_call(ins.mnemonic) && targets.contains(&ins.target) {
                    out.push((ins.addr, ins.target));
                }
                addr = addr.wrapping_add(ins.size.max(1));
            }
            Err(_) => {
                addr = addr.wrapping_add(2);
            }
        }
    }
    out
}

/// Linear decode from the entry, up to `n` instructions,
/// stopping after the first return. Entry-order listing (the
/// CFG listing is address-ordered; this one is not).
fn entry_listing(core: &mut Core, entry: u32, n: usize) -> String {
    let mut s = String::from("[");
    let mut addr = entry;
    for i in 0..n {
        let ins = match core.decode_at(addr) {
            Ok(x) => x,
            Err(_) => break,
        };
        if i > 0 {
            s.push(',');
        }
        s.push_str(&ins_json(&ins, core));
        addr = addr.wrapping_add(ins.size);
        if is_return(ins.mnemonic) {
            break;
        }
    }
    s.push(']');
    s
}

/// Sweep a region for l32r instructions whose literal VALUE is
/// one of the targets — the precise call-site evidence for
/// register-indirect calls (the address is loaded, then callx).
fn l32r_refs(core: &mut Core, lo: u32, hi: u32, targets: &HashSet<u32>) -> Vec<(u32, u32)> {
    let mut out = Vec::new();
    let mut addr = lo;
    while addr < hi {
        match core.decode_at(addr) {
            Ok(ins) => {
                if ins.name() == "l32r" {
                    if let Ok(v) = core.mem_read(ins.literal_address, 4) {
                        if targets.contains(&v) {
                            out.push((ins.addr, v));
                        }
                    }
                }
                addr = addr.wrapping_add(ins.size.max(1));
            }
            Err(_) => {
                addr = addr.wrapping_add(2);
            }
        }
    }
    out
}

pub fn run_static(segment: &[u8]) -> String {
    let seg_hi = 0x0801_4000u32 + segment.len() as u32;
    let (_boot, _anc, _si, mut core) = drives::stream_path(segment, Some(Assumptions::default()), false);
    let mut exports: Vec<u32> = Vec::new();
    for i in 0..7u32 {
        exports.push(core.mem_read(EXPORT_TABLE + i * 4, 4).expect("in: export read"));
    }
    let mut out = String::new();
    out.push_str(&format!(
        "{{\"experiment\":\"in-static\",\"exports\":{},\"exportTable\":{},\"gainApply\":{},\"processEntry\":{},\"functions\":{{",
        jarr(&exports),
        EXPORT_TABLE,
        GAIN_APPLY,
        PROCESS,
    ));
    // Per-function characterisation.
    let mut cfgs: Vec<(String, u32, Cfg)> = Vec::new();
    for (i, e) in exports.iter().enumerate() {
        cfgs.push((format!("export{}", i), *e, cfg_walk(&mut core, *e, 8192, seg_hi)));
    }
    cfgs.push(("gainApply".to_string(), GAIN_APPLY, cfg_walk(&mut core, GAIN_APPLY, 8192, seg_hi)));
    cfgs.push(("processEntry".to_string(), PROCESS, cfg_walk(&mut core, PROCESS, 8192, seg_hi)));
    for (i, (name, entry, cfg)) in cfgs.iter().enumerate() {
        if i > 0 {
            out.push(',');
        }
        let listing = if name == "gainApply" { 160 } else { 32 };
        out.push_str(&format!(
            "\"{}\":{{\"cfg\":{},\"earlyArgReads\":{},\"entryListing\":{}}}",
            name,
            cfg_json(&mut core, cfg, listing),
            jarr(&early_arg_reads(cfg, 24)),
            entry_listing(&mut core, *entry, 48),
        ));
    }
    out.push_str("},\"literalScan\":{");
    let mut scan_targets: Vec<u32> = exports.clone();
    scan_targets.push(EXPORT_TABLE);
    scan_targets.push(GAIN_APPLY);
    scan_targets.push(PROCESS);
    scan_targets.push(HEADER);
    let hits = word_scan(&core, &scan_targets);
    for (i, t) in scan_targets.iter().enumerate() {
        if i > 0 {
            out.push(',');
        }
        out.push_str(&format!("\"{}\":{}", t, jarr(hits.get(t).map(|v| v.as_slice()).unwrap_or(&[]))));
    }
    out.push_str("},\"callSweeps\":{");
    let gain_set: HashSet<u32> = [GAIN_APPLY, PROCESS].into_iter().collect();
    let xip_calls = call_sweep(&mut core, 0x0801_4000, seg_hi, &gain_set);
    let mut dso_targets: HashSet<u32> = exports.iter().copied().collect();
    dso_targets.insert(GAIN_APPLY);
    dso_targets.insert(PROCESS);
    let dso_calls = call_sweep(&mut core, DSO_BASE, DSO_BASE + DSO_LEN, &dso_targets);
    let fmt = |v: &[(u32, u32)]| -> String {
        let mut s = String::from("[");
        for (i, (a, t)) in v.iter().enumerate() {
            if i > 0 {
                s.push(',');
            }
            s.push_str(&format!("[{},{}]", a, t));
        }
        s.push(']');
        s
    };
    out.push_str(&format!("\"xipToGainOrProcess\":{},\"dsoInternal\":{}", fmt(&xip_calls), fmt(&dso_calls)));
    let mut ref_targets: HashSet<u32> = exports.iter().copied().collect();
    ref_targets.insert(GAIN_APPLY);
    ref_targets.insert(PROCESS);
    ref_targets.insert(EXPORT_TABLE);
    ref_targets.insert(HEADER);
    let xip_refs = l32r_refs(&mut core, 0x0801_4000, seg_hi, &ref_targets);
    let dso_refs = l32r_refs(&mut core, DSO_BASE, DSO_BASE + DSO_LEN, &ref_targets);
    out.push_str(&format!(
        ",\"l32rRefsXip\":{},\"l32rRefsDso\":{}}}",
        fmt(&xip_refs),
        fmt(&dso_refs)
    ));
    // The gain-apply handler table (its l32r literal 0x080B25A0):
    // dump 64 words as found in the loaded image.
    let mut table: Vec<u32> = Vec::new();
    for i in 0..64u32 {
        table.push(core.mem_read(0x080b_25a0 + i * 4, 4).unwrap_or(0));
    }
    out.push_str(&format!(",\"gainTable\":{}", jarr(&table)));
    // The export-table struct beyond the 7 slots (the module
    // handle): fn 0x08067428 hands exports a struct pointer read
    // from table+0x31C (RESULTS-IM §map step 7). Dump the whole
    // handle area as the genuine open left it, plus the first
    // words of the pointed-to struct.
    out.push_str(&format!(
        ",\"exportHandle\":{}",
        dump_words_pub(&mut core, EXPORT_TABLE, 0x340)
    ));
    let param_ptr = core.mem_read(EXPORT_TABLE + 0x31c, 4).unwrap_or(0);
    out.push_str(&format!(",\"paramStructPtr\":{}", param_ptr));
    if param_ptr != 0 {
        out.push_str(&format!(
            ",\"paramStructHead\":{}",
            dump_words_pub(&mut core, param_ptr, 256)
        ));
    }
    // Targeted listings: fn 0x08067428 (the stream-state
    // initialiser that calls exports with the param struct),
    // the process entry's export[2] call region, and the code
    // at export2's drive fault PC (0x04694614).
    out.push_str(&format!(
        ",\"fn67428Listing\":{}",
        entry_listing(&mut core, 0x0806_7428, 200)
    ));
    out.push_str(&format!(
        ",\"processEntryListing\":{}",
        entry_listing(&mut core, PROCESS, 200)
    ));
    out.push_str(&format!(
        ",\"export2FaultRegion\":{}",
        entry_listing(&mut core, 0x0469_45e0, 48)
    ));
    // Every call record the genuine open left in the core's
    // call log whose target is an export — the firmware's own
    // call conventions, measured, with caller and arguments.
    let eset: HashSet<u32> = exports.iter().copied().collect();
    out.push_str(",\"exportCallsDuringOpen\":[");
    let mut first = true;
    for rec in core.call_log.iter().filter(|r| eset.contains(&r.target)) {
        if !first {
            out.push(',');
        }
        first = false;
        out.push_str(&format!(
            "{{\"from\":{},\"target\":{},\"args\":{},\"returnValue\":{}}}",
            rec.from,
            rec.target,
            jarr(&rec.args),
            rec.return_value.map(|v| v.to_string()).unwrap_or_else(|| "null".into()),
        ));
    }
    out.push_str("]}");
    out
}

fn dump_words_pub(core: &mut Core, base: u32, len: u32) -> String {
    let mut s = String::from("[");
    for i in (0..len).step_by(4) {
        if i > 0 {
            s.push(',');
        }
        s.push_str(&core.mem_read(base + i, 4).map(|v| v.to_string()).unwrap_or_else(|_| "null".into()));
    }
    s.push(']');
    s
}

/* ---------------------------------------------------------- drive */

fn workbuf_summary(core: &mut Core) -> String {
    let mut first: Vec<u32> = Vec::new();
    let mut nonzero = 0u32;
    let mut extra: Vec<String> = Vec::new();
    for i in (0..WORKBUF_LEN).step_by(4) {
        let v = core.mem_read(WORKBUF + i, 4).expect("in: workbuf read");
        if i < 1024 {
            first.push(v);
        }
        if v != 0 {
            nonzero += 1;
            if i >= 1024 && extra.len() < 48 {
                extra.push(format!("[{},{}]", WORKBUF + i, v));
            }
        }
    }
    format!(
        "{{\"firstWords\":{},\"nonzeroWords\":{},\"extraNonzero\":[{}]}}",
        jarr(&first),
        nonzero,
        extra.join(",")
    )
}

fn dump_words(core: &mut Core, base: u32, len: u32) -> String {
    let mut s = String::from("[");
    for i in (0..len).step_by(4) {
        if i > 0 {
            s.push(',');
        }
        s.push_str(&core.mem_read(base + i, 4).expect("in: dump read").to_string());
    }
    s.push(']');
    s
}

pub fn run_drive(
    segment: &[u8],
    fe: Option<FeSemantics>,
    probe: &[f64],
    periods: usize,
    silence: bool,
    export_idx: usize,
    pattern: &str,
) -> String {
    let (_boot, _anc, _si, mut core) = drives::stream_path(segment, Some(Assumptions::default()), false);
    core.fe_override = fe;
    let export = core.mem_read(EXPORT_TABLE + (export_idx as u32) * 4, 4).expect("in: export read");
    let args: Vec<u32> = match pattern {
        "p0" => vec![],
        "p1" => vec![HEADER],
        "p2" => vec![WORKBUF + 16, HEADER],
        _ => panic!("in: bad pattern {}", pattern),
    };
    ik::setup_ctx(&mut core);
    core.store_log = Some(Vec::new());
    let mut out = String::new();
    out.push_str(&format!(
        "{{\"experiment\":\"in-drive\",\"fe\":\"{}\",\"silence\":{},\"exportIndex\":{},\"export\":{},\"pattern\":\"{}\",\"args\":{},\"periods\":[",
        fe.map(|f| f.name()).unwrap_or("identity"),
        silence,
        export_idx,
        export,
        pattern,
        jarr(&args),
    ));
    for p in 0..periods {
        if silence {
            ik::zero_port(&mut core, 0);
        } else {
            let block: Vec<f64> = (0..PERIOD).map(|i| probe.get(p * PERIOD + i).copied().unwrap_or(0.0)).collect();
            ik::feed(&mut core, 0, &block);
        }
        ik::zero_port(&mut core, 1);
        ik::zero_port(&mut core, 2);
        // The process entry runs first, as in the real period:
        // its staging state is firmware-written. Its own stores
        // are not part of this record.
        let (pstatus, _prv, pins, _pc, _pfp, _pfa) = ik::call(&mut core, PROCESS, &[CTX], 5_000_000);
        let log0 = core.store_log.as_ref().unwrap().len();
        let fe0 = core.fe_override_execs + core.assumption_exec_counts.fe_vendor;
        // A per-frame export completes in process-entry scale
        // (902 instructions); 250k is a generous bound. A call
        // that hits it is recorded as instruction-limit — a
        // non-returning drive, not a measurement.
        let (status, rv, ins, cyc, fp, fa) = ik::call(&mut core, export, &args, 250_000);
        let fe1 = core.fe_override_execs + core.assumption_exec_counts.fe_vendor;
        let log = core.store_log.as_ref().unwrap();
        let stores = &log[log0..];
        if p > 0 {
            out.push(',');
        }
        out.push_str(&format!(
            "{{\"period\":{},\"processStatus\":\"{}\",\"processInstructions\":{},\"exportStatus\":\"{}\",\"exportReturnValue\":{},\"exportInstructions\":{},\"exportCycles\":{},\"exportFaultPc\":{},\"exportFaultAddr\":{},\"feExecs\":{},\"storeCount\":{},\"stores\":[",
            p,
            pstatus,
            pins,
            status,
            rv.map(|v| v.to_string()).unwrap_or_else(|| "null".into()),
            ins,
            cyc,
            fp.map(|v| v.to_string()).unwrap_or_else(|| "null".into()),
            fa.map(|v| v.to_string()).unwrap_or_else(|| "null".into()),
            fe1 - fe0,
            stores.len(),
        ));
        for (i, (pc, addr, size, val)) in stores.iter().enumerate() {
            if i > 0 {
                out.push(',');
            }
            out.push_str(&format!("[{},{},{},{}]", pc, addr, size, val));
        }
        out.push_str("],\"ports\":[");
        for pi in 0..3usize {
            if pi > 0 {
                out.push(',');
            }
            out.push('[');
            for (i, v) in ik::capture_port(&mut core, pi).iter().enumerate() {
                if i > 0 {
                    out.push(',');
                }
                out.push_str(&format!("{:.9}", v));
            }
            out.push(']');
        }
        out.push_str(&format!(
            "],\"headerAfter\":{},\"workbuf\":{}}}",
            dump_words(&mut core, HEADER, HEADER_LEN),
            workbuf_summary(&mut core),
        ));
    }
    out.push_str(&format!("],\"storeLogTruncated\":{}}}", core.store_log_truncated));
    out
}

//! Task IP experiment drives — ASSUMPTION TRACK ONLY.
//!
//! Everything produced here is assumption-track data: valid for
//! relative benchmarking only, never audit evidence, never a
//! D-claim (dsp-emu/docs/assumption-track.md).
//!
//! - `ip-census`: Part 1 — the vendor wall's measured extent.
//!   On the genuine stream-open core (drives::stream_path), CFG
//!   walks seeded at the seven exports record every visited
//!   instruction whose decode is undecodable or vendor-class,
//!   in export[2]'s 797-byte body and in the whole vivid DSO
//!   text; a linear sweep of each region cross-checks the walk.
//!   The executed path is measured, not inferred: export[2] is
//!   driven (io-drive recipe) under identity and under A8a, the
//!   per-period PC histograms plus the fault PCs are unioned,
//!   and every PC up to the Item-1 call site is decoded.
//!   All raw words are read from the LOADED image in the
//!   genuine core — never from the unloaded segment (the
//!   RESULTS-IO byte-patching lesson).
//! - `ip-drive`: Part 2 — export[2] driven with its measured
//!   call arguments on the genuine state under one A8 override
//!   (word 1 layer) and one A9 override (word 2 layer), with
//!   the period stopped at the Item-1 call site 0x04694625
//!   (core stop_pc; the call is never executed — IO Item 1
//!   proved no legitimate load places its target). Raw facts
//!   only; the gates are evaluated by
//!   dsp-emu/audio-loop/run-ip.ts.

use crate::assumptions::{A8Semantics, A9Semantics, Assumptions};
use crate::drives;
use crate::ik;
use crate::xtensa::{Core, Ins};
use std::collections::{BTreeMap, BTreeSet, HashMap, HashSet};

const EXPORT_TABLE: u32 = 0x0454_51f0;
const PROCESS: u32 = 0x0806_7608;
const CTX: u32 = 0x0456_2800;
const HEADER: u32 = 0x0456_c6c0;
const WORKBUF: u32 = 0x0456_3020;
const DSO_BASE: u32 = 0x0469_1fa0;
const DSO_LEN: u32 = 0x897c;
const EXPORT2: u32 = 0x0469_4588;
const EXPORT2_LEN: u32 = 797;
const CALL_SITE: u32 = 0x0469_4625;
const PERIOD: usize = 64;

fn jarr(vals: &[u32]) -> String {
    let mut s = String::from("[");
    for (i, v) in vals.iter().enumerate() {
        if i > 0 {
            s.push(',');
        }
        s.push_str(&v.to_string());
    }
    s.push(']');
    s
}

/// Decode classification for the census. None = an ordinary
/// documented instruction. The vendor classes decode only
/// because a standing assumption (A1/A2/A4/A5) is on in the
/// genuine core; the undecodable classes have no decode under
/// any standing assumption.
fn bad_class(ins: &Ins) -> Option<&'static str> {
    if ins.mac.is_some() {
        return None;
    }
    match ins.mnemonic {
        "ill" | "ill.n" => Some("undecodable-ill"),
        "dens?" => Some("undecodable-dens"),
        "unknown" | "" => Some("undecodable-unassigned"),
        "tiefe.nop" => Some("vendor-A5"),
        "mactie.ldinc" => Some("vendor-A4"),
        "dens.r8" => Some("vendor-A1"),
        "dens.r9" => Some("vendor-A2"),
        _ => None,
    }
}

fn raw_word(core: &mut Core, addr: u32) -> u32 {
    let b0 = core.mem_read(addr, 1).unwrap_or(0);
    let b1 = core.mem_read(addr.wrapping_add(1), 1).unwrap_or(0);
    let b2 = core.mem_read(addr.wrapping_add(2), 1).unwrap_or(0);
    b0 | (b1 << 8) | (b2 << 16)
}

#[derive(Clone)]
struct Site {
    addr: u32,
    raw: u32,
    size: u32,
    name: String,
    class: &'static str,
}

fn site_json(s: &Site) -> String {
    format!(
        "{{\"addr\":{},\"raw\":{},\"size\":{},\"name\":\"{}\",\"class\":\"{}\"}}",
        s.addr, s.raw, s.size, s.name, s.class
    )
}

fn sites_json(sites: &[Site]) -> String {
    let mut out = String::from("[");
    for (i, s) in sites.iter().enumerate() {
        if i > 0 {
            out.push(',');
        }
        out.push_str(&site_json(s));
    }
    out.push(']');
    out
}

fn is_return(m: &str) -> bool {
    matches!(m, "ret" | "ret.n" | "retw" | "retw.n")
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

/// CFG walk over the DSO text from `entry`, following
/// fallthrough, in-region branch targets and in-region direct
/// call targets (a census walk: unlike IN's characterisation
/// walk it follows in-region calls, so shared tails and
/// DSO-internal callees are visited). Returns the visited
/// instruction map and every bad-class site visited.
fn cfg_walk(core: &mut Core, entry: u32) -> (BTreeMap<u32, Ins>, Vec<Site>, Vec<u32>) {
    let (home_lo, home_hi) = (DSO_BASE, DSO_BASE + DSO_LEN);
    let mut visited: BTreeMap<u32, Ins> = BTreeMap::new();
    let mut bad: Vec<Site> = Vec::new();
    let mut errors: Vec<u32> = Vec::new();
    let mut work: Vec<u32> = vec![entry];
    let mut seen: HashSet<u32> = HashSet::new();
    while let Some(addr) = work.pop() {
        if seen.contains(&addr) || visited.len() >= 65_536 {
            continue;
        }
        if addr != entry && !(home_lo..home_hi).contains(&addr) {
            continue;
        }
        seen.insert(addr);
        let ins = match core.decode_at(addr) {
            Ok(i) => i,
            Err(_) => {
                errors.push(addr);
                continue;
            }
        };
        if let Some(class) = bad_class(&ins) {
            bad.push(Site {
                addr: ins.addr,
                raw: raw_word(core, ins.addr),
                size: ins.size,
                name: ins.name(),
                class,
            });
        }
        let next = ins.addr.wrapping_add(ins.size.max(1));
        visited.insert(addr, ins);
        let in_home = |a: u32| (home_lo..home_hi).contains(&a);
        if is_return(ins.mnemonic) {
            // path ends
        } else if ins.mnemonic == "j" {
            if ins.target != 0 && in_home(ins.target) {
                work.push(ins.target);
            }
        } else if is_direct_call(ins.mnemonic) {
            if ins.target != 0 && in_home(ins.target) {
                work.push(ins.target);
            }
            work.push(next);
        } else if is_callx(ins.mnemonic) {
            work.push(next);
        } else if is_cond_branch(&ins) {
            if in_home(ins.target) {
                work.push(ins.target);
            }
            work.push(next);
        } else if ins.mnemonic == "jx" {
            // register jump: path ends
        } else {
            work.push(next);
        }
    }
    bad.sort_by_key(|s| s.addr);
    (visited, bad, errors)
}

/// Linear decode sweep of [lo, hi): step by decoded size; on a
/// decode error or a bad-class word, record and resync at +2.
/// Cross-check for the CFG walk only — a sweep desyncs across
/// literal pools and data embedded in the region, which the
/// report states beside its counts.
fn linear_sweep(core: &mut Core, lo: u32, hi: u32) -> (u32, Vec<Site>, Vec<u32>) {
    let mut count = 0u32;
    let mut bad: Vec<Site> = Vec::new();
    let mut errors: Vec<u32> = Vec::new();
    let mut addr = lo;
    while addr < hi {
        match core.decode_at(addr) {
            Ok(ins) => {
                count += 1;
                if let Some(class) = bad_class(&ins) {
                    bad.push(Site {
                        addr: ins.addr,
                        raw: raw_word(core, ins.addr),
                        size: ins.size,
                        name: ins.name(),
                        class,
                    });
                    addr = addr.wrapping_add(2);
                } else {
                    addr = addr.wrapping_add(ins.size.max(1));
                }
            }
            Err(_) => {
                errors.push(addr);
                addr = addr.wrapping_add(2);
            }
        }
    }
    (count, bad, errors)
}

fn scope_json(visited: usize, sites: &[Site], errors: &[u32]) -> String {
    let mut values: Vec<u32> = sites.iter().map(|s| s.raw).collect();
    values.sort_unstable();
    values.dedup();
    let mut und_values: Vec<u32> = sites
        .iter()
        .filter(|s| s.class.starts_with("undecodable"))
        .map(|s| s.raw)
        .collect();
    und_values.sort_unstable();
    und_values.dedup();
    let und_sites = sites.iter().filter(|s| s.class.starts_with("undecodable")).count();
    format!(
        "{{\"visitedInsns\":{},\"sites\":{},\"distinctValues\":{},\"distinctUndecodableValues\":{},\"undecodableSites\":{},\"decodeErrors\":{}}}",
        visited,
        sites_json(sites),
        jarr(&values),
        jarr(&und_values),
        und_sites,
        jarr(errors),
    )
}

/// One executed-path drive (io-drive recipe, period shape of
/// RESULTS-IN/IO): returns (executed PCs of the export call,
/// fault PC, status, instructions, stores into the DSO text).
fn path_drive(
    segment: &[u8],
    a8: Option<A8Semantics>,
    periods: usize,
    probe: &[f64],
) -> (BTreeSet<u32>, Option<u32>, String, u64, u32) {
    let (_b, _a, _si, mut core) = drives::stream_path(segment, Some(Assumptions::default()), false);
    core.a8_override = a8;
    let export = core.mem_read(EXPORT_TABLE + 2 * 4, 4).expect("ip: export read");
    let args: Vec<u32> = vec![WORKBUF + 16, HEADER];
    ik::setup_ctx(&mut core);
    core.store_log = Some(Vec::new());
    let mut pcs: BTreeSet<u32> = BTreeSet::new();
    let mut fault_pc: Option<u32> = None;
    let mut status = String::new();
    let mut ins_total = 0u64;
    let mut text_stores = 0u32;
    for p in 0..periods {
        let block: Vec<f64> = (0..PERIOD)
            .map(|i| probe.get(p * PERIOD + i).copied().unwrap_or(0.0))
            .collect();
        ik::feed(&mut core, 0, &block);
        ik::zero_port(&mut core, 1);
        ik::zero_port(&mut core, 2);
        let log0 = core.store_log.as_ref().unwrap().len();
        let (_ps, _prv, _pins, _pc, _pfp, _pfa) = ik::call(&mut core, PROCESS, &[CTX], 5_000_000);
        core.prof_hist = Some(HashMap::new());
        let (st, _rv, ins, _cyc, fp, _fa) = ik::call(&mut core, export, &args, 250_000);
        let prof = core.prof_hist.take().unwrap_or_default();
        for pc in prof.keys() {
            pcs.insert(*pc);
        }
        if let Some(f) = fp {
            pcs.insert(f);
            fault_pc = Some(f);
        }
        status = st;
        ins_total += ins;
        let log = core.store_log.as_ref().unwrap();
        for (_, addr, _, _) in &log[log0..] {
            if (DSO_BASE..DSO_BASE + DSO_LEN).contains(addr) {
                text_stores += 1;
            }
        }
    }
    (pcs, fault_pc, status, ins_total, text_stores)
}

pub fn run_census(segment: &[u8], probe: &[f64]) -> String {
    let (_b, _a, _si, mut core) = drives::stream_path(segment, Some(Assumptions::default()), false);
    let mut exports: Vec<u32> = Vec::new();
    for i in 0..7u32 {
        exports.push(core.mem_read(EXPORT_TABLE + i * 4, 4).expect("ip: export read"));
    }
    // Export[2] walk, scoped to its 797-byte body.
    let (e2_visited, e2_bad_all, e2_errors) = cfg_walk(&mut core, EXPORT2);
    let e2_bad: Vec<Site> = e2_bad_all
        .into_iter()
        .filter(|s| (EXPORT2..EXPORT2 + EXPORT2_LEN).contains(&s.addr))
        .collect();
    // Whole-DSO walks: union over all seven export seeds.
    let mut dso_visited: BTreeMap<u32, Ins> = BTreeMap::new();
    let mut dso_bad_map: BTreeMap<u32, Site> = BTreeMap::new();
    let mut dso_errors: Vec<u32> = Vec::new();
    for e in &exports {
        let (v, b, errs) = cfg_walk(&mut core, *e);
        for (a, ins) in v {
            dso_visited.entry(a).or_insert(ins);
        }
        for s in b {
            dso_bad_map.entry(s.addr).or_insert(s);
        }
        dso_errors.extend(errs);
    }
    dso_errors.sort_unstable();
    dso_errors.dedup();
    let dso_bad: Vec<Site> = dso_bad_map.values().cloned().collect();
    // Linear-sweep cross-checks.
    let (e2_sweep_n, e2_sweep_bad, e2_sweep_err) = linear_sweep(&mut core, EXPORT2, EXPORT2 + EXPORT2_LEN);
    let (dso_sweep_n, dso_sweep_bad, dso_sweep_err) = linear_sweep(&mut core, DSO_BASE, DSO_BASE + DSO_LEN);
    // Executed path: identity drive (faults at word 1) and A8a
    // drive (passes word 1, faults at word 2), period 0..8
    // union, exactly the io-drive recipe.
    let (id_pcs, id_fault, id_status, id_ins, id_text_stores) = path_drive(segment, None, 8, probe);
    let (a8_pcs, a8_fault, a8_status, a8_ins, a8_text_stores) =
        path_drive(segment, Some(A8Semantics::RegS), 8, probe);
    let mut path_pcs: BTreeSet<u32> = id_pcs.union(&a8_pcs).copied().collect();
    path_pcs.insert(CALL_SITE);
    let path_in_scope: Vec<u32> = path_pcs
        .iter()
        .copied()
        .filter(|a| (EXPORT2..=CALL_SITE).contains(a))
        .collect();
    let mut path_sites: Vec<Site> = Vec::new();
    for a in &path_in_scope {
        if let Ok(ins) = core.decode_at(*a) {
            if let Some(class) = bad_class(&ins) {
                path_sites.push(Site {
                    addr: ins.addr,
                    raw: raw_word(&mut core, ins.addr),
                    size: ins.size,
                    name: ins.name(),
                    class,
                });
            }
        }
    }
    let mut path_values: Vec<u32> = path_sites
        .iter()
        .filter(|s| s.class.starts_with("undecodable"))
        .map(|s| s.raw)
        .collect();
    path_values.sort_unstable();
    path_values.dedup();
    let e2_scope = scope_json(
        e2_visited
            .keys()
            .filter(|a| (EXPORT2..EXPORT2 + EXPORT2_LEN).contains(a))
            .count(),
        &e2_bad,
        &e2_errors
            .iter()
            .copied()
            .filter(|a| (EXPORT2..EXPORT2 + EXPORT2_LEN).contains(a))
            .collect::<Vec<_>>(),
    );
    let dso_scope = scope_json(dso_visited.len(), &dso_bad, &dso_errors);
    let e2_sweep_scope = scope_json(e2_sweep_n as usize, &e2_sweep_bad, &e2_sweep_err);
    let dso_sweep_scope = scope_json(dso_sweep_n as usize, &dso_sweep_bad, &dso_sweep_err);
    format!(
        "{{\"experiment\":\"ip-census\",\"exports\":{},\"textBase\":{},\"textLen\":{},\"export2\":{},\"export2Sweep\":{},\"dso\":{},\"dsoSweep\":{},\"path\":{{\"identity\":{{\"status\":\"{}\",\"faultPc\":{},\"instructions\":{},\"pcCount\":{},\"textStores\":{}}},\"a8a\":{{\"status\":\"{}\",\"faultPc\":{},\"instructions\":{},\"pcCount\":{},\"textStores\":{}}},\"pcCount\":{},\"sites\":{},\"distinctUndecodableValues\":{},\"undecodableSites\":{}}}}}",
        jarr(&exports),
        DSO_BASE,
        DSO_LEN,
        e2_scope,
        e2_sweep_scope,
        dso_scope,
        dso_sweep_scope,
        id_status,
        id_fault.map(|v| v.to_string()).unwrap_or_else(|| "null".into()),
        id_ins,
        id_pcs.len(),
        id_text_stores,
        a8_status,
        a8_fault.map(|v| v.to_string()).unwrap_or_else(|| "null".into()),
        a8_ins,
        a8_pcs.len(),
        a8_text_stores,
        path_in_scope.len(),
        sites_json(&path_sites),
        jarr(&path_values),
        path_sites.iter().filter(|s| s.class.starts_with("undecodable")).count(),
    )
}

/* ---------------------------------------------------------- drive */

/// ik::call with the period stopped at the Item-1 call site:
/// the call instruction is never executed (IO Item 1: no
/// legitimate load places its target). Status "stopped" is
/// produced only by this stop.
fn call_stop(
    core: &mut Core,
    entry: u32,
    args: &[u32],
    max: u64,
) -> (String, Option<u32>, u64, u64, Option<u32>, Option<u32>) {
    core.stop_pc = Some(CALL_SITE);
    let r = ik::call(core, entry, args, max);
    core.stop_pc = None;
    r
}

pub fn run_drive(
    segment: &[u8],
    a8: Option<A8Semantics>,
    a9: Option<A9Semantics>,
    probe: &[f64],
    periods: usize,
    silence: bool,
) -> String {
    let (_b, _a, _si, mut core) = drives::stream_path(segment, Some(Assumptions::default()), false);
    core.a8_override = a8;
    core.a9_override = a9;
    let export = core.mem_read(EXPORT_TABLE + 2 * 4, 4).expect("ip: export read");
    let args: Vec<u32> = vec![WORKBUF + 16, HEADER];
    ik::setup_ctx(&mut core);
    core.store_log = Some(Vec::new());
    let mut out = String::new();
    out.push_str(&format!(
        "{{\"experiment\":\"ip-drive\",\"a8\":\"{}\",\"a9\":\"{}\",\"silence\":{},\"exportIndex\":2,\"export\":{},\"args\":{},\"periods\":[",
        a8.map(|f| f.name()).unwrap_or("identity"),
        a9.map(|f| f.name()).unwrap_or("identity"),
        silence,
        export,
        jarr(&args),
    ));
    for p in 0..periods {
        if silence {
            ik::zero_port(&mut core, 0);
        } else {
            let block: Vec<f64> = (0..PERIOD)
                .map(|i| probe.get(p * PERIOD + i).copied().unwrap_or(0.0))
                .collect();
            ik::feed(&mut core, 0, &block);
        }
        ik::zero_port(&mut core, 1);
        ik::zero_port(&mut core, 2);
        let (pstatus, _prv, pins, _pc, _pfp, _pfa) = ik::call(&mut core, PROCESS, &[CTX], 5_000_000);
        let log0 = core.store_log.as_ref().unwrap().len();
        let a8_0 = core.a8_execs;
        let a9_0 = core.a9_execs;
        core.prof_hist = Some(HashMap::new());
        let (status, rv, ins, cyc, fp, fa) = call_stop(&mut core, export, &args, 250_000);
        let prof = core.prof_hist.take().unwrap_or_default();
        let mut prof_pairs: Vec<(u32, u64)> = prof.iter().map(|(pc, c)| (*pc, c[0])).collect();
        prof_pairs.sort();
        let mut prof_json = String::from("[");
        for (i, (pc, n)) in prof_pairs.iter().enumerate() {
            if i > 0 {
                prof_json.push(',');
            }
            prof_json.push_str(&format!("[{},{}]", pc, n));
        }
        prof_json.push(']');
        let regs = core.logical_registers();
        let (lbeg, lend, lcount) = (
            core.get_sr(crate::xtensa::sr::LBEG as u32),
            core.get_sr(crate::xtensa::sr::LEND as u32),
            core.get_sr(crate::xtensa::sr::LCOUNT as u32),
        );
        let mregs: Vec<u32> = (0..4).map(|i| core.get_sr((crate::xtensa::sr::M0 + i) as u32)).collect();
        let log = core.store_log.as_ref().unwrap();
        let stores = &log[log0..];
        if p > 0 {
            out.push(',');
        }
        out.push_str(&format!(
            "{{\"period\":{},\"processStatus\":\"{}\",\"processInstructions\":{},\"exportStatus\":\"{}\",\"exportReturnValue\":{},\"exportInstructions\":{},\"exportCycles\":{},\"exportFaultPc\":{},\"exportFaultAddr\":{},\"a8Execs\":{},\"a9Execs\":{},\"regs\":{},\"lbeg\":{},\"lend\":{},\"lcount\":{},\"accLo\":{},\"accHi\":{},\"storeCount\":{},\"stores\":[",
            p,
            pstatus,
            pins,
            status,
            rv.map(|v| v.to_string()).unwrap_or_else(|| "null".into()),
            ins,
            cyc,
            fp.map(|v| v.to_string()).unwrap_or_else(|| "null".into()),
            fa.map(|v| v.to_string()).unwrap_or_else(|| "null".into()),
            core.a8_execs - a8_0,
            core.a9_execs - a9_0,
            jarr(&regs),
            lbeg,
            lend,
            lcount,
            core.get_sr(crate::xtensa::sr::ACCLO as u32),
            core.get_sr(crate::xtensa::sr::ACCHI as u32),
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
        out.push_str(&format!("],\"mregs\":{},\"prof\":{}}}", jarr(&mregs), prof_json));
    }
    out.push_str(&format!("],\"storeLogTruncated\":{}}}", core.store_log_truncated));
    out
}

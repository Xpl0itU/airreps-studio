//! Task IO experiment drives — ASSUMPTION TRACK ONLY.
//!
//! Everything produced here is assumption-track data: valid for
//! relative benchmarking only, never audit evidence, never a
//! D-claim (dsp-emu/docs/assumption-track.md).
//!
//! - `io-item1`: Item 1 — the missing code at 0x046B6968. Dumps
//!   the built image (boot-only core and the genuine stream-open
//!   core of drives::stream_path) around the call target, the
//!   populated ranges of the registered IRAM/DRAM allocation
//!   regions, the module registry, the load-path call records,
//!   and decode sweeps for the loader cluster (direct calls to
//!   pisplit_load / the vivid library_load, l32r references to
//!   the eleven embedded ELF addresses and to the region pair).
//! - `io-drive`: Item 2 — export[2] driven with its measured
//!   call arguments on the genuine stream-open state (the
//!   in-drive recipe) under A5 identity or one A8 candidate
//!   override for the kernel word 0x00842F, with the full store
//!   stream, port captures and a fault-context register dump.
//!   Raw facts only; the gates are evaluated by
//!   dsp-emu/audio-loop/run-io.ts.

use crate::assumptions::Assumptions;
use crate::drives;
use crate::ik;
use crate::xtensa::{Core, Ins};
use std::collections::{HashMap, HashSet};

pub const TARGET: u32 = 0x046b_6968;
const IRAM_LO: u32 = 0x0469_1f60;
const IRAM_HI: u32 = 0x046c_0000;
const DRAM_LO: u32 = 0x0456_e470;
const DRAM_HI: u32 = 0x045c_0000;
const REGISTRY: u32 = 0x0454_79ec;
const PISPLIT_LOAD: u32 = 0x0803_fff0;
const LIBRARY_LOAD: u32 = 0x0806_7ae0;
const GET_HANDLE: u32 = 0x0427_f230;
const COMPLETION: u32 = 0x0804_0324;
const DISPATCHER: u32 = 0x0427_c190;
const LOAD_CALLBACK: u32 = 0x0806_79c0;
const REGION_REG: u32 = 0x0805_9574;
const MODULE_INIT: u32 = 0x0803_fd50;
const EXPORT_TABLE: u32 = 0x0454_51f0;
const PROCESS: u32 = 0x0806_7608;
const CTX: u32 = 0x0456_2800;
const HEADER: u32 = 0x0456_c6c0;
const WORKBUF: u32 = 0x0456_3020;
const PERIOD: usize = 64;

const ELF_XIP: [u32; 11] = [
    0x0806_e80c, 0x0807_cc30, 0x0808_6640, 0x0808_91cc, 0x0808_a9cc, 0x0808_d778, 0x0809_066c,
    0x0809_8d8c, 0x080a_4cd4, 0x080a_64e8, 0x080a_8978,
];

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

fn dump_words(core: &mut Core, base: u32, len: u32) -> String {
    let mut s = String::from("[");
    for i in (0..len).step_by(4) {
        if i > 0 {
            s.push(',');
        }
        s.push_str(
            &core
                .mem_read(base + i, 4)
                .map(|v| v.to_string())
                .unwrap_or_else(|_| "null".into()),
        );
    }
    s.push(']');
    s
}

/// [start, end) ranges of nonzero words inside [lo, hi).
fn nonzero_ranges(core: &mut Core, lo: u32, hi: u32) -> String {
    let mut ranges: Vec<(u32, u32)> = Vec::new();
    let mut cur: Option<u32> = None;
    let mut a = lo;
    while a < hi {
        let v = core.mem_read(a, 4).unwrap_or(0);
        if v != 0 {
            if cur.is_none() {
                cur = Some(a);
            }
        } else if let Some(s) = cur.take() {
            ranges.push((s, a));
        }
        a += 4;
    }
    if let Some(s) = cur {
        ranges.push((s, hi));
    }
    let mut out = String::from("[");
    for (i, (s, e)) in ranges.iter().enumerate() {
        if i > 0 {
            out.push(',');
        }
        out.push_str(&format!("[{},{}]", s, e));
    }
    out.push(']');
    out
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
                if e.len() < 512 {
                    e.push(idx * 4096 + (w * 4) as u32);
                }
            }
        }
    }
    hits
}

fn is_direct_call(m: &str) -> bool {
    matches!(m, "call0" | "call4" | "call8" | "call12")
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

fn fmt_pairs(v: &[(u32, u32)]) -> String {
    let mut s = String::from("[");
    for (i, (a, t)) in v.iter().enumerate() {
        if i > 0 {
            s.push(',');
        }
        s.push_str(&format!("[{},{}]", a, t));
    }
    s.push(']');
    s
}

fn ins_json(ins: &Ins, core: &mut Core) -> String {
    let lit = if ins.name() == "l32r" {
        core.mem_read(ins.literal_address, 4)
            .map(|v| v.to_string())
            .unwrap_or_else(|_| "null".into())
    } else {
        "null".to_string()
    };
    format!(
        "{{\"addr\":{},\"size\":{},\"raw\":{},\"name\":\"{}\",\"r\":{},\"s\":{},\"t\":{},\"imm\":{},\"target\":{},\"litAddr\":{},\"litVal\":{},\"sr\":{}}}",
        ins.addr, ins.size, ins.raw, ins.name(), ins.r, ins.s, ins.t, ins.imm, ins.target,
        ins.literal_address, lit, ins.sr
    )
}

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
        if matches!(ins.mnemonic, "ret" | "ret.n" | "retw" | "retw.n") {
            break;
        }
    }
    s.push(']');
    s
}

pub fn run_item1(segment: &[u8]) -> String {
    let seg_hi = 0x0801_4000u32 + segment.len() as u32;
    // Boot-only core: what does the boot itself place at the target?
    let mut boot_core = Core::new(416_000_000, Some(Assumptions::default()));
    boot_core.load_segment(segment);
    let boot = boot_core.boot(3_000_000);
    let boot_target = dump_words(&mut boot_core, TARGET - 0x40, 0x140);
    let boot_iram = nonzero_ranges(&mut boot_core, IRAM_LO, IRAM_HI);

    // Genuine stream-open core.
    let (_b, _a, _si, mut core) = drives::stream_path(segment, Some(Assumptions::default()), false);
    let mut out = String::new();
    out.push_str(&format!(
        "{{\"experiment\":\"io-item1\",\"bootStatus\":\"{}\",\"bootInstructions\":{},\"bootTargetWindow\":{},\"bootIramNonzero\":{},",
        boot.status, boot.instructions, boot_target, boot_iram
    ));
    out.push_str(&format!(
        "\"targetWindow\":{},\"iramNonzero\":{},\"dramNonzeroHead\":{},",
        dump_words(&mut core, TARGET - 0x40, 0x140),
        nonzero_ranges(&mut core, IRAM_LO, IRAM_HI),
        nonzero_ranges(&mut core, DRAM_LO, DRAM_LO + 0x2_0000),
    ));
    out.push_str(&format!(
        "\"targetListing\":{},\"registry\":{},\"queueObj\":{},",
        entry_listing(&mut core, TARGET, 24),
        dump_words(&mut core, REGISTRY, 0x400),
        dump_words(&mut core, 0x0454_5f40, 0x100),
    ));
    out.push_str(&format!(
        "\"export2Listing\":{},",
        entry_listing(&mut core, 0x0469_4588, 316)
    ));
    // The registry's module table: 11 entries of 0xA8 bytes at
    // the pointer recorded in the registry's second word.
    let table_base = core.mem_read(REGISTRY + 4, 4).unwrap_or(0);
    out.push_str("\"moduleEntries\":[");
    for e in 0..11u32 {
        if e > 0 {
            out.push(',');
        }
        out.push_str(&dump_words(&mut core, table_base + e * 0xa8, 0xa8));
    }
    out.push_str("],");
    out.push_str("\"valueHits\":{");
    let targets: [u32; 5] = [TARGET, 0x0469_a91c, 0x0469_a920, 0x0457_3c44, 0x0457_3d84];
    for (i, (v, hits)) in word_scan(&mut core, &targets).iter().enumerate() {
        if i > 0 {
            out.push(',');
        }
        out.push_str(&format!("\"{}\":[", v));
        for (j, h) in hits.iter().enumerate() {
            if j > 0 {
                out.push(',');
            }
            out.push_str(&h.to_string());
        }
        out.push(']');
    }
    out.push_str("},");
    // Load-path call records from the genuine open.
    let watched: HashSet<u32> = [
        PISPLIT_LOAD, LIBRARY_LOAD, GET_HANDLE, COMPLETION, DISPATCHER, LOAD_CALLBACK, REGION_REG,
        MODULE_INIT,
    ]
    .into_iter()
    .collect();
    out.push_str("\"loadCalls\":[");
    let mut first = true;
    for rec in core.call_log.iter().filter(|r| watched.contains(&r.target)) {
        if !first {
            out.push(',');
        }
        first = false;
        out.push_str(&format!(
            "{{\"from\":{},\"target\":{},\"args\":{},\"returnValue\":{},\"stubbed\":{}}}",
            rec.from,
            rec.target,
            jarr(&rec.args),
            rec.return_value.map(|v| v.to_string()).unwrap_or_else(|| "null".into()),
            rec.stubbed
        ));
    }
    out.push_str("],\"regionPairHits\":{");
    let hits = word_scan(&core, &[IRAM_LO, IRAM_HI, DRAM_LO, DRAM_HI]);
    for (i, t) in [IRAM_LO, IRAM_HI, DRAM_LO, DRAM_HI].iter().enumerate() {
        if i > 0 {
            out.push(',');
        }
        out.push_str(&format!(
            "\"{}\":{}",
            t,
            jarr(hits.get(t).map(|v| v.as_slice()).unwrap_or(&[]))
        ));
    }
    out.push_str("},\"elfPtrHits\":{");
    let ehits = word_scan(&core, &ELF_XIP);
    for (i, t) in ELF_XIP.iter().enumerate() {
        if i > 0 {
            out.push(',');
        }
        out.push_str(&format!(
            "\"{}\":{}",
            t,
            jarr(ehits.get(t).map(|v| v.as_slice()).unwrap_or(&[]))
        ));
    }
    // Decode sweeps on the built image: direct calls to the loader
    // cluster, and l32r references to the ELF addresses (which
    // function loads which DSO).
    let call_targets: HashSet<u32> = [PISPLIT_LOAD, LIBRARY_LOAD, TARGET].into_iter().collect();
    let xip_calls = call_sweep(&mut core, 0x0801_4000, seg_hi, &call_targets);
    let elf_set: HashSet<u32> = ELF_XIP.into_iter().collect();
    let xip_refs = l32r_refs(&mut core, 0x0801_4000, seg_hi, &elf_set);
    let dso_refs = l32r_refs(&mut core, 0x0469_1fa0, 0x0469_a91c, &elf_set);
    out.push_str(&format!(
        "}},\"xipCallSweep\":{},\"xipElfRefs\":{},\"dsoElfRefs\":{}}}",
        fmt_pairs(&xip_calls),
        fmt_pairs(&xip_refs),
        fmt_pairs(&dso_refs)
    ));
    out
}

/* --------------------------------------------------------- resume */

/// Item 1 resume experiment: on the genuine stream-open state,
/// call the vivid library_load a second time with the same
/// (empty) arguments stream_path used, then service the
/// PISPLIT queue exactly as stream_path does. The first call
/// ends on the cust0 semaphore wait (as pinned); this measures
/// whether the firmware's own load path, given a completed
/// first load, places any further code — in particular whether
/// anything lands at the export[2] call target. Raw facts only.
pub fn run_resume(segment: &[u8]) -> String {
    let (_, _, _, mut core) = drives::stream_path(segment, None, false);
    let target_before = dump_words(&mut core, TARGET - 0x40, 0x140);
    let exports_before = dump_words(&mut core, EXPORT_TABLE, 7 * 4);
    let h = core.mem_read(0x0456_dc80 + 8, 4).unwrap_or(0);
    let status_before = core.mem_read(h.wrapping_add(0x64), 4).unwrap_or(0);
    core.call_log.clear();
    let (l_status, _l_rv, l_ins, _l_cyc, l_fp, l_fa) =
        ik::call(&mut core, LIBRARY_LOAD, &[], 100_000_000);
    let load = format!(
        "{{\"status\":\"{}\",\"instructions\":{},\"faultPc\":{},\"faultAddr\":{}}}",
        l_status,
        l_ins,
        l_fp.map(|v| v.to_string()).unwrap_or_else(|| "null".into()),
        l_fa.map(|v| v.to_string()).unwrap_or_else(|| "null".into())
    );
    // Service the queue exactly as drives::stream_path does.
    let qb = 0x0454_5f60u32;
    let mut descs: Vec<(u32, u32, u32)> = Vec::new();
    for i in 0..3u32 {
        let b = qb + i * 0x20;
        let src = core.mem_read(b, 4).unwrap_or(0);
        let dst = core.mem_read(b + 4, 4).unwrap_or(0);
        let len = core.mem_read(b + 8, 4).unwrap_or(0) & 0x00ff_ffff;
        descs.push((src, dst, len));
        let mut o = 0u32;
        while o < len {
            let v = core.mem_read(src.wrapping_add(o), 4).unwrap_or(0);
            let _ = core.mem_write(dst.wrapping_add(o), 4, v);
            o += 4;
        }
    }
    for _ in 0..3 {
        let _ = core.call_live(0x0427_c190, &[0x0454_5f40], &crate::xtensa::RunOptions {
            max_instructions: Some(20_000_000),
            ..Default::default()
        });
    }
    let status_after = core.mem_read(h.wrapping_add(0x64), 4).unwrap_or(0);
    let watched = [
        PISPLIT_LOAD,
        LIBRARY_LOAD,
        GET_HANDLE,
        COMPLETION,
        LOAD_CALLBACK,
        DISPATCHER,
    ];
    let mut calls = String::from("[");
    let mut first = true;
    for c in core.call_log.iter() {
        if !watched.contains(&c.target) {
            continue;
        }
        if !first {
            calls.push(',');
        }
        first = false;
        calls.push_str(&format!(
            "{{\"from\":{},\"target\":{},\"args\":{},\"returnValue\":{},\"stubbed\":{}}}",
            c.from,
            c.target,
            jarr(&c.args),
            c.return_value.map(|v| v.to_string()).unwrap_or_else(|| "null".into()),
            c.stubbed
        ));
    }
    calls.push(']');
    let mut desc_json = String::from("[");
    for (i, (src, dst, len)) in descs.iter().enumerate() {
        if i > 0 {
            desc_json.push(',');
        }
        desc_json.push_str(&format!("[{},{},{}]", src, dst, len));
    }
    desc_json.push(']');
    let iram_json = nonzero_ranges(&mut core, IRAM_LO, IRAM_HI);
    format!(
        "{{\"experiment\":\"io-resume\",\"statusBefore\":{},\"statusAfter\":{},\
         \"load\":{},\"descriptors\":{},\"calls\":{},\
         \"targetBefore\":{},\"targetAfter\":{},\
         \"exportsBefore\":{},\"exportsAfter\":{},\"iramNonzero\":{}}}",
        status_before,
        status_after,
        load,
        desc_json,
        calls,
        target_before,
        dump_words(&mut core, TARGET - 0x40, 0x140),
        exports_before,
        dump_words(&mut core, EXPORT_TABLE, 7 * 4),
        iram_json,
    )
}

/* ---------------------------------------------------------- drive */

/// One export[2] drive on the genuine stream-open state (the
/// in-drive recipe: per period the process entry runs first,
/// then export[2] is called with (workbuf+16, header)), under an
/// optional A8 override for the kernel word. The register dump
/// is taken from the core state at the moment the export call
/// ends (on a fault, the faulting state).
pub fn run_drive(
    segment: &[u8],
    a8: Option<crate::assumptions::A8Semantics>,
    probe: &[f64],
    periods: usize,
    silence: bool,
) -> String {
    let (_boot, _anc, _si, mut core) = drives::stream_path(segment, Some(Assumptions::default()), false);
    core.a8_override = a8;
    let export = core.mem_read(EXPORT_TABLE + 2 * 4, 4).expect("io: export read");
    let args: Vec<u32> = vec![WORKBUF + 16, HEADER];
    ik::setup_ctx(&mut core);
    core.store_log = Some(Vec::new());
    let mut out = String::new();
    out.push_str(&format!(
        "{{\"experiment\":\"io-drive\",\"a8\":\"{}\",\"silence\":{},\"exportIndex\":2,\"export\":{},\"args\":{},\"periods\":[",
        a8.map(|f| f.name()).unwrap_or("identity"),
        silence,
        export,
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
        let (pstatus, _prv, pins, _pc, _pfp, _pfa) = ik::call(&mut core, PROCESS, &[CTX], 5_000_000);
        let log0 = core.store_log.as_ref().unwrap().len();
        let a8_0 = core.a8_execs;
        core.prof_hist = Some(std::collections::HashMap::new());
        let (status, rv, ins, cyc, fp, fa) = ik::call(&mut core, export, &args, 250_000);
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
        let a8_1 = core.a8_execs;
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
            "{{\"period\":{},\"processStatus\":\"{}\",\"processInstructions\":{},\"exportStatus\":\"{}\",\"exportReturnValue\":{},\"exportInstructions\":{},\"exportCycles\":{},\"exportFaultPc\":{},\"exportFaultAddr\":{},\"a8Execs\":{},\"regs\":{},\"lbeg\":{},\"lend\":{},\"lcount\":{},\"accLo\":{},\"accHi\":{},\"storeCount\":{},\"stores\":[",
            p,
            pstatus,
            pins,
            status,
            rv.map(|v| v.to_string()).unwrap_or_else(|| "null".into()),
            ins,
            cyc,
            fp.map(|v| v.to_string()).unwrap_or_else(|| "null".into()),
            fa.map(|v| v.to_string()).unwrap_or_else(|| "null".into()),
            a8_1 - a8_0,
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

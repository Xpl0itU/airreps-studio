//! Task IK experiment drives — ASSUMPTION TRACK ONLY.
//!
//! Everything produced here is assumption-track data: valid for
//! relative benchmarking only, never audit evidence, never a
//! D-claim (dsp-emu/docs/assumption-track.md). Two experiments:
//!
//! - `run_process`: the pinned core-B recipe (boot, anc_init,
//!   constructed ctx — dsp-emu/audio-loop/drive.ts) with the FE
//!   word under A5 identity or one A7 candidate override, running
//!   the process entry for N periods with harness feeding at the
//!   ctx port buffers, a full store trace, and per-period port
//!   captures. The falsification gates are evaluated by the TS
//!   runner (dsp-emu/audio-loop/run-ik.ts) from this raw output.
//! - `run_handlers`: the partial loop — the PEQ handler and the
//!   ANC-gain handler driven with swept boundary inputs (PEQ
//!   descriptor fields; ANC gain blocks), reporting each case's
//!   outcome, its exact memory footprint (page-diff) and the
//!   handler's control-struct state after the drive.
//!
//! Sample encoding mirrors drive.ts (a HARNESS ENCODING; the
//! stored words' Q-format is UNPINNED): s32 = round(x * 2^31),
//! clamped.

use crate::assumptions::{Assumptions, FeSemantics};
use crate::xtensa::{Core, RunOptions};

const ANC_INIT: u32 = 0x0806_5130;
const PROCESS: u32 = 0x0806_7608;
const PEQ_THUNK: u32 = 0x0804_4068;
const GAIN_HANDLER: u32 = 0x0805_d18c;
const CTX: u32 = 0x0456_2800;
const PORTS: [u32; 3] = [0x0457_0000, 0x0457_1000, 0x0457_2000];
const DESC: u32 = 0x0456_2000;
const GAINBLK: u32 = 0x0457_3000;
const PEQ_STRUCT: u32 = 0x0454_27d4;
const ANC_CTRL_STRUCT: u32 = 0x0456_1bd0;
const STAGED_PTR_BASE: u32 = 0x0455_7c9c;
const PERIOD: usize = 64;

pub(crate) fn encode_sample(x: f64) -> u32 {
    let v = (x * 2147483648.0).round();
    v.max(-2147483648.0).min(2147483647.0) as i32 as u32
}

pub(crate) fn decode_sample(w: u32) -> f64 {
    (w as i32) as f64 / 2147483648.0
}

fn outcome_json(status: &str, rv: Option<u32>, ins: u64, cyc: u64, fp: Option<u32>, fa: Option<u32>) -> String {
    let o = |v: Option<u32>| v.map(|x| x.to_string()).unwrap_or_else(|| "null".into());
    format!(
        "\"status\":\"{}\",\"returnValue\":{},\"instructions\":{},\"cycles\":{},\"faultPc\":{},\"faultAddr\":{}",
        status,
        o(rv),
        ins,
        cyc,
        o(fp),
        o(fa)
    )
}

pub(crate) fn call(core: &mut Core, entry: u32, args: &[u32], max: u64) -> (String, Option<u32>, u64, u64, Option<u32>, Option<u32>) {
    let ins0 = core.instructions;
    let cyc0 = core.cycles;
    let opts = RunOptions { max_instructions: Some(max), ..Default::default() };
    let r = core.call_live(entry, args, &opts);
    let (fp, fa) = if r.status == "fault" {
        match &core.last_fault {
            Some(f) => (Some(f.pc), f.addr),
            None => (None, None),
        }
    } else {
        (None, None)
    };
    (r.status, r.return_value, core.instructions - ins0, core.cycles - cyc0, fp, fa)
}

pub(crate) fn booted_core(segment: &[u8], fe: Option<FeSemantics>) -> Core {
    let mut core = Core::new(416_000_000, Some(Assumptions::default()));
    core.fe_override = fe;
    core.load_segment(segment);
    core.boot(3_000_000);
    call(&mut core, ANC_INIT, &[], 2_000_000);
    core
}

pub(crate) fn setup_ctx(core: &mut Core) {
    for i in (0..256).step_by(4) {
        core.mem_write(CTX + i, 4, 0).expect("ik: CTX clear");
    }
    core.mem_write(CTX + 76, 4, PORTS[0]).expect("ik: CTX+76");
    core.mem_write(CTX + 80, 4, PORTS[1]).expect("ik: CTX+80");
    core.mem_write(CTX + 84, 4, PORTS[2]).expect("ik: CTX+84");
    core.mem_write(CTX + 126, 2, 0).expect("ik: CTX+126");
}

pub(crate) fn feed(core: &mut Core, port: usize, samples: &[f64]) {
    for (i, x) in samples.iter().enumerate() {
        core.mem_write(PORTS[port] + (i * 4) as u32, 4, encode_sample(*x)).expect("ik: feed");
    }
}

pub(crate) fn zero_port(core: &mut Core, port: usize) {
    for i in 0..PERIOD {
        core.mem_write(PORTS[port] + (i * 4) as u32, 4, 0).expect("ik: zero port");
    }
}

pub(crate) fn capture_port(core: &mut Core, port: usize) -> Vec<f64> {
    (0..PERIOD)
        .map(|i| decode_sample(core.mem_read(PORTS[port] + (i * 4) as u32, 4).expect("ik: capture")))
        .collect()
}

pub fn run_process(segment: &[u8], fe: Option<FeSemantics>, probe: &[f64], periods: usize, silence: bool) -> String {
    let mut core = booted_core(segment, fe);
    setup_ctx(&mut core);
    core.store_log = Some(Vec::new());
    let mut out = String::new();
    out.push_str(&format!(
        "{{\"experiment\":\"ik-process\",\"fe\":\"{}\",\"silence\":{},\"periods\":[",
        fe.map(|f| f.name()).unwrap_or("identity"),
        silence
    ));
    for p in 0..periods {
        if silence {
            zero_port(&mut core, 0);
        } else {
            let block: Vec<f64> = (0..PERIOD).map(|i| probe.get(p * PERIOD + i).copied().unwrap_or(0.0)).collect();
            feed(&mut core, 0, &block);
        }
        zero_port(&mut core, 1);
        zero_port(&mut core, 2);
        let log0 = core.store_log.as_ref().unwrap().len();
        let fe0 = core.fe_override_execs + core.assumption_exec_counts.fe_vendor;
        let (status, rv, ins, cyc, fp, fa) = call(&mut core, PROCESS, &[CTX], 5_000_000);
        let fe1 = core.fe_override_execs + core.assumption_exec_counts.fe_vendor;
        let log = core.store_log.as_ref().unwrap();
        let stores = &log[log0..];
        if p > 0 {
            out.push(',');
        }
        out.push_str(&format!(
            "{{\"period\":{},{},\"feExecs\":{},\"storeCount\":{},\"stores\":[",
            p,
            outcome_json(&status, rv, ins, cyc, fp, fa),
            fe1 - fe0,
            stores.len()
        ));
        for (i, (pc, addr, size, val)) in stores.iter().enumerate() {
            if i > 0 {
                out.push(',');
            }
            out.push_str(&format!("[{},{},{},{}]", pc, addr, size, val));
        }
        out.push_str("],\"ports\":[");
        for (pi, _) in PORTS.iter().enumerate() {
            if pi > 0 {
                out.push(',');
            }
            out.push('[');
            for (i, v) in capture_port(&mut core, pi).iter().enumerate() {
                if i > 0 {
                    out.push(',');
                }
                out.push_str(&format!("{:.9}", v));
            }
            out.push(']');
        }
        out.push_str("]}");
    }
    out.push_str(&format!("],\"storeLogTruncated\":{}}}", core.store_log_truncated));
    out
}

/* ---------------------------------------------------------- handlers */

type Snap = Vec<(u32, Vec<u8>)>;

fn snapshot(core: &Core) -> Snap {
    core.memory
        .page_indices()
        .map(|idx| (idx, core.memory.page_bytes(idx).to_vec()))
        .collect()
}

/// Word-level diff: (addr, old, new) for every changed 4-byte word.
fn diff(a: &Snap, b: &Snap) -> Vec<(u32, u32, u32)> {
    use std::collections::HashMap;
    let ma: HashMap<u32, &Vec<u8>> = a.iter().map(|(i, p)| (*i, p)).collect();
    let mb: HashMap<u32, &Vec<u8>> = b.iter().map(|(i, p)| (*i, p)).collect();
    let mut idxs: Vec<u32> = ma.keys().chain(mb.keys()).copied().collect();
    idxs.sort_unstable();
    idxs.dedup();
    let mut out = Vec::new();
    for idx in idxs {
        let pa = ma.get(&idx);
        let pb = mb.get(&idx);
        if pa == pb {
            continue;
        }
        for w in 0..(4096 / 4) {
            let word = |p: Option<&&Vec<u8>>| -> u32 {
                match p {
                    Some(p) => u32::from_le_bytes(p[w * 4..w * 4 + 4].try_into().unwrap()),
                    None => 0,
                }
            };
            let (x, y) = (word(pa), word(pb));
            if x != y {
                out.push((idx * 4096 + (w * 4) as u32, x, y));
            }
        }
    }
    out
}

fn footprint_json(d: &[(u32, u32, u32)], cap: usize) -> String {
    let mut s = format!("\"footprintCount\":{},\"footprint\":[", d.len());
    for (i, (a, x, y)) in d.iter().take(cap).enumerate() {
        if i > 0 {
            s.push(',');
        }
        s.push_str(&format!("[{},{},{}]", a, x, y));
    }
    s.push(']');
    s
}

fn struct_json(core: &mut Core, base: u32, bytes: u32) -> String {
    let mut s = String::from("[");
    for i in (0..bytes).step_by(4) {
        if i > 0 {
            s.push(',');
        }
        s.push_str(&core.mem_read(base + i, 4).expect("ik: struct read").to_string());
    }
    s.push(']');
    s
}

pub fn run_handlers(segment: &[u8]) -> String {
    let mut out = String::new();
    // Staged-block pointers (global struct 0x04557C9C +72/+76), read
    // on a fresh booted core before any PEQ drive.
    let (p72, p76) = {
        let mut c = booted_core(segment, None);
        (
            c.mem_read(STAGED_PTR_BASE + 72, 4).expect("ik: staged +72"),
            c.mem_read(STAGED_PTR_BASE + 76, 4).expect("ik: staged +76"),
        )
    };
    out.push_str(&format!(
        "{{\"experiment\":\"ik-handlers\",\"peq\":{{\"stagedPointers\":[{},{}],\"cases\":[",
        p72, p76
    ));
    let mut first = true;
    let mut peq_case = |label: String, phase: u32, enable: u32, band: u32, staged_fill: Option<u32>| {
        let mut core = booted_core(segment, None);
        if let Some(fill) = staged_fill {
            if p72 != 0 {
                for i in 0..16u32 {
                    core.mem_write(p72 + i * 4, 4, fill.wrapping_mul(i + 1)).expect("ik: staged fill");
                }
            }
        }
        for i in (0..64).step_by(4) {
            core.mem_write(DESC + i, 4, 0).expect("ik: DESC clear");
        }
        core.mem_write(DESC, 4, 0x0457_3000).expect("ik: DESC+0");
        core.mem_write(DESC + 4, 2, 0xe401).expect("ik: DESC+4");
        core.mem_write(DESC + 6, 1, band).expect("ik: DESC+6");
        core.mem_write(DESC + 7, 1, phase).expect("ik: DESC+7");
        core.mem_write(DESC + 12, 1, enable).expect("ik: DESC+12");
        core.mem_write(DESC + 13, 1, 2).expect("ik: DESC+13");
        let snap = snapshot(&core);
        let (status, rv, ins, cyc, fp, fa) = call(&mut core, PEQ_THUNK, &[DESC], 5_000_000);
        let d = diff(&snap, &snapshot(&core));
        if !first {
            out.push(',');
        }
        first = false;
        out.push_str(&format!(
            "{{\"label\":\"{}\",{},\"structAfter\":{},{} }}",
            label,
            outcome_json(&status, rv, ins, cyc, fp, fa),
            struct_json(&mut core, PEQ_STRUCT, 48),
            footprint_json(&d, 400)
        ));
    };
    for phase in [0u32, 1] {
        for enable in [0u32, 1] {
            for band in 0..4u32 {
                peq_case(format!("phase{}-enable{}-band{}", phase, enable, band), phase, enable, band, None);
            }
        }
    }
    if p72 != 0 {
        peq_case("phase1-enable1-band0-stagedZero".into(), 1, 1, 0, Some(0));
        peq_case("phase1-enable1-band0-stagedPattern".into(), 1, 1, 0, Some(0x8000));
    }
    // Boundary-location family: the recipe-faithful sweep above
    // varies the fields in the descriptor; these cases instead
    // carry the same field bytes in the block the descriptor
    // points at (DESC+0), descriptor fields zeroed, to determine
    // which of the two the handler actually consumes.
    let mut block_case = |label: String, phase: u32, enable: u32, band: u32| {
        let mut core = booted_core(segment, None);
        for i in (0..64).step_by(4) {
            core.mem_write(DESC + i, 4, 0).expect("ik: DESC clear");
        }
        for i in (0..64).step_by(4) {
            core.mem_write(0x0457_3000 + i, 4, 0).expect("ik: BLK clear");
        }
        core.mem_write(DESC, 4, 0x0457_3000).expect("ik: DESC+0");
        core.mem_write(0x0457_3000 + 4, 2, 0xe401).expect("ik: BLK+4");
        core.mem_write(0x0457_3000 + 6, 1, band).expect("ik: BLK+6");
        core.mem_write(0x0457_3000 + 7, 1, phase).expect("ik: BLK+7");
        core.mem_write(0x0457_3000 + 12, 1, enable).expect("ik: BLK+12");
        core.mem_write(0x0457_3000 + 13, 1, 2).expect("ik: BLK+13");
        let snap = snapshot(&core);
        let (status, rv, ins, cyc, fp, fa) = call(&mut core, PEQ_THUNK, &[DESC], 5_000_000);
        let d = diff(&snap, &snapshot(&core));
        if !first {
            out.push(',');
        }
        first = false;
        out.push_str(&format!(
            "{{\"label\":\"{}\",{},\"structAfter\":{},{} }}",
            label,
            outcome_json(&status, rv, ins, cyc, fp, fa),
            struct_json(&mut core, PEQ_STRUCT, 48),
            footprint_json(&d, 400)
        ));
    };
    for phase in [0u32, 1] {
        for enable in [0u32, 1] {
            for band in 0..4u32 {
                block_case(format!("blk-phase{}-enable{}-band{}", phase, enable, band), phase, enable, band);
            }
        }
    }
    // Argument-consumption probes: does the thunk dereference its
    // descriptor argument at all in this state?
    for (label, arg) in [("descNull", 0u32), ("descIsBlock", 0x0457_3000u32)] {
        let mut core = booted_core(segment, None);
        let snap = snapshot(&core);
        let (status, rv, ins, cyc, fp, fa) = call(&mut core, PEQ_THUNK, &[arg], 5_000_000);
        let d = diff(&snap, &snapshot(&core));
        if !first {
            out.push(',');
        }
        first = false;
        out.push_str(&format!(
            "{{\"label\":\"{}\",{},\"structAfter\":{},{} }}",
            label,
            outcome_json(&status, rv, ins, cyc, fp, fa),
            struct_json(&mut core, PEQ_STRUCT, 48),
            footprint_json(&d, 400)
        ));
    }
    out.push_str("]},\"gains\":{\"cases\":[");
    // Gain vectors: six s16 channels packed LE into 12 bytes.
    let mut vectors: Vec<(String, [i16; 6])> = vec![("zero".into(), [0; 6]), ("all+256".into(), [256; 6]), ("all-256".into(), [-256; 6])];
    for ch in 0..6 {
        let mut v = [0i16; 6];
        v[ch] = 256;
        vectors.push((format!("ch{}+256", ch), v));
        let mut v = [0i16; 6];
        v[ch] = -256;
        vectors.push((format!("ch{}-256", ch), v));
    }
    let mut first = true;
    for (label, v) in &vectors {
        let mut core = booted_core(segment, None);
        for i in (0..12).step_by(4) {
            core.mem_write(GAINBLK + i, 4, 0).expect("ik: GAINBLK clear");
        }
        for (i, g) in v.iter().enumerate() {
            core.mem_write(GAINBLK + (i * 2) as u32, 2, (*g as u16) as u32).expect("ik: gain write");
        }
        let snap = snapshot(&core);
        let (status, rv, ins, cyc, fp, fa) = call(&mut core, GAIN_HANDLER, &[(0x0d33 << 16) | 0x063f, GAINBLK], 2_000_000);
        let d = diff(&snap, &snapshot(&core));
        if !first {
            out.push(',');
        }
        first = false;
        out.push_str(&format!(
            "{{\"label\":\"{}\",{},\"structAfter\":{},{} }}",
            label,
            outcome_json(&status, rv, ins, cyc, fp, fa),
            struct_json(&mut core, ANC_CTRL_STRUCT, 128),
            footprint_json(&d, 400)
        ));
    }
    out.push_str("]}}");
    out
}

/// Minimal probe-file reader: a JSON array of numbers, as written
/// by dsp-emu/audio-loop/run-ik.ts from the pinned corpus.
pub fn read_probe(text: &str) -> Result<Vec<f64>, String> {
    let t = text.trim().trim_start_matches('[').trim_end_matches(']');
    if t.trim().is_empty() {
        return Ok(Vec::new());
    }
    t.split(',')
        .map(|x| x.trim().parse::<f64>().map_err(|e| format!("probe parse: {}", e)))
        .collect()
}

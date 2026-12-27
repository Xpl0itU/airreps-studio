//! Task IM experiment drives — ASSUMPTION TRACK ONLY.
//!
//! Everything produced here is assumption-track data: valid for
//! relative benchmarking only, never audit evidence, never a
//! D-claim (dsp-emu/docs/assumption-track.md).
//!
//! The genuine stream-open drive: the pinned core-A recipe
//! (drives::stream_path — boot, anc_init, preloader module-table
//! init, region registration, the PISPLIT library load completed
//! through the firmware's own copy-descriptor queue and
//! dispatcher, then stream_init) executed on ONE core, and the
//! process entry then driven on that same core, so the kernel
//! runs on the header/coefficient state the firmware itself
//! built (stream_init's tail fn 0x08067428 + the loaded vivid
//! module), not on FN's constructed zeroed context. The only
//! harness construction left is the stream ctx's port-pointer
//! fields (ctx+76/+80/+84, +126) — the framework-assigned
//! stream-buffer addresses, UNPINNED in
//! dsp-emu/docs/dsp-control-parameters.md §10.2 — planted
//! exactly as in the pinned FN/IK recipe. No header or
//! coefficient value is planted.
//!
//! Variants:
//! - "genuine": stream_path core, then process periods.
//! - "constructed": the IK core-B recipe (boot + anc_init only)
//!   for comparison, identical otherwise.
//! The process call's return trap is parameterisable so the
//! kernel store's value register can be identified by varying
//! the call frame (a measurement of the harness frame, not of
//! firmware state).

use crate::assumptions::{Assumptions, FeSemantics};
use crate::drives;
use crate::ik;
use crate::xtensa::{Core, RunOptions};

const PROCESS: u32 = 0x0806_7608;
const CTX: u32 = 0x0456_2800;
const PORTS: [u32; 3] = [0x0457_0000, 0x0457_1000, 0x0457_2000];
const HEADER: u32 = 0x0456_c6c0;
const HEADER_LEN: u32 = 0x340;
const PERIOD: usize = 64;

fn call_trap(
    core: &mut Core,
    entry: u32,
    args: &[u32],
    max: u64,
    trap: Option<u32>,
) -> (String, Option<u32>, u64, u64, Option<u32>, Option<u32>) {
    let ins0 = core.instructions;
    let cyc0 = core.cycles;
    let opts = RunOptions { max_instructions: Some(max), return_trap: trap, ..Default::default() };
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

fn dump_words(core: &mut Core, base: u32, len: u32) -> String {
    let mut s = String::from("[");
    for i in (0..len).step_by(4) {
        if i > 0 {
            s.push(',');
        }
        s.push_str(&core.mem_read(base + i, 4).expect("im: dump read").to_string());
    }
    s.push(']');
    s
}

pub fn run_im(
    segment: &[u8],
    fe: Option<FeSemantics>,
    probe: &[f64],
    periods: usize,
    silence: bool,
    variant: &str,
    trap: Option<u32>,
) -> String {
    let (mut core, open_json) = if variant == "genuine" {
        let (boot, anc_init, si, mut core) = drives::stream_path(segment, Some(Assumptions::default()), false);
        core.fe_override = fe;
        let oj = format!(
            "{{\"boot\":{{{}}},\"ancInit\":{{{}}},\"streamInit\":{{{}}},\"workBufferGuard\":{},\"headerAfterOpen\":{},\"exportsAfterOpen\":{}}}",
            outcome_json(&boot.status, boot.return_value, boot.instructions, boot.cycles, boot.fault_pc, boot.fault_addr),
            outcome_json(&anc_init.status, anc_init.return_value, anc_init.instructions, anc_init.cycles, anc_init.fault_pc, anc_init.fault_addr),
            outcome_json(&si.base.status, si.base.return_value, si.base.instructions, si.base.cycles, si.base.fault_pc, si.base.fault_addr),
            si.work_buffer_guard,
            dump_words(&mut core, HEADER, HEADER_LEN),
            dump_words(&mut core, 0x0454_51f0, 28),
        );
        (core, oj)
    } else {
        let core = ik::booted_core(segment, fe);
        (core, "null".to_string())
    };
    ik::setup_ctx(&mut core);
    core.store_log = Some(Vec::new());
    let mut out = String::new();
    out.push_str(&format!(
        "{{\"experiment\":\"im-process\",\"variant\":\"{}\",\"fe\":\"{}\",\"silence\":{},\"trap\":{},\"open\":{},\"periods\":[",
        variant,
        fe.map(|f| f.name()).unwrap_or("identity"),
        silence,
        trap.map(|t| t.to_string()).unwrap_or_else(|| "null".into()),
        open_json,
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
        let log0 = core.store_log.as_ref().unwrap().len();
        let fe0 = core.fe_override_execs + core.assumption_exec_counts.fe_vendor;
        let (status, rv, ins, cyc, fp, fa) = call_trap(&mut core, PROCESS, &[CTX], 5_000_000, trap);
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
            for (i, v) in ik::capture_port(&mut core, pi).iter().enumerate() {
                if i > 0 {
                    out.push(',');
                }
                out.push_str(&format!("{:.9}", v));
            }
            out.push(']');
        }
        out.push_str(&format!("],\"headerAfter\":{}}}", dump_words(&mut core, HEADER, HEADER_LEN)));
    }
    out.push_str(&format!("],\"storeLogTruncated\":{}}}", core.store_log_truncated));
    out
}

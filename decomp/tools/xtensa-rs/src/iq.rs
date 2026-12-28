//! Task IQ Part 2 experiment drive — ASSUMPTION TRACK ONLY.
//!
//! Everything produced here is assumption-track data: valid for
//! relative benchmarking only, never audit evidence, never a
//! D-claim (dsp-emu/docs/assumption-track.md).
//!
//! `iq-drive`: export[2] driven exactly as ip-drive drives it
//! (genuine stream-open state, measured call arguments, period
//! stopped at the Item-1 call site 0x04694625 — the call is
//! never executed), under one A8 override and one A9 override.
//! The one addition: after each period's export call, the full
//! contents of the pre-stated capture regions are read out —
//! the work-buffer region, the header region, and a 16-byte
//! window around the prologue's stack store slot (the third
//! non-copy store target in ip-stacked-gates.json). IP measured
//! store streams only; no round before this one captured what
//! a period leaves in the buffers. Raw facts only; the
//! coupling criterion is evaluated by
//! dsp-emu/audio-loop/run-iq.ts.

use crate::assumptions::{A8Semantics, A9Semantics, Assumptions};
use crate::drives;
use crate::ik;
use crate::xtensa::Core;

const EXPORT_TABLE: u32 = 0x0454_51f0;
const PROCESS: u32 = 0x0806_7608;
const CTX: u32 = 0x0456_2800;
const HEADER: u32 = 0x0456_c6c0;
const WORKBUF: u32 = 0x0456_3020;
const CALL_SITE: u32 = 0x0469_4625;
const PERIOD: usize = 64;

// Capture regions, pre-stated in run-iq.ts before any drive:
// the work buffer at its firmware-required size (0x969D, the
// export[4] figure of RESULTS-IN), the header struct span
// covering every field any export reads (+0x430 the highest),
// and the stack slot window.
const WB_LEN: u32 = 0x969d;
const HDR_LEN: u32 = 0x500;
const STACKWIN: u32 = 0x045f_efd0;
const STACKWIN_LEN: u32 = 0x10;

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

fn capture(core: &mut Core, base: u32, len: u32) -> Vec<u32> {
    let words = (len + 3) / 4;
    (0..words)
        .map(|i| core.mem_read(base + i * 4, 4).unwrap_or(0))
        .collect()
}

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
    let export = core.mem_read(EXPORT_TABLE + 2 * 4, 4).expect("iq: export read");
    let args: Vec<u32> = vec![WORKBUF + 16, HEADER];
    ik::setup_ctx(&mut core);
    core.store_log = Some(Vec::new());
    let mut out = String::new();
    out.push_str(&format!(
        "{{\"experiment\":\"iq-drive\",\"a8\":\"{}\",\"a9\":\"{}\",\"silence\":{},\"exportIndex\":2,\"export\":{},\"args\":{},\"wbBase\":{},\"wbLen\":{},\"hdrBase\":{},\"hdrLen\":{},\"stackwinBase\":{},\"stackwinLen\":{},\"periods\":[",
        a8.map(|f| f.name()).unwrap_or("identity"),
        a9.map(|f| f.name()).unwrap_or("identity"),
        silence,
        export,
        jarr(&args),
        WORKBUF,
        WB_LEN,
        HEADER,
        HDR_LEN,
        STACKWIN,
        STACKWIN_LEN,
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
        let (status, _rv, ins, _cyc, fp, _fa) = call_stop(&mut core, export, &args, 250_000);
        let stores: Vec<(u32, u32, u32, u32)> = core.store_log.as_ref().unwrap()[log0..].to_vec();
        let wb = capture(&mut core, WORKBUF, WB_LEN);
        let hdr = capture(&mut core, HEADER, HDR_LEN);
        let stack = capture(&mut core, STACKWIN, STACKWIN_LEN);
        if p > 0 {
            out.push(',');
        }
        out.push_str(&format!(
            "{{\"period\":{},\"processStatus\":\"{}\",\"processInstructions\":{},\"exportStatus\":\"{}\",\"exportInstructions\":{},\"exportFaultPc\":{},\"a8Execs\":{},\"a9Execs\":{},\"storeCount\":{},\"stores\":[",
            p,
            pstatus,
            pins,
            status,
            ins,
            fp.map(|v| v.to_string()).unwrap_or_else(|| "null".into()),
            core.a8_execs - a8_0,
            core.a9_execs - a9_0,
            stores.len(),
        ));
        for (i, (pc, addr, size, val)) in stores.iter().enumerate() {
            if i > 0 {
                out.push(',');
            }
            out.push_str(&format!("[{},{},{},{}]", pc, addr, size, val));
        }
        out.push_str(&format!(
            "],\"wb\":{},\"hdr\":{},\"stackwin\":{}}}",
            jarr(&wb),
            jarr(&hdr),
            jarr(&stack),
        ));
    }
    out.push_str("]}");
    out
}

//! Task IY experiment drive — ASSUMPTION TRACK ONLY (A10).
//!
//! Everything produced here is assumption-track data: valid for
//! relative benchmarking only, never audit evidence, never a
//! D-claim (dsp-emu/docs/assumption-track.md, A10 entry).
//!
//! `iy-drive`: export[2] driven exactly as iq-drive drives it
//! (genuine stream-open state, measured call arguments), under
//! one A8 override and one A9 override, with ONE change: the
//! Item-1 call at 0x04694625 is NOT truncated. Instead, when
//! --a10 is on, a call stub (assumption A10, registered in
//! dsp-emu/docs/assumption-track.md BEFORE this mode ran) is
//! registered for the call's decoded target for the duration
//! of the export call, through the core's own call-stub
//! facility: the stub returns its first argument unchanged
//! (the call8 return slot a10 keeps the value the caller
//! placed there), writes no memory, and changes no other
//! register — the minimum a real callee could do. Execution
//! therefore continues into export[2]'s post-call remainder,
//! which no previous run has ever executed. The falsification
//! gates are pre-stated and evaluated by
//! dsp-emu/audio-loop/run-iy.ts.
//!
//! With --a10 off no stub is registered and the call executes
//! into the zero-filled target region (the control).
//!
//! Per period the drive records everything iq-drive recorded
//! (store stream, work-buffer / header / stack-window
//! captures) plus: the decoded call site (name, target), the
//! stubbed-call records from the core's call log, a per-PC
//! execution histogram of the export call, the post-call
//! logical registers, and the word-level diff of the DSO
//! data region across the export call (a capture iq-drive
//! did not take; the post-call remainder's writes are not
//! known in advance to land in iq's regions).
//!
//! --stub-scope period additionally keeps the stub registered
//! during the per-period process-entry call (used only by
//! the A7a secondary configuration, whose process entry
//! completes and can reach the export[2] gate itself).

use crate::assumptions::{A8Semantics, A9Semantics, Assumptions, FeSemantics};
use crate::drives;
use crate::ik;
use crate::xtensa::Core;
use std::collections::HashMap;

const EXPORT_TABLE: u32 = 0x0454_51f0;
const PROCESS: u32 = 0x0806_7608;
const CTX: u32 = 0x0456_2800;
const HEADER: u32 = 0x0456_c6c0;
const WORKBUF: u32 = 0x0456_3020;
const CALL_SITE: u32 = 0x0469_4625;
const PERIOD: usize = 64;

const WB_LEN: u32 = 0x969d;
const HDR_LEN: u32 = 0x500;
const STACKWIN: u32 = 0x045f_efd0;
const STACKWIN_LEN: u32 = 0x10;
// DSO #00's loaded data copy (RESULTS-IO Item 1: data
// 0x08077288 -> 0x0456E4CC len 0x5778).
const DATA_BASE: u32 = 0x0456_e4cc;
const DATA_LEN: u32 = 0x5778;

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

fn opt(v: Option<u32>) -> String {
    v.map(|x| x.to_string()).unwrap_or_else(|| "null".into())
}

pub fn run_drive(
    segment: &[u8],
    a8: Option<A8Semantics>,
    a9: Option<A9Semantics>,
    fe: Option<FeSemantics>,
    a10: bool,
    a10_zero: bool,
    stub_scope_period: bool,
    probe: &[f64],
    periods: usize,
    silence: bool,
) -> String {
    let (_b, _a, _si, mut core) = drives::stream_path(segment, Some(Assumptions::default()), false);
    core.a8_override = a8;
    core.a9_override = a9;
    core.fe_override = fe;
    // The call site, decoded on the genuine loaded image: the
    // stub is registered for the target the decoder computes,
    // not for a hardcoded address.
    let call_ins = core.decode_at(CALL_SITE).expect("iy: call site decode");
    let call_target = call_ins.target;
    let export = core.mem_read(EXPORT_TABLE + 2 * 4, 4).expect("iy: export read");
    let args: Vec<u32> = vec![WORKBUF + 16, HEADER];
    ik::setup_ctx(&mut core);
    core.store_log = Some(Vec::new());
    let mut out = String::new();
    out.push_str(&format!(
        "{{\"experiment\":\"iy-drive\",\"a8\":\"{}\",\"a9\":\"{}\",\"fe\":\"{}\",\"a10\":{},\"a10Mode\":\"{}\",\"stubScope\":\"{}\",\"silence\":{},\"exportIndex\":2,\"export\":{},\"args\":{},\"callSite\":{},\"callName\":\"{}\",\"callTarget\":{},\"callSize\":{},\"wbBase\":{},\"wbLen\":{},\"hdrBase\":{},\"hdrLen\":{},\"stackwinBase\":{},\"stackwinLen\":{},\"dataBase\":{},\"dataLen\":{},\"periods\":[",
        a8.map(|f| f.name()).unwrap_or("identity"),
        a9.map(|f| f.name()).unwrap_or("identity"),
        fe.map(|f| f.name()).unwrap_or("none"),
        a10,
        if !a10 {
            "off"
        } else if a10_zero {
            "zero"
        } else {
            "arg0"
        },
        if stub_scope_period { "period" } else { "export" },
        silence,
        export,
        jarr(&args),
        CALL_SITE,
        call_ins.name(),
        call_target,
        call_ins.size,
        WORKBUF,
        WB_LEN,
        HEADER,
        HDR_LEN,
        STACKWIN,
        STACKWIN_LEN,
        DATA_BASE,
        DATA_LEN,
    ));
    // ASSUMPTION A10 stub closure: return the first argument
    // unchanged (a10, the call8 return slot, keeps the value
    // the caller placed there); no memory writes, no other
    // register change. See the register entry. The a10_zero
    // variant (a10 := 0) is NOT the registered assumption: it
    // exists only as the stub-influence sensitivity bound the
    // runner uses when a measured quantity must be checked
    // for manufacture by the stub's a10 handling.
    let register_stub = |core: &mut Core| {
        if a10 {
            core.register_call_stub(
                call_target,
                Box::new(move |_c, args| {
                    Some(if a10_zero {
                        0
                    } else {
                        args.first().copied().unwrap_or(0)
                    })
                }),
            );
        }
    };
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
        if stub_scope_period {
            register_stub(&mut core);
        }
        let plog0 = core.call_log.len();
        let (pstatus, _prv, pins, _pc, _pfp, _pfa) = ik::call(&mut core, PROCESS, &[CTX], 5_000_000);
        let process_stub_calls = core.call_log[plog0..]
            .iter()
            .filter(|r| r.stubbed && r.target == call_target)
            .count();
        if stub_scope_period {
            core.call_stubs.remove(&call_target);
        }
        let data_before = capture(&mut core, DATA_BASE, DATA_LEN);
        let log0 = core.store_log.as_ref().unwrap().len();
        let clog0 = core.call_log.len();
        let a8_0 = core.a8_execs;
        let a9_0 = core.a9_execs;
        register_stub(&mut core);
        core.prof_hist = Some(HashMap::new());
        let (status, rv, ins, _cyc, fp, fa) = ik::call(&mut core, export, &args, 250_000);
        let (fault_kind, fault_mnemonic, fault_message) = match &core.last_fault {
            Some(f) if status == "fault" => (
                f.kind.to_string(),
                f.mnemonic.clone().unwrap_or_default(),
                f.message.clone(),
            ),
            _ => (String::new(), String::new(), String::new()),
        };
        let prof = core.prof_hist.take().unwrap_or_default();
        if a10 {
            core.call_stubs.remove(&call_target);
        }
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
        let stub_calls: Vec<String> = core.call_log[clog0..]
            .iter()
            .filter(|r| r.stubbed && r.target == call_target)
            .map(|r| {
                format!(
                    "{{\"from\":{},\"args\":{},\"returnValue\":{}}}",
                    r.from,
                    jarr(&r.args),
                    opt(r.return_value)
                )
            })
            .collect();
        let regs = core.logical_registers();
        let stores: Vec<(u32, u32, u32, u32)> = core.store_log.as_ref().unwrap()[log0..].to_vec();
        let wb = capture(&mut core, WORKBUF, WB_LEN);
        let hdr = capture(&mut core, HEADER, HDR_LEN);
        let stack = capture(&mut core, STACKWIN, STACKWIN_LEN);
        let data_after = capture(&mut core, DATA_BASE, DATA_LEN);
        let mut data_diff = String::from("[");
        let mut dfirst = true;
        for (i, (x, y)) in data_before.iter().zip(data_after.iter()).enumerate() {
            if x != y {
                if !dfirst {
                    data_diff.push(',');
                }
                dfirst = false;
                data_diff.push_str(&format!("[{},{}]", DATA_BASE + (i * 4) as u32, y));
            }
        }
        data_diff.push(']');
        if p > 0 {
            out.push(',');
        }
        out.push_str(&format!(
            "{{\"period\":{},\"processStatus\":\"{}\",\"processInstructions\":{},\"processStubCalls\":{},\"exportStatus\":\"{}\",\"exportReturnValue\":{},\"exportInstructions\":{},\"exportFaultPc\":{},\"exportFaultAddr\":{},\"exportFaultKind\":\"{}\",\"exportFaultMnemonic\":\"{}\",\"exportFaultMessage\":\"{}\",\"a8Execs\":{},\"a9Execs\":{},\"stubCalls\":[{}],\"regs\":{},\"storeCount\":{},\"stores\":[",
            p,
            pstatus,
            pins,
            process_stub_calls,
            status,
            opt(rv),
            ins,
            opt(fp),
            opt(fa),
            fault_kind.replace('\\', "\\\\").replace('"', "\\\""),
            fault_mnemonic.replace('\\', "\\\\").replace('"', "\\\""),
            fault_message.replace('\\', "\\\\").replace('"', "\\\""),
            core.a8_execs - a8_0,
            core.a9_execs - a9_0,
            stub_calls.join(","),
            jarr(&regs),
            stores.len(),
        ));
        for (i, (pc, addr, size, val)) in stores.iter().enumerate() {
            if i > 0 {
                out.push(',');
            }
            out.push_str(&format!("[{},{},{},{}]", pc, addr, size, val));
        }
        out.push_str(&format!(
            "],\"prof\":{},\"wb\":{},\"hdr\":{},\"stackwin\":{},\"dataDiff\":{}}}",
            prof_json,
            jarr(&wb),
            jarr(&hdr),
            jarr(&stack),
            data_diff,
        ));
    }
    out.push_str("]}");
    out
}

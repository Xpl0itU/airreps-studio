//! xtensa-rs — Rust port of the TS Xtensa DSP0 core
//! (emulator/xtensa.ts), Task IA. The TS core is the semantics of
//! record; this binary exists to be differentially proven against
//! it (see parity/ and RESULTS-IA.md) and, once admitted, to serve
//! as the audio-loop harness's fast execution backend.
//!
//! Modes:
//!   drives     --segment F --assumptions SPEC   run the pinned
//!              firmware drives (drive.ts recipe) and print the
//!              outcome record + full-state digests as JSON.
//!   decode     --segment F --assumptions SPEC   linear-sweep
//!              decode of the segment's XIP view, one line per
//!              instruction (decoder differential input).
//!   bench-boot --segment F --reps N             time N
//!              assumption-track boots (boot call only).
//!
//! SPEC: "off" | "default" | comma list of k=v overrides on the
//! defaults (densR8, densR9, maddnS, divnS, macTieLdinc,
//! feVendor, traceHook).

mod assumptions;
mod digest;
mod drives;
mod ik;
mod im;
mod r#in;
mod io;
mod ip;
mod iq;
mod iy;
mod xtensa;

use assumptions::{Assumptions, DensExtension, MaddnFormula};
use std::time::Instant;
use xtensa::Core;

fn parse_assumptions(spec: &str) -> Result<Option<Assumptions>, String> {
    if spec == "off" {
        return Ok(None);
    }
    let mut a = Assumptions::default();
    if spec == "default" || spec == "on" {
        return Ok(Some(a));
    }
    for part in spec.split(',') {
        let (k, v) = part
            .split_once('=')
            .ok_or_else(|| format!("bad assumptions term '{}'", part))?;
        match k {
            "densR8" => a.dens_r8 = DensExtension::parse(v).ok_or_else(|| format!("bad densR8 '{}'", v))?,
            "densR9" => a.dens_r9 = DensExtension::parse(v).ok_or_else(|| format!("bad densR9 '{}'", v))?,
            "maddnS" => a.maddn_s = MaddnFormula::parse(v).ok_or_else(|| format!("bad maddnS '{}'", v))?,
            "divnS" => a.divn_s = parse_bool(v)?,
            "macTieLdinc" => a.mac_tie_ldinc = parse_bool(v)?,
            "feVendor" => a.fe_vendor = parse_bool(v)?,
            "traceHook" => a.trace_hook = parse_bool(v)?,
            _ => return Err(format!("unknown assumptions key '{}'", k)),
        }
    }
    Ok(Some(a))
}

fn parse_bool(v: &str) -> Result<bool, String> {
    match v {
        "true" => Ok(true),
        "false" => Ok(false),
        _ => Err(format!("bad boolean '{}'", v)),
    }
}

fn assumptions_json(a: &Option<Assumptions>) -> String {
    match a {
        None => "null".to_string(),
        Some(a) => format!(
            "{{\"densR8\":\"{}\",\"densR9\":\"{}\",\"maddnS\":\"{}\",\"divnS\":{},\"macTieLdinc\":{},\"feVendor\":{},\"traceHook\":{}}}",
            a.dens_r8.name(),
            a.dens_r9.name(),
            a.maddn_s.name(),
            a.divn_s,
            a.mac_tie_ldinc,
            a.fe_vendor,
            a.trace_hook
        ),
    }
}

fn opt_u32(v: Option<u32>) -> String {
    match v {
        None => "null".to_string(),
        Some(x) => x.to_string(),
    }
}

fn opt_str(v: &Option<String>) -> String {
    match v {
        None => "null".to_string(),
        Some(s) => format!("\"{}\"", s),
    }
}

fn outcome_json(o: &drives::DriveOutcome) -> String {
    format!(
        "{{\"status\":\"{}\",\"returnValue\":{},\"instructions\":{},\"cycles\":{},\"faultPc\":{},\"faultAddr\":{},\"faultMnemonic\":{}}}",
        o.status,
        opt_u32(o.return_value),
        o.instructions,
        o.cycles,
        opt_u32(o.fault_pc),
        opt_u32(o.fault_addr),
        opt_str(&o.fault_mnemonic)
    )
}

fn arg(args: &[String], name: &str) -> Result<String, String> {
    args.windows(2)
        .find(|w| w[0] == name)
        .map(|w| w[1].clone())
        .ok_or_else(|| format!("missing {}", name))
}

fn main() {
    let args: Vec<String> = std::env::args().skip(1).collect();
    if let Err(e) = run(&args) {
        eprintln!("xtensa-rs: {}", e);
        std::process::exit(1);
    }
}

fn run(args: &[String]) -> Result<(), String> {
    let mode = args.first().ok_or("usage: xtensa-rs <drives|decode|bench-boot|prof> ...")?;
    let segment_path = arg(args, "--segment")?;
    let segment = std::fs::read(&segment_path).map_err(|e| format!("read {}: {}", segment_path, e))?;
    match mode.as_str() {
        "drives" => {
            let spec = arg(args, "--assumptions")?;
            let assumptions = parse_assumptions(&spec)?;
            let d = drives::run_firmware_drives(&segment, assumptions);
            let c = &d.assumption_exec_counts;
            println!(
                "{{\"assumptions\":{},\"assumptionExecCounts\":{{\"densR8\":{},\"densR9\":{},\"maddnS\":{},\"divnS\":{},\"macTieLdinc\":{},\"feVendor\":{},\"traceHook\":{}}},\"boot\":{},\"ancInit\":{},\"streamInit\":{},\"peqHandler\":{},\"ancGainHandler\":{},\"processEntry\":{},\"digestA\":\"{}\",\"digestB\":\"{}\"}}",
                assumptions_json(&assumptions),
                c.dens_r8,
                c.dens_r9,
                c.maddn_s,
                c.divn_s,
                c.mac_tie_ldinc,
                c.fe_vendor,
                c.trace_hook,
                outcome_json(&d.boot),
                outcome_json(&d.anc_init),
                {
                    let mut s = outcome_json(&d.stream_init.base);
                    s.insert_str(s.len() - 1, &format!(",\"workBufferGuard\":{}", d.stream_init.work_buffer_guard));
                    s
                },
                outcome_json(&d.peq_handler),
                outcome_json(&d.anc_gain_handler),
                outcome_json(&d.process_entry),
                d.digest_a,
                d.digest_b
            );
            Ok(())
        }
        "prof" => {
            // trace-prof (Task ID): the pinned drive recipe with
            // per-PC histograms per drive window + call-target
            // counts, written as JSON to --out.
            let spec = arg(args, "--assumptions")?;
            let out_path = arg(args, "--out")?;
            let assumptions = parse_assumptions(&spec)?;
            let (d, prof) = drives::run_drives_prof(&segment, assumptions);
            let windows_json = |path: &str,
                                windows: &[(String, std::collections::HashMap<u32, [u64; 2]>)],
                                window_calls: &[(String, std::collections::BTreeMap<u32, [u64; 2]>)]|
             -> Result<String, String> {
                if windows.len() != window_calls.len() {
                    return Err("prof: window/calls length mismatch".into());
                }
                let mut parts = Vec::new();
                for ((label, hist), (clabel, calls)) in windows.iter().zip(window_calls.iter()) {
                    if label != clabel {
                        return Err(format!("prof: window label {} != calls label {}", label, clabel));
                    }
                    let mut pcs: Vec<(&u32, &[u64; 2])> = hist.iter().collect();
                    pcs.sort_by_key(|(a, _)| **a);
                    let ti: u64 = pcs.iter().map(|(_, v)| v[0]).sum();
                    let tc: u64 = pcs.iter().map(|(_, v)| v[1]).sum();
                    let mut body = String::new();
                    for (i, (a, v)) in pcs.iter().enumerate() {
                        if i > 0 {
                            body.push(',');
                        }
                        body.push_str(&format!("\"0x{:x}\": [{},{}]", a, v[0], v[1]));
                    }
                    let mut cbody = String::new();
                    for (i, (a, v)) in calls.iter().enumerate() {
                        if i > 0 {
                            cbody.push(',');
                        }
                        cbody.push_str(&format!("\"0x{:x}\": [{},{}]", a, v[0], v[1]));
                    }
                    parts.push(format!(
                        "{{\"path\":\"{}\",\"label\":\"{}\",\"instructions\":{},\"cycles\":{},\"pcs\":{{{}}},\"calls\":{{{}}}}}",
                        path, label, ti, tc, body, cbody
                    ));
                }
                Ok(parts.join(","))
            };
            let targets_json = |m: &std::collections::BTreeMap<u32, u64>| -> String {
                m.iter()
                    .map(|(a, n)| format!("\"0x{:x}\":{}", a, n))
                    .collect::<Vec<_>>()
                    .join(",")
            };
            let out = format!(
                "{{\"assumptions\":{},\"drives\":{{\"boot\":{},\"ancInit\":{},\"streamInit\":{},\"peqHandler\":{},\"ancGainHandler\":{},\"processEntry\":{}}},\"windows\":[{},{}],\"callTargets\":{{\"A\":{{{}}},\"B\":{{{}}}}}}}",
                assumptions_json(&assumptions),
                outcome_json(&d.boot),
                outcome_json(&d.anc_init),
                outcome_json(&d.stream_init.base),
                outcome_json(&d.peq_handler),
                outcome_json(&d.anc_gain_handler),
                outcome_json(&d.process_entry),
                windows_json("A", &prof.windows_a, &prof.window_calls_a)?,
                windows_json("B", &prof.windows_b, &prof.window_calls_b)?,
                targets_json(&prof.call_targets_a),
                targets_json(&prof.call_targets_b)
            );
            std::fs::write(&out_path, out).map_err(|e| format!("write {}: {}", out_path, e))?;
            Ok(())
        }
        "decode" => {
            let spec = arg(args, "--assumptions")?;
            let assumptions = parse_assumptions(&spec)?;
            let mut core = Core::new(416_000_000, assumptions);
            core.load_segment(&segment);
            let base = 0x0801_4000u32;
            let end = base + segment.len() as u32;
            let mut addr = base;
            let mut out = String::new();
            while addr < end {
                match core.decode_at(addr) {
                    Ok(ins) => {
                        out.push_str(&format!(
                            "{:08x} {} {:08x} {} {} {} {} {} {:08x} {:08x} {}\n",
                            ins.addr,
                            ins.size,
                            ins.raw,
                            ins.name(),
                            ins.r,
                            ins.s,
                            ins.t,
                            ins.imm,
                            ins.target,
                            ins.literal_address,
                            ins.sr
                        ));
                        addr = addr.wrapping_add(ins.size);
                    }
                    Err(f) => {
                        let a = f.addr.map(|x| x.to_string()).unwrap_or_else(|| "none".to_string());
                        out.push_str(&format!("FAULT {:08x} {} {}\n", addr, f.kind, a));
                        break;
                    }
                }
            }
            print!("{}", out);
            Ok(())
        }
        "debug-calllog" => {
            let spec = arg(args, "--assumptions")?;
            let assumptions = parse_assumptions(&spec)?;
            let mut core = Core::new(416_000_000, assumptions);
            core.load_segment(&segment);
            core.boot(3_000_000);
            let mut out = String::new();
            for r in &core.call_log {
                let args: Vec<String> = r.args.iter().map(|a| a.to_string()).collect();
                out.push_str(&format!(
                    "{:x} {:x} [{}] {} {}\n",
                    r.target,
                    r.from,
                    args.join(","),
                    r.return_value.map(|v| v.to_string()).unwrap_or_else(|| "-".to_string()),
                    r.stubbed as u8
                ));
            }
            print!("{}", out);
            Ok(())
        }
        "debug-stages" => {
            let spec = arg(args, "--assumptions")?;
            let assumptions = parse_assumptions(&spec)?;
            let mut core = Core::new(416_000_000, assumptions);
            core.load_segment(&segment);
            let stages: Vec<(&str, Box<dyn Fn(&mut Core)>)> = vec![
                ("boot", Box::new(|c: &mut Core| { c.boot(3_000_000); })),
                ("ancInit", Box::new(|c: &mut Core| {
                    c.call_live(0x0806_5130, &[], &xtensa::RunOptions { max_instructions: Some(2_000_000), ..Default::default() });
                })),
                ("peq", Box::new(|c: &mut Core| {
                    let desc = 0x0456_2000u32;
                    for i in (0..64).step_by(4) { c.mem_write(desc + i, 4, 0).unwrap(); }
                    c.mem_write(desc, 4, 0x0457_3000).unwrap();
                    c.mem_write(desc + 4, 2, 0xe401).unwrap();
                    c.mem_write(desc + 6, 1, 3).unwrap();
                    c.mem_write(desc + 7, 1, 0).unwrap();
                    c.mem_write(desc + 12, 1, 1).unwrap();
                    c.mem_write(desc + 13, 1, 2).unwrap();
                    c.call_live(0x0804_4068, &[desc], &xtensa::RunOptions { max_instructions: Some(5_000_000), ..Default::default() });
                })),
                ("gain", Box::new(|c: &mut Core| {
                    let gainblk = 0x0457_3000u32;
                    for i in (0..12).step_by(4) { c.mem_write(gainblk + i, 4, 0).unwrap(); }
                    c.call_live(0x0805_d18c, &[(0x0d33 << 16) | 0x063f, gainblk], &xtensa::RunOptions { max_instructions: Some(2_000_000), ..Default::default() });
                })),
                ("process", Box::new(|c: &mut Core| {
                    let ctx = 0x0456_2800u32;
                    for i in (0..256).step_by(4) { c.mem_write(ctx + i, 4, 0).unwrap(); }
                    c.mem_write(ctx + 76, 4, 0x0457_0000).unwrap();
                    c.mem_write(ctx + 80, 4, 0x0457_1000).unwrap();
                    c.mem_write(ctx + 84, 4, 0x0457_2000).unwrap();
                    c.mem_write(ctx + 126, 2, 0).unwrap();
                    c.call_live(0x0806_7608, &[ctx], &xtensa::RunOptions { max_instructions: Some(5_000_000), ..Default::default() });
                })),
            ];
            for (label, f) in stages {
                f(&mut core);
                for (name, hex) in digest::core_digest_sections(&core) {
                    if name != "full" {
                        println!("{} {} {}", label, name, hex);
                    }
                }
            }
            Ok(())
        }
        "debug-sections" => {
            let spec = arg(args, "--assumptions")?;
            let assumptions = parse_assumptions(&spec)?;
            let (_, _, _, core_a) = drives::stream_path(&segment, assumptions, false);
            let (_, _, _, core_b) = drives::handler_path(&segment, assumptions, false);
            for (label, core) in [("A", &core_a), ("B", &core_b)] {
                for (name, hex) in digest::core_digest_sections(core) {
                    println!("{} {} {}", label, name, hex);
                }
            }
            Ok(())
        }
        "debug-state" => {
            let spec = arg(args, "--assumptions")?;
            let assumptions = parse_assumptions(&spec)?;
            let (_, _, _, core_a) = drives::stream_path(&segment, assumptions, false);
            let (_, _, _, core_b) = drives::handler_path(&segment, assumptions, false);
            for (label, core) in [("A", &core_a), ("B", &core_b)] {
                let m = &core.memory;
                println!(
                    "{} pages={} callLog={} tlbLog={} extRegLog={} extRegs={} mmioLog={} firstTouch={} timerStore={} audioStore={} cStore={} winOvf={} winUnd={} halted={:?} waiti={:?}",
                    label,
                    m.page_indices().count(),
                    core.call_log.len(),
                    core.tlb_write_log.len(),
                    core.external_reg_log.len(),
                    core.external_regs.len(),
                    m.mmio_log.len(),
                    m.mmio_first_touch_order.len(),
                    m.timer_store.len(),
                    m.audio_store.len(),
                    m.c_store.len(),
                    core.window_overflows,
                    core.window_underflows,
                    core.halted,
                    core.waiti_level
                );
            }
            Ok(())
        }
        "bench-boot" => {
            let reps: u32 = arg(args, "--reps")
                .map_err(|_| "missing --reps".to_string())?
                .parse()
                .map_err(|_| "bad --reps".to_string())?;
            let mut total_ins = 0u64;
            let mut elapsed = 0f64;
            for _ in 0..reps {
                let mut core = Core::new(416_000_000, Some(Assumptions::default()));
                core.load_segment(&segment);
                let t0 = Instant::now();
                let r = core.boot(3_000_000);
                elapsed += t0.elapsed().as_secs_f64();
                total_ins += r.instructions;
            }
            println!(
                "{{\"reps\":{},\"instructions\":{},\"bootSeconds\":{:.4},\"minsnPerSec\":{:.3}}}",
                reps,
                total_ins,
                elapsed,
                (total_ins as f64 / elapsed) / 1.0e6
            );
            Ok(())
        }
        "decode-range" => {
            // Tooling only (Task IM): targeted decode from an exact
            // address — the linear-sweep `decode` mode desyncs across
            // literal pools/data. Default drives are untouched.
            let spec = arg(args, "--assumptions")?;
            let assumptions = parse_assumptions(&spec)?;
            let from: u32 = u32::from_str_radix(arg(args, "--from")?.trim_start_matches("0x"), 16)
                .map_err(|_| "bad --from".to_string())?;
            let count: usize = arg(args, "--count")
                .map_err(|_| "missing --count".to_string())?
                .parse()
                .map_err(|_| "bad --count".to_string())?;
            let mut core = Core::new(416_000_000, assumptions);
            core.load_segment(&segment);
            let mut addr = from;
            for _ in 0..count {
                match core.decode_at(addr) {
                    Ok(ins) => {
                        // Resolve the literal's contents for l32r so
                        // references can be followed statically.
                        let lit = if ins.name() == "l32r" {
                            core.mem_read(ins.literal_address, 4)
                                .map(|v| format!(" ; =0x{:08x}", v))
                                .unwrap_or_default()
                        } else {
                            String::new()
                        };
                        println!(
                            "{:08x} {} {:08x} {} {} {} {} {} {:08x} {:08x} {}{}",
                            ins.addr, ins.size, ins.raw, ins.name(), ins.r, ins.s, ins.t,
                            ins.imm, ins.target, ins.literal_address, ins.sr, lit
                        );
                        addr = addr.wrapping_add(ins.size);
                    }
                    Err(f) => {
                        println!("FAULT {:08x} {} {:?}", addr, f.kind, f.addr);
                        break;
                    }
                }
            }
            Ok(())
        }
        "im-process" => {
            // Task IM: process-entry periods on the genuine
            // stream-open state (core-A recipe) or the constructed
            // state (IK recipe), with an optional return-trap
            // override for the call-frame identification control.
            let fe_name = arg(args, "--fe")?;
            let fe = if fe_name == "identity" {
                None
            } else {
                Some(
                    assumptions::FeSemantics::parse(&fe_name)
                        .ok_or_else(|| format!("bad --fe '{}'", fe_name))?,
                )
            };
            let probe_path = arg(args, "--probe")?;
            let probe_text = std::fs::read_to_string(&probe_path)
                .map_err(|e| format!("read {}: {}", probe_path, e))?;
            let probe = ik::read_probe(&probe_text)?;
            let periods: usize = arg(args, "--periods")
                .map_err(|_| "missing --periods".to_string())?
                .parse()
                .map_err(|_| "bad --periods".to_string())?;
            let silence = args.iter().any(|a| a == "--silence");
            let variant = arg(args, "--variant")?;
            let trap = match args.windows(2).find(|w| w[0] == "--trap") {
                Some(w) => Some(
                    u32::from_str_radix(w[1].trim_start_matches("0x"), 16)
                        .map_err(|_| "bad --trap".to_string())?,
                ),
                None => None,
            };
            println!("{}", im::run_im(&segment, fe, &probe, periods, silence, &variant, trap));
            Ok(())
        }
        "ik-process" => {
            // Task IK: process-entry periods under A5 identity or
            // one A7 candidate override. Raw facts only; the gates
            // are evaluated by dsp-emu/audio-loop/run-ik.ts.
            let fe_name = arg(args, "--fe")?;
            let fe = if fe_name == "identity" {
                None
            } else {
                Some(
                    assumptions::FeSemantics::parse(&fe_name)
                        .ok_or_else(|| format!("bad --fe '{}'", fe_name))?,
                )
            };
            let probe_path = arg(args, "--probe")?;
            let probe_text = std::fs::read_to_string(&probe_path)
                .map_err(|e| format!("read {}: {}", probe_path, e))?;
            let probe = ik::read_probe(&probe_text)?;
            let periods: usize = arg(args, "--periods")
                .map_err(|_| "missing --periods".to_string())?
                .parse()
                .map_err(|_| "bad --periods".to_string())?;
            let silence = args.iter().any(|a| a == "--silence");
            println!("{}", ik::run_process(&segment, fe, &probe, periods, silence));
            Ok(())
        }
        "in-static" => {
            // Task IN: static characterisation of the seven
            // stream exports + the gain-apply fn on the genuine
            // stream-open core. Raw facts only.
            println!("{}", r#in::run_static(&segment));
            Ok(())
        }
        "in-drive" => {
            // Task IN: drive one export with one argument
            // pattern on the genuine stream-open state.
            let fe_name = arg(args, "--fe")?;
            let fe = if fe_name == "identity" {
                None
            } else {
                Some(
                    assumptions::FeSemantics::parse(&fe_name)
                        .ok_or_else(|| format!("bad --fe '{}'", fe_name))?,
                )
            };
            let probe_path = arg(args, "--probe")?;
            let probe_text = std::fs::read_to_string(&probe_path)
                .map_err(|e| format!("read {}: {}", probe_path, e))?;
            let probe = ik::read_probe(&probe_text)?;
            let periods: usize = arg(args, "--periods")
                .map_err(|_| "missing --periods".to_string())?
                .parse()
                .map_err(|_| "bad --periods".to_string())?;
            let silence = args.iter().any(|a| a == "--silence");
            let export_idx: usize = arg(args, "--export")
                .map_err(|_| "missing --export".to_string())?
                .parse()
                .map_err(|_| "bad --export".to_string())?;
            let pattern = arg(args, "--pattern")?;
            println!(
                "{}",
                r#in::run_drive(&segment, fe, &probe, periods, silence, export_idx, &pattern)
            );
            Ok(())
        }
        "io-item1" => {
            // Task IO Item 1: the missing code at 0x046B6968 —
            // built-image dumps and loader-cluster sweeps. Raw
            // facts only.
            println!("{}", io::run_item1(&segment));
            Ok(())
        }
        "io-resume" => {
            // Task IO Item 1 resume experiment: second library_load
            // call on the genuine state. Raw facts only.
            println!("{}", io::run_resume(&segment));
            Ok(())
        }
        "io-drive" => {
            // Task IO Item 2: export[2] on the genuine stream-open
            // state under A5 identity or one A8 candidate override
            // for the kernel word 0x00842F. Raw facts only; the
            // gates are evaluated by dsp-emu/audio-loop/run-io.ts.
            let a8_name = arg(args, "--a8")?;
            let a8 = if a8_name == "identity" {
                None
            } else {
                Some(
                    assumptions::A8Semantics::parse(&a8_name)
                        .ok_or_else(|| format!("bad --a8 '{}'", a8_name))?,
                )
            };
            let probe_path = arg(args, "--probe")?;
            let probe_text = std::fs::read_to_string(&probe_path)
                .map_err(|e| format!("read {}: {}", probe_path, e))?;
            let probe = ik::read_probe(&probe_text)?;
            let periods: usize = arg(args, "--periods")
                .map_err(|_| "missing --periods".to_string())?
                .parse()
                .map_err(|_| "bad --periods".to_string())?;
            let silence = args.iter().any(|a| a == "--silence");
            println!("{}", io::run_drive(&segment, a8, &probe, periods, silence));
            Ok(())
        }
        "ip-census" => {
            // Task IP Part 1: the vendor wall census on the
            // genuine stream-open state. Raw facts only; the
            // branch decision is made by run-ip.ts.
            let probe_path = arg(args, "--probe")?;
            let probe_text = std::fs::read_to_string(&probe_path)
                .map_err(|e| format!("read {}: {}", probe_path, e))?;
            let probe = ik::read_probe(&probe_text)?;
            println!("{}", ip::run_census(&segment, &probe));
            Ok(())
        }
        "ip-drive" => {
            // Task IP Part 2: export[2] under one A8 override
            // (word 1) and one A9 override (word 2), the period
            // stopped at the Item-1 call site. Raw facts only;
            // the gates are evaluated by run-ip.ts.
            let a8_name = arg(args, "--a8")?;
            let a8 = if a8_name == "identity" {
                None
            } else {
                Some(
                    assumptions::A8Semantics::parse(&a8_name)
                        .ok_or_else(|| format!("bad --a8 '{}'", a8_name))?,
                )
            };
            let a9_name = arg(args, "--a9")?;
            let a9 = if a9_name == "identity" {
                None
            } else {
                Some(
                    assumptions::A9Semantics::parse(&a9_name)
                        .ok_or_else(|| format!("bad --a9 '{}'", a9_name))?,
                )
            };
            let probe_path = arg(args, "--probe")?;
            let probe_text = std::fs::read_to_string(&probe_path)
                .map_err(|e| format!("read {}: {}", probe_path, e))?;
            let probe = ik::read_probe(&probe_text)?;
            let periods: usize = arg(args, "--periods")
                .map_err(|_| "missing --periods".to_string())?
                .parse()
                .map_err(|_| "bad --periods".to_string())?;
            let silence = args.iter().any(|a| a == "--silence");
            println!("{}", ip::run_drive(&segment, a8, a9, &probe, periods, silence));
            Ok(())
        }
        "iq-drive" => {
            // Task IQ Part 2: ip-drive's recipe plus per-period
            // captures of the work-buffer / header / stack-slot
            // regions. Raw facts only; the coupling criterion is
            // evaluated by run-iq.ts.
            let a8_name = arg(args, "--a8")?;
            let a8 = if a8_name == "identity" {
                None
            } else {
                Some(
                    assumptions::A8Semantics::parse(&a8_name)
                        .ok_or_else(|| format!("bad --a8 '{}'", a8_name))?,
                )
            };
            let a9_name = arg(args, "--a9")?;
            let a9 = if a9_name == "identity" {
                None
            } else {
                Some(
                    assumptions::A9Semantics::parse(&a9_name)
                        .ok_or_else(|| format!("bad --a9 '{}'", a9_name))?,
                )
            };
            let probe_path = arg(args, "--probe")?;
            let probe_text = std::fs::read_to_string(&probe_path)
                .map_err(|e| format!("read {}: {}", probe_path, e))?;
            let probe = ik::read_probe(&probe_text)?;
            let periods: usize = arg(args, "--periods")
                .map_err(|_| "missing --periods".to_string())?
                .parse()
                .map_err(|_| "bad --periods".to_string())?;
            let silence = args.iter().any(|a| a == "--silence");
            println!("{}", iq::run_drive(&segment, a8, a9, &probe, periods, silence));
            Ok(())
        }
        "iy-drive" => {
            // Task IY: iq-drive's recipe with the Item-1 call
            // stubbed under assumption A10 (registered in
            // dsp-emu/docs/assumption-track.md), so export[2]'s
            // post-call remainder executes for the first time.
            // Raw facts only; the gates are evaluated by
            // dsp-emu/audio-loop/run-iy.ts.
            let a8_name = arg(args, "--a8")?;
            let a8 = if a8_name == "identity" {
                None
            } else {
                Some(
                    assumptions::A8Semantics::parse(&a8_name)
                        .ok_or_else(|| format!("bad --a8 '{}'", a8_name))?,
                )
            };
            let a9_name = arg(args, "--a9")?;
            let a9 = if a9_name == "identity" {
                None
            } else {
                Some(
                    assumptions::A9Semantics::parse(&a9_name)
                        .ok_or_else(|| format!("bad --a9 '{}'", a9_name))?,
                )
            };
            let fe_name = arg(args, "--fe")?;
            let fe = if fe_name == "identity" || fe_name == "none" {
                None
            } else {
                Some(
                    assumptions::FeSemantics::parse(&fe_name)
                        .ok_or_else(|| format!("bad --fe '{}'", fe_name))?,
                )
            };
            let a10 = match arg(args, "--a10")?.as_str() {
                "on" => true,
                "off" => false,
                other => return Err(format!("bad --a10 '{}'", other)),
            };
            let a10_zero = match args
                .windows(2)
                .find(|w| w[0] == "--a10-mode")
                .map(|w| w[1].as_str())
            {
                None | Some("arg0") => false,
                Some("zero") => true,
                Some(other) => return Err(format!("bad --a10-mode '{}'", other)),
            };
            let stub_scope_period = match arg(args, "--stub-scope")?.as_str() {
                "export" => false,
                "period" => true,
                other => return Err(format!("bad --stub-scope '{}'", other)),
            };
            let probe_path = arg(args, "--probe")?;
            let probe_text = std::fs::read_to_string(&probe_path)
                .map_err(|e| format!("read {}: {}", probe_path, e))?;
            let probe = ik::read_probe(&probe_text)?;
            let periods: usize = arg(args, "--periods")
                .map_err(|_| "missing --periods".to_string())?
                .parse()
                .map_err(|_| "bad --periods".to_string())?;
            let silence = args.iter().any(|a| a == "--silence");
            println!(
                "{}",
                iy::run_drive(&segment, a8, a9, fe, a10, a10_zero, stub_scope_period, &probe, periods, silence)
            );
            Ok(())
        }
        "ik-handlers" => {
            // Task IK: the partial loop (PEQ + ANC-gain handlers).
            println!("{}", ik::run_handlers(&segment));
            Ok(())
        }
        _ => Err(format!("unknown mode '{}'", mode)),
    }
}

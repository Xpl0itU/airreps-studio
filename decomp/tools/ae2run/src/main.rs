//! ae2run — native differential runner daemon.
//!
//! Behaviour-identical port of ae2_probe.semantic_check_vma
//! (see compare.rs / runner.rs / mt.rs). Protocol: JSON lines
//! on stdin, one JSON line per job on stdout.
//!
//! First line (optional): {"init_image_path": "<path to the
//! plaintext flash image>"} — loaded once, reused by all jobs.
//! Job: {"id", "orig": hex, "cand": hex, "addr", "cases",
//! "returns_value", "cap", "lo", "relativize_frame",
//! "saved_push", "cand_sp_shift", "observe_s0", "call_model",
//! "env_advance", "callees", "std_pokes", "entry_regs_addr",
//! "it_arms_orig", "it_arms_cand"} — all but id/orig/cand/addr
//! optional with the Python defaults.
//! Reply: {"id", "verdict", "detail", "elapsed_ms"}.
//!
//! Subcommand `mt-check <vectors.json>` verifies the CPython
//! MT19937 port against golden vectors and exits.

mod compare;
mod cover;
mod formed;
mod mt;
mod probe;
mod runner;

use std::collections::HashSet;
use std::io::{BufRead, BufReader, BufWriter, Write};
use std::time::Instant;

use serde_json::{json, Value};

use compare::{semantic_check, CheckOpts};
use mt::PyRandom;
use runner::{CallModel, CallSpec, RunOpts};

fn hex_decode(s: &str) -> Vec<u8> {
    let b = s.as_bytes();
    let mut out = Vec::with_capacity(b.len() / 2);
    let mut i = 0;
    while i + 1 < b.len() {
        let hi = (b[i] as char).to_digit(16).unwrap_or(0) as u8;
        let lo = (b[i + 1] as char).to_digit(16).unwrap_or(0) as u8;
        out.push((hi << 4) | lo);
        i += 2;
    }
    out
}

fn as_u32(v: &Value) -> u32 {
    v.as_u64().unwrap_or(0) as u32
}

fn parse_call_model(v: &Value) -> Option<CallModel> {
    if v.is_null() {
        return None;
    }
    let mut m = CallModel::default();
    for (k, vals) in v.as_object()? {
        let specs: Vec<CallSpec> = vals
            .as_array()?
            .iter()
            .map(|s| {
                if let Some(n) = s.as_u64() {
                    CallSpec::Ret(n as u32)
                } else {
                    let ret = s.get("ret").map(as_u32).unwrap_or(0);
                    let writes = s
                        .get("writes")
                        .and_then(|w| w.as_array())
                        .map(|arr| {
                            arr.iter()
                                .map(|t| {
                                    let t = t.as_array().unwrap();
                                    (
                                        t[0].as_u64().unwrap() as usize,
                                        as_u32(&t[1]),
                                        hex_decode(t[2].as_str().unwrap()),
                                    )
                                })
                                .collect()
                        })
                        .unwrap_or_default();
                    let abs_writes = s
                        .get("abs_writes")
                        .and_then(|w| w.as_array())
                        .map(|arr| {
                            arr.iter()
                                .map(|t| {
                                    let t = t.as_array().unwrap();
                                    (as_u32(&t[0]), hex_decode(t[1].as_str().unwrap()))
                                })
                                .collect()
                        })
                        .unwrap_or_default();
                    CallSpec::Dict {
                        ret,
                        writes,
                        abs_writes,
                    }
                }
            })
            .collect();
        if k == "indirect" {
            m.indirect = Some(specs);
        } else if let Some(site) = k.strip_prefix("site:") {
            // Task GW (M1): per-callsite entry, keyed by
            // the call instruction's address.
            let addr = u32::from_str_radix(site.trim_start_matches("0x"), 16)
                .unwrap_or(0);
            m.by_site.insert(addr, specs);
        } else {
            let addr = u32::from_str_radix(k.trim_start_matches("0x"), 16).unwrap_or(0);
            m.by_addr.insert(addr, specs);
        }
    }
    Some(m)
}

fn parse_pokes(v: Option<&Value>) -> Vec<(u32, Vec<u8>)> {
    v.and_then(|v| v.as_object())
        .map(|o| {
            o.iter()
                .map(|(k, val)| {
                    (
                        u32::from_str_radix(k.trim_start_matches("0x"), 16)
                            .unwrap_or(0),
                        hex_decode(val.as_str().unwrap_or("")),
                    )
                })
                .collect()
        })
        .unwrap_or_default()
}

/// {"kind":"cover", "code": hex, "addr", "lo"?, "pokes"?,
/// "call_model"?, "cases":[{"regs":[13], "zero_ram",
/// "seed", "scratch": hex | "scratch_seed": int}]} ->
/// {"results":[{"completed", "hits":[sorted]}]}
fn run_cover_job(image: &[u8], job: &Value) -> Value {
    let t0 = Instant::now();
    let code = hex_decode(job["code"].as_str().unwrap_or(""));
    let addr = as_u32(&job["addr"]);
    let opts = cover::CovOpts {
        lo: job.get("lo").and_then(|v| v.as_u64()).map(|x| x as u32),
        pokes: parse_pokes(job.get("pokes")),
        call_model: job.get("call_model").and_then(parse_call_model),
    };
    let mut results = Vec::new();
    if let Some(cases) = job.get("cases").and_then(|v| v.as_array()) {
        // Parse every case up front (Task HF: the runs then
        // execute indexed, optionally in parallel; results
        // are assembled in case order either way). A job
        // carrying any traced case keeps the serial path.
        let mut parsed: Vec<(cover::CovCase, bool)> = Vec::new();
        for c in cases {
            let mut regs = [0u32; 13];
            if let Some(r) = c.get("regs").and_then(|v| v.as_array()) {
                for (i, x) in r.iter().take(13).enumerate() {
                    regs[i] = as_u32(x);
                }
            }
            let zero_ram = c
                .get("zero_ram")
                .and_then(|v| v.as_bool())
                .unwrap_or(false);
            let scratch = if let Some(s) = c.get("scratch").and_then(|v| v.as_str()) {
                let s = hex_decode(s);
                if s.len() > 0x10000 {
                    return json!({
                        "id": job.get("id").cloned().unwrap_or(Value::Null),
                        "error": "Invalid memory write (UC_ERR_WRITE_UNMAPPED)",
                        "elapsed_ms": t0.elapsed().as_secs_f64() * 1000.0,
                    });
                }
                s
            } else if let Some(seed) = c.get("scratch_seed").and_then(|v| v.as_u64()) {
                cover::scratch_from_seed(seed, zero_ram)
            } else {
                vec![0u8; 0x10000]
            };
            let case = cover::CovCase {
                regs,
                scratch,
                seed: c.get("seed").and_then(|v| v.as_u64()).unwrap_or(0) as u32,
                zero_ram,
            };
            let trace = c.get("trace").and_then(|v| v.as_bool()).unwrap_or(false);
            parsed.push((case, trace));
        }
        let any_trace = parsed.iter().any(|(_, t)| *t);
        let runs: Vec<((bool, std::collections::HashSet<u32>), Vec<(u32, u32, u32, u32)>)> =
            if any_trace {
                parsed
                    .iter()
                    .map(|(case, trace)| {
                        if *trace {
                            cover::run_cov_traced(image, &code, addr, case, &opts)
                        } else {
                            (cover::run_cov(image, &code, addr, case, &opts), Vec::new())
                        }
                    })
                    .collect()
            } else {
                crate::mt::run_indexed(parsed.len(), crate::mt::jobs_par(), |i| {
                    (cover::run_cov(image, &code, addr, &parsed[i].0, &opts),
                     Vec::new())
                })
            };
        for (((completed, hits), out), (_, trace)) in runs.into_iter().zip(parsed.iter()) {
            let mut hits: Vec<u32> = hits.into_iter().collect();
            hits.sort_unstable();
            let mut res = json!({"completed": completed, "hits": hits});
            if *trace {
                res["out"] = json!(out
                    .iter()
                    .map(|(a, lr, pc, sp)| json!([a, lr, pc, sp]))
                    .collect::<Vec<_>>());
            }
            results.push(res);
        }
    }
    json!({
        "id": job.get("id").cloned().unwrap_or(Value::Null),
        "results": results,
        "elapsed_ms": t0.elapsed().as_secs_f64() * 1000.0,
    })
}

/// The (orig-side, cand-side) RunOpts a pair-shaped job
/// carries — shared by run_pair_job and run_pair_batch_job.
fn pair_opts(job: &Value) -> (RunOpts, RunOpts) {
    let arms = |key: &str| -> HashSet<u32> {
        job.get(key)
            .and_then(|v| v.as_array())
            .map(|a| a.iter().map(as_u32).collect())
            .unwrap_or_default()
    };
    let base = RunOpts {
        cap: job.get("cap").and_then(|v| v.as_u64()).unwrap_or(40000),
        lo: None,
        call_model: job.get("call_model").and_then(parse_call_model),
        env_advance: None,
        // Task HE: the pair job honours the same "callees"
        // declaration as the semantic job — out-of-span
        // direct call targets of the original are abstracted
        // on BOTH sides (before HE they were abstracted only
        // for the original, so a target falling inside a
        // longer candidate blob executed the candidate's own
        // bytes there: the 0x081ca76c shape). Preserved
        // verbatim when Task HF extracted pair_opts from
        // run_pair_job (Task HH).
        callees: job
            .get("callees")
            .and_then(|v| v.as_array())
            .map(|a| a.iter().map(as_u32).collect())
            .unwrap_or_default(),
        pokes: parse_pokes(job.get("pokes")),
        sp_shift: 0,
        entry_apsr: job
            .get("entry_apsr")
            .and_then(|v| v.as_u64())
            .map(|x| x as u32),
        observe_s0: false,
        // Task HE: likewise the entry-register page (the
        // ENTRY_REGS / entry-LR model), previously dropped
        // by the pair job. Preserved under HF/HH as above.
        entry_regs_addr: job
            .get("entry_regs_addr")
            .and_then(|v| v.as_u64())
            .map(|x| x as u32),
        it_arms: HashSet::new(),
        count: false,
    };
    let mut o_opts = base.clone();
    o_opts.it_arms = arms("it_arms_orig");
    let mut c_opts = base;
    c_opts.it_arms = arms("it_arms_cand");
    // Task GW (M1 fix): a pair job may carry a separate
    // candidate-side call model ("call_model_cand") — the
    // steering layer's per-callsite specs translated to
    // the candidate's own callsite addresses (callsite
    // keys are layout-variant; see ft_formed's
    // _translate_model). Absent = the shared model, as
    // before.
    if let Some(cm) = job.get("call_model_cand") {
        c_opts.call_model = parse_call_model(cm);
    }
    // Task HM item 2: a pair job may carry "cand_sp_shift"
    // — candidate-side frame-base alignment (the std
    // chain's SP_SHIFT model, extended to formed joint
    // cases whose ('S',…) stack-argument pokes are
    // addressed from the unshifted entry SP): the
    // candidate runs with its entry SP raised by the
    // shift so the compiled render's _frame + FRAME_PAD
    // coincides with that entry SP and the pokes land in
    // the frame slots the candidate reads;
    // formed::run_pair normalises the candidate's exit
    // SP back before comparing, exactly as compare.rs
    // does for the semantic job.
    if let Some(s) = job.get("cand_sp_shift").and_then(|v| v.as_i64()) {
        c_opts.sp_shift = s;
    }
    // Task HW: a pair job may carry "lo" — the original's
    // extent floor (the base of the unit extent containing
    // the entry, below the entry itself; ft_formed's
    // UNIT_LO_RECORDS declaration). The runner's span for
    // the original becomes [lo, addr + orig.len()): code
    // the unit reaches below the entry executes from the
    // resident image instead of being abstraction-
    // completed at the span edge (the semantic job's
    // Task DW `lo`, which pair_opts never forwarded).
    // Original side only: the candidate blob is one
    // compiled function placed at the entry and already
    // executes its true extent, so its span stays
    // entry-anchored.
    if let Some(l) = job.get("lo").and_then(|v| v.as_u64()) {
        o_opts.lo = Some(l as u32);
    }
    (o_opts, c_opts)
}

/// {"kind":"pair", "orig": hex, "cand": hex, "addr",
/// "regs":[13], "scratch": hex, "case": int, "cap"?,
/// "pokes"?, "call_model"?, "entry_apsr"?,
/// "frame_relativize"?, "it_arms_orig"?, "it_arms_cand"?}
/// -> {"status", "detail"} (ft_formed.run_case's contract)
fn run_pair_job(image: &[u8], job: &Value) -> Value {
    let t0 = Instant::now();
    let orig = hex_decode(job["orig"].as_str().unwrap_or(""));
    let cand = hex_decode(job["cand"].as_str().unwrap_or(""));
    let addr = as_u32(&job["addr"]);
    let mut regs = [0u32; 13];
    if let Some(r) = job.get("regs").and_then(|v| v.as_array()) {
        for (i, x) in r.iter().take(13).enumerate() {
            regs[i] = as_u32(x);
        }
    }
    let scratch = hex_decode(job["scratch"].as_str().unwrap_or(""));
    if scratch.len() > 0x10000 {
        return json!({
            "id": job.get("id").cloned().unwrap_or(Value::Null),
            "error": "Invalid memory write (UC_ERR_WRITE_UNMAPPED)",
            "elapsed_ms": t0.elapsed().as_secs_f64() * 1000.0,
        });
    }
    let (o_opts, c_opts) = pair_opts(job);
    let frame_relativize = job
        .get("frame_relativize")
        .and_then(|v| v.as_bool())
        .unwrap_or(false);
    let case = job.get("case").and_then(|v| v.as_u64()).unwrap_or(0) as u32;
    // Task OA / PR-P1-W4: the candidate's execution address
    // ("cand_addr", its link VMA when relocated); absent =
    // the entry, as before.
    let cand_addr = job
        .get("cand_addr")
        .and_then(|v| v.as_u64())
        .map(|x| x as u32)
        .unwrap_or(addr);
    // Task IU: opt-in instruction counting ("count": true).
    // Absent/false = the production path, byte-identical.
    if job.get("count").and_then(|v| v.as_bool()).unwrap_or(false) {
        let (res, o_n, c_n) = formed::run_pair_counted(
            image, &orig, &cand, addr, cand_addr, &regs, &scratch, case, &o_opts,
            &c_opts, frame_relativize,
        );
        return json!({
            "id": job.get("id").cloned().unwrap_or(Value::Null),
            "status": res.status,
            "detail": res.detail,
            "o_insns": o_n,
            "c_insns": c_n,
            "elapsed_ms": t0.elapsed().as_secs_f64() * 1000.0,
        });
    }
    let res = formed::run_pair(
        image,
        &orig,
        &cand,
        addr,
        cand_addr,
        &regs,
        &scratch,
        case,
        &o_opts,
        &c_opts,
        frame_relativize,
    );
    json!({
        "id": job.get("id").cloned().unwrap_or(Value::Null),
        "status": res.status,
        "detail": res.detail,
        "elapsed_ms": t0.elapsed().as_secs_f64() * 1000.0,
    })
}

/// {"kind":"pair_batch", ...same shared fields as "pair"
/// (minus regs/scratch/case), "cases":[{"regs":[13],
/// "scratch": hex, "case": int, "pokes"?}, ...]}
/// -> {"results":[{"status","detail"} | {"error": msg}]}
/// Task HF: ft_formed's run_all loop is list-driven — the
/// whole case list crosses the wire once and the cases run
/// indexed (optionally in parallel); per-case results come
/// back in list order, each exactly a "pair" job's result
/// for that case (an oversize scratch is that case's error
/// entry, as run_pair_job's job-level error).
fn run_pair_batch_job(image: &[u8], job: &Value) -> Value {
    let t0 = Instant::now();
    let orig = hex_decode(job["orig"].as_str().unwrap_or(""));
    let cand = hex_decode(job["cand"].as_str().unwrap_or(""));
    let addr = as_u32(&job["addr"]);
    let (o_opts, c_opts) = pair_opts(job);
    let frame_relativize = job
        .get("frame_relativize")
        .and_then(|v| v.as_bool())
        .unwrap_or(false);
    // Task OA / PR-P1-W4: candidate execution address, as
    // in run_pair_job.
    let cand_addr = job
        .get("cand_addr")
        .and_then(|v| v.as_u64())
        .map(|x| x as u32)
        .unwrap_or(addr);
    let empty: Vec<Value> = Vec::new();
    let cases = job.get("cases").and_then(|v| v.as_array()).unwrap_or(&empty);
    // Parse up front: (regs, scratch, case, per-case pokes)
    let mut parsed: Vec<([u32; 13], Vec<u8>, u32, Option<Vec<(u32, Vec<u8>)>>)> =
        Vec::new();
    for c in cases {
        let mut regs = [0u32; 13];
        if let Some(r) = c.get("regs").and_then(|v| v.as_array()) {
            for (i, x) in r.iter().take(13).enumerate() {
                regs[i] = as_u32(x);
            }
        }
        let scratch = hex_decode(c.get("scratch").and_then(|v| v.as_str()).unwrap_or(""));
        let case = c.get("case").and_then(|v| v.as_u64()).unwrap_or(0) as u32;
        let pokes = c.get("pokes").map(|_| parse_pokes(c.get("pokes")));
        parsed.push((regs, scratch, case, pokes));
    }
    // Task IU: opt-in instruction counting ("count": true).
    let count = job.get("count").and_then(|v| v.as_bool()).unwrap_or(false);
    let results = crate::mt::run_indexed(parsed.len(), crate::mt::jobs_par(), |i| {
        let (regs, scratch, case, pokes) = &parsed[i];
        if scratch.len() > 0x10000 {
            return json!({"error": "Invalid memory write (UC_ERR_WRITE_UNMAPPED)"});
        }
        let (oo, co) = match pokes {
            Some(p) => {
                let mut oo = o_opts.clone();
                let mut co = c_opts.clone();
                oo.pokes = p.clone();
                co.pokes = p.clone();
                (oo, co)
            }
            None => (o_opts.clone(), c_opts.clone()),
        };
        if count {
            let (res, o_n, c_n) = formed::run_pair_counted(
                image, &orig, &cand, addr, cand_addr, regs, scratch, *case, &oo, &co,
                frame_relativize,
            );
            return json!({"status": res.status, "detail": res.detail,
                          "o_insns": o_n, "c_insns": c_n});
        }
        let res = formed::run_pair(
            image, &orig, &cand, addr, cand_addr, regs, scratch, *case, &oo, &co,
            frame_relativize,
        );
        json!({"status": res.status, "detail": res.detail})
    });
    json!({
        "id": job.get("id").cloned().unwrap_or(Value::Null),
        "results": results,
        "elapsed_ms": t0.elapsed().as_secs_f64() * 1000.0,
    })
}

fn run_job(image: &[u8], job: &Value) -> Value {
    let t0 = Instant::now();
    let orig = hex_decode(job["orig"].as_str().unwrap_or(""));
    let cand = hex_decode(job["cand"].as_str().unwrap_or(""));
    let addr = as_u32(&job["addr"]);
    let mut base = RunOpts {
        cap: job.get("cap").and_then(|v| v.as_u64()).unwrap_or(40000),
        lo: job.get("lo").and_then(|v| v.as_u64()).map(|x| x as u32),
        call_model: job.get("call_model").and_then(parse_call_model),
        env_advance: job.get("env_advance").and_then(|v| v.as_array()).map(|a| {
            (
                a[0].as_u64().unwrap() as usize,
                as_u32(&a[1]),
                as_u32(&a[2]),
            )
        }),
        callees: job
            .get("callees")
            .and_then(|v| v.as_array())
            .map(|a| a.iter().map(as_u32).collect())
            .unwrap_or_default(),
        pokes: job
            .get("std_pokes")
            .and_then(|v| v.as_object())
            .map(|o| {
                o.iter()
                    .map(|(k, v)| {
                        (
                            u32::from_str_radix(k.trim_start_matches("0x"), 16)
                                .unwrap_or(0),
                            hex_decode(v.as_str().unwrap_or("")),
                        )
                    })
                    .collect()
            })
            .unwrap_or_default(),
        sp_shift: 0,
        entry_apsr: job
            .get("entry_apsr")
            .and_then(|v| v.as_u64())
            .map(|x| x as u32),
        observe_s0: job
            .get("observe_s0")
            .and_then(|v| v.as_bool())
            .unwrap_or(false),
        entry_regs_addr: job
            .get("entry_regs_addr")
            .and_then(|v| v.as_u64())
            .map(|x| x as u32),
        it_arms: HashSet::new(),
        count: false,
    };
    let _ = &mut base;
    let arms = |key: &str| -> HashSet<u32> {
        job.get(key)
            .and_then(|v| v.as_array())
            .map(|a| a.iter().map(as_u32).collect())
            .unwrap_or_default()
    };
    let opts = CheckOpts {
        cases: job.get("cases").and_then(|v| v.as_u64()).unwrap_or(32) as u32,
        returns_value: job
            .get("returns_value")
            .and_then(|v| v.as_bool())
            .unwrap_or(true),
        relativize_frame: job
            .get("relativize_frame")
            .and_then(|v| v.as_bool())
            .unwrap_or(false),
        saved_push: job.get("saved_push").and_then(|v| v.as_array()).map(|a| {
            a.iter().map(|x| x.as_u64().unwrap() as usize).collect()
        }),
        cand_sp_shift: job
            .get("cand_sp_shift")
            .and_then(|v| v.as_i64())
            .unwrap_or(0),
        base,
        it_arms_orig: arms("it_arms_orig"),
        it_arms_cand: arms("it_arms_cand"),
        trace: job.get("trace").and_then(|v| v.as_bool()).unwrap_or(false),
    };
    let res = semantic_check(image, &orig, &cand, addr, &opts);
    let mut resp = json!({
        "id": job.get("id").cloned().unwrap_or(Value::Null),
        "verdict": res.verdict,
        "detail": res.detail,
        "elapsed_ms": t0.elapsed().as_secs_f64() * 1000.0,
    });
    if opts.trace {
        let cases: Vec<Value> = res
            .trace
            .iter()
            .map(|t| {
                json!({
                    "case": t.case,
                    "outcome": t.outcome,
                    "o_regs": t.o_regs.map(|r| r.to_vec()),
                    "c_regs": t.c_regs.map(|r| r.to_vec()),
                    "o_sp": t.o_sp,
                    "c_sp": t.c_sp,
                    "mem_diff_keys": t.mem_diff_keys,
                })
            })
            .collect();
        resp["cases"] = json!(cases);
    }
    resp
}

fn mt_check(path: &str) -> i32 {
    let vec: Value = serde_json::from_str(&std::fs::read_to_string(path).unwrap()).unwrap();
    let mut fails = 0;
    for (name, want) in vec.as_object().unwrap() {
        let want = want.clone();
        let got: Option<Value> = if let Some(seed) = name.strip_prefix("randbytes_seed_") {
            let seed: u64 = seed.parse().unwrap();
            let bytes = PyRandom::seed_int(seed).randbytes(64);
            Some(json!(bytes.iter().map(|b| format!("{b:02x}")).collect::<String>()))
        } else if name == "page_04001000_case3" {
            let bytes = mt::seeded_page(0x0400_1000, 3);
            Some(json!(bytes.iter().map(|b| format!("{b:02x}")).collect::<String>()))
        } else if name == "master_first_randrange" {
            let mut m = PyRandom::seed_int(0x081c_b500);
            Some(json!(m.randrange(1 << 30)))
        } else if name == "case0_scratch_first32" {
            let mut m = PyRandom::seed_int(0x081c_b500);
            let s0 = m.randrange(1 << 30);
            let mut rng = PyRandom::seed_int(s0);
            let bytes: Vec<u8> = (0..32).map(|_| rng.randrange(256) as u8).collect();
            Some(json!(bytes.iter().map(|b| format!("{b:02x}")).collect::<String>()))
        } else if name == "randrange_mixed" {
            let mut rng = PyRandom::seed_int(123_456_789);
            let vals = [
                rng.randrange(4),
                rng.randrange(64),
                rng.randrange(0x800),
                rng.randrange(1 << 32),
                rng.randrange(0x1000),
                rng.randrange(256),
            ];
            Some(json!(vals))
        } else {
            None
        };
        match got {
            Some(g) if g == want => println!("OK   {name}"),
            Some(g) => {
                println!("FAIL {name}: got {g}, want {want}");
                fails += 1;
            }
            None => println!("SKIP {name}"),
        }
    }
    if fails == 0 {
        0
    } else {
        1
    }
}

extern "C" {
    fn malloc_trim(pad: usize) -> std::ffi::c_int;
}

/// Task PY W3: return freed heap pages to the OS at job
/// boundaries (AE2RUN_TRIM_EVERY jobs; default 64, 0 = off).
/// Measured: -12.4 MB RSS after a control session at no
/// measurable CPU cost (P1-W3-RESULTS). glibc malloc_trim
/// only releases free memory at the top of the heap / free
/// mmap chunks; it cannot move live data.
fn maybe_trim() {
    static EVERY: std::sync::OnceLock<u64> = std::sync::OnceLock::new();
    static COUNT: std::sync::atomic::AtomicU64 = std::sync::atomic::AtomicU64::new(0);
    let every = *EVERY.get_or_init(|| {
        std::env::var("AE2RUN_TRIM_EVERY")
            .ok()
            .and_then(|s| s.parse::<u64>().ok())
            .unwrap_or(64)
    });
    if every == 0 {
        return;
    }
    let n = COUNT.fetch_add(1, std::sync::atomic::Ordering::Relaxed) + 1;
    if n % every == 0 {
        // SAFETY: malloc_trim(0) is a glibc allocator call with
        // no pointer arguments and no preconditions beyond a
        // live C allocator (LOCAL FACT: this process links
        // glibc and all allocations go through it); it only
        // releases pages the allocator itself marked free.
        unsafe { malloc_trim(0) };
    }
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() >= 4 && args[1] == "bench" {
        let image = std::fs::read(&args[2]).unwrap();
        let addr: u32 = u32::from_str_radix(args[3].trim_start_matches("0x"), 16).unwrap();
        let off = (addr - runner::FLASH_OF_RAW0) as usize;
        let code = image[off..off + 64].to_vec();
        runner::set_image_tag(&image);
        runner::bench_seeded();
        let regs = [1u32; 13];
        let scratch = vec![0u8; 0x10000];
        let t = std::time::Instant::now();
        for c in 0..50u32 {
            let _ = runner::run_vma(&image, &code, addr, &regs, &scratch, c, c % 4 == 3,
                                    &runner::RunOpts { cap: 40000, ..Default::default() });
        }
        println!("run_vma avg: {:.2} ms", t.elapsed().as_secs_f64() * 1000.0 / 50.0);
        return;
    }
    if args.len() >= 3 && args[1] == "mt-check" {
        std::process::exit(mt_check(&args[2]));
    }
    let stdin = std::io::stdin();
    let mut lines = BufReader::new(stdin.lock()).lines();
    let stdout = std::io::stdout();
    let mut out = BufWriter::new(stdout.lock());
    let mut image: Vec<u8> = Vec::new();
    // optional init line
    let mut pending: Option<String> = None;
    if let Some(Ok(first)) = lines.next() {
        if let Ok(v) = serde_json::from_str::<Value>(&first) {
            if let Some(p) = v.get("init_image_path").and_then(|x| x.as_str()) {
                image = std::fs::read(p).expect("image read failed");
                runner::set_image_tag(&image);
                let resp = json!({"ready": true, "image_bytes": image.len()});
                writeln!(out, "{resp}").unwrap();
                out.flush().unwrap();
            } else {
                pending = Some(first);
            }
        } else {
            pending = Some(first);
        }
    }
    let mut handle = |line: &str, out: &mut BufWriter<std::io::StdoutLock>| {
        if line.trim().is_empty() {
            return;
        }
        let job: Value = match serde_json::from_str(line) {
            Ok(v) => v,
            Err(e) => {
                writeln!(out, "{}", json!({"error": format!("bad json: {e}")})).unwrap();
                out.flush().unwrap();
                return;
            }
        };
        if let Some(p) = job.get("init_image_path").and_then(|x| x.as_str()) {
            image = std::fs::read(p).expect("image read failed");
            runner::set_image_tag(&image);
            writeln!(out, "{}", json!({"ready": true, "image_bytes": image.len()})).unwrap();
            out.flush().unwrap();
            return;
        }
        let resp = match job.get("kind").and_then(|v| v.as_str()) {
            Some("cover") => run_cover_job(&image, &job),
            Some("pair") => run_pair_job(&image, &job),
            Some("pair_batch") => run_pair_batch_job(&image, &job),
            Some("probe") => probe::run_probe_job(&job),
            _ => run_job(&image, &job),
        };
        writeln!(out, "{resp}").unwrap();
        out.flush().unwrap();
        maybe_trim();
    };
    if let Some(first) = pending {
        handle(&first, &mut out);
    }
    for line in lines {
        match line {
            Ok(l) => handle(&l, &mut out),
            Err(_) => break,
        }
    }
}

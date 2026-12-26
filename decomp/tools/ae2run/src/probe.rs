//! probe job (Task HC): a behaviour-identical port of the two
//! Python hot paths inside ae2_probe.probe_fn that GR's profile
//! convicted — the compiler ladder (cprobe.compile_obj /
//! section_bytes / vma_bytes / linked_bytes, subprocess tools
//! run by the daemon, optionally in parallel lanes) and
//! pipeline.semantic_check (the programme model, ported below
//! on the CPython MT streams in mt.rs).
//!
//! The VMA semantic ladder is NOT re-ported: the Python shim
//! (tools/gl/ae2run_probe.py) composes probe_fn's decision tree
//! and calls the existing semantic job (ae2run_client) for it,
//! exactly as GS wired verify_band. Capstone-dependent
//! tripwires (_check_vma_orphans, the FP-hard VFP-mnemonic
//! half) stay in the shim, which runs the real Python checks
//! on the artifacts this job produces and falls back to the
//! Python probe_fn for the record if one fires.
//!
//! Error strings replicate cprobe.run / the cprobe helpers
//! exactly: a nonzero tool exit yields the last line of
//! stderr (or stdout when stderr is empty), or "tool failed".

use std::collections::BTreeMap;
use std::path::{Path, PathBuf};
use std::process::Command;
use std::sync::atomic::{AtomicBool, AtomicUsize, Ordering};
use std::sync::Mutex;

use serde_json::{json, Map, Value};
use unicorn_engine::unicorn_const::{Arch, Mode, Prot};
use unicorn_engine::{RegisterARM, Unicorn};

use crate::mt::PyRandom;
use crate::runner::err_str;

// ---------------------------------------------------------------- tools

/// Runtime = the Python RuntimeError text (caught per-opt by
/// probe_fn); Crash = what Python lets propagate (spawn
/// failure, file IO) — aborts the job, the shim raises.
enum ToolErr {
    Runtime(String),
    Crash(String),
}

fn tool_fail_msg(stderr: &str, stdout: &str) -> String {
    let pick = if stderr.is_empty() { stdout } else { stderr };
    let t = pick.trim();
    if t.is_empty() {
        "tool failed".to_string()
    } else {
        t.lines().last().unwrap_or("tool failed").to_string()
    }
}

/// cprobe.run: raise RuntimeError on nonzero exit.
fn run_tool(argv: &[String]) -> Result<std::process::Output, ToolErr> {
    match Command::new(&argv[0]).args(&argv[1..]).output() {
        Ok(out) => {
            if out.status.success() {
                Ok(out)
            } else {
                Err(ToolErr::Runtime(tool_fail_msg(
                    &String::from_utf8_lossy(&out.stderr),
                    &String::from_utf8_lossy(&out.stdout),
                )))
            }
        }
        Err(e) => Err(ToolErr::Crash(format!("spawn {argv0}: {e}", argv0 = argv[0]))),
    }
}

/// subprocess.run without a status check (nm / readelf in the
/// cprobe helpers): stdout is used whatever the exit code.
fn capture_tool(argv: &[String]) -> Result<std::process::Output, ToolErr> {
    Command::new(&argv[0])
        .args(&argv[1..])
        .output()
        .map_err(|e| ToolErr::Crash(format!("spawn {}: {e}", argv[0])))
}

fn trunc300(s: &str) -> String {
    s.chars().take(300).collect()
}

#[derive(Clone)]
struct Cfg {
    name: String,
    cc: String,
    ld: String,
    objcopy: String,
    nm: String,
    extra: Vec<String>,
}

fn read_file(p: &Path) -> Result<Vec<u8>, ToolErr> {
    std::fs::read(p).map_err(|e| ToolErr::Crash(format!("read {}: {e}", p.display())))
}

fn compile_obj(
    cfg: &Cfg,
    src: &str,
    opt: &str,
    tag: &str,
    flags: &[String],
    build: &Path,
) -> Result<PathBuf, ToolErr> {
    std::fs::create_dir_all(build)
        .map_err(|e| ToolErr::Crash(format!("mkdir {}: {e}", build.display())))?;
    let obj = build.join(format!("{tag}_{}.o", &opt[1..]));
    let mut argv: Vec<String> = vec![cfg.cc.clone()];
    argv.extend(cfg.extra.iter().cloned());
    argv.extend(flags.iter().cloned());
    argv.push(opt.to_string());
    argv.push("-c".to_string());
    argv.push(src.to_string());
    argv.push("-o".to_string());
    argv.push(obj.to_string_lossy().into_owned());
    run_tool(&argv)?;
    Ok(obj)
}

fn readelf_for(cfg: &Cfg) -> Result<String, ToolErr> {
    let nm = &cfg.nm;
    if nm.ends_with("nm") {
        let cand = format!("{}readelf", &nm[..nm.len() - 2]);
        if Path::new(&cand).exists() || which(&cand) {
            return Ok(cand);
        }
    }
    for name in ["llvm-readelf", "arm-none-eabi-readelf"] {
        if which(name) {
            return Ok(name.to_string());
        }
    }
    Err(ToolErr::Runtime(
        "no readelf available for the Task DZ orphan-section tripwire".to_string(),
    ))
}

fn which(prog: &str) -> bool {
    if prog.contains('/') {
        return Path::new(prog).exists();
    }
    match std::env::var_os("PATH") {
        Some(p) => std::env::split_paths(&p).any(|d| d.join(prog).exists()),
        None => false,
    }
}

/// cprobe._check_obj_orphans (nm/readelf text parse; no
/// capstone involved, ported exactly).
fn check_obj_orphans(cfg: &Cfg, obj: &Path, symbol: &str) -> Result<(), ToolErr> {
    let out = capture_tool(&[cfg.nm.clone(), obj.to_string_lossy().into_owned()])?;
    let text = String::from_utf8_lossy(&out.stdout);
    let mut defined: Vec<String> = Vec::new();
    for line in text.lines() {
        let parts: Vec<&str> = line.split_whitespace().collect();
        if parts.len() >= 3 && (parts[parts.len() - 2] == "t" || parts[parts.len() - 2] == "T") {
            let s = parts[parts.len() - 1].to_string();
            if !defined.contains(&s) {
                defined.push(s);
            }
        }
    }
    defined.retain(|s| s != symbol);
    if defined.is_empty() {
        return Ok(());
    }
    let readelf = readelf_for(cfg)?;
    let out = capture_tool(&[
        readelf,
        "-r".to_string(),
        "-W".to_string(),
        obj.to_string_lossy().into_owned(),
    ])?;
    let text = String::from_utf8_lossy(&out.stdout);
    let mut cur: Option<String> = None;
    for line in text.lines() {
        if let Some(cap) = reloc_section(line) {
            cur = Some(cap);
            continue;
        }
        if let Some(c) = &cur {
            if c.ends_with(&format!(".text.{symbol}")) || c == ".rel.text" || c == ".rela.text" {
                let parts: Vec<&str> = line.split_whitespace().collect();
                if parts.len() >= 5 && defined.iter().any(|d| d == parts[4]) {
                    return Err(ToolErr::Runtime(format!(
                        "candidate {symbol} calls into orphan section symbol {} \
                         (out-of-line helper clone dropped by extraction \
                         — Task DZ tripwire)",
                        parts[4]
                    )));
                }
            }
        }
    }
    Ok(())
}

fn reloc_section(line: &str) -> Option<String> {
    let start = line.find("Relocation section '")? + "Relocation section '".len();
    let end = line[start..].find('\'')? + start;
    Some(line[start..end].to_string())
}

fn section_bytes(
    cfg: &Cfg,
    obj: &Path,
    symbol: &str,
    tag: &str,
    build: &Path,
) -> Result<Vec<u8>, ToolErr> {
    let out = build.join(format!("{tag}.bin"));
    run_tool(&[
        cfg.objcopy.clone(),
        "-O".to_string(),
        "binary".to_string(),
        format!("--only-section=.text.{symbol}"),
        obj.to_string_lossy().into_owned(),
        out.to_string_lossy().into_owned(),
    ])?;
    let data = read_file(&out)?;
    if data.is_empty() {
        return Err(ToolErr::Runtime(format!(
            "section .text.{symbol} empty/not found in object"
        )));
    }
    check_obj_orphans(cfg, obj, symbol)?;
    Ok(data)
}

struct Tripwire {
    kind: String, // "vma" | "linked"
    cname: String,
    opt: Option<String>,
    elf: String,
}

fn nm_undefined(cfg: &Cfg, obj: &Path) -> Result<Vec<String>, ToolErr> {
    let out = capture_tool(&[
        cfg.nm.clone(),
        "-u".to_string(),
        obj.to_string_lossy().into_owned(),
    ])?;
    let text = String::from_utf8_lossy(&out.stdout);
    let mut syms = Vec::new();
    for line in text.lines() {
        let parts: Vec<&str> = line.split_whitespace().collect();
        if !parts.is_empty() {
            syms.push(parts[parts.len() - 1].to_string());
        }
    }
    Ok(syms)
}

fn is_ext_sym(sym: &str) -> Option<String> {
    let rest = sym.strip_prefix("ext_")?;
    if rest.len() == 8
        && rest
            .chars()
            .all(|c| c.is_ascii_digit() || ('a'..='f').contains(&c))
    {
        Some(rest.to_string())
    } else {
        None
    }
}

fn link_script(assigns: &[String], symbol: &str, addr: u32) -> String {
    let mut s = assigns.join("\n");
    s.push_str("\nSECTIONS {\n");
    s.push_str(&format!(
        "  .text.{symbol} {addr:#x} : {{ *(.text.{symbol}) }}\n"
    ));
    s.push_str("  /DISCARD/ : { *(.ARM.attributes) *(.comment) *(.note*) }\n}\n");
    s
}

fn write_file(p: &Path, data: &[u8]) -> Result<(), ToolErr> {
    std::fs::write(p, data)
        .map_err(|e| ToolErr::Crash(format!("write {}: {e}", p.display())))
}

fn vma_bytes(
    cfg: &Cfg,
    obj: &Path,
    symbol: &str,
    addr: u32,
    tag: &str,
    build: &Path,
) -> Result<(Vec<u8>, String), ToolErr> {
    let syms = nm_undefined(cfg, obj)?;
    let mut assigns = Vec::new();
    for sym in &syms {
        match is_ext_sym(sym) {
            Some(digits) => assigns.push(format!("{sym} = 0x{digits};")),
            None => {
                return Err(ToolErr::Runtime(format!(
                    "undefined symbol {sym} is not an ext_<addr> binding"
                )))
            }
        }
    }
    let script = build.join(format!("{tag}_vma.ld"));
    write_file(&script, link_script(&assigns, symbol, addr).as_bytes())?;
    let elf = build.join(format!("{tag}_vma.elf"));
    run_tool(&[
        cfg.ld.clone(),
        "-T".to_string(),
        script.to_string_lossy().into_owned(),
        "-o".to_string(),
        elf.to_string_lossy().into_owned(),
        obj.to_string_lossy().into_owned(),
    ])?;
    let out = build.join(format!("{tag}_vma.bin"));
    run_tool(&[
        cfg.objcopy.clone(),
        "-O".to_string(),
        "binary".to_string(),
        format!("--only-section=.text.{symbol}"),
        elf.to_string_lossy().into_owned(),
        out.to_string_lossy().into_owned(),
    ])?;
    let data = read_file(&out)?;
    Ok((data, elf.to_string_lossy().into_owned()))
}

fn linked_bytes(
    cfg: &Cfg,
    obj: &Path,
    symbol: &str,
    addr: u32,
    tag: &str,
    build: &Path,
) -> Result<(Vec<u8>, String), ToolErr> {
    let syms = nm_undefined(cfg, obj)?;
    let mut assigns = Vec::new();
    for sym in &syms {
        if let Some(digits) = is_ext_sym(sym) {
            assigns.push(format!("{sym} = 0x{digits};"));
        } else if *sym == format!("func_{addr:08x}") {
            assigns.push(format!("{sym} = 0x{addr:x};"));
        } else {
            return Err(ToolErr::Runtime(format!(
                "undefined symbol {sym} is not an ext_<addr> binding \
                 or the record's own func_ self-call"
            )));
        }
    }
    let script = build.join(format!("{tag}_lnk.ld"));
    write_file(&script, link_script(&assigns, symbol, addr).as_bytes())?;
    let elf = build.join(format!("{tag}_lnk.elf"));
    run_tool(&[
        cfg.ld.clone(),
        "-T".to_string(),
        script.to_string_lossy().into_owned(),
        "-o".to_string(),
        elf.to_string_lossy().into_owned(),
        obj.to_string_lossy().into_owned(),
    ])?;
    let out = build.join(format!("{tag}_lnk.bin"));
    run_tool(&[
        cfg.objcopy.clone(),
        "-O".to_string(),
        "binary".to_string(),
        format!("--only-section=.text.{symbol}"),
        elf.to_string_lossy().into_owned(),
        out.to_string_lossy().into_owned(),
    ])?;
    let data = read_file(&out)?;
    if data.is_empty() {
        return Err(ToolErr::Runtime(format!(
            "section .text.{symbol} empty after linked build"
        )));
    }
    Ok((data, elf.to_string_lossy().into_owned()))
}

/// cprobe.classify, verbatim.
fn classify(orig: &[u8], cand: &[u8]) -> String {
    if orig == cand {
        return "identical".to_string();
    }
    if orig.len() != cand.len() {
        return format!(
            "length differs (orig {} vs cand {})",
            orig.len(),
            cand.len()
        );
    }
    let n = orig.len();
    let diffs = orig.iter().zip(cand.iter()).filter(|(a, b)| a != b).count();
    if diffs <= (n / 8).max(2) {
        format!("encoding-class ({diffs}/{n} bytes differ)")
    } else {
        format!("structural ({diffs}/{n} bytes differ)")
    }
}

// ---------------------------------------------------------------- pipeline

const SEM_CODE: u32 = 0x1000_0000;
const SEM_STACK: u32 = 0x2000_0000;
const SEM_SCRATCH: u32 = 0x3000_0000;
const SEM_SENTINEL: u32 = 0x0000_FFF0;

struct PipeOut {
    regs: [u32; 13],
    sp: u32,
    mem: Vec<u8>,
}

/// pipeline._run_one's two outcomes: a completed run's
/// observable state, or the (None, error) pair Python
/// returns. Err(ToolErr) = what Python lets propagate out
/// of _run_one (construction / mapping failures).
enum PipeRes {
    Done(PipeOut),
    Failed(String),
}

fn pipe_run_one(code: &[u8], regs: &[u32; 13], scratch: &[u8]) -> Result<PipeRes, ToolErr> {
    if code.len() > 0x10000 {
        return Err(ToolErr::Crash("pipeline code exceeds 64K region".into()));
    }
    let crash = |what: &str, e: &unicorn_engine::unicorn_const::uc_error| {
        ToolErr::Crash(format!("{what}: {}", err_str(e)))
    };
    let mut uc = Unicorn::new(Arch::ARM, Mode::THUMB | Mode::MCLASS)
        .map_err(|e| crash("uc new", &e))?;
    for base in [SEM_CODE, SEM_STACK, SEM_SCRATCH] {
        uc.mem_map(base as u64, 0x10000, Prot::ALL)
            .map_err(|e| crash("mem_map", &e))?;
    }
    let mut padded = code.to_vec();
    padded.resize(0x10000, 0);
    uc.mem_write(SEM_CODE as u64, &padded)
        .map_err(|e| crash("mem_write code", &e))?;
    uc.mem_write(SEM_SCRATCH as u64, scratch)
        .map_err(|e| crash("mem_write scratch", &e))?;
    const REGS: [RegisterARM; 13] = [
        RegisterARM::R0,
        RegisterARM::R1,
        RegisterARM::R2,
        RegisterARM::R3,
        RegisterARM::R4,
        RegisterARM::R5,
        RegisterARM::R6,
        RegisterARM::R7,
        RegisterARM::R8,
        RegisterARM::R9,
        RegisterARM::R10,
        RegisterARM::R11,
        RegisterARM::R12,
    ];
    for (r, v) in REGS.iter().zip(regs.iter()) {
        uc.reg_write(*r, *v as u64).map_err(|e| crash("reg_write", &e))?;
    }
    uc.reg_write(RegisterARM::SP, (SEM_STACK + 0x8000) as u64)
        .map_err(|e| crash("reg_write sp", &e))?;
    uc.reg_write(RegisterARM::LR, (SEM_SENTINEL | 1) as u64)
        .map_err(|e| crash("reg_write lr", &e))?;
    if let Err(e) = uc.emu_start((SEM_CODE | 1) as u64, SEM_SENTINEL as u64, 0, 20000) {
        return Ok(PipeRes::Failed(format!("fault: {}", err_str(&e))));
    }
    let pc = uc.reg_read(RegisterARM::PC).map_err(|e| crash("reg_read pc", &e))? as u32;
    if pc != SEM_SENTINEL {
        return Ok(PipeRes::Failed(
            "did not return (instruction cap or wild branch)".to_string(),
        ));
    }
    let mut regs_out = [0u32; 13];
    for (i, r) in REGS.iter().enumerate() {
        regs_out[i] = uc.reg_read(*r).map_err(|e| crash("reg_read", &e))? as u32;
    }
    let sp = uc.reg_read(RegisterARM::SP).map_err(|e| crash("reg_read sp", &e))? as u32;
    let mut mem = uc
        .mem_read_as_vec(SEM_SCRATCH as u64, 0x10000)
        .map_err(|e| crash("mem_read scratch", &e))?;
    let stack_hi = uc
        .mem_read_as_vec((SEM_STACK + 0x4000) as u64, 0x4000)
        .map_err(|e| crash("mem_read stack", &e))?;
    mem.extend_from_slice(&stack_hi);
    Ok(PipeRes::Done(PipeOut { regs: regs_out, sp, mem }))
}

/// pipeline.semantic_check, verbatim (case generation on
/// the CPython MT stream seeded with the address).
fn pipe_semantic_check(
    orig: &[u8],
    cand: &[u8],
    addr: u32,
    cases: u32,
) -> Result<(String, String), ToolErr> {
    let mut rng = PyRandom::seed_int(addr as u64);
    let mut compared: u32 = 0;
    let mut skipped: u32 = 0;
    for case in 0..cases {
        let mut scratch = vec![0u8; 0x10000];
        for b in scratch.iter_mut().take(4096) {
            *b = rng.randrange(256) as u8;
        }
        let family = case % 3;
        let mut regs = [0u32; 13];
        if family == 0 {
            for r in regs.iter_mut() {
                *r = rng.randrange(256) as u32;
            }
        } else if family == 1 {
            let mut offs: Vec<u32> = (0..4).map(|_| rng.randrange(0x40) as u32 * 4).collect();
            offs.sort_unstable();
            for (i, o) in offs.iter().enumerate() {
                regs[i] = SEM_SCRATCH + 0x100 + o;
            }
            for r in regs.iter_mut().skip(4) {
                *r = rng.randrange(256) as u32;
            }
        } else {
            for r in regs.iter_mut() {
                match rng.randrange(4) {
                    0 => *r = rng.randrange(64) as u32,
                    1 => *r = SEM_SCRATCH + rng.randrange(0x800) as u32 * 4,
                    2 => *r = rng.randrange(1 << 32) as u32,
                    _ => *r = SEM_SCRATCH + rng.randrange(0x1000) as u32,
                }
            }
        }
        let o = match pipe_run_one(orig, &regs, &scratch)? {
            PipeRes::Failed(_) => {
                skipped += 1;
                continue;
            }
            PipeRes::Done(x) => x,
        };
        let c = match pipe_run_one(cand, &regs, &scratch)? {
            PipeRes::Failed(e) => {
                return Ok((
                    "INCONCLUSIVE".to_string(),
                    format!("candidate {e} where original completed (case {case})"),
                ));
            }
            PipeRes::Done(x) => x,
        };
        compared += 1;
        if o.regs != c.regs || o.sp != c.sp || o.mem != c.mem {
            let diffs: Vec<usize> = (0..13).filter(|&i| o.regs[i] != c.regs[i]).collect();
            let why = if !diffs.is_empty() {
                format!("r{} differs", diffs[0])
            } else if o.sp != c.sp {
                "sp differs".to_string()
            } else {
                "memory writes differ".to_string()
            };
            return Ok((
                "FAIL".to_string(),
                format!(
                    "case {case}: {why} (orig r0=0x{:08X} cand r0=0x{:08X})",
                    o.regs[0], c.regs[0]
                ),
            ));
        }
    }
    if compared < 6 {
        return Ok((
            "INCONCLUSIVE".to_string(),
            format!(
                "only {compared} comparable cases completed ({skipped} skipped: \
                 original faults / no return on synthetic inputs)"
            ),
        ));
    }
    Ok((
        "PASS".to_string(),
        format!(
            "{compared} seeded input cases ({skipped} skipped): \
             registers + memory writes identical"
        ),
    ))
}

// ---------------------------------------------------------------- ladder

struct LadderCtx {
    src: String,
    symbol: String,
    leaf: bool,
    addr: u32,
    orig: Vec<u8>,
    flags: Vec<String>,
    build: PathBuf,
}

struct TaskOut {
    ci: usize,
    opt: String,
    entry: Value,
    cand: Option<Vec<u8>>,
    tripwire: Option<Tripwire>,
}

fn ladder_task(ctx: &LadderCtx, cfg: &Cfg, opt: &str) -> Result<TaskOut, ToolErr> {
    let tag = format!("{}_{}", ctx.symbol, cfg.name);
    let entry = |e: Value, cand: Option<Vec<u8>>, tw: Option<Tripwire>| TaskOut {
        ci: 0,
        opt: opt.to_string(),
        entry: e,
        cand,
        tripwire: tw,
    };
    let obj = match compile_obj(cfg, &ctx.src, opt, &tag, &ctx.flags, &ctx.build) {
        Ok(o) => o,
        Err(ToolErr::Runtime(m)) => {
            return Ok(entry(json!({"error": trunc300(&m)}), None, None))
        }
        Err(c) => return Err(c),
    };
    let etag = format!("{tag}_{}", &opt[1..]);
    let got: Result<(Vec<u8>, Option<Tripwire>), ToolErr> = if ctx.leaf {
        section_bytes(cfg, &obj, &ctx.symbol, &etag, &ctx.build).map(|d| (d, None))
    } else {
        vma_bytes(cfg, &obj, &ctx.symbol, ctx.addr, &etag, &ctx.build).map(|(d, elf)| {
            (
                d,
                Some(Tripwire {
                    kind: "vma".to_string(),
                    cname: cfg.name.clone(),
                    opt: Some(opt.to_string()),
                    elf,
                }),
            )
        })
    };
    match got {
        Ok((cand, tw)) => {
            let e = json!({
                "byte_compare": if cand == ctx.orig { "PASS" } else { "FAIL" },
                "cand_len": cand.len(),
                "class": classify(&ctx.orig, &cand),
            });
            Ok(entry(e, Some(cand), tw))
        }
        Err(ToolErr::Runtime(m)) => Ok(entry(json!({"error": trunc300(&m)}), None, None)),
        Err(c) => Err(c),
    }
}

fn hex_encode(b: &[u8]) -> String {
    let mut s = String::with_capacity(b.len() * 2);
    for x in b {
        s.push_str(&format!("{x:02x}"));
    }
    s
}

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

fn as_str_list(v: &Value) -> Vec<String> {
    v.as_array()
        .map(|a| {
            a.iter()
                .filter_map(|x| x.as_str().map(|s| s.to_string()))
                .collect()
        })
        .unwrap_or_default()
}

/// The probe job: ladder (+ GH linked build, FP nm-half
/// check, pipeline check) for one record. The shim
/// composes the semantic decision tree around this.
pub fn run_probe_job(job: &Value) -> Value {
    let t0 = std::time::Instant::now();
    let id = job.get("id").cloned().unwrap_or(Value::Null);
    match probe_inner(job) {
        Ok(mut v) => {
            v["id"] = id;
            v["elapsed_ms"] = json!(t0.elapsed().as_secs_f64() * 1000.0);
            v
        }
        Err(ToolErr::Runtime(m)) | Err(ToolErr::Crash(m)) => json!({
            "id": id, "error": m,
            "elapsed_ms": t0.elapsed().as_secs_f64() * 1000.0,
        }),
    }
}

fn probe_inner(job: &Value) -> Result<Value, ToolErr> {
    let fnj = job.get("fn").cloned().unwrap_or(Value::Null);
    let addr_s = fnj.get("address").and_then(|v| v.as_str()).unwrap_or("0x0");
    let addr = u32::from_str_radix(addr_s.trim_start_matches("0x"), 16).unwrap_or(0);
    let symbol = fnj.get("symbol").and_then(|v| v.as_str()).unwrap_or("").to_string();
    let leaf = fnj.get("leaf").and_then(|v| v.as_bool()).unwrap_or(true);
    let rv = fnj
        .get("returns_value")
        .and_then(|v| v.as_bool())
        .unwrap_or(true);
    let src = fnj.get("source").and_then(|v| v.as_str()).unwrap_or("").to_string();
    let orig = hex_decode(job.get("orig").and_then(|v| v.as_str()).unwrap_or(""));
    let cases = job.get("cases").and_then(|v| v.as_u64()).unwrap_or(32) as u32;
    let fp_declared = job
        .get("fp_declared")
        .and_then(|v| v.as_bool())
        .unwrap_or(false);
    let build = PathBuf::from(
        job.get("build_dir").and_then(|v| v.as_str()).unwrap_or(""),
    );
    let flags = if fp_declared {
        as_str_list(&job["fp_cpu_flags"])
    } else {
        as_str_list(&job["cpu_flags"])
    };
    let opt_levels = as_str_list(&job["opt_levels"]);
    let mut cfgs: Vec<Cfg> = Vec::new();
    if let Some(arr) = job.get("compilers").and_then(|v| v.as_array()) {
        for c in arr {
            cfgs.push(Cfg {
                name: c.get("name").and_then(|v| v.as_str()).unwrap_or("").to_string(),
                cc: c.get("cc").and_then(|v| v.as_str()).unwrap_or("").to_string(),
                ld: c.get("ld").and_then(|v| v.as_str()).unwrap_or("").to_string(),
                objcopy: c
                    .get("objcopy")
                    .and_then(|v| v.as_str())
                    .unwrap_or("")
                    .to_string(),
                nm: c.get("nm").and_then(|v| v.as_str()).unwrap_or("").to_string(),
                extra: as_str_list(&c["extra"]),
            });
        }
    }
    let ctx = LadderCtx {
        src,
        symbol: symbol.clone(),
        leaf,
        addr,
        orig: orig.clone(),
        flags,
        build: build.clone(),
    };
    // ---- ladder: one task per (compiler, opt) ----
    let mut tasks: Vec<(usize, usize)> = Vec::new(); // (cfg idx, opt idx)
    let mut skipped: Vec<(usize, String)> = Vec::new();
    for (ci, cfg) in cfgs.iter().enumerate() {
        if cfg.cc != "clang" && !Path::new(&cfg.cc).exists() {
            skipped.push((ci, format!("compiler not found: {}", cfg.cc)));
            continue;
        }
        for oi in 0..opt_levels.len() {
            tasks.push((ci, oi));
        }
    }
    let par = job
        .get("ladder_par")
        .and_then(|v| v.as_u64())
        .unwrap_or(1)
        .clamp(1, 8) as usize;
    let results: Mutex<Vec<TaskOut>> = Mutex::new(Vec::new());
    let crash: Mutex<Option<String>> = Mutex::new(None);
    let next = AtomicUsize::new(0);
    let stop = AtomicBool::new(false);
    let lanes = if par <= 1 || tasks.len() <= 1 {
        1
    } else {
        par.min(tasks.len())
    };
    std::thread::scope(|s| {
        for _ in 0..lanes {
            s.spawn(|| loop {
                if stop.load(Ordering::Relaxed) {
                    return;
                }
                let ti = next.fetch_add(1, Ordering::Relaxed);
                if ti >= tasks.len() {
                    return;
                }
                let (ci, oi) = tasks[ti];
                match ladder_task(&ctx, &cfgs[ci], &opt_levels[oi]) {
                    Ok(mut out) => {
                        out.ci = ci;
                        results.lock().unwrap().push(out);
                    }
                    Err(ToolErr::Runtime(m)) | Err(ToolErr::Crash(m)) => {
                        // ladder_task converts per-opt
                        // Runtime errors itself; anything
                        // reaching here aborts the job.
                        *crash.lock().unwrap() = Some(m);
                        stop.store(true, Ordering::Relaxed);
                        return;
                    }
                }
            });
        }
    });
    if let Some(m) = crash.lock().unwrap().take() {
        return Err(ToolErr::Crash(m));
    }
    let mut outs = results.into_inner().unwrap();
    outs.sort_by_key(|o| (o.ci, opt_levels.iter().position(|x| x == &o.opt).unwrap_or(0)));
    // ---- assemble the Python-shaped tables ----
    let mut compilers = Map::new();
    let mut cand_store: BTreeMap<String, BTreeMap<String, Vec<u8>>> = BTreeMap::new();
    let mut tripwires: Vec<Tripwire> = Vec::new();
    for (ci, msg) in &skipped {
        compilers.insert(cfgs[*ci].name.clone(), json!({"error": msg}));
    }
    for out in outs {
        let cname = cfgs[out.ci].name.clone();
        let per = compilers
            .entry(cname.clone())
            .or_insert_with(|| Value::Object(Map::new()));
        per.as_object_mut()
            .unwrap()
            .insert(out.opt.clone(), out.entry);
        if let Some(cand) = out.cand {
            cand_store
                .entry(cname)
                .or_default()
                .insert(out.opt, cand);
        }
        if let Some(tw) = out.tripwire {
            tripwires.push(tw);
        }
    }
    // compiler order in the reply follows the job's order
    let mut compilers_ord = Map::new();
    for cfg in &cfgs {
        if let Some(v) = compilers.remove(&cfg.name) {
            compilers_ord.insert(cfg.name.clone(), v);
        }
    }
    // ---- Task FQ FP-hard nm half (the capstone mnemonic
    // half stays with the shim; the cand bytes stay in the
    // store either way, as in Python) ----
    let mut fp_check: Option<Value> = None;
    if fp_declared {
        if let Some(gcc) = cfgs.iter().find(|c| c.name == "gcc13") {
            if cand_store
                .get("gcc13")
                .map(|m| m.contains_key("-Os"))
                .unwrap_or(false)
            {
                let obj = build.join(format!("{symbol}_gcc13_Os.o"));
                let syms = nm_undefined(gcc, &obj)?;
                let bad: Vec<&str> = syms
                    .iter()
                    .filter(|ln| {
                        // verify_dn's regex, re.search over
                        // the nm line's symbol: the check
                        // runs on undefined symbols only.
                        let s = ln.as_str();
                        s.contains("__aeabi_f")
                            || s.contains("__aeabi_d")
                            || s.contains("__aeabi_i2f")
                            || s.contains("__aeabi_ui2f")
                    })
                    .map(|s| s.as_str())
                    .collect();
                if !bad.is_empty() {
                    let bad_fmt = format!(
                        "[{}]",
                        bad.iter()
                            .map(|s| format!("'{s}'"))
                            .collect::<Vec<_>>()
                            .join(", ")
                    );
                    let msg = format!(
                        "FP-hard option void for 0x{addr:08x}: candidate \
                         pulls FP libcalls {bad_fmt}"
                    );
                    if let Some(per) = compilers_ord
                        .get_mut("gcc13")
                        .and_then(|v| v.as_object_mut())
                    {
                        per.insert("-Os".to_string(), json!({"error": trunc300(&msg)}));
                    }
                } else {
                    fp_check = Some(json!({"obj": obj.to_string_lossy()}));
                }
            }
        }
    }
    // ---- byte passes / tier tree ----
    // byte_passes in probe_fn's construction order:
    // compilers in dict order, opts in OPT_LEVELS order
    // (the JSON maps are key-sorted; the list is not).
    let mut byte_passes: Vec<String> = Vec::new();
    for cfg in &cfgs {
        if let Some(per) = compilers_ord
            .get(&cfg.name)
            .and_then(|v| v.as_object())
        {
            for opt in &opt_levels {
                if per
                    .get(opt)
                    .and_then(|v| v.get("byte_compare"))
                    .and_then(|x| x.as_str())
                    == Some("PASS")
                {
                    byte_passes.push(format!("{}@{opt}", cfg.name));
                }
            }
        }
    }
    let mut cand_bytes = Map::new();
    let mut cand_store_json = Map::new();
    for (cname, per) in &cand_store {
        let mut lens = Map::new();
        let mut hexes = Map::new();
        for (opt, b) in per {
            lens.insert(opt.clone(), json!(b.len()));
            hexes.insert(opt.clone(), json!(hex_encode(b)));
        }
        cand_bytes.insert(cname.clone(), Value::Object(lens));
        cand_store_json.insert(cname.clone(), Value::Object(hexes));
    }
    let mut resp = json!({
        "compilers": compilers_ord,
        "cand_bytes": cand_bytes,
        "cand_store": cand_store_json,
        "byte_passes": byte_passes,
        "tripwires": tripwires.iter().map(|t| json!({
            "kind": t.kind, "cname": t.cname, "opt": t.opt, "elf": t.elf,
        })).collect::<Vec<_>>(),
        "fp_check": fp_check,
    });
    if !byte_passes.is_empty() {
        resp["tree"] = json!("byte");
        return Ok(resp);
    }
    // ---- semantic ladder selection (probe_fn order) ----
    let mut cand_pick: Option<(String, Vec<u8>)> = None;
    for cname in ["gcc13", "llvm-et", "gcc15", "clang-sys"] {
        if let Some(b) = cand_store.get(cname).and_then(|m| m.get("-Os")) {
            cand_pick = Some((cname.to_string(), b.clone()));
            resp["semantic_build"] = json!(format!("{cname}@-Os"));
            break;
        }
    }
    let (cand_cname, cand) = match cand_pick {
        Some(x) => x,
        None => {
            resp["tree"] = json!("no_cand");
            return Ok(resp);
        }
    };
    // ---- Task GH linked build for leaf candidates ----
    let mut vcand = cand.clone();
    let mut linked = false;
    if leaf {
        if let Some(cfg) = cfgs.iter().find(|c| c.name == cand_cname) {
            let obj = build.join(format!("{symbol}_{cand_cname}_Os.o"));
            if obj.exists() {
                let undef = nm_undefined(cfg, &obj)?;
                if !undef.is_empty() {
                    let tag = format!("{symbol}_{cand_cname}");
                    match linked_bytes(cfg, &obj, &symbol, addr, &tag, &build) {
                        Ok((data, elf)) => {
                            vcand = data;
                            linked = true;
                            resp["tripwires"]
                                .as_array_mut()
                                .unwrap()
                                .push(json!({
                                    "kind": "linked", "cname": cand_cname,
                                    "opt": null, "elf": elf,
                                }));
                        }
                        Err(ToolErr::Runtime(_)) => {
                            // Python: vcand stays the section
                            // bytes, gh_linked False.
                        }
                        Err(c) => return Err(c),
                    }
                }
            }
        }
    }
    resp["linked_build"] = json!(linked);
    resp["cand_hex"] = json!(hex_encode(&cand));
    resp["vcand_hex"] = json!(hex_encode(&vcand));
    if fp_declared {
        resp["tree"] = json!("fp_vma");
    } else if leaf && rv {
        let (verdict, detail) = pipe_semantic_check(&orig, &cand, addr, cases)?;
        resp["pipeline"] = json!({"verdict": verdict, "detail": detail});
        resp["tree"] = json!("pipeline");
    } else {
        resp["tree"] = json!("direct_vma");
    }
    Ok(resp)
}

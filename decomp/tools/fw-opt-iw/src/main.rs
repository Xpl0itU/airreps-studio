//! fw-opt-iw — Task IW opt-in variant of fw-opt (the IB
//! harness, copied verbatim except the one marked change):
//! with FWOPT_IW_SKIP_UNPLACED_SEG set, records outside the
//! segment build's placed set skip the per-variant segment
//! build (its output is the baseline's by construction).
//! Env unset, this binary is the incumbent fw-opt. The
//! incumbent remains the default; see RESULTS-IW.md.
//!
//! Per record, one iteration is:
//!   1. baseline: the record's shipped source adjudicated
//!      through the formed chain on the ae2run daemon
//!      (fw_opt_driver.py, hm_run's standing configuration)
//!      + a build_segment.py --baseline custom run of the
//!      shipped tree (confinement verdict + build sha);
//!   2. variant: the variant source swapped in for exactly
//!      that one function's file, segment build re-run,
//!      adjudication re-run, shipped source restored and
//!      byte-verified;
//!   3. a keep/discard row per loop spec §4: discard on any
//!      behaviour regression (verdict tier, failures,
//!      coverage) or size regression; keep only when
//!      behaviour holds and size improves (or the tier
//!      improves with no size regression); identical rows
//!      are "no-change".
//!
//! Executed-instruction counts are recorded as null: the
//! chain's entry points (gi_formed.adjudicate_sized, the
//! daemon client) do not expose them. Size is the compiled
//! candidate's .text bytes from the chain's own compile
//! (cprobe section build), the build artefact of record.
//!
//! Fail-closed: any failure (daemon/admission error from
//! the chain, segment-build failure, confinement failure,
//! restore mismatch) aborts the run; the table is still
//! written, marked "complete": false with the error, and
//! the exit code is nonzero. A partial table is never
//! presented as complete.
//!
//! Usage:
//!   fw-opt --repo <fork-rewrite> --job <job.json>
//!          [--self-check] --out <table.json> [--md <table.md>]
//!
//! Job: {"records": [{"address": "0x........",
//!        "build": "gcc13@-Os"            (default),
//!        "variant_source": "<path>"      (optional),
//!        "variant_build": "gcc13@-O2"    (optional)}]}
//! A record with neither variant field is measured at
//! baseline only. --self-check forces every record's
//! variant to be the identity (shipped source, same build)
//! run through the full swap/build/adjudicate path; every
//! delta must be zero and the baseline verdict must equal
//! the ledger standing, or the run exits 2 (gate failed).

mod json;

use json::Json;
use std::collections::BTreeMap;
use std::path::{Path, PathBuf};
use std::process::Command;

struct Cfg {
    repo: PathBuf,
    job: PathBuf,
    self_check: bool,
    out: PathBuf,
    md: Option<PathBuf>,
}

struct Measure {
    verdict: String,
    formed_verdict: String,
    byte_identical: bool,
    comparable: i64,
    failures: i64,
    blocks_total: i64,
    blocks_covered: i64,
    cand_text_bytes: i64,
}

fn tier(verdict: &str) -> i64 {
    match verdict {
        "C-byte" => 4,
        "C-semantic" => 3,
        "coverage-partial" => 2,
        "no-comparable" => 1,
        _ => 0, // FAIL and anything unexpected
    }
}

fn main() {
    let cfg = parse_args();
    let code = match run(&cfg) {
        Ok(code) => code,
        Err(e) => {
            eprintln!("fw-opt: aborted: {e}");
            1
        }
    };
    std::process::exit(code);
}

fn parse_args() -> Cfg {
    let mut repo = std::env::current_dir().unwrap();
    let mut job = None;
    let mut out = None;
    let mut md = None;
    let mut self_check = false;
    let mut a = std::env::args().skip(1);
    while let Some(k) = a.next() {
        match k.as_str() {
            "--repo" => repo = PathBuf::from(a.next().expect("--repo value")),
            "--job" => job = Some(PathBuf::from(a.next().expect("--job value"))),
            "--out" => out = Some(PathBuf::from(a.next().expect("--out value"))),
            "--md" => md = Some(PathBuf::from(a.next().expect("--md value"))),
            "--self-check" => self_check = true,
            other => {
                eprintln!("fw-opt: unknown argument {other}");
                std::process::exit(2);
            }
        }
    }
    Cfg {
        repo,
        job: job.expect("--job is required"),
        self_check,
        out: out.expect("--out is required"),
        md,
    }
}

struct Ctx {
    repo: PathBuf,
    decomp: PathBuf,
    python: String,
    driver: PathBuf,
    ledger: Json,
    modules: Json,
}

impl Ctx {
    fn load(cfg: &Cfg) -> Result<Ctx, String> {
        let repo = cfg
            .repo
            .canonicalize()
            .map_err(|e| format!("repo path: {e}"))?;
        let decomp = repo.join("decomp");
        let ledger = load_json(&decomp.join("ledger.json"))?;
        let modules = load_json(&decomp.join("src/modules.json"))?;
        let python = match std::env::var("FWOPT_PYTHON") {
            Ok(p) => p,
            Err(_) => {
                let venv = repo
                    .parent()
                    .map(|p| {
                        p.join("decomp-tools/venv/bin/python3")
                    })
                    .filter(|p| p.exists());
                match venv {
                    Some(p) => p.to_string_lossy().into_owned(),
                    None => "python3".to_string(),
                }
            }
        };
        Ok(Ctx {
            driver: decomp.join("tools/fw-opt/fw_opt_driver.py"),
            repo,
            decomp,
            python,
            ledger,
            modules,
        })
    }

    fn segment_build(&self) -> Result<(bool, String), String> {
        let o = Command::new("python3")
            .arg(self.decomp.join("tools/build_segment.py"))
            .args(["--model", "865", "--baseline", "custom"])
            .current_dir(&self.repo)
            .output()
            .map_err(|e| format!("build_segment spawn: {e}"))?;
        if !o.status.success() {
            return Err(format!(
                "build_segment failed: {}",
                String::from_utf8_lossy(&o.stderr)
                    .lines()
                    .last()
                    .unwrap_or("")
            ));
        }
        let rep = load_json(
            &self.decomp.join("build/segment/865-custom/report.json"),
        )?;
        let pass = rep
            .get("stock_confinement")
            .and_then(|c| c.get("confinement_pass"))
            .and_then(|v| v.as_bool())
            .ok_or("report.json: no confinement_pass")?;
        let sha = rep
            .get("built_sha256")
            .and_then(|v| v.as_str())
            .ok_or("report.json: no built_sha256")?
            .to_string();
        Ok((pass, sha))
    }

    fn adjudicate(
        &self,
        addr: &str,
        size: i64,
        src_rel: &str,
        build: &str,
        symbol: &str,
    ) -> Result<Measure, String> {
        let o = Command::new(&self.python)
            .arg(&self.driver)
            .args([addr, &size.to_string(), src_rel, build, symbol])
            .output()
            .map_err(|e| format!("driver spawn: {e}"))?;
        if !o.status.success() {
            let err = String::from_utf8_lossy(&o.stderr);
            let tail: Vec<&str> = err.lines().rev().take(4).collect();
            return Err(format!(
                "driver failed for {addr}: {}",
                tail.into_iter().rev().collect::<Vec<_>>().join(" | ")
            ));
        }
        let stdout = String::from_utf8_lossy(&o.stdout);
        let line = stdout
            .lines()
            .rev()
            .find(|l| l.trim_start().starts_with('{'))
            .ok_or("driver emitted no JSON")?;
        let j = json::parse(line).map_err(|e| e.to_string())?;
        let get_i = |k: &str| {
            j.get(k)
                .and_then(|v| v.as_i64())
                .ok_or_else(|| format!("driver JSON missing {k}"))
        };
        Ok(Measure {
            verdict: j
                .get("verdict")
                .and_then(|v| v.as_str())
                .ok_or("driver JSON missing verdict")?
                .to_string(),
            formed_verdict: j
                .get("formed_verdict")
                .and_then(|v| v.as_str())
                .unwrap_or("")
                .to_string(),
            byte_identical: j
                .get("byte_identical")
                .and_then(|v| v.as_bool())
                .unwrap_or(false),
            comparable: get_i("comparable")?,
            failures: get_i("failures")?,
            blocks_total: get_i("blocks_total")?,
            blocks_covered: get_i("blocks_covered")?,
            cand_text_bytes: get_i("cand_text_bytes")?,
        })
    }
}

fn load_json(p: &Path) -> Result<Json, String> {
    let text = std::fs::read_to_string(p)
        .map_err(|e| format!("read {}: {e}", p.display()))?;
    json::parse(&text).map_err(|e| format!("{}: {e}", p.display()))
}

/// The entry definition's symbol: the first
/// `uint32_t <name>(uint32_t a0` whose name carries the
/// record's address suffix (all shipped conversion sources
/// name the entry after its address); falls back to the
/// first such definition at all.
fn entry_symbol(source: &str, addr_hex: &str) -> Option<String> {
    let mut fallback = None;
    for line in source.lines() {
        let t = line.trim_start();
        if let Some(rest) = t.strip_prefix("uint32_t ") {
            let name: String = rest
                .chars()
                .take_while(|c| c.is_ascii_alphanumeric() || *c == '_')
                .collect();
            let after = &rest[name.len()..];
            if after.starts_with("(uint32_t a0") && !name.is_empty() {
                if name.to_lowercase().ends_with(addr_hex) {
                    return Some(name);
                }
                if fallback.is_none() {
                    fallback = Some(name);
                }
            }
        }
    }
    fallback
}

fn measure_json(m: &Measure) -> Json {
    let mut o = BTreeMap::new();
    o.insert("verdict".into(), Json::Str(m.verdict.clone()));
    o.insert(
        "formed_verdict".into(),
        Json::Str(m.formed_verdict.clone()),
    );
    o.insert("byte_identical".into(), Json::Bool(m.byte_identical));
    o.insert("comparable".into(), Json::Int(m.comparable));
    o.insert("failures".into(), Json::Int(m.failures));
    o.insert("blocks_total".into(), Json::Int(m.blocks_total));
    o.insert("blocks_covered".into(), Json::Int(m.blocks_covered));
    o.insert("cand_text_bytes".into(), Json::Int(m.cand_text_bytes));
    o.insert("insns".into(), Json::Null);
    Json::Obj(o)
}

fn decide(base: &Measure, var: &Measure) -> &'static str {
    let size_delta = var.cand_text_bytes - base.cand_text_bytes;
    if tier(&var.verdict) < tier(&base.verdict)
        || var.failures > base.failures
        || var.blocks_covered < base.blocks_covered
    {
        return "discard";
    }
    if size_delta > 0 {
        return "discard";
    }
    if size_delta < 0 || tier(&var.verdict) > tier(&base.verdict) {
        return "keep";
    }
    "no-change"
}

fn run(cfg: &Cfg) -> Result<i32, String> {
    let mut report = BTreeMap::new();
    report.insert("tool".into(), Json::Str("fw-opt".into()));
    report.insert("self_check".into(), Json::Bool(cfg.self_check));
    let mut rows: Vec<Json> = Vec::new();
    let mut swapped_any = false;

    let finish = |report: &mut BTreeMap<String, Json>,
                  rows: &Vec<Json>,
                  complete: bool,
                  error: Option<String>,
                  self_check_pass: Option<bool>|
     -> Result<i32, String> {
        report.insert("rows".into(), Json::Arr(rows.clone()));
        report.insert("complete".into(), Json::Bool(complete));
        if let Some(e) = error {
            report.insert("error".into(), Json::Str(e));
        }
        if let Some(p) = self_check_pass {
            report.insert("self_check_pass".into(), Json::Bool(p));
        }
        let text = json::to_string(&Json::Obj(report.clone()));
        std::fs::write(&cfg.out, format!("{text}\n"))
            .map_err(|e| format!("write {}: {e}", cfg.out.display()))?;
        if let Some(md) = &cfg.md {
            let m = render_md(report, rows);
            std::fs::write(md, m)
                .map_err(|e| format!("write {}: {e}", md.display()))?;
        }
        Ok(if !complete {
            1
        } else if self_check_pass == Some(false) {
            2
        } else {
            0
        })
    };

    macro_rules! abort {
        ($e:expr) => {
            return finish(&mut report, &rows, false, Some($e), None)
        };
    }

    let ctx = match Ctx::load(cfg) {
        Ok(c) => c,
        Err(e) => abort!(e),
    };
    let job = match load_json(&cfg.job) {
        Ok(j) => j,
        Err(e) => abort!(e),
    };
    let records = match job.get("records") {
        Some(Json::Arr(a)) => a.clone(),
        _ => abort!("job has no records array".to_string()),
    };

    // Baseline segment build of the shipped tree (once).
    let (base_conf, base_sha) = match ctx.segment_build() {
        Ok(v) => v,
        Err(e) => abort!(e),
    };
    if !base_conf {
        abort!("baseline segment build fails stock confinement \
                on the shipped tree"
            .to_string());
    }
    let mut seg = BTreeMap::new();
    seg.insert("confinement_pass".into(), Json::Bool(base_conf));
    seg.insert("built_sha256".into(), Json::Str(base_sha.clone()));
    report.insert("segment_baseline".into(), Json::Obj(seg));

    let mut all_zero = true;
    for rec in &records {
        let addr = match rec.get("address").and_then(|v| v.as_str()) {
            Some(a) => a.to_string(),
            None => abort!("job record without address".to_string()),
        };
        let build = rec
            .get("build")
            .and_then(|v| v.as_str())
            .unwrap_or("gcc13@-Os")
            .to_string();
        let lrow = match ctx.ledger.get(&addr) {
            Some(r) => r.clone(),
            None => abort!(format!("{addr} not in the ledger")),
        };
        let size = lrow
            .get("size")
            .and_then(|v| v.as_i64())
            .unwrap_or(0);
        let cc = lrow.get("c_conversion").cloned().unwrap_or(Json::Null);
        let standing = cc
            .get("form")
            .and_then(|v| v.as_str())
            .unwrap_or("")
            .to_string();
        let src_rel = match cc.get("source").and_then(|v| v.as_str()) {
            Some(s) => s.to_string(),
            None => abort!(format!("{addr}: no shipped source in ledger")),
        };
        let src_path = ctx.decomp.join(&src_rel);
        let src_text = match std::fs::read_to_string(&src_path) {
            Ok(t) => t,
            Err(e) => abort!(format!("{addr}: read source: {e}")),
        };
        let addr_hex = addr.trim_start_matches("0x").to_lowercase();
        let symbol = match entry_symbol(&src_text, &addr_hex) {
            Some(s) => s,
            None => abort!(format!(
                "{addr}: no entry definition found in {src_rel}"
            )),
        };
        let placed = ctx
            .modules
            .get("functions")
            .and_then(|f| f.get(&addr))
            .is_some();

        let base = match ctx.adjudicate(&addr, size, &src_rel, &build, &symbol)
        {
            Ok(m) => m,
            Err(e) => abort!(e),
        };
        let standing_match = base.verdict == standing;

        // Variant path: identity under --self-check, else
        // only when the job names a variant.
        let want_variant = cfg.self_check
            || rec.get("variant_source").is_some()
            || rec.get("variant_build").is_some();
        let mut row = BTreeMap::new();
        row.insert("address".into(), Json::Str(addr.clone()));
        row.insert("symbol".into(), Json::Str(symbol.clone()));
        row.insert("standing".into(), Json::Str(standing.clone()));
        row.insert("standing_match".into(), Json::Bool(standing_match));
        row.insert("placed_in_segment_build".into(), Json::Bool(placed));
        row.insert("build".into(), Json::Str(build.clone()));
        row.insert("baseline".into(), measure_json(&base));

        if want_variant {
            let var_build = if cfg.self_check {
                build.clone()
            } else {
                rec.get("variant_build")
                    .and_then(|v| v.as_str())
                    .unwrap_or(&build)
                    .to_string()
            };
            let var_bytes: Vec<u8> = if cfg.self_check
                || rec.get("variant_source").is_none()
            {
                src_text.clone().into_bytes()
            } else {
                let vp = rec
                    .get("variant_source")
                    .and_then(|v| v.as_str())
                    .unwrap();
                match std::fs::read(vp) {
                    Ok(b) => b,
                    Err(e) => abort!(format!("{addr}: read variant: {e}")),
                }
            };
            // Swap in, build + adjudicate, restore (always).
            let orig_bytes = src_text.clone().into_bytes();
            let mut stage_err: Option<String> = None;
            let mut var_measure: Option<Measure> = None;
            let mut var_conf = false;
            let mut var_sha = String::new();
            if let Err(e) = std::fs::write(&src_path, &var_bytes) {
                stage_err = Some(format!("{addr}: swap-in: {e}"));
            } else {
                swapped_any = true;
                // Task IW opt-in: with FWOPT_IW_SKIP_UNPLACED_SEG
                // set, a record outside the segment build's
                // placed set skips the variant segment build —
                // build_segment never reads its source, so the
                // build output is the baseline's by construction
                // (IB §3/§6). The baseline build above and the
                // post-restore final build still run, and the
                // restore is still byte-verified per record.
                // shortcut: placed records still pay the build;
                // upgrade if the placed set ever becomes the
                // common case for iteration jobs.
                let skip_seg = !placed
                    && std::env::var_os("FWOPT_IW_SKIP_UNPLACED_SEG")
                        .is_some();
                if skip_seg {
                    var_conf = base_conf;
                    var_sha = base_sha.clone();
                } else {
                    match ctx.segment_build() {
                        Ok((c, s)) => {
                            var_conf = c;
                            var_sha = s;
                        }
                        Err(e) => stage_err = Some(e),
                    }
                }
                if stage_err.is_none() {
                    if !var_conf {
                        stage_err = Some(format!(
                            "{addr}: variant segment build fails \
                             stock confinement"
                        ));
                    } else {
                        match ctx.adjudicate(
                            &addr, size, &src_rel, &var_build, &symbol,
                        ) {
                            Ok(m) => var_measure = Some(m),
                            Err(e) => stage_err = Some(e),
                        }
                    }
                }
                // Restore + byte-verify, whatever happened.
                if let Err(e) = std::fs::write(&src_path, &orig_bytes) {
                    abort!(format!(
                        "{addr}: RESTORE FAILED: {e} — tree left \
                         with the variant in place"
                    ));
                }
                match std::fs::read(&src_path) {
                    Ok(back) if back == orig_bytes => {}
                    _ => abort!(format!(
                        "{addr}: restore verification failed — \
                         tree not byte-identical to shipped state"
                    )),
                }
            }
            if let Some(e) = stage_err {
                abort!(e);
            }
            let var = var_measure.unwrap();
            let mut delta = BTreeMap::new();
            delta.insert(
                "cand_text_bytes".into(),
                Json::Int(var.cand_text_bytes - base.cand_text_bytes),
            );
            delta.insert(
                "comparable".into(),
                Json::Int(var.comparable - base.comparable),
            );
            delta.insert(
                "failures".into(),
                Json::Int(var.failures - base.failures),
            );
            delta.insert(
                "blocks_covered".into(),
                Json::Int(var.blocks_covered - base.blocks_covered),
            );
            delta.insert("insns".into(), Json::Null);
            let decision = decide(&base, &var);
            if cfg.self_check {
                let zero = var.cand_text_bytes == base.cand_text_bytes
                    && var.comparable == base.comparable
                    && var.failures == base.failures
                    && var.blocks_covered == base.blocks_covered
                    && var.blocks_total == base.blocks_total
                    && var.verdict == base.verdict
                    && var_sha == base_sha
                    && standing_match;
                if !zero {
                    all_zero = false;
                }
                row.insert(
                    "zero_delta".into(),
                    Json::Bool(zero),
                );
            }
            row.insert("variant".into(), measure_json(&var));
            row.insert("delta".into(), Json::Obj(delta));
            row.insert(
                "variant_segment_built_sha256".into(),
                Json::Str(var_sha),
            );
            row.insert("decision".into(), Json::Str(decision.into()));
        }
        rows.push(Json::Obj(row));
    }

    // If anything was swapped, prove the tree is back at
    // the baseline build fingerprint.
    if swapped_any {
        match ctx.segment_build() {
            Ok((conf, sha)) => {
                let restored = conf && sha == base_sha;
                report.insert(
                    "tree_restored".into(),
                    Json::Bool(restored),
                );
                if !restored {
                    abort!(
                        "final segment build does not reproduce \
                         the baseline fingerprint after restore"
                            .to_string()
                    );
                }
            }
            Err(e) => abort!(e),
        }
    }

    let pass = if cfg.self_check { Some(all_zero) } else { None };
    finish(&mut report, &rows, true, None, pass)
}

fn render_md(report: &BTreeMap<String, Json>, rows: &[Json]) -> String {
    let mut s = String::new();
    s.push_str("# fw-opt iteration table\n\n");
    if let Some(e) = report.get("error").and_then(|v| v.as_str()) {
        s.push_str(&format!("**RUN ABORTED (partial table): {e}**\n\n"));
    }
    if report.get("complete").and_then(|v| v.as_bool()) == Some(false) {
        s.push_str("**This table is PARTIAL — the run aborted.**\n\n");
    }
    if let Some(p) = report.get("self_check_pass").and_then(|v| v.as_bool()) {
        s.push_str(&format!(
            "Zero-delta self-check: {}\n\n",
            if p { "PASS" } else { "FAIL" }
        ));
    }
    s.push_str(
        "| address | standing | baseline (verdict, cmp, blocks, bytes) \
         | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |\n\
         |---|---|---|---|---|---|\n",
    );
    for r in rows {
        let g = |k: &str| r.get(k).cloned().unwrap_or(Json::Null);
        let fmt_m = |m: &Json| -> String {
            match m {
                Json::Obj(_) => format!(
                    "{}, {}, {}/{}, {}",
                    m.get("verdict").and_then(|v| v.as_str()).unwrap_or("-"),
                    m.get("comparable").and_then(|v| v.as_i64()).unwrap_or(0),
                    m.get("blocks_covered")
                        .and_then(|v| v.as_i64())
                        .unwrap_or(0),
                    m.get("blocks_total")
                        .and_then(|v| v.as_i64())
                        .unwrap_or(0),
                    m.get("cand_text_bytes")
                        .and_then(|v| v.as_i64())
                        .unwrap_or(0),
                ),
                _ => "—".into(),
            }
        };
        let delta = g("delta")
            .get("cand_text_bytes")
            .and_then(|v| v.as_i64())
            .map(|d| d.to_string())
            .unwrap_or_else(|| "—".into());
        s.push_str(&format!(
            "| {} | {} | {} | {} | {} | {} |\n",
            g("address").as_str().unwrap_or("-"),
            g("standing").as_str().unwrap_or("-"),
            fmt_m(&g("baseline")),
            fmt_m(&g("variant")),
            delta,
            g("decision").as_str().unwrap_or("—"),
        ));
    }
    s.push_str(
        "\nInstruction counts: n/a — the chain's entry points do not \
         expose executed-instruction counts (recorded as null in the \
         JSON table). Size = the compiled candidate's .text bytes \
         (cprobe section build).\n",
    );
    s
}

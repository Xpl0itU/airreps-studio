//! size-ledger — per-function size accounting for the
//! S865 CM4 C conversions (Task IC; HZ ranked plan item 3).
//!
//! For every converted census row (ledger c_conversion form
//! C-byte / C-semantic): the stock span (ledger size, with
//! size corrections applied) vs the bytes our C build
//! actually produces, taken from build artefacts:
//!
//!   * segment-placed evidence — the function is placed by
//!     build_segment.py --baseline custom; its build bytes
//!     are the placed section's size in that build's own
//!     link map. Only the build's byte-PASS manifest subset
//!     (~1,000 functions) is placed.
//!   * candidate-compile evidence — every other row: the
//!     shipped source compiled by the chain's own cprobe
//!     section build (size_compile.py, replicating
//!     fw_opt_driver.py's standalone compile incl. FP_HARD
//!     auto-detection), under the record's own build config
//!     where the record carries one (fw-opt job file, then
//!     the promoting tranche's adjudication payload, then
//!     any payload, then an unambiguous source-header token),
//!     else the chain default gcc13@-Os, flagged as such.
//!
//! The gate is reconciliation: the placed sections parsed
//! from the link map must reproduce the segment build
//! report's own provenance accounting to the byte, class by
//! class, and partition the segment exactly. Any mismatch
//! aborts the run; the table is still written, marked
//! "complete": false with the failing arithmetic named.
//! A row whose compile fails is reported with its error,
//! never a substitute number.
//!
//! Usage:
//!   size-ledger --repo <fork-rewrite> --out <table.json>
//!               [--skip-build]

mod json;

use json::Json;
use std::collections::BTreeMap;
use std::path::{Path, PathBuf};
use std::process::Command;

struct Cfg {
    repo: PathBuf,
    out: PathBuf,
    skip_build: bool,
}

fn main() {
    let cfg = parse_args();
    let code = match run(&cfg) {
        Ok(code) => code,
        Err(e) => {
            eprintln!("size-ledger: aborted: {e}");
            1
        }
    };
    std::process::exit(code);
}

fn parse_args() -> Cfg {
    let mut repo = std::env::current_dir().unwrap();
    let mut out = None;
    let mut skip_build = false;
    let mut a = std::env::args().skip(1);
    while let Some(k) = a.next() {
        match k.as_str() {
            "--repo" => repo = PathBuf::from(a.next().expect("--repo value")),
            "--out" => out = Some(PathBuf::from(a.next().expect("--out value"))),
            "--skip-build" => skip_build = true,
            other => {
                eprintln!("size-ledger: unknown argument {other}");
                std::process::exit(2);
            }
        }
    }
    Cfg {
        repo,
        skip_build,
        out: out.expect("--out is required"),
    }
}

fn load_json(p: &Path) -> Result<Json, String> {
    let text = std::fs::read_to_string(p)
        .map_err(|e| format!("read {}: {e}", p.display()))?;
    json::parse(&text).map_err(|e| format!("{}: {e}", p.display()))
}

fn gi(j: &Json, k: &str) -> i64 {
    j.get(k).and_then(|v| v.as_i64()).unwrap_or(0)
}

fn gs<'a>(j: &'a Json, k: &str) -> &'a str {
    j.get(k).and_then(|v| v.as_str()).unwrap_or("")
}

/// One placed output section from the link map.
struct Section {
    name: String,
    addr: i64,
    size: i64,
}

fn parse_link_map(text: &str) -> Vec<Section> {
    let mut out = Vec::new();
    let mut in_map = false;
    let lines: Vec<&str> = text.lines().collect();
    let mut i = 0;
    while i < lines.len() {
        let l = lines[i];
        if l.starts_with("Linker script and memory map") {
            in_map = true;
            i += 1;
            continue;
        }
        if !in_map || !l.starts_with('.') {
            i += 1;
            continue;
        }
        let toks: Vec<&str> = l.split_whitespace().collect();
        let hex = |s: &str| -> Option<i64> {
            s.strip_prefix("0x")
                .and_then(|h| i64::from_str_radix(h, 16).ok())
        };
        if toks.len() >= 3 {
            if let (Some(a), Some(s)) = (hex(toks[1]), hex(toks[2])) {
                out.push(Section {
                    name: toks[0].to_string(),
                    addr: a,
                    size: s,
                });
                i += 1;
                continue;
            }
        }
        if toks.len() == 1 && i + 1 < lines.len() {
            let t2: Vec<&str> =
                lines[i + 1].split_whitespace().collect();
            if t2.len() >= 2 {
                if let (Some(a), Some(s)) = (hex(t2[0]), hex(t2[1])) {
                    out.push(Section {
                        name: toks[0].to_string(),
                        addr: a,
                        size: s,
                    });
                    i += 2;
                    continue;
                }
            }
        }
        i += 1;
    }
    out
}

/// Section class, mirroring build_segment.py's provenance
/// classes for the custom baseline.
fn classify(name: &str) -> &'static str {
    if name == ".mp_module" {
        "module-c-source"
    } else if name.starts_with(".mp_hook_") {
        "source-hook"
    } else if name.starts_with(".mp_ptr_") {
        "source-pointer"
    } else if name.starts_with(".rodata.") {
        "source-data"
    } else if name.starts_with(".residue.") {
        "residue"
    } else if name.starts_with(".text.") {
        "text"
    } else {
        "other"
    }
}

/// "census span 586 -> adjudicated 596 (Task HT)" -> 586.
fn census_span(cc: &Json) -> Option<i64> {
    let s = gs(cc, "size_correction");
    let rest = s.strip_prefix("census span ")?;
    let num: String =
        rest.chars().take_while(|c| c.is_ascii_digit()).collect();
    num.parse().ok()
}

/// Build-config tokens in a source header:
/// (gcc13|gcc15|clang-sys|llvm-et)@(-O<alnum>+). Returns
/// the distinct set in first-appearance order.
fn header_configs(text: &str) -> Vec<String> {
    let head = &text[..text.len().min(8192)];
    let mut found: Vec<String> = Vec::new();
    for comp in ["gcc13", "gcc15", "clang-sys", "llvm-et"] {
        let pat = format!("{comp}@");
        let mut from = 0;
        while let Some(pos) = head[from..].find(&pat) {
            let at = from + pos + pat.len();
            let opt: String = head[at..]
                .chars()
                .take_while(|c| c.is_ascii_alphanumeric() || *c == '-')
                .collect();
            if opt.starts_with("-O") && opt.len() > 2 {
                let cfg = format!("{comp}@{opt}");
                if !found.contains(&cfg) {
                    found.push(cfg);
                }
            }
            from = at;
        }
    }
    found
}

struct Row {
    addr: String,
    form: String,
    in_census: bool,
    stock_span: i64,
    census_span: Option<i64>,
    source: String,
    by: String,
}

fn run(cfg: &Cfg) -> Result<i32, String> {
    let repo = cfg
        .repo
        .canonicalize()
        .map_err(|e| format!("repo path: {e}"))?;
    let decomp = repo.join("decomp");
    let python = match std::env::var("SIZE_LEDGER_PYTHON") {
        Ok(p) => p,
        Err(_) => {
            let venv = repo
                .parent()
                .map(|p| p.join("decomp-tools/venv/bin/python3"))
                .filter(|p| p.exists());
            match venv {
                Some(p) => p.to_string_lossy().into_owned(),
                None => "python3".to_string(),
            }
        }
    };

    let mut report = BTreeMap::new();
    report.insert("tool".into(), Json::Str("size-ledger".into()));
    let mut rows_json: Vec<Json> = Vec::new();
    let finish = |report: &mut BTreeMap<String, Json>,
                  rows: &Vec<Json>,
                  complete: bool,
                  error: Option<String>|
     -> Result<i32, String> {
        report.insert("rows".into(), Json::Arr(rows.clone()));
        report.insert("complete".into(), Json::Bool(complete));
        if let Some(e) = error {
            report.insert("error".into(), Json::Str(e));
        }
        let text = json::to_string(&Json::Obj(report.clone()));
        std::fs::write(&cfg.out, format!("{text}\n"))
            .map_err(|e| format!("write {}: {e}", cfg.out.display()))?;
        Ok(if complete { 0 } else { 1 })
    };
    macro_rules! abort {
        ($e:expr) => {
            return finish(&mut report, &rows_json, false, Some($e))
        };
    }

    // ---- segment build (fresh, unless --skip-build) --------
    let segdir = decomp.join("build/segment/865-custom");
    if !cfg.skip_build {
        let o = Command::new("python3")
            .arg(decomp.join("tools/build_segment.py"))
            .args(["--model", "865", "--baseline", "custom"])
            .current_dir(&repo)
            .output()
            .map_err(|e| format!("build_segment spawn: {e}"))?;
        if !o.status.success() {
            abort!(format!(
                "build_segment failed: {}",
                String::from_utf8_lossy(&o.stderr)
                    .lines()
                    .last()
                    .unwrap_or("")
            ));
        }
    }
    let seg = match load_json(&segdir.join("report.json")) {
        Ok(j) => j,
        Err(e) => abort!(e),
    };
    if seg
        .get("stock_confinement")
        .and_then(|c| c.get("confinement_pass"))
        .and_then(|v| v.as_bool())
        != Some(true)
    {
        abort!("segment build report: confinement_pass is not true"
            .to_string());
    }
    let map_text = match std::fs::read_to_string(segdir.join("link-map.txt")) {
        Ok(t) => t,
        Err(e) => abort!(format!("read link-map.txt: {e}")),
    };
    let sections = parse_link_map(&map_text);
    let prov = seg
        .get("provenance_bytes")
        .cloned()
        .unwrap_or(Json::Null);
    let seg_len = gi(&seg, "segment_len");
    let promoted_bytes = gi(&seg, "promoted_source_bytes");

    // ---- manifest + placed set ------------------------------
    let modules = match load_json(&decomp.join("src/modules.json")) {
        Ok(j) => j,
        Err(e) => abort!(e),
    };
    let man_fns = modules
        .get("functions")
        .cloned()
        .unwrap_or(Json::Null);
    // symbol -> manifest addresses (a symbol may repeat)
    let mut sym2addr: BTreeMap<String, Vec<String>> = BTreeMap::new();
    if let Json::Obj(m) = &man_fns {
        for (addr, ent) in m {
            let sym = gs(ent, "symbol").to_string();
            sym2addr.entry(sym).or_default().push(addr.clone());
        }
    }

    let mut class_bytes: BTreeMap<String, i64> = BTreeMap::new();
    let mut placed: BTreeMap<String, (String, i64)> = BTreeMap::new();
    let mut native_secs: Vec<(String, i64, i64)> = Vec::new();
    let mut other_secs: Vec<(String, i64)> = Vec::new();
    for s in &sections {
        let cls = classify(&s.name);
        *class_bytes.entry(cls.to_string()).or_insert(0) += s.size;
        match cls {
            "text" => {
                let sym = &s.name[".text.".len()..];
                let hit = sym2addr.get(sym).and_then(|addrs| {
                    addrs.iter().find(|a| {
                        i64::from_str_radix(
                            a.trim_start_matches("0x"),
                            16,
                        )
                        .ok()
                            == Some(s.addr)
                    })
                });
                match hit {
                    Some(a) => {
                        placed.insert(
                            a.clone(),
                            (s.name.clone(), s.size),
                        );
                    }
                    None => native_secs.push((
                        s.name.clone(),
                        s.addr,
                        s.size,
                    )),
                }
            }
            "other" => {
                if s.size != 0 {
                    other_secs.push((s.name.clone(), s.size));
                }
            }
            _ => {}
        }
    }

    // ---- reconciliation (the gate) ---------------------------
    let sum_class = |c: &str| class_bytes.get(c).copied().unwrap_or(0);
    let placed_bytes: i64 = placed.values().map(|(_, s)| *s).sum();
    let native_bytes: i64 = native_secs.iter().map(|(_, _, s)| *s).sum();
    let mut rec = BTreeMap::new();
    let mut rec_ok = true;
    let mut rec_err = String::new();
    let check = |name: &str,
                 got: i64,
                 want: i64,
                 rec: &mut BTreeMap<String, Json>,
                 ok: &mut bool,
                 err: &mut String| {
        rec.insert(name.into(), Json::Int(got));
        rec.insert(format!("{name}_expected"), Json::Int(want));
        if got != want {
            *ok = false;
            *err = format!(
                "reconciliation: {name} = {got}, segment build \
                 report says {want}"
            );
        }
    };
    check(
        "placed_census_bytes",
        placed_bytes,
        gi(&prov, "source"),
        &mut rec,
        &mut rec_ok,
        &mut rec_err,
    );
    check(
        "native_form_bytes",
        native_bytes,
        gi(&prov, "source-native"),
        &mut rec,
        &mut rec_ok,
        &mut rec_err,
    );
    for (cls, key) in [
        ("source-hook", "source-hook"),
        ("source-pointer", "source-pointer"),
        ("source-data", "source-data"),
        ("module-c-source", "module-c-source"),
        ("residue", "residue"),
    ] {
        check(
            &format!("class_{key}"),
            sum_class(cls),
            gi(&prov, key),
            &mut rec,
            &mut rec_ok,
            &mut rec_err,
        );
    }
    let total_secs: i64 = class_bytes.values().sum();
    check(
        "segment_partition_bytes",
        total_secs,
        seg_len,
        &mut rec,
        &mut rec_ok,
        &mut rec_err,
    );
    check(
        "promoted_source_bytes",
        total_secs - sum_class("residue"),
        promoted_bytes,
        &mut rec,
        &mut rec_ok,
        &mut rec_err,
    );
    rec.insert(
        "placed_census_functions".into(),
        Json::Int(placed.len() as i64),
    );
    rec.insert(
        "report_promoted_functions".into(),
        Json::Int(gi(&seg, "promoted_functions")),
    );
    let carve_count = sections
        .iter()
        .filter(|s| {
            matches!(
                classify(&s.name),
                "module-c-source"
                    | "source-hook"
                    | "source-pointer"
                    | "source-data"
            )
        })
        .count() as i64;
    let promoted_want =
        placed.len() as i64 + native_secs.len() as i64 + carve_count;
    if promoted_want != gi(&seg, "promoted_functions") {
        rec_ok = false;
        rec_err = format!(
            "reconciliation: placed census {} + native {} + carve \
             sections != report promoted_functions {}",
            placed.len(),
            native_secs.len(),
            gi(&seg, "promoted_functions")
        );
    }
    if !other_secs.is_empty() {
        rec_ok = false;
        rec_err = format!(
            "reconciliation: unclassified nonzero sections in \
             link map: {other_secs:?}"
        );
    }
    rec.insert("pass".into(), Json::Bool(rec_ok));
    report.insert("reconciliation".into(), Json::Obj(rec));
    let mut segj = BTreeMap::new();
    segj.insert(
        "built_sha256".into(),
        Json::Str(gs(&seg, "built_sha256").to_string()),
    );
    segj.insert("segment_len".into(), Json::Int(seg_len));
    segj.insert(
        "promoted_source_bytes".into(),
        Json::Int(promoted_bytes),
    );
    segj.insert("provenance_bytes".into(), prov.clone());
    segj.insert(
        "fresh_build".into(),
        Json::Bool(!cfg.skip_build),
    );
    report.insert("segment_build".into(), Json::Obj(segj));
    if !rec_ok {
        abort!(rec_err);
    }

    // ---- converted rows --------------------------------------
    let ledger = match load_json(&decomp.join("ledger.json")) {
        Ok(j) => j,
        Err(e) => abort!(e),
    };
    let mut rows: Vec<Row> = Vec::new();
    if let Json::Obj(m) = &ledger {
        for (addr, r) in m {
            let cc = r.get("c_conversion").cloned().unwrap_or(Json::Null);
            let form = gs(&cc, "form").to_string();
            if !form.starts_with("C-") {
                continue;
            }
            rows.push(Row {
                addr: addr.clone(),
                in_census: !form.contains("out-of-census"),
                form,
                stock_span: gi(r, "size"),
                census_span: census_span(&cc),
                source: gs(&cc, "source").to_string(),
                by: gs(&cc, "by").to_string(),
            });
        }
    }
    rows.sort_by(|a, b| a.addr.cmp(&b.addr));

    // ---- build-config resolution ------------------------------
    // (a) fw-opt job files: the record's config as recorded
    // by Task IB.
    let mut job_cfg: BTreeMap<String, String> = BTreeMap::new();
    for f in ["fw-opt-selfcheck.json", "fw-opt-demo.json"] {
        if let Ok(j) = load_json(&decomp.join("cwork").join(f)) {
            if let Some(Json::Arr(recs)) = j.get("records") {
                for r in recs {
                    let a = gs(r, "address").to_string();
                    let b = gs(r, "build").to_string();
                    if !a.is_empty() && !b.is_empty() {
                        job_cfg.entry(a).or_insert(b);
                    }
                }
            }
        }
    }
    // (b)+(c) adjudication payloads: addr -> [(task, build)]
    // over PROMOTE entries carrying probe_semantic_build.
    let mut pay: BTreeMap<String, Vec<(String, String)>> =
        BTreeMap::new();
    let cwork = decomp.join("cwork");
    let mut pay_files: Vec<PathBuf> = Vec::new();
    if let Ok(rd) = std::fs::read_dir(&cwork) {
        for e in rd.flatten() {
            let n = e.file_name().to_string_lossy().into_owned();
            if n.starts_with("adjudication-") && n.ends_with(".json") {
                pay_files.push(e.path());
            }
        }
    }
    pay_files.sort();
    for f in &pay_files {
        let fname = f.file_name().unwrap().to_string_lossy();
        let task = fname
            .trim_start_matches("adjudication-")
            .trim_end_matches(".json")
            .to_string();
        let j = match load_json(f) {
            Ok(j) => j,
            Err(_) => continue,
        };
        let entries = j
            .get("adjudications")
            .cloned()
            .unwrap_or_else(|| j.clone());
        if let Json::Obj(m) = entries {
            for (addr, e) in m {
                let v = gs(&e, "verdict").to_string();
                let b = gs(&e, "probe_semantic_build").to_string();
                if v.starts_with("PROMOTE") && !b.is_empty() {
                    pay.entry(addr).or_default().push((task.clone(), b));
                }
            }
        }
    }

    let resolve_cfg = |row: &Row| -> (String, String) {
        if let Some(b) = job_cfg.get(&row.addr) {
            return (b.clone(), "job-file".into());
        }
        // promoting task: "Task HT" -> adjudication-ht.json
        let task = row
            .by
            .strip_prefix("Task ")
            .map(|t| t.trim().to_lowercase());
        if let Some(t) = &task {
            if let Some(entries) = pay.get(&row.addr) {
                if let Some((_, b)) =
                    entries.iter().find(|(pt, _)| pt == t)
                {
                    return (b.clone(), format!("payload:{t}"));
                }
            }
        }
        if let Some(entries) = pay.get(&row.addr) {
            let mut distinct: Vec<&String> =
                entries.iter().map(|(_, b)| b).collect();
            distinct.sort();
            distinct.dedup();
            if distinct.len() == 1 {
                let t = &entries[0].0;
                return (
                    distinct[0].clone(),
                    format!("payload:{t}"),
                );
            }
        }
        let src_path = decomp.join(&row.source);
        if let Ok(text) = std::fs::read_to_string(&src_path) {
            let cfgs = header_configs(&text);
            if cfgs.len() == 1 {
                return (cfgs[0].clone(), "header".into());
            }
        }
        ("gcc13@-Os".into(), "default".into())
    };

    // ---- candidate compiles -----------------------------------
    let workdir = decomp.join("cwork/build/size-ledger");
    if let Err(e) = std::fs::create_dir_all(&workdir) {
        abort!(format!("mkdir {}: {e}", workdir.display()));
    }
    let mut manifest: Vec<Json> = Vec::new();
    let mut row_cfg: BTreeMap<String, (String, String)> =
        BTreeMap::new();
    for row in &rows {
        if placed.contains_key(&row.addr) {
            continue;
        }
        let (b, src_tag) = resolve_cfg(row);
        row_cfg.insert(row.addr.clone(), (b.clone(), src_tag));
        let mut o = BTreeMap::new();
        o.insert("address".into(), Json::Str(row.addr.clone()));
        o.insert("source".into(), Json::Str(row.source.clone()));
        o.insert("build".into(), Json::Str(b));
        manifest.push(Json::Obj(o));
    }
    let mut compiled: BTreeMap<String, Json> = BTreeMap::new();
    if !manifest.is_empty() {
        let man_path = workdir.join("manifest.json");
        let res_path = workdir.join("results.json");
        let mut mj = BTreeMap::new();
        mj.insert("records".into(), Json::Arr(manifest.clone()));
        if let Err(e) =
            std::fs::write(&man_path, json::to_string(&Json::Obj(mj)))
        {
            abort!(format!("write manifest: {e}"));
        }
        let helper = decomp.join("tools/size-ledger/size_compile.py");
        let o = Command::new(&python)
            .arg(&helper)
            .arg(&man_path)
            .arg(&res_path)
            .arg("3")
            .output()
            .map_err(|e| format!("size_compile spawn: {e}"))?;
        if !o.status.success() {
            abort!(format!(
                "size_compile failed: {}",
                String::from_utf8_lossy(&o.stderr)
                    .lines()
                    .last()
                    .unwrap_or("")
            ));
        }
        let res = match load_json(&res_path) {
            Ok(j) => j,
            Err(e) => abort!(e),
        };
        if let Some(Json::Arr(rs)) = res.get("results") {
            for r in rs {
                compiled
                    .insert(gs(r, "address").to_string(), r.clone());
            }
        }
        if compiled.len() != manifest.len() {
            abort!(format!(
                "size_compile returned {} results for {} manifest \
                 records — partial compile set, refusing to \
                 present it as complete",
                compiled.len(),
                manifest.len()
            ));
        }
    }

    // ---- assemble rows + totals --------------------------------
    let mut tot_stock = 0i64;
    let mut tot_build = 0i64;
    let mut n_grow = 0i64;
    let mut n_shrink = 0i64;
    let mut n_match = 0i64;
    let mut n_err = 0i64;
    let mut by_form: BTreeMap<String, (i64, i64, i64)> =
        BTreeMap::new();
    for row in &rows {
        let mut o = BTreeMap::new();
        o.insert("address".into(), Json::Str(row.addr.clone()));
        o.insert("form".into(), Json::Str(row.form.clone()));
        o.insert("in_census".into(), Json::Bool(row.in_census));
        o.insert("stock_span".into(), Json::Int(row.stock_span));
        if let Some(cs) = row.census_span {
            o.insert("census_span".into(), Json::Int(cs));
        }
        o.insert("source".into(), Json::Str(row.source.clone()));
        let (build_bytes, evidence): (Option<i64>, &str) =
            if let Some((sec, size)) = placed.get(&row.addr) {
                o.insert("section".into(), Json::Str(sec.clone()));
                (Some(*size), "segment-placed")
            } else {
                let (b, tag) = row_cfg
                    .get(&row.addr)
                    .cloned()
                    .unwrap_or_default();
                o.insert("build_config".into(), Json::Str(b));
                o.insert(
                    "build_config_source".into(),
                    Json::Str(tag),
                );
                match compiled.get(&row.addr) {
                    Some(r) => {
                        if let Some(e) = r.get("error") {
                            o.insert("error".into(), e.clone());
                            (None, "candidate-compile")
                        } else {
                            o.insert(
                                "symbol".into(),
                                Json::Str(
                                    gs(r, "symbol").to_string(),
                                ),
                            );
                            (
                                r.get("build_bytes")
                                    .and_then(|v| v.as_i64()),
                                "candidate-compile",
                            )
                        }
                    }
                    None => {
                        o.insert(
                            "error".into(),
                            Json::Str(
                                "no compile result returned"
                                    .into(),
                            ),
                        );
                        (None, "candidate-compile")
                    }
                }
            };
        o.insert("evidence".into(), Json::Str(evidence.into()));
        match build_bytes {
            Some(bb) => {
                o.insert("build_bytes".into(), Json::Int(bb));
                o.insert(
                    "delta".into(),
                    Json::Int(bb - row.stock_span),
                );
                tot_stock += row.stock_span;
                tot_build += bb;
                match bb.cmp(&row.stock_span) {
                    std::cmp::Ordering::Greater => n_grow += 1,
                    std::cmp::Ordering::Less => n_shrink += 1,
                    std::cmp::Ordering::Equal => n_match += 1,
                }
                let key = if row.form.starts_with("C-byte") {
                    "C-byte"
                } else {
                    "C-semantic"
                };
                let e = by_form.entry(key.into()).or_insert((0, 0, 0));
                e.0 += 1;
                e.1 += row.stock_span;
                e.2 += bb;
            }
            None => {
                o.insert("build_bytes".into(), Json::Null);
                n_err += 1;
            }
        }
        rows_json.push(Json::Obj(o));
    }
    let mut tot = BTreeMap::new();
    tot.insert(
        "converted_rows".into(),
        Json::Int(rows.len() as i64),
    );
    tot.insert(
        "measured_rows".into(),
        Json::Int((rows.len() as i64) - n_err),
    );
    tot.insert("stock_bytes".into(), Json::Int(tot_stock));
    tot.insert("build_bytes".into(), Json::Int(tot_build));
    tot.insert(
        "delta_bytes".into(),
        Json::Int(tot_build - tot_stock),
    );
    tot.insert("grow".into(), Json::Int(n_grow));
    tot.insert("shrink".into(), Json::Int(n_shrink));
    tot.insert("match".into(), Json::Int(n_match));
    tot.insert("not_produced".into(), Json::Int(n_err));
    let mut bf = BTreeMap::new();
    for (k, (n, s, b)) in &by_form {
        let mut o = BTreeMap::new();
        o.insert("rows".into(), Json::Int(*n));
        o.insert("stock_bytes".into(), Json::Int(*s));
        o.insert("build_bytes".into(), Json::Int(*b));
        o.insert("delta_bytes".into(), Json::Int(b - s));
        bf.insert(k.clone(), Json::Obj(o));
    }
    tot.insert("by_form".into(), Json::Obj(bf));
    report.insert("totals".into(), Json::Obj(tot));
    eprintln!(
        "size-ledger: {} rows, {} measured, {} not produced; \
         stock {} -> build {} ({:+})",
        rows.len(),
        rows.len() as i64 - n_err,
        n_err,
        tot_stock,
        tot_build,
        tot_build - tot_stock
    );
    finish(&mut report, &rows_json, true, None)
}

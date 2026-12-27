//! trace-prof — hot-path ranking from execution traces
//! (Task ID; HZ ranked plan item 4).
//!
//! Modes:
//!   dsp --prof <xtensa-rs prof.json> --baseline <baseline-stock.json>
//!       --out <ranking.json> [--top N]
//!     Per-PC histograms from xtensa-rs' prof mode over the
//!     pinned audio-loop drives. GATE (fail-closed): every
//!     drive's outcome count must equal the pinned baseline
//!     count, and every window's histogram sum must equal its
//!     drive's count; any mismatch aborts before any output
//!     is written. Attribution: a PC belongs to the greatest
//!     known function entry <= PC, where entries are the
//!     union of the drives' own call-log targets and the
//!     drive entry points. PCs below the smallest entry are
//!     reported as an explicit unattributed bucket. A row's
//!     `calls` is the call total on the drive's own path
//!     across the whole recipe (the gate itself uses the
//!     per-window call slices, which are stricter).
//!   cm4 --hist <cm4-boot-hist.json> --ledger <ledger.json>
//!       --size-ledger <size-ledger-s865.json>
//!       --out <ranking.json> [--top N]
//!     Per-PC histogram of the honest SoC boot path (up to
//!     the idle window, produced by cm4-boot-hist.ts). GATE:
//!     the histogram sum must equal the generator's recorded
//!     core instruction total, and the generator's break
//!     cross-check counts must match the histogram exactly
//!     at the checked PCs. Attribution: census ledger ranges
//!     [address, address+size); PCs outside every range fall
//!     into named region buckets. Converted rows are joined
//!     with size-ledger (stock/build/delta bytes) by address.

mod json;

use json::Json;
use std::collections::BTreeMap;
use std::process::exit;

fn fail(msg: &str) -> ! {
    eprintln!("trace-prof: ABORT: {}", msg);
    exit(1);
}

fn arg(args: &[String], name: &str) -> String {
    args.windows(2)
        .find(|w| w[0] == name)
        .map(|w| w[1].clone())
        .unwrap_or_else(|| fail(&format!("missing {}", name)))
}

fn arg_opt(args: &[String], name: &str) -> Option<String> {
    args.windows(2).find(|w| w[0] == name).map(|w| w[1].clone())
}

fn load(path: &str) -> Json {
    let text = std::fs::read_to_string(path).unwrap_or_else(|e| fail(&format!("read {}: {}", path, e)));
    json::parse(&text).unwrap_or_else(|e| fail(&format!("{}: {}", path, e)))
}

fn hex_key(s: &str) -> u32 {
    let t = s.strip_prefix("0x").unwrap_or(s);
    u32::from_str_radix(t, 16).unwrap_or_else(|_| fail(&format!("bad hex address '{}'", s)))
}

fn jnum(v: &Json, what: &str) -> u64 {
    v.as_i64().unwrap_or_else(|| fail(&format!("{}: expected number", what))) as u64
}

fn obj<'a>(v: &'a Json, what: &str) -> &'a BTreeMap<String, Json> {
    match v {
        Json::Obj(m) => m,
        _ => fail(&format!("{}: expected object", what)),
    }
}

fn arr<'a>(v: &'a Json, what: &str) -> &'a Vec<Json> {
    match v {
        Json::Arr(a) => a,
        _ => fail(&format!("{}: expected array", what)),
    }
}

fn pct(part: u64, total: u64) -> f64 {
    if total == 0 {
        0.0
    } else {
        part as f64 * 100.0 / total as f64
    }
}

#[derive(Default, Clone)]
struct FnStat {
    insns: u64,
    cycles: u64,
    calls: u64,
    top_pcs: Vec<(u32, u64, u64)>, // (pc, insns, cycles), sorted desc by insns
}

/// Attribute a per-PC histogram to functions by the
/// nearest-preceding-entry rule. `entries` sorted ascending.
/// PCs below the first entry go to the returned bucket.
fn attribute(
    hist: &BTreeMap<u32, [u64; 2]>,
    entries: &[u32],
) -> (BTreeMap<u32, FnStat>, [u64; 2]) {
    let mut fns: BTreeMap<u32, FnStat> = BTreeMap::new();
    let mut unattr = [0u64; 2];
    for (pc, v) in hist {
        match entries.binary_search(pc) {
            Ok(i) => {
                let e = fns.entry(entries[i]).or_default();
                e.insns += v[0];
                e.cycles += v[1];
                e.top_pcs.push((*pc, v[0], v[1]));
            }
            Err(0) => {
                unattr[0] += v[0];
                unattr[1] += v[1];
            }
            Err(i) => {
                let e = fns.entry(entries[i - 1]).or_default();
                e.insns += v[0];
                e.cycles += v[1];
                e.top_pcs.push((*pc, v[0], v[1]));
            }
        }
    }
    for st in fns.values_mut() {
        st.top_pcs.sort_by(|a, b| b.1.cmp(&a.1));
        st.top_pcs.truncate(10);
    }
    (fns, unattr)
}

fn ranked(fns: &BTreeMap<u32, FnStat>) -> Vec<(u32, FnStat)> {
    let mut v: Vec<(u32, FnStat)> = fns.iter().map(|(a, s)| (*a, s.clone())).collect();
    v.sort_by(|a, b| b.1.insns.cmp(&a.1.insns).then(a.0.cmp(&b.0)));
    v
}

// ---------------------------------------------------------------- DSP

fn run_dsp(args: &[String]) {
    let prof = load(&arg(args, "--prof"));
    let baseline = load(&arg(args, "--baseline"));
    let out_path = arg(args, "--out");
    let top: usize = arg_opt(args, "--top").map(|s| s.parse().unwrap_or(25)).unwrap_or(25);

    // Pinned drive counts from the baseline record.
    let bdrives = obj(baseline.get("drives").unwrap_or_else(|| fail("baseline: no drives")), "baseline.drives");
    let mut pins: BTreeMap<String, u64> = BTreeMap::new();
    for (k, v) in bdrives {
        pins.insert(k.clone(), jnum(v.get("instructions").unwrap_or_else(|| fail("baseline drive: no instructions")), "baseline instructions"));
    }

    // GATE 1: the prof run's own drive outcomes equal the pins.
    let pdrives = obj(prof.get("drives").unwrap_or_else(|| fail("prof: no drives")), "prof.drives");
    for (k, pin) in &pins {
        let got = pdrives
            .get(k)
            .and_then(|d| d.get("instructions"))
            .map(|v| jnum(v, "prof drive instructions"))
            .unwrap_or_else(|| fail(&format!("prof: drive {} missing", k)));
        if got != *pin {
            fail(&format!("gate: drive {} count {} != pinned baseline {}", k, got, pin));
        }
    }

    // Windows: label -> drive key.
    let label_drive = |label: &str| -> Option<&'static str> {
        match label {
            "boot" => Some("boot"),
            "anc_init" => Some("ancInit"),
            "stream_init" => Some("streamInit"),
            "peq_handler" => Some("peqHandler"),
            "anc_gain_handler" => Some("ancGainHandler"),
            "process_entry" => Some("processEntry"),
            _ => None,
        }
    };

    // Function entries: union of call targets on both paths +
    // the drive entry points (from the drive recipe of record).
    let mut entries: Vec<u32> = vec![0x0806_5130, 0x0806_7368, 0x0804_4068, 0x0805_d18c, 0x0806_7608];
    let ct = obj(prof.get("callTargets").unwrap_or_else(|| fail("prof: no callTargets")), "callTargets");
    for path in ["A", "B"] {
        let m = obj(ct.get(path).unwrap_or_else(|| fail("callTargets: path missing")), "callTargets.path");
        for (a, _) in m {
            entries.push(hex_key(a));
        }
    }
    entries.sort_unstable();
    entries.dedup();

    // Per-path call totals from the windows' own call slices
    // (a ranking row's `calls` is its own path's total, never
    // a cross-path sum).
    let mut call_counts_by_path: BTreeMap<String, BTreeMap<u32, u64>> = BTreeMap::new();
    for w in arr(prof.get("windows").unwrap_or_else(|| fail("prof: no windows")), "prof.windows") {
        let path = w.get("path").and_then(|v| v.as_str()).unwrap_or("").to_string();
        if let Some(calls) = w.get("calls") {
            let acc = call_counts_by_path.entry(path).or_default();
            for (a, v) in obj(calls, "window.calls") {
                *acc.entry(hex_key(a)).or_insert(0) += jnum(&arr(v, "call entry")[0], "calls");
            }
        }
    }

    // GATE 2: each pinned window's histogram reconciles with
    // its drive count; the two boot windows (same recipe on
    // two fresh cores) must be identical maps.
    let windows = arr(prof.get("windows").unwrap_or_else(|| fail("prof: no windows")), "prof.windows");
    let mut boot_maps: Vec<BTreeMap<u32, [u64; 2]>> = Vec::new();
    let mut rankings_json: Vec<Json> = Vec::new();
    let mut headline: Vec<(String, u32, u64, u64, f64)> = Vec::new(); // (drive, entry, insns, cycles, share)
    for w in windows {
        let path = w.get("path").and_then(|v| v.as_str()).unwrap_or("").to_string();
        let label = w.get("label").and_then(|v| v.as_str()).unwrap_or("").to_string();
        let declared = jnum(w.get("instructions").unwrap_or_else(|| fail("window: no instructions")), "window instructions");
        let pcs = obj(w.get("pcs").unwrap_or_else(|| fail("window: no pcs")), "window.pcs");
        let mut hist: BTreeMap<u32, [u64; 2]> = BTreeMap::new();
        let mut sum = 0u64;
        for (a, v) in pcs {
            let va = arr(v, "pc entry");
            let iv = jnum(&va[0], "pc insns");
            let cv = jnum(&va[1], "pc cycles");
            hist.insert(hex_key(a), [iv, cv]);
            sum += iv;
        }
        if sum != declared {
            fail(&format!("gate: window {}/{} histogram sum {} != window total {}", path, label, sum, declared));
        }
        // GATE 3 (per window): every non-stubbed call in the
        // window's own call slice executes its target's entry
        // instruction at least once, so the histogram count at
        // the entry PC must be >= the non-stubbed call count.
        // A violation means the histogram and the call log —
        // two independent counters in the same run — disagree.
        if let Some(calls) = w.get("calls") {
            for (a, v) in obj(calls, "window.calls") {
                let va = arr(v, "call entry");
                let nonstub = jnum(&va[1], "non-stubbed calls");
                let target = hex_key(a);
                let at_entry = hist.get(&target).map(|x| x[0]).unwrap_or(0);
                if at_entry < nonstub {
                    fail(&format!(
                        "gate: window {}/{}: entry 0x{:x} histogram {} < non-stubbed calls {}",
                        path, label, target, at_entry, nonstub
                    ));
                }
            }
        }
        let Some(drive_key) = label_drive(label.as_str()) else {
            continue; // inter-drive recipe windows (preloader etc.) are not ranked drives
        };
        let pin = pins[drive_key];
        if declared != pin {
            fail(&format!("gate: window {}/{} total {} != pinned {} {}", path, label, declared, drive_key, pin));
        }
        if label == "boot" {
            boot_maps.push(hist.clone());
        }
        // Rank this drive: path A for stream-path drives, B for handler drives.
        let want_path = if ["peq_handler", "anc_gain_handler", "process_entry"].contains(&label.as_str()) { "B" } else { "A" };
        if path != want_path {
            continue;
        }
        let (mut fns, unattr) = attribute(&hist, &entries);
        if let Some(acc) = call_counts_by_path.get(&path) {
            for (a, st) in fns.iter_mut() {
                st.calls = acc.get(a).copied().unwrap_or(0);
            }
        }
        let rk = ranked(&fns);
        for (a, st) in rk.iter().take(5) {
            headline.push((label.clone(), *a, st.insns, st.cycles, pct(st.insns, declared)));
        }
        let mut rows: Vec<Json> = Vec::new();
        for (a, st) in rk.iter().take(top) {
            let mut tp: Vec<Json> = Vec::new();
            for (pc, i, c) in &st.top_pcs {
                tp.push(Json::Obj(BTreeMap::from([
                    ("pc".into(), Json::Str(format!("0x{:x}", pc))),
                    ("insns".into(), Json::Int(*i as i64)),
                    ("cycles".into(), Json::Int(*c as i64)),
                ])));
            }
            rows.push(Json::Obj(BTreeMap::from([
                ("entry".into(), Json::Str(format!("0x{:x}", a))),
                ("insns".into(), Json::Int(st.insns as i64)),
                ("cycles".into(), Json::Int(st.cycles as i64)),
                ("share_pct".into(), Json::Float(pct(st.insns, declared))),
                ("calls".into(), Json::Int(st.calls as i64)),
                ("top_pcs".into(), Json::Arr(tp)),
            ])));
        }
        rankings_json.push(Json::Obj(BTreeMap::from([
            ("drive".into(), Json::Str(label.clone())),
            ("path".into(), Json::Str(path.clone())),
            ("total_insns".into(), Json::Int(declared as i64)),
            ("unattributed_insns".into(), Json::Int(unattr[0] as i64)),
            ("functions".into(), Json::Arr(rows)),
        ])));
        println!(
            "dsp {:<16} total {:>7}  top: {}",
            label,
            declared,
            rk.iter()
                .take(3)
                .map(|(a, st)| format!("0x{:x} {:.1}%", a, pct(st.insns, declared)))
                .collect::<Vec<_>>()
                .join(", ")
        );
    }
    if boot_maps.len() == 2 && boot_maps[0] != boot_maps[1] {
        fail("gate: path A and path B boot histograms differ (same recipe, fresh cores)");
    }

    // Call-log evidence for the report: per ranked window,
    // the most-called target, its non-stubbed count in that
    // window, and the histogram count at its entry PC (the
    // surplus over non-stubbed calls is fallthrough entries).
    let mut checks: Vec<Json> = Vec::new();
    for w in windows {
        let path = w.get("path").and_then(|v| v.as_str()).unwrap_or("");
        let label = w.get("label").and_then(|v| v.as_str()).unwrap_or("");
        if label_drive(label).is_none() {
            continue;
        }
        let Some(calls) = w.get("calls") else { continue };
        let pcs = obj(w.get("pcs").unwrap(), "window.pcs");
        let mut best: Option<(u32, u64, u64)> = None; // target, total, nonstub
        for (a, v) in obj(calls, "window.calls") {
            let va = arr(v, "call entry");
            let total = jnum(&va[0], "calls");
            let nonstub = jnum(&va[1], "non-stubbed calls");
            if best.map(|(_, t, _)| total > t).unwrap_or(true) {
                best = Some((hex_key(a), total, nonstub));
            }
        }
        if let Some((target, total, nonstub)) = best {
            let at_entry = pcs
                .get(&format!("0x{:x}", target))
                .map(|v| jnum(&arr(v, "pc entry")[0], "pc insns"))
                .unwrap_or(0);
            checks.push(Json::Obj(BTreeMap::from([
                ("window".into(), Json::Str(format!("{}/{}", path, label))),
                ("most_called".into(), Json::Str(format!("0x{:x}", target))),
                ("calls_total".into(), Json::Int(total as i64)),
                ("calls_nonstubbed".into(), Json::Int(nonstub as i64)),
                ("hist_at_entry".into(), Json::Int(at_entry as i64)),
            ])));
            println!(
                "call check {}/{}: most-called 0x{:x} calls {} ({} non-stubbed), hist at entry {}",
                path, label, target, total, nonstub, at_entry
            );
        }
    }

    let out = Json::Obj(BTreeMap::from([
        ("tool".into(), Json::Str("trace-prof dsp".into())),
        ("gate".into(), Json::Str("PASS: drive outcomes == pinned baseline; every window histogram reconciles; boot windows identical across paths".into())),
        ("entries".into(), Json::Int(entries.len() as i64)),
        ("call_log_checks".into(), Json::Arr(checks)),
        ("drives".into(), Json::Arr(rankings_json)),
    ]));
    std::fs::write(&out_path, json::to_string(&out)).unwrap_or_else(|e| fail(&format!("write {}: {}", out_path, e)));
    println!("wrote {}", out_path);
}

// ---------------------------------------------------------------- CM4

fn region_of(pc: u32) -> &'static str {
    match pc {
        0x0000_0000..=0x0003_ffff => "boot-region/alias",
        0x0400_0000..=0x0402_ffff => "sysram",
        0x0420_0000..=0x042b_ffff => "ram2",
        0x0450_0000..=0x046f_ffff => "dsp-sysram-window",
        0x0800_0000..=0x087f_ffff => "flash-xip-outside-ledger",
        0x1400_0000..=0x14ff_ffff => "ram-alias-window",
        0x4000_0000..=0x4fff_ffff => "mmio",
        0xe000_0000..=0xe00f_ffff => "ppb",
        _ => "other",
    }
}

fn run_cm4(args: &[String]) {
    let hist_j = load(&arg(args, "--hist"));
    let ledger = load(&arg(args, "--ledger"));
    let size_ledger = load(&arg(args, "--size-ledger"));
    let out_path = arg(args, "--out");
    let top: usize = arg_opt(args, "--top").map(|s| s.parse().unwrap_or(25)).unwrap_or(25);

    // GATE 1: histogram sum == the generator's recorded core total.
    let total = jnum(hist_j.get("total_insns").unwrap_or_else(|| fail("hist: no total_insns")), "total_insns");
    let boot_total = jnum(
        hist_j.get("boot_path_insns").unwrap_or_else(|| fail("hist: no boot_path_insns")),
        "boot_path_insns",
    );
    let pcs = obj(hist_j.get("pcs").unwrap_or_else(|| fail("hist: no pcs")), "hist.pcs");
    let mut hist: BTreeMap<u32, u64> = BTreeMap::new();
    let mut sum = 0u64;
    for (a, v) in pcs {
        let n = jnum(v, "pc count");
        hist.insert(hex_key(a), n);
        sum += n;
    }
    if sum != boot_total {
        fail(&format!("gate: histogram sum {} != recorded boot-path total {}", sum, boot_total));
    }
    println!("cm4 boot path: {} insns (of {} to idle-stop window end)", boot_total, total);

    // GATE 2: the generator's independent break-count cross-check
    // must match the histogram exactly at the checked PCs.
    if let Some(checks) = hist_j.get("break_checks") {
        for c in arr(checks, "break_checks") {
            let pc = hex_key(c.get("pc").and_then(|v| v.as_str()).unwrap_or_else(|| fail("break_check: no pc")));
            let bc = jnum(c.get("break_count").unwrap_or_else(|| fail("break_check: no count")), "break_count");
            let hc = hist.get(&pc).copied().unwrap_or(0);
            if bc != hc {
                fail(&format!("gate: break cross-check at 0x{:x}: break {} != histogram {}", pc, bc, hc));
            }
            println!("break cross-check 0x{:x}: {} == histogram", pc, bc);
        }
    } else {
        fail("gate: hist carries no break_checks — refusing to rank an unverified trace");
    }

    // Ledger ranges for attribution.
    let led = obj(&ledger, "ledger");
    let mut ranges: Vec<(u32, u32)> = Vec::new(); // (start, end)
    for (a, row) in led {
        let start = hex_key(a);
        let size = row.get("size").map(|v| jnum(v, "ledger size")).unwrap_or(0);
        if size > 0 {
            ranges.push((start, start + size as u32));
        }
    }
    ranges.sort_unstable();

    // Size-ledger join data by address.
    let mut sizes: BTreeMap<u32, (i64, i64, i64, String)> = BTreeMap::new(); // stock, build, delta, form
    for r in arr(size_ledger.get("rows").unwrap_or_else(|| fail("size-ledger: no rows")), "size-ledger.rows") {
        let a = hex_key(r.get("address").and_then(|v| v.as_str()).unwrap_or_else(|| fail("size row: no address")));
        let stock = r.get("stock_span").map(|v| jnum(v, "stock") as i64).unwrap_or(-1);
        let build = r.get("build_bytes").and_then(|v| v.as_i64()).unwrap_or(-1);
        let delta = r.get("delta").and_then(|v| v.as_i64()).unwrap_or(-1);
        let form = r.get("form").and_then(|v| v.as_str()).unwrap_or("").to_string();
        sizes.insert(a, (stock, build, delta, form));
    }

    // Attribute.
    let mut fn_insns: BTreeMap<u32, u64> = BTreeMap::new();
    let mut fn_pcs: BTreeMap<u32, Vec<(u32, u64)>> = BTreeMap::new();
    let mut regions: BTreeMap<&'static str, u64> = BTreeMap::new();
    for (pc, n) in &hist {
        // binary search: last range with start <= pc
        let idx = ranges.partition_point(|r| r.0 <= *pc);
        let hit = if idx > 0 && *pc < ranges[idx - 1].1 { Some(ranges[idx - 1].0) } else { None };
        match hit {
            Some(start) => {
                *fn_insns.entry(start).or_insert(0) += n;
                fn_pcs.entry(start).or_default().push((*pc, *n));
            }
            None => {
                *regions.entry(region_of(*pc)).or_insert(0) += n;
            }
        }
    }

    let mut rows: Vec<(u32, u64)> = fn_insns.iter().map(|(a, n)| (*a, *n)).collect();
    rows.sort_by(|a, b| b.1.cmp(&a.1).then(a.0.cmp(&b.0)));

    // Size fields are null when the row has no size-ledger
    // measurement (not converted, or not produced there) —
    // never a substitute number.
    let opt_i64 = |v: i64| if v < 0 { Json::Null } else { Json::Int(v) };
    let mut fn_json: Vec<Json> = Vec::new();
    for (a, n) in rows.iter().take(top) {
        let (stock, build, delta, form) = sizes.get(a).cloned().unwrap_or((-1, -1, 0, String::new()));
        let mut tp = fn_pcs.get(a).cloned().unwrap_or_default();
        tp.sort_by(|x, y| y.1.cmp(&x.1));
        tp.truncate(10);
        fn_json.push(Json::Obj(BTreeMap::from([
            ("entry".into(), Json::Str(format!("0x{:x}", a))),
            ("insns".into(), Json::Int(*n as i64)),
            ("share_pct".into(), Json::Float(pct(*n, boot_total))),
            ("stock_bytes".into(), opt_i64(stock)),
            ("build_bytes".into(), opt_i64(build)),
            ("delta_bytes".into(), if build < 0 { Json::Null } else { Json::Int(delta) }),
            ("form".into(), Json::Str(form)),
            (
                "top_pcs".into(),
                Json::Arr(
                    tp.iter()
                        .map(|(pc, c)| {
                            Json::Obj(BTreeMap::from([
                                ("pc".into(), Json::Str(format!("0x{:x}", pc))),
                                ("insns".into(), Json::Int(*c as i64)),
                            ]))
                        })
                        .collect(),
                ),
            ),
        ])));
    }

    // Hot x grown candidate order: converted rows ranked by
    // insns x growth (only positive growth counts).
    let mut hg: Vec<(u32, u64, i64, i64)> = Vec::new(); // entry, insns, delta, score
    for (a, n) in &rows {
        if let Some((_, _, delta, _)) = sizes.get(a) {
            if *delta > 0 && *n > 0 {
                hg.push((*a, *n, *delta, (*n as i64) * *delta));
            }
        }
    }
    hg.sort_by(|a, b| b.3.cmp(&a.3).then(a.0.cmp(&b.0)));
    let mut hg_json: Vec<Json> = Vec::new();
    for (a, n, delta, score) in hg.iter().take(top) {
        hg_json.push(Json::Obj(BTreeMap::from([
            ("entry".into(), Json::Str(format!("0x{:x}", a))),
            ("insns".into(), Json::Int(*n as i64)),
            ("share_pct".into(), Json::Float(pct(*n, boot_total))),
            ("delta_bytes".into(), Json::Int(*delta)),
            ("hot_x_grown".into(), Json::Int(*score)),
        ])));
    }

    let mut region_json: Vec<Json> = Vec::new();
    let mut reg_sorted: Vec<(&str, u64)> = regions.iter().map(|(k, v)| (*k, *v)).collect();
    reg_sorted.sort_by(|a, b| b.1.cmp(&a.1));
    for (name, n) in &reg_sorted {
        region_json.push(Json::Obj(BTreeMap::from([
            ("region".into(), Json::Str(name.to_string())),
            ("insns".into(), Json::Int(*n as i64)),
            ("share_pct".into(), Json::Float(pct(*n, boot_total))),
        ])));
    }

    println!("{:<12} {:>10} {:>6}  {:>7} {:>7} {:>7}", "entry", "insns", "share%", "stock", "build", "delta");
    for r in fn_json.iter().take(top) {
        let g = |k: &str| r.get(k).cloned().unwrap_or(Json::Null);
        println!(
            "{:<12} {:>10} {:>6.2}  {:>7} {:>7} {:>7}",
            g("entry").as_str().unwrap_or(""),
            g("insns").as_i64().unwrap_or(0),
            g("share_pct").as_f64().unwrap_or(0.0),
            g("stock_bytes").as_i64().unwrap_or(-1),
            g("build_bytes").as_i64().unwrap_or(-1),
            g("delta_bytes").as_i64().unwrap_or(0)
        );
    }

    let out = Json::Obj(BTreeMap::from([
        ("tool".into(), Json::Str("trace-prof cm4".into())),
        (
            "gate".into(),
            Json::Str("PASS: histogram sum == recorded boot-path total; break cross-checks exact".into()),
        ),
        ("boot_path_insns".into(), Json::Int(boot_total as i64)),
        ("total_insns_to_stop".into(), Json::Int(total as i64)),
        ("functions".into(), Json::Arr(fn_json)),
        ("hot_x_grown".into(), Json::Arr(hg_json)),
        ("outside_ledger_regions".into(), Json::Arr(region_json)),
    ]));
    std::fs::write(&out_path, json::to_string(&out)).unwrap_or_else(|e| fail(&format!("write {}: {}", out_path, e)));
    println!("wrote {}", out_path);
}

fn main() {
    let args: Vec<String> = std::env::args().skip(1).collect();
    match args.first().map(|s| s.as_str()) {
        Some("dsp") => run_dsp(&args),
        Some("cm4") => run_cm4(&args),
        _ => fail("usage: trace-prof <dsp|cm4> [options]"),
    }
}

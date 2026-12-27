//! semantic_check: a behaviour-identical port of
//! ae2_probe.semantic_check_vma — case generation (CPython
//! random streams), the per-case differential, and the compare
//! rules (strict regs/SP/non-stack memory, Task DY frame
//! relativization, Task FJ saved-slot model, s0 observation),
//! including the exact verdict/detail string formats.

use std::collections::BTreeSet;

use crate::mt::PyRandom;
use crate::runner::{run_vma_filled, run_vma_orig_cached, RunErr, RunOpts, Snap, RAM_WINDOWS, VMA_SCRATCH, VMA_STACK};

pub struct CheckOpts {
    pub cases: u32,
    pub returns_value: bool,
    pub relativize_frame: bool,
    pub saved_push: Option<Vec<usize>>,
    pub cand_sp_shift: i64,
    pub base: RunOpts, // shared run options (cap, lo, models...)
    pub it_arms_orig: std::collections::HashSet<u32>,
    pub it_arms_cand: std::collections::HashSet<u32>,
    pub trace: bool,
}

/// One per-case outcome, for the A/B parity harness.
#[derive(Clone, Debug)]
pub struct CaseTrace {
    pub case: u32,
    pub outcome: String, // pass | skip | fail | relativized | slot | cand_inconclusive
    pub o_regs: Option<[u32; 13]>,
    pub c_regs: Option<[u32; 13]>,
    pub o_sp: Option<u32>,
    pub c_sp: Option<u32>,
    pub mem_diff_keys: Vec<String>,
}

pub struct CheckResult {
    pub verdict: String,
    pub detail: String,
    pub trace: Vec<CaseTrace>,
}

/// Materialise one RAM window's full bytes from the sparse
/// snapshot (seeded/zero fill + touched-page overlays).
fn win_bytes(s: &Snap, wi: usize) -> Vec<u8> {
    let (wbase, wsize) = crate::runner::RAM_WINDOWS[wi];
    let mut out = if s.zero_ram {
        vec![0u8; wsize as usize]
    } else {
        crate::mt::seeded_window(wbase, wsize, s.case)
    };
    for (page, content) in &s.wins[wi] {
        let off = (page - wbase) as usize;
        out[off..off + content.len()].copy_from_slice(content);
    }
    out
}

/// Non-stack memory view in _snap dict order, fully
/// materialised. Used only on diff paths (frame relativization,
/// FAIL detail, parity trace) — the hot equality path is
/// mem_equal below.
pub(crate) fn mem_entries(s: &Snap) -> Vec<(String, Vec<u8>)> {
    let mut v: Vec<(String, Vec<u8>)> = vec![
        ("scratch".to_string(), s.scratch.clone()),
        ("win_00000000".to_string(), win_bytes(s, 0)),
        ("win_04000000".to_string(), win_bytes(s, 1)),
        ("win_14000000".to_string(), win_bytes(s, 2)),
    ];
    for (page, content) in &s.pages {
        v.push((format!("page_{page:08x}"), content.clone()));
    }
    v
}

pub(crate) fn mem_equal(a: &Snap, b: &Snap) -> bool {
    if a.scratch != b.scratch {
        return false;
    }
    // Sparse window equality: both sides list exactly the
    // pages whose content differs from the shared fill, so
    // map equality is full-content equality.
    for wi in 0..3 {
        let (wa, wb) = (&a.wins[wi], &b.wins[wi]);
        if wa.len() != wb.len() {
            return false;
        }
        for (p, ca) in wa {
            match wb.iter().find(|(p2, _)| p2 == p) {
                Some((_, cb)) if cb == ca => {}
                _ => return false,
            }
        }
    }
    // page_* dict equality (order-free)
    if a.pages.len() != b.pages.len() {
        return false;
    }
    for (p, ca) in &a.pages {
        match b.pages.iter().find(|(p2, _)| p2 == p) {
            Some((_, cb)) if cb == ca => {}
            _ => return false,
        }
    }
    true
}

pub(crate) fn frame_delta_explains(o: &Snap, c: &Snap, cmp_regs: &[usize]) -> Option<u32> {
    if o.sp != c.sp {
        return None;
    }
    let mut delta: Option<u32> = None;
    let mut check = |ov: u32, cv: u32, delta: &mut Option<u32>| -> bool {
        let d = ov.wrapping_sub(cv);
        if !(VMA_STACK <= ov && ov < VMA_STACK + 0x10000
            && VMA_STACK <= cv && cv < VMA_STACK + 0x10000)
        {
            return false;
        }
        if delta.is_none() {
            *delta = Some(d);
        }
        *delta == Some(d)
    };
    for &i in cmp_regs {
        if o.regs[i] != c.regs[i] && !check(o.regs[i], c.regs[i], &mut delta) {
            return None;
        }
    }
    let o_mem = mem_entries(o);
    let c_mem = mem_entries(c);
    // set(o_mem) == set(c_mem) required
    if o_mem.len() != c_mem.len()
        || o_mem.iter().any(|(k, _)| !c_mem.iter().any(|(k2, _)| k2 == k))
    {
        return None;
    }
    for (k, ob) in &o_mem {
        let cb = &c_mem.iter().find(|(k2, _)| k2 == k).unwrap().1;
        if ob.iter().eq(cb.iter()) {
            continue;
        }
        if ob.len() != cb.len() {
            return None;
        }
        let n = ob.len();
        let mut pos = 0usize;
        while pos < n {
            if ob[pos] == cb[pos] {
                pos += 1;
                continue;
            }
            let start = pos;
            while pos < n && ob[pos] != cb[pos] {
                pos += 1;
            }
            let mut p = start;
            while p < pos {
                let mut placed = false;
                let w_lo = p.saturating_sub(3);
                for w in w_lo..=p {
                    if w + 4 > n {
                        continue;
                    }
                    if ob[w..p] != cb[w..p] {
                        continue;
                    }
                    let ow = u32::from_le_bytes([ob[w], ob[w + 1], ob[w + 2], ob[w + 3]]);
                    let cw = u32::from_le_bytes([cb[w], cb[w + 1], cb[w + 2], cb[w + 3]]);
                    if check(ow, cw, &mut delta) {
                        p = w + 4;
                        placed = true;
                        break;
                    }
                }
                if !placed {
                    return None;
                }
            }
        }
    }
    delta
}

fn slot_explains_std(
    o: &Snap,
    c: &Snap,
    entry: &[u32; 13],
    push: &[usize],
    cmp_regs: &[usize],
) -> bool {
    if o.sp != c.sp {
        return false;
    }
    if !mem_equal(o, c) {
        return false;
    }
    let diffs: Vec<usize> = cmp_regs
        .iter()
        .cloned()
        .filter(|&i| o.regs[i] != c.regs[i])
        .collect();
    if diffs.is_empty() {
        return false;
    }
    let stk = &o.stack;
    let base = VMA_STACK + 0x4000;
    let sp0 = VMA_STACK + 0x8000;
    let n = push.len() as i64;
    for i in diffs {
        let idx = match push.iter().position(|&x| x == i) {
            Some(p) => p as i64,
            None => return false,
        };
        if c.regs[i] != entry[i] {
            return false;
        }
        let off = (sp0 as i64 - 4 * (n - idx) - base as i64) as usize;
        if off + 4 > stk.len() {
            return false;
        }
        let word = u32::from_le_bytes([stk[off], stk[off + 1], stk[off + 2], stk[off + 3]]);
        if word != o.regs[i] {
            return false;
        }
    }
    true
}

fn gen_case(master: &mut PyRandom, case: u32) -> ([u32; 13], Vec<u8>, bool) {
    let seed = master.randrange(1 << 30) + case as u64;
    let mut rng = PyRandom::seed_int(seed);
    let zero_ram = case % 4 == 3;
    let scratch = if zero_ram {
        vec![0u8; 0x10000]
    } else {
        let mut s = Vec::with_capacity(0x10000);
        for _ in 0..4096 {
            s.push(rng.randrange(256) as u8);
        }
        s.resize(0x10000, 0);
        s
    };
    let mut regs = [0u32; 13];
    match case % 3 {
        0 => {
            for r in regs.iter_mut() {
                *r = rng.randrange(256) as u32;
            }
        }
        1 => {
            let base = VMA_SCRATCH + 0x100;
            let mut offs: Vec<u32> = (0..4).map(|_| (rng.randrange(0x40) * 4) as u32).collect();
            offs.sort();
            for (i, o) in offs.iter().enumerate() {
                regs[i] = base + o;
            }
            for r in regs.iter_mut().skip(4) {
                *r = rng.randrange(256) as u32;
            }
        }
        _ => {
            for r in regs.iter_mut() {
                match rng.randrange(4) {
                    0 => *r = rng.randrange(64) as u32,
                    1 => *r = VMA_SCRATCH + (rng.randrange(0x800) * 4) as u32,
                    2 => *r = rng.randrange(1 << 32) as u32,
                    _ => *r = VMA_SCRATCH + rng.randrange(0x1000) as u32,
                }
            }
        }
    }
    (regs, scratch, zero_ram)
}

pub(crate) fn err_text(e: &RunErr) -> String {
    match e {
        RunErr::Fault(m) => format!("fault: {m}"),
        RunErr::DidNotReturn => {
            "did not return (instruction cap or wild branch)".to_string()
        }
    }
}

pub(crate) fn py_str_list(items: &[String]) -> String {
    let inner: Vec<String> = items.iter().map(|s| format!("'{s}'")).collect();
    format!("[{}]", inner.join(", "))
}

pub fn semantic_check(
    image: &[u8],
    orig: &[u8],
    cand: &[u8],
    addr: u32,
    opts: &CheckOpts,
) -> CheckResult {
    let mut cmp_regs: Vec<usize> = Vec::new();
    if opts.returns_value {
        cmp_regs.push(0);
    }
    cmp_regs.extend(4..12);
    let mut master = PyRandom::seed_int(addr as u64);
    let mut compared = 0u32;
    let mut skipped = 0u32;
    let mut stack_diff_cases = 0u32;
    let mut frame_deltas: BTreeSet<u32> = BTreeSet::new();
    let mut slot_explained: Vec<u32> = Vec::new();
    let mut trace: Vec<CaseTrace> = Vec::new();
    let trace_keys = |o: &Snap, c: &Snap| -> Vec<String> {
        let oe = mem_entries(o);
        let ce = mem_entries(c);
        let mut keys: Vec<String> = oe
            .iter()
            .filter(|(k, v)| match ce.iter().find(|(k2, _)| k2 == k) {
                Some((_, v2)) => v2 != v,
                None => true,
            })
            .map(|(k, _)| k.clone())
            .collect();
        for (k, _) in &ce {
            if !oe.iter().any(|(k2, _)| k2 == k) {
                keys.push(k.clone());
            }
        }
        keys
    };

    let mut o_opts = opts.base.clone();
    o_opts.sp_shift = 0;
    o_opts.it_arms = opts.it_arms_orig.clone();
    o_opts.observe_s0 = opts.base.observe_s0;
    let mut c_opts = opts.base.clone();
    c_opts.sp_shift = opts.cand_sp_shift;
    c_opts.it_arms = opts.it_arms_cand.clone();

    // Task HF: the cases are independent runs. They now
    // execute (optionally in parallel, AE2RUN_JOBS_PAR) into
    // indexed outcomes first; the decision loop below then
    // replays over the outcomes in case order, so every
    // verdict, detail string, trace entry and early return
    // is the old interleaved loop's, byte for byte. (On a
    // FAIL/INCONCLUSIVE record the parallel form runs cases
    // past the decision point that the serial loop would
    // not have reached — wasted work, no observable
    // difference: verdicts are taken only from the replay.)
    let mut inputs: Vec<([u32; 13], Vec<u8>, bool)> =
        Vec::with_capacity(opts.cases as usize);
    for case in 0..opts.cases {
        inputs.push(gen_case(&mut master, case));
    }
    let run_one = |idx: usize| {
        let (regs, scratch, zero_ram) = &inputs[idx];
        let case = idx as u32;
        let fills: [std::sync::Arc<Vec<u8>>; 3] = if *zero_ram {
            [
                std::sync::Arc::new(Vec::new()),
                std::sync::Arc::new(Vec::new()),
                std::sync::Arc::new(Vec::new()),
            ]
        } else {
            RAM_WINDOWS.map(|(wb, ws)| crate::cover::wincache::window(wb, ws, case))
        };
        let fills_ref = if *zero_ram { None } else { Some(&fills) };
        let o = run_vma_orig_cached(
            image, orig, addr, regs, scratch, case, *zero_ram, &o_opts, fills_ref,
        );
        let c = if o.is_ok() {
            Some(run_vma_filled(
                image, cand, addr, regs, scratch, case, *zero_ram, &c_opts, fills_ref,
            ))
        } else {
            None
        };
        (o, c)
    };
    let outcomes = crate::mt::run_indexed(
        opts.cases as usize,
        crate::mt::jobs_par(),
        run_one,
    );
    for case in 0..opts.cases {
        let regs = &inputs[case as usize].0;
        let (o_res, c_res) = &outcomes[case as usize];
        let o = match o_res {
            Ok(s) => s.clone(),
            Err(_) => {
                skipped += 1;
                if opts.trace {
                    trace.push(CaseTrace {
                        case,
                        outcome: "skip".to_string(),
                        o_regs: None,
                        c_regs: None,
                        o_sp: None,
                        c_sp: None,
                        mem_diff_keys: Vec::new(),
                    });
                }
                continue;
            }
        };
        let mut c = match c_res {
            Some(Ok(s)) => s.clone(),
            Some(Err(e)) => {
                if opts.trace {
                    trace.push(CaseTrace {
                        case,
                        outcome: "cand_inconclusive".to_string(),
                        o_regs: Some(o.regs),
                        c_regs: None,
                        o_sp: Some(o.sp),
                        c_sp: None,
                        mem_diff_keys: Vec::new(),
                    });
                }
                return CheckResult {
                    verdict: "INCONCLUSIVE".to_string(),
                    detail: format!(
                        "candidate {} where original completed (case {case})",
                        err_text(e)
                    ),
                    trace,
                };
            }
            None => unreachable!("cand runs whenever orig does"),
        };
        if opts.cand_sp_shift != 0 {
            c.sp = (c.sp as i64 - opts.cand_sp_shift) as u32;
        }
        compared += 1;
        if o.stack != c.stack {
            stack_diff_cases += 1;
        }
        let diffs: Vec<usize> = cmp_regs
            .iter()
            .cloned()
            .filter(|&i| o.regs[i] != c.regs[i])
            .collect();
        let mem_diff = !mem_equal(&o, &c);
        if !diffs.is_empty() || o.sp != c.sp || mem_diff {
            if opts.relativize_frame {
                if let Some(d) = frame_delta_explains(&o, &c, &cmp_regs) {
                    frame_deltas.insert(d);
                    if opts.trace {
                        trace.push(CaseTrace {
                            case,
                            outcome: "relativized".to_string(),
                            o_regs: Some(o.regs),
                            c_regs: Some(c.regs),
                            o_sp: Some(o.sp),
                            c_sp: Some(c.sp),
                            mem_diff_keys: trace_keys(&o, &c),
                        });
                    }
                    continue;
                }
            }
            if let Some(push) = &opts.saved_push {
                if !diffs.is_empty() && slot_explains_std(&o, &c, &regs, push, &cmp_regs) {
                    slot_explained.push(case);
                    if opts.trace {
                        trace.push(CaseTrace {
                            case,
                            outcome: "slot".to_string(),
                            o_regs: Some(o.regs),
                            c_regs: Some(c.regs),
                            o_sp: Some(o.sp),
                            c_sp: Some(c.sp),
                            mem_diff_keys: trace_keys(&o, &c),
                        });
                    }
                    continue;
                }
            }
            if opts.trace {
                trace.push(CaseTrace {
                    case,
                    outcome: "fail".to_string(),
                    o_regs: Some(o.regs),
                    c_regs: Some(c.regs),
                    o_sp: Some(o.sp),
                    c_sp: Some(c.sp),
                    mem_diff_keys: trace_keys(&o, &c),
                });
            }
            let why = if !diffs.is_empty() {
                format!("r{} differs", diffs[0])
            } else if o.sp != c.sp {
                "sp differs".to_string()
            } else {
                let oe = mem_entries(&o);
                let ce = mem_entries(&c);
                let keys: Vec<String> = oe
                    .iter()
                    .filter(|(k, v)| match ce.iter().find(|(k2, _)| k2 == k) {
                        Some((_, v2)) => v2 != v,
                        None => true,
                    })
                    .map(|(k, _)| k.clone())
                    .take(2)
                    .collect();
                format!("memory writes differ ({})", py_str_list(&keys))
            };
            return CheckResult {
                verdict: "FAIL".to_string(),
                detail: format!(
                    "case {case}: {why} (orig r0=0x{:08X} cand r0=0x{:08X})",
                    o.regs[0], c.regs[0]
                ),
                trace,
            };
        }
        if opts.base.observe_s0 && o.s0 != c.s0 {
            if opts.trace {
                trace.push(CaseTrace {
                    case,
                    outcome: "fail".to_string(),
                    o_regs: Some(o.regs),
                    c_regs: Some(c.regs),
                    o_sp: Some(o.sp),
                    c_sp: Some(c.sp),
                    mem_diff_keys: Vec::new(),
                });
            }
            return CheckResult {
                verdict: "FAIL".to_string(),
                detail: format!(
                    "case {case}: s0 differs (orig s0=0x{:08X} cand s0=0x{:08X})",
                    o.s0.unwrap_or(0),
                    c.s0.unwrap_or(0)
                ),
                trace,
            };
        }
        if opts.trace {
            trace.push(CaseTrace {
                case,
                outcome: "pass".to_string(),
                o_regs: Some(o.regs),
                c_regs: Some(c.regs),
                o_sp: Some(o.sp),
                c_sp: Some(c.sp),
                mem_diff_keys: Vec::new(),
            });
        }
    }
    if compared < 6 {
        return CheckResult {
            verdict: "INCONCLUSIVE".to_string(),
            detail: format!(
                "only {compared} comparable cases completed ({skipped} skipped)"
            ),
            trace,
        };
    }
    let stack_note = if stack_diff_cases == 0 {
        "stack bytes also identical".to_string()
    } else {
        format!(
            "frame-private stack bytes differed in {stack_diff_cases} case(s) (not gated, see model note)"
        )
    };
    let mut rel_note = String::new();
    if !frame_deltas.is_empty() {
        let mut items: Vec<String> = frame_deltas
            .iter()
            .map(|d| format!("0x{d:x}"))
            .collect();
        items.sort(); // Python sorts the hex strings, not the values
        rel_note += &format!(
            "; frame-pointer relativized in {} delta class(es) {} (Task DY compare rule: every difference a stack-window pointer translated by one constant delta)",
            frame_deltas.len(),
            py_str_list(&items)
        );
    }
    if let Some(model) = &opts.base.call_model {
        let mut items: Vec<String> = model
            .by_addr
            .keys()
            .map(|a| format!("0x{a:x}"))
            .collect();
        for a in model.by_site.keys() {
            items.push(format!("site:0x{a:08x}"));
        }
        if model.indirect.is_some() {
            items.push("indirect".to_string());
        }
        items.sort();
        rel_note += &format!(
            "; environment call model active for {} (Task DZ: modelled callee return values + side effects, identical for both sides)",
            py_str_list(&items)
        );
    }
    if let Some((reg, off, step)) = opts.base.env_advance {
        rel_note += &format!(
            "; environment advance model active (Task DZ: word at [r{reg}+0x{off:x}] += 0x{step:x} per read, identical for both sides)"
        );
    }
    if !opts.base.pokes.is_empty() {
        rel_note += "; environment precondition pokes active (Task FM STD_POKES: declared absolute writes applied after seeding, identical for both sides)";
    }
    if opts.base.observe_s0 {
        rel_note += "; s0 (AAPCS float return register) compared bit-exact (Task FQ FP observation for FP_HARD-declared records)";
    }
    if opts.cand_sp_shift != 0 {
        rel_note += &format!(
            "; candidate frame-base alignment active (SP_SHIFT {:+}: the Task EG model, extended to the std corpus by Task FM)",
            opts.cand_sp_shift
        );
    }
    if !slot_explained.is_empty() {
        let items: Vec<String> = slot_explained.iter().map(|c| c.to_string()).collect();
        rel_note += &format!(
            "; saved-register slot model explained {} case(s) [{}] (Task FJ: the original's own in-frame writes overwrote its saved callee-saved slots; the candidate's exit values are the ABI-restored entry values the Task ES model names)",
            slot_explained.len(),
            items.join(", ")
        );
    }
    CheckResult {
        verdict: "PASS".to_string(),
        detail: format!(
            "{compared} seeded input cases ({skipped} skipped): registers + non-stack memory writes identical (callee-stub model); {stack_note}{rel_note}"
        ),
        trace,
    }
}

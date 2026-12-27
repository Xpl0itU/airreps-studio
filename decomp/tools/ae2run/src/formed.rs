//! run_pair: a behaviour-identical port of
//! ft_formed.run_case — the formed chain's per-case
//! differential. Runs orig and cand through runner::run_vma
//! under the same declared environment (pokes, call model,
//! entry APSR) and applies run_case's compare: r0 + r4–r11,
//! SP, and non-stack memory, strict, with the optional
//! Task FY frame-relativization rule (ae2's DY rule).
//!
//! The wire contract is the sparse one: the job carries the
//! formed scratch image in (64 KB, bounded), and the reply
//! is only (status, detail) — no snapshots cross the wire.
//! Statuses and detail strings are run_case's own:
//! pass/"" · fail/"r{i} differs"|"sp differs"|"memory
//! writes differ (...)" · skip/{orig error} ·
//! nonreturn/{cand error}.

use crate::compare::{err_text, frame_delta_explains, mem_entries, mem_equal, py_str_list};
use crate::runner::{run_vma_filled, run_vma_orig_cached, RunOpts, RAM_WINDOWS};

pub struct PairResult {
    pub status: String,
    pub detail: String,
}

const CMP_REGS: [usize; 9] = [0, 4, 5, 6, 7, 8, 9, 10, 11];

pub fn run_pair(
    image: &[u8],
    orig: &[u8],
    cand: &[u8],
    addr: u32,
    regs: &[u32; 13],
    scratch: &[u8],
    case: u32,
    o_opts: &RunOpts,
    c_opts: &RunOpts,
    frame_relativize: bool,
) -> PairResult {
    let fills: [std::sync::Arc<Vec<u8>>; 3] =
        RAM_WINDOWS.map(|(wb, ws)| crate::cover::wincache::window(wb, ws, case));
    let o = match run_vma_orig_cached(image, orig, addr, regs, scratch, case, false, o_opts, Some(&fills)) {
        Ok(s) => s,
        Err(e) => {
            return PairResult {
                status: "skip".to_string(),
                detail: err_text(&e),
            }
        }
    };
    let mut c = match run_vma_filled(image, cand, addr, regs, scratch, case, false, c_opts, Some(&fills)) {
        Ok(s) => s,
        Err(e) => {
            return PairResult {
                status: "nonreturn".to_string(),
                detail: err_text(&e),
            }
        }
    };
    // Task HM item 2: candidate frame-base alignment —
    // the candidate ran with its entry SP shifted (see
    // pair_opts in main.rs); normalise its exit SP back
    // before the compare, as compare.rs does for the
    // semantic job's cand_sp_shift.
    if c_opts.sp_shift != 0 {
        c.sp = (c.sp as i64 - c_opts.sp_shift) as u32;
    }
    let diffs: Vec<usize> = CMP_REGS
        .iter()
        .cloned()
        .filter(|&i| o.regs[i] != c.regs[i])
        .collect();
    let mem_diff = !mem_equal(&o, &c);
    if !diffs.is_empty() || o.sp != c.sp || mem_diff {
        if frame_relativize && frame_delta_explains(&o, &c, &CMP_REGS).is_some() {
            return PairResult {
                status: "pass".to_string(),
                detail: String::new(),
            };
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
        return PairResult {
            status: "fail".to_string(),
            detail: why,
        };
    }
    PairResult {
        status: "pass".to_string(),
        detail: String::new(),
    }
}

//! S865 stock function at 0x081fc234 — Rust port (Task IR5)
//! of the Task IJ4 readability rewrite in
//! `src/app/081f/parallel_table_first_mismatch__081fc234.c`
//! (entry renamed by Task IS). Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV3 (scoped volatile
//! helpers, control flow in safe code).
//!
//! Understanding: full — scans the 8-byte-stride table at
//! 0x0830F904: for each entry it probes through the two
//! callees and returns the parallel-table word at
//! 0x0830F900 + i*8 for the first index whose probe fails;
//! at the 0x1A bound it returns the word at 0x0830F900.

#![no_std]

extern "C" {
    fn ext_081cb184(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083056a8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Parallel result table base.
const RESULTS: u32 = 0x0830F900;
/// Probe table base (first entry at +4).
const ENTRIES: u32 = 0x0830F904;
/// Entry stride in both tables.
const STRIDE: u32 = 8;
/// Scan bound: the index runs 0..0x1A.
const BOUND: u32 = 0x1A;

/// Volatile word read at a raw address (the fixed
/// tables are read through the volatile discipline
/// of the C).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Parallel-table word at index `i`.
#[inline(always)]
fn result_at(i: u32) -> u32 {
    read_u32(RESULTS.wrapping_add(i * STRIDE))
}

#[no_mangle]
pub extern "C" fn parallel_table_first_mismatch__081fc234(
    fwd0: u32,
    fwd1: u32,
    fwd2: u32,
    fwd3: u32,
) -> u32 {
    let mut i = 0u32;
    loop {
        if i == BOUND {
            return read_u32(RESULTS);
        }
        let ent = read_u32(ENTRIES.wrapping_add(i * STRIDE));
        let u = unsafe { ext_081cb184(fwd0, fwd1, fwd2, fwd3) };
        let v = unsafe { ext_083056a8(ent, fwd0, u, fwd3) };
        if v == 0 {
            return result_at(i);
        }
        i = i.wrapping_add(1);
    }
}

//! S865 stock function at 0x08214188 — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/0821/dual_lookup_hit_code__08214188.c`
//! (entry renamed by Task IS). Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV3 (scoped volatile
//! helper, control flow in safe code).
//!
//! Understanding: full — runs two lookups with the entry
//! arguments; a hit is the probe callee accepting (return
//! nonzero) the word at the first result's +164, or, if
//! that misses, the word at the second result's +12. The
//! code 0x0D on a hit and 0 otherwise is both logged and
//! returned.

#![no_std]

extern "C" {
    fn ext_0820f224(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082114b8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08214e18(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Probed-word offsets in the two lookup results.
const FIRST_WORD_164: u32 = 164;
const SECOND_WORD_12: u32 = 12;

/// Volatile word read at a raw address (the lookup
/// results are caller buffers of unprovable extent).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// One probe: a null result misses; otherwise the
/// probe callee decides on the word at `off`.
#[inline(always)]
fn probe(result: u32, off: u32, fwd1: u32, fwd2: u32, fwd3: u32) -> bool {
    result != 0
        && unsafe { ext_0820f224(read_u32(result.wrapping_add(off)), fwd1, fwd2, fwd3) } != 0
}

#[no_mangle]
pub extern "C" fn dual_lookup_hit_code__08214188(fwd0: u32, fwd1: u32, fwd2: u32, fwd3: u32) -> u32 {
    let v1 = unsafe { ext_082114b8(fwd0, fwd1, fwd2, fwd3) };
    let v2 = unsafe { ext_08214e18(fwd0, fwd1, fwd2, fwd3) };
    // MS2 shrink restatement: the two probes as one
    // short-circuit expression (the second probe runs
    // only when the first missed, as in the C).
    let hit = probe(v1, FIRST_WORD_164, fwd1, fwd2, fwd3)
        || probe(v2, SECOND_WORD_12, fwd1, fwd2, fwd3);
    let code = if hit { 0x0D } else { 0 };
    unsafe { ext_08309260(0x08339484, 0x0607729D, 1, code) };
    code
}

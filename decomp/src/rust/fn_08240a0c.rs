//! S865 stock function at 0x08240a0c — Rust port (Task IR4)
//! of the Task IJ readability rewrite in
//! `src/app/0824/app_fn_08240a0c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV4 (scoped volatile
//! helpers, FFI calls in their own scoped blocks,
//! control flow in safe code).
//!
//! Understanding: partial — the mechanics are fully
//! traced (a fallback chain: the first callee's
//! nonzero result wins, then the second callee's,
//! otherwise a third callee runs and a fourth is
//! called with the word at 0x1423A414 and the second
//! callee's zero result), but the chain's purpose is
//! not established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08240890(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082409c8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0825b42c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0825b850(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309850(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The fixed cell read for the fourth callee.
const FIXED_CELL: u32 = 0x1423A414;

/// Volatile word read at a raw address (the fixed
/// cell, read through the C's volatile discipline).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

#[no_mangle]
pub extern "C" fn fn_08240a0c(lead: u32, ctx1: u32, ctx2: u32, ctx3: u32) -> u32 {
    // FFI calls: each is its own scoped block.
    let mut result = unsafe { ext_0825b850(lead, ctx1, ctx2, ctx3) };
    if result == 0 {
        result = unsafe { ext_0825b42c(0, ctx1, ctx2, ctx3) };
        if result == 0 {
            unsafe { ext_08240890(1, ctx1, ctx2, ctx3) };
            let word = read_u32(FIXED_CELL);
            let sent = unsafe { ext_08309850(word, 4, 0x96, result) };
            // Stock calls the 0x08309850 veneer with a plain
            // bl; the barrier keeps the compiled form a call,
            // not a sibcall into the veneer.
            return core::hint::black_box(sent);
        }
    }
    unsafe { ext_082409c8(result, ctx1, ctx2, ctx3) }
}

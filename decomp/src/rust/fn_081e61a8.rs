//! S865 stock function at 0x081e61a8 — Rust port (Task IR3),
//! refactored under Task IV to the human-written bar.
//! Original: the readability rewrite in
//! `src/app/081e/app_fn_081e61a8.c`. Rewritten to idiom
//! standard v2 under Task IV4 (scoped volatile helpers,
//! FFI calls in their own scoped blocks, control flow
//! in safe code).
//!
//! What it does (traced from the body): forwards all four
//! arguments to the status helper; only a status of
//! exactly 2 continues — the word at 0x14230360 is passed
//! to the release helper (with -1 and the word's own
//! address), a non-zero result is returned, otherwise the
//! report helper runs and the result is the constant
//! 0x0601B4BE + 0x36. Any other status is returned as-is.

#![no_std]

extern "C" {
    fn ext_08267e20(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083090b0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309630(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309e10(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The fixed word cell passed to the release helper.
const WORD_CELL: u32 = 0x14230360;

/// Volatile word read at a raw address (the fixed
/// cell, read through the C's volatile discipline).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

#[no_mangle]
pub extern "C" fn fn_081e61a8(ctx0: u32, ctx1: u32, ctx2: u32, ctx3: u32) -> u32 {
    // FFI calls: each is its own scoped block.
    let status = unsafe { ext_08309630(ctx0, ctx1, ctx2, ctx3) };
    if status != 2 {
        return status;
    }
    let word = read_u32(WORD_CELL);
    let released = unsafe { ext_083090b0(word, 0xFFFFFFFF, ctx2, WORD_CELL) };
    if released != 0 {
        return released;
    }
    unsafe { ext_08309e10(0x0833936C, 0x0601B480, released, WORD_CELL) };
    // OC Phase 1 (NX R1 F10): stock tail-branches to the
    // error handler 0x08267e20 with (0x0601B4BE + 0x36,
    // 0x0601B4BE, 0x21A, WORD_CELL).
    unsafe { ext_08267e20(0x0601B4BEu32.wrapping_add(0x36), 0x0601B4BE, 0x21A, WORD_CELL) }
}

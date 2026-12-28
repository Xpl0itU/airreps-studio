//! S865 stock function at 0x08220c20 — Rust port (Task IR5)
//! of the Task IJ3 readability rewrite in
//! `src/app/0822/app_fn_08220c20.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV4 (scoped volatile
//! helpers, FFI calls in their own scoped blocks,
//! control flow in safe code).
//!
//! Understanding: partial — the mechanics are fully traced
//! (the byte at record + 6, offset by 0x1860, keys a callee
//! probe; a log call follows unconditionally, and the
//! result maps the probe's zero to 0 and any nonzero to
//! the error word 0x03FFFFF1), but what the probe checks
//! is not established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081e640c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The key byte is at record + 6.
const BYTE_OFF_6: u32 = 6;
/// The key offset added before the probe call.
const KEY_ADD: u32 = 0x1860;
/// The error word returned for a nonzero probe result.
const ERROR_WORD: u32 = 0x03FFFFF1;

/// Volatile byte read at a raw address (the caller's
/// record, read through the C's volatile discipline).
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

#[no_mangle]
pub extern "C" fn fn_08220c20(record: u32, fwd1: u32, fwd2: u32, fwd3: u32) -> u32 {
    let key_byte = read_u8(record.wrapping_add(BYTE_OFF_6));
    // FFI calls: each is its own scoped block.
    let probe = unsafe { ext_081e640c(key_byte.wrapping_add(KEY_ADD), fwd1, fwd2, fwd3) };
    unsafe { ext_08309260(0x08338C88, 0x06084570, 4, record) };
    if probe == 0 {
        0
    } else {
        ERROR_WORD
    }
}

//! S865 stock function at 0x082a8278 — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/082a/app_fn_082a8278.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV4 (scoped volatile
//! helpers, FFI calls in their own scoped blocks,
//! control flow in safe code).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a probe callee returning 0xFF short-circuits to 0;
//! otherwise a global counter byte at 0x14242404 + 2041
//! is decremented, two notification callees run with the
//! probe result, a word at 0xB0010000 + 752 is read and
//! discarded — the read is observable and kept — and 1
//! is returned), but what the counter meters is not
//! established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081fd344(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082989c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309070(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Global counter byte.
const CELL: u32 = 0x14242404 + 2041;
/// The cell whose word is read and discarded, as the
/// C performs it.
const DISCARDED_CELL: u32 = 0xB0010000 + 752;

/// Volatile byte read at a raw address (the counter
/// cell, read through the C's volatile discipline).
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

/// Volatile word read at a raw address.
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

#[no_mangle]
pub extern "C" fn fn_082a8278(ctx0: u32, ctx1: u32, ctx2: u32, ctx3: u32) -> u32 {
    // FFI call: the unsafe boundary.
    let probe = unsafe { ext_08309070(ctx0, ctx1, ctx2, ctx3) };
    if probe == 0xFF {
        return 0;
    }
    let counter = read_u8(CELL);
    write_u8(CELL, counter.wrapping_sub(1) as u8);
    // FFI calls: each is its own scoped block.
    unsafe { ext_081fd344(0, 0x0605BBA3, 1, probe) };
    unsafe { ext_082989c0(probe, 0x0605BBA3, 1, probe) };
    let _discarded = read_u32(DISCARDED_CELL);
    1
}

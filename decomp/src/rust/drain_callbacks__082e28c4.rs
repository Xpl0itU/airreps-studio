//! S865 stock function at 0x082e28c4 — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/082e/app_fn_082e28c4.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV3 (scoped volatile
//! helpers, the drain loop in safe code).
//!
//! Understanding: full (mechanics) — drains up to
//! three stored handler pointers at the first
//! argument's +296/+300/+304: each nonzero pointer
//! is invoked through the dispatch callee (the first
//! with the entry arguments, the others with a zero
//! fourth argument) and its slot is cleared. Returns
//! the third invocation's result, or zero when the
//! third slot was empty.

#![no_std]

extern "C" {
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The three handler slots sit at consecutive word
/// offsets from +296, in drain order (Task JU: computed
/// arithmetically — a materialised offset table landed
/// in .rodata, which the package path refuses).

/// Volatile word read at a raw address (the caller's
/// slot struct is a raw address of unprovable extent).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile word store at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn drain_callbacks__082e28c4(obj: u32, fwd1: u32, fwd2: u32, fwd3: u32) -> u32 {
    // Task NB-S3: unrolled to the C's straight-line
    // three-slot shape. The loop form recomputed the
    // slot address per iteration and paid loop
    // overhead plus a wide callee-saved prologue,
    // where the C walks the three slots in line.
    let handler = read_u32(obj.wrapping_add(296));
    if handler != 0 {
        unsafe { ext_08309150(handler, fwd1, fwd2, fwd3) };
        write_u32(obj.wrapping_add(296), 0);
    }
    let handler = read_u32(obj.wrapping_add(300));
    if handler != 0 {
        unsafe { ext_08309150(handler, fwd1, fwd2, 0) };
        write_u32(obj.wrapping_add(300), 0);
    }
    let handler = read_u32(obj.wrapping_add(304));
    if handler == 0 {
        return 0;
    }
    let result = unsafe { ext_08309150(handler, fwd1, fwd2, 0) };
    write_u32(obj.wrapping_add(304), 0);
    result
}

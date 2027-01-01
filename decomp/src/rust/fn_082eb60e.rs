//! S865 stock function at 0x082eb60e — Rust port (Task IR),
//! refactored under Task IV batch 2. Original: the Task IJ3
//! readability rewrite in `src/app/082e/app_fn_082eb60e.c`.
//!
//! What it does (traced from the body): asks a first callee
//! for a level, passing count - 1. If the level is at most
//! 8 (signed), a second callee runs on the value and
//! value + 1 with the count. Otherwise both the value and
//! count - 1 are shifted right by level - 8 under ARM
//! register-shift semantics and the second callee runs on
//! the shifted value, shifted + 1, and shifted count + 1.
//! The second callee's result is returned on both paths.

#![no_std]

extern "C" {
    fn ext_082eb394(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082eb4f2(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082eb59e(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// ARM register-shift semantics for a byte shift amount
// (the C's `>> (sh & 0xFF)` on this target): a count of
// 32 or more yields 0 for a logical shift. Rust's `>>`
// masks the count to 5 bits instead, so the C's counts
// are reproduced explicitly here.
#[inline(always)]
fn lsr32(x: u32, sh: u32) -> u32 {
    let s = sh & 0xFF;
    if s >= 32 { 0 } else { x >> s }
}

#[no_mangle]
pub extern "C" fn fn_082eb60e(word0: u32, value: u32, count: u32, word3: u32) -> u32 {
    let count_m1 = count.wrapping_sub(1);
    // FFI level call: the unsafe boundary. The chain binds
    // each ext_ name to the stock callee.
    let level = unsafe { ext_082eb394(count_m1, value, count, word3) };
    if (level as i32) <= 8 {
        // FFI tail call on the low-level path: the unsafe
        // boundary.
        return unsafe { ext_082eb4f2(word0, value, value.wrapping_add(1), count) };
    }
    let shift = level.wrapping_sub(8);
    let shifted = lsr32(value, shift);
    let shifted_count = lsr32(count_m1, shift).wrapping_add(1);
    // FFI call on the shifted path: the unsafe boundary.
    unsafe { ext_082eb4f2(word0, shifted, shifted.wrapping_add(1), shifted_count) };
    // OC fix (NX R3 F9): stock then forms value masked to
    // the low `shift` bits (register-shift semantics: a
    // shift byte of 32 or more leaves value unmasked) and
    // tail-calls 0x082EB59E(word0, masked, shift,
    // shifted_count); its result is the return.
    let shb = shift & 0xFF;
    let masked = if shb >= 32 {
        value
    } else {
        value & ((1u32 << shb) - 1)
    };
    unsafe { ext_082eb59e(word0, masked, shift, shifted_count) }
}

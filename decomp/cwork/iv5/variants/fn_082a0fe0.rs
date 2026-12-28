//! S865 stock function at 0x082a0fe0 — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/082a/app_fn_082a0fe0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a validation cascade over the length-prefixed buffer
//! at the first argument and the object returned by the
//! probe callee: each failed check exits through the same
//! tail callee with a distinct third argument — 0x24 for
//! the two early checks, 0x1E when the object's byte at
//! +5 matches the buffer's low bit — and a final dispatch
//! when all checks pass), but what is validated is not
//! established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_082a0c7a(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d0ab0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d0d90(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d2fdc(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Offset added to the probed object for the second
/// probe callee.
const PROBE_OFF_0X2B0: u32 = 0x2B0;
/// Offset of the flag byte in the probed object.
const FLAG_BYTE_OFF_658: u32 = 658;
/// Offset of the compared byte in the probed object.
const BYTE_OFF_5: u32 = 5;
/// The tag byte sits three bytes before the buffer end.
const TAG_BACK_OFF: u32 = 3;

/// Volatile halfword read at a raw address (the caller
/// buffer and the probed object are raw memory).
#[inline(always)]
fn read_u16(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

/// Volatile byte read at a raw address.
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

#[no_mangle]
pub extern "C" fn fn_082a0fe0(buffer: u32, fwd1: u32, fwd2: u32, _unused3: u32) -> u32 {
    let length = read_u16(buffer);
    let end = buffer.wrapping_add(length);
    let tag = read_u8(end.wrapping_sub(TAG_BACK_OFF));
    let probed = unsafe { ext_082d0ab0(tag, fwd1, fwd2, end) };
    let check = unsafe { ext_082d2fdc(0x13, probed.wrapping_add(PROBE_OFF_0X2B0), fwd2, end) };
    if check != 0 {
        unsafe { ext_082a0c7a(buffer, 0x13, 0x24, end) };
        return 0;
    }
    let flag = read_u8(probed.wrapping_add(FLAG_BYTE_OFF_658));
    if flag != 0 {
        unsafe { ext_082a0c7a(buffer, 0x13, 0x24, flag) };
        return 0;
    }
    let length_again = read_u16(buffer);
    let object_byte = read_u8(probed.wrapping_add(BYTE_OFF_5));
    let low_bit = read_u8(length_again.wrapping_add(buffer)) & 1;
    if object_byte == low_bit {
        unsafe { ext_082a0c7a(buffer, 0x13, 0x1E, low_bit) };
        return 0;
    }
    unsafe { ext_082d0d90(probed, 9, buffer, low_bit) };
    0
}

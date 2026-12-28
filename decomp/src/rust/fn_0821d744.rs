//! S865 stock function at 0x0821d744 — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/0821/app_fn_0821d744.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV4 (scoped volatile
//! helpers, FFI calls in their own scoped blocks,
//! control flow in safe code).
//!
//! Understanding: partial — the mechanics are fully traced
//! (fetches an object through the first callee; when the
//! object's word at +4 is zero it tries a second callee
//! with tag 0x0F, and on success sets the byte at +12,
//! emits the fixed log call with code 0 and returns 0;
//! otherwise the code is 0x30 for a nonzero first
//! argument, the byte is set and the log call carries
//! the code), but what the object or the codes mean is
//! not established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_082186b0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082186b8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The tested word is at object + 4.
const WORD_OFF_4: u32 = 4;
/// The flag byte set on both paths is at object + 12.
const BYTE_OFF_12: u32 = 12;

/// Volatile word read at a raw address (the fetched
/// object, read through the C's volatile discipline).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

#[no_mangle]
pub extern "C" fn fn_0821d744(key: u32, fwd1: u32, fwd2: u32, fwd3: u32) -> u32 {
    // FFI calls: each is its own scoped block.
    let object = unsafe { ext_082186b0(key, fwd1, fwd2, fwd3) };
    let word = read_u32(object.wrapping_add(WORD_OFF_4));
    if word == 0 {
        let second = unsafe { ext_082186b8(0x0F, word, fwd2, fwd3) };
        if second == 0 {
            write_u8(object.wrapping_add(BYTE_OFF_12), 1);
            unsafe { ext_08309260(0x08339484, 0x0608098F, 1, 0) };
            return 0;
        }
    }
    let code = if key == 0 { 0 } else { 0x30 };
    write_u8(object.wrapping_add(BYTE_OFF_12), 1);
    unsafe { ext_08309260(0x08339484, 0x0608098F, 1, code) };
    code
}

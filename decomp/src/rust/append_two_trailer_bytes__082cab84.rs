//! S865 stock function at 0x082cab84 — Rust port (Task IR5)
//! of the Task IJ4 readability rewrite in
//! `src/app/082c/append_two_trailer_bytes__082cab84.c`
//! (entry renamed by Task IS). Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV3 (scoped volatile
//! helpers, control flow in safe code).
//!
//! Understanding: full — appends two trailer bytes to the
//! length-prefixed buffer at the third argument: the byte
//! (second argument | ~1) at the current end and 0x11
//! after it, then a callee runs with the two end positions
//! kept distinct — the length halfword is reloaded after
//! the first store, exactly as the C renders it, because
//! the first store can land on the header. Returns the
//! buffer argument.

#![no_std]

extern "C" {
    fn ext_082cab0c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d11a0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Volatile halfword read at a raw address (the caller
/// buffer is a raw address of unprovable extent).
#[inline(always)]
fn read_u16(addr: u32) -> u16 {
    unsafe { core::ptr::read_volatile(addr as *const u16) }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

/// Current end of the length-prefixed buffer: the
/// length halfword is reloaded on every call, as in
/// the C (a store can land on the header).
#[inline(always)]
fn end_of(buf: u32) -> u32 {
    (read_u16(buf) as u32).wrapping_add(buf)
}

#[no_mangle]
pub extern "C" fn append_two_trailer_bytes__082cab84(
    fwd0: u32,
    byte_bits: u32,
    buf: u32,
    _a3: u32,
) -> u32 {
    let e1 = end_of(buf);
    write_u8(e1, (byte_bits | !1u32) as u8);
    let e2 = end_of(buf);
    write_u8(e2.wrapping_add(1), 0x11);
    unsafe { ext_082cab0c(fwd0.wrapping_add(0x91), e1.wrapping_add(2), e1, e2) };
    // SAFETY: FFI call to the chain-bound callee (stock's exit tail call).
    unsafe { ext_082d11a0(buf, 1, e1, e2) }
}

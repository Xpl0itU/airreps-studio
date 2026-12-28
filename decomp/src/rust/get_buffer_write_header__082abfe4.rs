//! S865 stock function at 0x082abfe4 — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/082a/get_buffer_write_header__082abfe4.c`
//! (entry renamed by Task IS). Behaviour transcribed
//! statement by statement; proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR4 /
//! adjudication-ir4.json). Rewritten to idiom standard
//! v2 under Task IV3 (scoped volatile helpers, control
//! flow in safe code).
//!
//! Understanding: full (mechanics) — obtains a buffer
//! from the allocator callee and stamps its write
//! header: length halfword 0x0C, bytes 9 and 3 at
//! +12/+13, the first argument's byte at +14 and the
//! second argument's halfword at +15. A failed
//! allocation returns zero untouched.

#![no_std]

extern "C" {
    fn ext_08309bb0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Header field offsets in the obtained buffer (the
// layout is the C's stamp order; roles beyond position
// are unestablished, so the names stay mechanical).
const LEN_HALF_0: u32 = 0;
const BYTE_12: u32 = 12;
const BYTE_13: u32 = 13;
const BYTE_14: u32 = 14;
const HALF_15: u32 = 15;

/// Volatile halfword store at a raw address (the
/// obtained buffer is a raw address of unprovable
/// extent, so it cannot be a safe slice).
#[inline(always)]
fn write_u16(addr: u32, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

#[no_mangle]
pub extern "C" fn get_buffer_write_header__082abfe4(
    byte_value: u32,
    halfword_value: u32,
    ctx2: u32,
    ctx3: u32,
) -> u32 {
    let buf = unsafe { ext_08309bb0(0x11, 2, ctx2, ctx3) };
    if buf == 0 {
        return 0;
    }
    write_u16(buf + LEN_HALF_0, 0x0C);
    write_u8(buf + BYTE_12, 9);
    write_u8(buf + BYTE_13, 3);
    write_u8(buf + BYTE_14, byte_value as u8);
    write_u16(buf + HALF_15, halfword_value as u16);
    buf
}

//! S865 stock function at 0x082dc472 — Rust port (Task IR2)
//! of the Task IJ4 readability rewrite in
//! `src/app/082d/app_fn_082dc472.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json). Rewritten to
//! idiom standard v2 under Task IV4 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, the
//! copy sequence in safe code).
//!
//! Name evidence (the C header's own description): the
//! body is a record copy from the second argument to
//! the first, mixing direct field copies with four
//! block-copy callees; the return value is the last
//! block copy's result.

#![no_std]

extern "C" {
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Volatile word read at a raw address (the two caller
/// records, read through the C's volatile discipline).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile halfword read at a raw address.
#[inline(always)]
fn read_u16(addr: u32) -> u16 {
    unsafe { core::ptr::read_volatile(addr as *const u16) }
}

/// Volatile byte read at a raw address.
#[inline(always)]
fn read_u8(addr: u32) -> u8 {
    unsafe { core::ptr::read_volatile(addr as *const u8) }
}

/// Volatile word store at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

/// Volatile halfword store at a raw address.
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
pub extern "C" fn copy_record__082dc472(dst: u32, src: u32, _unused2: u32, _unused3: u32) -> u32 {
    let w = read_u32(src);
    write_u32(dst, w);
    // FFI calls: each is its own scoped block.
    unsafe { ext_08309de0(dst.wrapping_add(4), src.wrapping_add(4), 0x03, w) };
    let b7 = read_u8(dst.wrapping_add(7));
    write_u8(dst.wrapping_add(7), b7 | 0x01);
    write_u8(dst.wrapping_add(8), read_u8(src.wrapping_add(7)));
    write_u8(dst.wrapping_add(9), read_u8(src.wrapping_add(8)));
    let h = read_u16(src.wrapping_add(10));
    write_u16(dst.wrapping_add(10), h);
    unsafe { ext_08309de0(dst.wrapping_add(0x0C), src.wrapping_add(0x0C), 0x05, h as u32) };
    write_u8(dst.wrapping_add(17), read_u8(src.wrapping_add(17)));
    let h2 = read_u16(src.wrapping_add(18));
    write_u16(dst.wrapping_add(18), h2);
    unsafe { ext_08309de0(dst.wrapping_add(0x14), src.wrapping_add(0x14), 0x08, h2 as u32) };
    let res = unsafe { ext_08309de0(dst.wrapping_add(0x1C), src.wrapping_add(0x1C), 0x10, h2 as u32) };
    write_u32(dst.wrapping_add(44), read_u32(src.wrapping_add(44)));
    write_u8(dst.wrapping_add(48), read_u8(src.wrapping_add(48)));
    write_u32(dst.wrapping_add(52), read_u32(src.wrapping_add(52)));
    write_u8(dst.wrapping_add(56), read_u8(src.wrapping_add(56)));
    let s57 = read_u8(src.wrapping_add(57));
    write_u16(dst.wrapping_add(60), s57 as u16);
    res
}

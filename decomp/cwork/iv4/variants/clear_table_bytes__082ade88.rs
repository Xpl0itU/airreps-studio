//! S865 stock function at 0x082ade88 — Rust port (Task IR2)
//! of the Task IJ4 readability rewrite in
//! `src/app/082a/app_fn_082ade88.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json). Rewritten to
//! idiom standard v2 under Task IV4 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, the
//! clear sequence in safe code).
//!
//! Name evidence: the body clears a scatter of bytes (and
//! one word) around the table base 0x04025B98, interleaved
//! with calls to the clear callee, and returns the tail
//! call's result. No argument is used.

#![no_std]

extern "C" {
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Table base; the cleared bytes sit at +0x1024..+0x1038.
const BASE: u32 = 0x04025B98;

/// Volatile byte store at a raw address (the fixed
/// table bytes, cleared through the C's volatile
/// discipline).
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

/// Volatile word store at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn clear_table_bytes__082ade88(_unused0: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    let p = BASE.wrapping_add(0x1025);
    write_u8(p.wrapping_add(1), 0);
    write_u8(p.wrapping_add(2), 0);
    write_u8(p.wrapping_add(3), 0);
    write_u8(BASE.wrapping_add(0x1025), 0);
    write_u8(BASE.wrapping_add(0x1031), 0);
    write_u8(BASE.wrapping_add(0x102E), 0);
    write_u8(BASE.wrapping_add(0x102B), 0);
    // FFI calls: each is its own scoped block.
    unsafe { ext_082665c0(0x04026BC4, 0, 0x02, 0x102B) };
    write_u8(BASE.wrapping_add(0x1030), 0);
    write_u8(BASE.wrapping_add(0x102F), 0);
    write_u8(BASE.wrapping_add(0x1024), 0);
    unsafe { ext_082665c0(0x142460A8, 0, 0x0438, 0x1024) };
    write_u8(BASE.wrapping_add(0x1033), 0);
    write_u32(BASE.wrapping_add(0x1034), 0);
    write_u8(BASE.wrapping_add(0x1038), 0);
    write_u8(0x14245374, 0);
    unsafe { ext_082665c0(0x14245388, 0, 0x16, 0x14245374) }
}

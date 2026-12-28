//! S865 stock function at 0x082a1484 — Rust port (Task IR4)
//! of the Task IJ readability rewrite in
//! `src/app/082a/app_fn_082a1484.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV3 (scoped volatile
//! helpers, control flow in safe code).
//!
//! Understanding: full (mechanics) — resolves a
//! record exactly as lookup_with_fallbacks__082a13e4
//! does (header halfword, key byte at record end - 3,
//! lookup callee), then dispatches on the byte at
//! the resolved record + 5: value 1 goes to the
//! submit callee with tag 0x44, anything else to the
//! fallback callee with the entry arguments. Returns
//! zero on both paths.

#![no_std]

extern "C" {
    fn ext_082d0ab0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d0d90(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Volatile halfword read at a raw address (the
/// caller-supplied record is a raw address of
/// unprovable extent).
#[inline(always)]
fn read_u16(addr: u32) -> u16 {
    unsafe { core::ptr::read_volatile(addr as *const u16) }
}

/// Volatile byte read at a raw address.
#[inline(always)]
fn read_u8(addr: u32) -> u8 {
    unsafe { core::ptr::read_volatile(addr as *const u8) }
}

#[no_mangle]
pub extern "C" fn resolve_and_dispatch__082a1484(
    record: u32,
    fwd1: u32,
    fwd2: u32,
    _a3: u32,
) -> u32 {
    let header = read_u16(record) as u32;
    let end = record.wrapping_add(header);
    let key = read_u8(end.wrapping_sub(3)) as u32;
    let found = unsafe { ext_082d0ab0(key, fwd1, fwd2, end) };
    let flag = read_u8(found.wrapping_add(5)) as u32;
    if flag == 1 {
        unsafe { ext_082d0d90(found, 0x44, record, flag) };
    } else {
        unsafe { ext_08309150(record, fwd1, fwd2, flag) };
    }
    0
}

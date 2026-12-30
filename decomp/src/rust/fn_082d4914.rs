//! S865 stock function at 0x082d4914 — Rust port (Task IR5)
//! of the Task IJ4 readability rewrite in
//! `src/app/082d/app_fn_082d4914.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped volatile
//! helpers, control flow in safe code).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a notification call carries the halfword reached
//! through the double pointer at the source record + 8,
//! then the destination record at the second argument plus
//! its length halfword is filled: constant tag bytes at
//! +2/+4/+3/+6/+7 and a field scatter from the source
//! record — word at +28, bytes and halfwords at +12..+24
//! in the C's exact order, odd offsets included — ending
//! with the same double-pointer halfword at +25), but what
//! the records represent is not established, so the entry
//! keeps its fn_ name. Returns the second argument.

#![no_std]

extern "C" {
    fn ext_081fd344(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d11a0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Source record offsets (mechanical).
const SRC_PTR_OFF_684: u32 = 684;
const SRC_INNER_PTR_OFF: u32 = 8;
const SRC_WORD_OFF_28: u32 = 28;

/// Volatile byte read at a raw address (the caller
/// records are raw memory).
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile halfword read at a raw address.
#[inline(always)]
fn read_u16(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

/// Volatile word read at a raw address.
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

/// Volatile halfword store at a raw address.
#[inline(always)]
fn write_u16(addr: u32, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
}

/// Volatile word store at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

/// The halfword reached through the source record's
/// double pointer at +8.
#[inline(always)]
fn inner_halfword(source: u32) -> u32 {
    read_u16(read_u32(source.wrapping_add(SRC_INNER_PTR_OFF)))
}

#[no_mangle]
pub extern "C" fn fn_082d4914(source_base: u32, dest_base: u32, _unused2: u32, _unused3: u32) -> u32 {
    let source = read_u32(source_base.wrapping_add(SRC_PTR_OFF_684));
    let dest = read_u16(dest_base).wrapping_add(dest_base);
    unsafe { ext_081fd344(0, 0x060CB80B, 3, inner_halfword(source)) };
    // The fill order is the C's exact order, odd
    // offsets included.
    write_u8(dest.wrapping_add(2), 9);
    write_u8(dest.wrapping_add(4), 0x10);
    write_u8(dest.wrapping_add(3), 0);
    write_u8(dest.wrapping_add(6), 0x17);
    write_u8(dest.wrapping_add(7), 0);
    write_u32(dest.wrapping_add(8), read_u32(source.wrapping_add(SRC_WORD_OFF_28)));
    write_u8(dest.wrapping_add(12), read_u8(source.wrapping_add(14)) as u8);
    write_u8(dest.wrapping_add(13), read_u8(source.wrapping_add(17)) as u8);
    write_u8(dest.wrapping_add(14), read_u8(source.wrapping_add(18)) as u8);
    write_u16(dest.wrapping_add(15), read_u16(source.wrapping_add(20)) as u16);
    write_u8(dest.wrapping_add(17), read_u8(source.wrapping_add(19)) as u8);
    write_u16(dest.wrapping_add(18), read_u16(source.wrapping_add(22)) as u16);
    write_u8(dest.wrapping_add(21), read_u8(source.wrapping_add(12)) as u8);
    write_u8(dest.wrapping_add(20), read_u8(source.wrapping_add(24)) as u8);
    write_u8(dest.wrapping_add(22), read_u8(source.wrapping_add(13)) as u8);
    write_u8(dest.wrapping_add(23), read_u8(source.wrapping_add(15)) as u8);
    write_u8(dest.wrapping_add(24), read_u8(source.wrapping_add(16)) as u8);
    let inner = inner_halfword(source);
    write_u16(dest.wrapping_add(25), inner as u16);
    // SAFETY: FFI call to the chain-bound callee (stock's exit tail call).
    unsafe { ext_082d11a0(dest_base, 6, 0x17, inner) }
}

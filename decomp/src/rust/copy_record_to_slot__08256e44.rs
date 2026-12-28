//! S865 stock function at 0x08256e44 — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/0825/app_fn_08256e44.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV3 (scoped volatile
//! helpers, named offset constants, control flow in safe
//! code).
//!
//! Understanding: full — the destination is the fixed
//! table at 0x1423B058, slot size 0x1C, indexed by the
//! first argument. The record at the third argument is
//! copied into the slot field by field (in the C's
//! order, which interleaves reads and writes), the
//! second argument lands as a halfword at slot + 4,
//! the fourth argument's byte at slot + 16, and the
//! halfword copied to slot + 8 is the return value.

#![no_std]

/// Fixed table base; slot stride is 0x1C.
const TABLE: u32 = 0x1423B058;
const STRIDE: u32 = 0x1C;

// Slot field offsets (the layout is the C's field order;
// roles beyond position are unestablished, so the names
// stay mechanical).
const SLOT_WORD_0: u32 = 0;
const SLOT_HALF_4: u32 = 4;
const SLOT_HALF_8: u32 = 8;
const SLOT_WORD_12: u32 = 12;
const SLOT_BYTE_16: u32 = 16;
const SLOT_WORD_20: u32 = 20;
const SLOT_BYTE_24: u32 = 24;
// Source record offsets, in the C's read order.
const SRC_WORD_0: u32 = 0;
const SRC_HALF_4: u32 = 4;
const SRC_HALF_6: u32 = 6;
const SRC_WORD_8: u32 = 8;
const SRC_WORD_12: u32 = 12;
const SLOT_HALF_6: u32 = 6;

/// Volatile word read at a raw address (the table slot
/// and the source record are raw addresses of
/// unprovable extent, so neither can be a safe slice).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile halfword read at a raw address.
#[inline(always)]
fn read_u16(addr: u32) -> u16 {
    unsafe { core::ptr::read_volatile(addr as *const u16) }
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
pub extern "C" fn copy_record_to_slot__08256e44(
    index: u32,
    field_halfword: u32,
    src: u32,
    field_byte: u32,
) -> u32 {
    let slot = TABLE.wrapping_add(STRIDE.wrapping_mul(index));
    write_u32(slot + SLOT_WORD_0, read_u32(src + SRC_WORD_0));
    write_u16(slot + SLOT_HALF_6, read_u16(src + SRC_HALF_4));
    write_u32(slot + SLOT_WORD_20, read_u32(src + SRC_WORD_12));
    let copied = read_u16(src + SRC_HALF_6) as u32;
    write_u16(slot + SLOT_HALF_8, copied as u16);
    write_u8(slot + SLOT_BYTE_16, field_byte as u8);
    write_u32(slot + SLOT_WORD_12, read_u32(src + SRC_WORD_8));
    write_u8(slot + SLOT_BYTE_24, 0);
    write_u16(slot + SLOT_HALF_4, field_halfword as u16);
    copied
}

//! S865 stock function at 0x082d057c — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/082d/app_fn_082d057c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV4 (scoped volatile
//! helpers with named offsets, FFI calls in their own
//! scoped blocks, control flow in safe code).
//!
//! Understanding: partial — the mechanics are fully
//! traced (when the byte reached through the first
//! argument's +16 pointer, at +4, equals 5: a callee
//! runs, the bit named by the struct's index byte at
//! +4 is cleared in the byte at 0x14242404 + 8, the
//! struct's first 0x28 bytes are cleared through the
//! clear callee, and the index byte is set to 0xFF),
//! but the record's role is not established, so the
//! entry keeps its fn_ name. The shift helper is the
//! C's own sh_lsl, with its carry cell.

#![no_std]

extern "C" {
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d1650(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The C's carry cell for sh_lsl (its static _shc).
static mut SHC: i32 = 0;
/// Bitset cell whose byte at +8 loses the cleared bit.
const BITSET: u32 = 0x14242404;
// The record's field offsets: the index byte, the
// word handed to the first callee, and the pointer
// word to the inner record.
const INDEX_OFF_4: u32 = 4;
const FIELD_OFF_8: u32 = 8;
const INNER_PTR_OFF_16: u32 = 16;

/// Volatile word read at a raw address (the caller-
/// supplied record, read through the C's volatile
/// discipline).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile byte read at a raw address.
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

/// The C's sh_lsl helper verbatim: variable-count
/// left shift recording the shifted-out bit in SHC.
/// The carry cell is written on every path, exactly
/// as in the C; it is private to this module, and each
/// write is the helper's single raw operation.
#[inline(always)]
fn sh_lsl(value: u32, count: u32) -> u32 {
    let count = count & 0xFF;
    if count == 0 {
        unsafe { SHC = -1 };
        return value;
    }
    if count < 32 {
        unsafe { SHC = ((value >> (32 - count)) & 1) as i32 };
        return value << count;
    }
    if count == 32 {
        unsafe { SHC = (value & 1) as i32 };
        return 0;
    }
    unsafe { SHC = 0 };
    0
}

#[no_mangle]
pub extern "C" fn fn_082d057c(record: u32, fwd1: u32, fwd2: u32, _unused3: u32) -> u32 {
    let inner = read_u32(record.wrapping_add(INNER_PTR_OFF_16));
    let kind = read_u8(inner.wrapping_add(INDEX_OFF_4));
    if kind != 5 {
        return 0;
    }
    let index = read_u8(record.wrapping_add(INDEX_OFF_4));
    let field = read_u32(record.wrapping_add(FIELD_OFF_8));
    // FFI call: the unsafe boundary.
    unsafe { ext_082d1650(field, fwd1, fwd2, kind) };
    let mask = sh_lsl(1, index) as u8;
    let cell = BITSET.wrapping_add(8);
    let cleared = read_u8(cell) as u8 & !mask;
    write_u8(cell, cleared);
    // FFI call: the unsafe boundary.
    unsafe { ext_082665c0(record, 0, 0x28, cleared as u32) };
    write_u8(record.wrapping_add(INDEX_OFF_4), 0xFF);
    1
}

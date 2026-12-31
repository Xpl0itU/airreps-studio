//! S865 stock function at 0x0826369c — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/0826/app_fn_0826369c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).
//!
//! Understanding: partial — the mechanics are fully
//! traced (logs, returns the log result unless the
//! word at 0x142404B8 equals the argument, in which
//! case it sets the byte at 0x142404AE and returns a
//! second callee's result), but the check's meaning
//! is not established, so the entry keeps its fn_
//! name.

#![no_std]

extern "C" {
    fn ext_0824079c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08263658(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The compared word cell.
const WORD_CELL: u32 = 0x142404B8;
/// The byte cell set on a match.
const BYTE_CELL: u32 = 0x142404AE;
/// The flag byte cell read after the second callee.
const FLAG_CELL: u32 = 0x142404AF;

/// Volatile word read at a raw address (the fixed cells
/// are raw memory).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

/// Volatile byte read at a raw address.
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

#[no_mangle]
pub extern "C" fn fn_0826369c(value: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    let logged = unsafe { ext_08309260(0x08338C18, 0x060BFFD3, 2, value) };
    if read_u32(WORD_CELL) != value {
        return logged;
    }
    write_u8(BYTE_CELL, 1);
    let second = unsafe { ext_0824079c(0, 4, 1, 0x14) };
    if read_u8(FLAG_CELL) != 1 {
        return second;
    }
    unsafe { ext_08263658(second, 4, 1, 0x14) }
}

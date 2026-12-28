//! S865 stock function at 0x081e9ff8 — Rust port (Task IR4)
//! of the Task IJ readability rewrite in
//! `src/app/081e/app_fn_081e9ff8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).
//!
//! Understanding: partial — the mechanics are fully
//! traced (logs; only the zero first argument with a
//! nonzero fourth proceeds: a callee derives a byte
//! that is published to the cell at 0x14230958, logged
//! again, and copied out through the third argument),
//! but the byte's meaning is not established, so the
//! entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08221b84(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Published byte cell.
const CELL: u32 = 0x14230958;

/// Volatile byte read at a raw address (the published
/// cell is raw memory at a fixed address).
#[inline(always)]
fn read_u8(addr: u32) -> u8 {
    unsafe { core::ptr::read_volatile(addr as *const u8) }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

#[no_mangle]
pub extern "C" fn fn_081e9ff8(input: u32, _unused1: u32, out: u32, gate: u32) -> u32 {
    let log_result = unsafe { ext_08309260(0x083388D0, 0x0601E01A, 3, input) };
    if input != 0 {
        return 0;
    }
    if gate == 0 {
        return 1;
    }
    let derived = unsafe { ext_08221b84(log_result, 0x0601E01A, 3, input) };
    write_u8(CELL, derived as u8);
    unsafe { ext_08309260(0x083388D0, 0x0601E076, 1, derived) };
    let published = read_u8(CELL);
    write_u8(out, published);
    1
}

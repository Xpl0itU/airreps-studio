//! S865 stock function at 0x082b8a94 — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/082b/state_byte_transition__082b8a94.c`
//! (entry renamed by Task IS). Behaviour transcribed
//! statement by statement; proof is the fw-opt
//! adjudication of this source through fw_opt_driver_rs.py
//! (see RESULTS-IR4 /
//! adjudication-ir4.json). Rewritten to idiom standard
//! v2 under Task IV3 (scoped volatile helpers, the
//! dispatch match in safe code).
//!
//! Understanding: full (mechanics) — a state-byte
//! transition: state 1 is terminal (returns 0); any
//! other nonzero state runs the assert-style callee
//! and returns 1; state 0 registers the object with
//! the callee at the table slot + 0x20C, sets the
//! state byte to 1, and returns 1.

#![no_std]

extern "C" {
    fn ext_08267dd4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d31c8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Table base cell for the registration call.
const TABLE_CELL: u32 = 0x14242404;
/// Registration slot offset from the table base.
const SLOT_OFF_20C: u32 = 0x20C;

/// Volatile byte read at a raw address.
#[inline(always)]
fn read_u8(addr: u32) -> u8 {
    unsafe { core::ptr::read_volatile(addr as *const u8) }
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

#[no_mangle]
pub extern "C" fn state_byte_transition__082b8a94(state_addr: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let state = read_u8(state_addr) as u32;
    match state {
        1 => 0,
        0 => {
            let table = read_u32(TABLE_CELL);
            unsafe { ext_082d31c8(table.wrapping_add(SLOT_OFF_20C), state_addr, 3, 0x17) };
            write_u8(state_addr, 1);
            1
        }
        other => {
            unsafe { ext_08267dd4(0x0832E881, 0x0832FDF6, 0xD0, other) };
            1
        }
    }
}

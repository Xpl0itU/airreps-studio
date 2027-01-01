//! S865 stock function at 0x082cacec — Rust port (Task IR4
//! batch 1), refactored and renamed under Task IV (name:
//! Task IS2 decision for this record). Original: the Task
//! IJ3 readability rewrite in
//! `src/app/082c/app_fn_082cacec.c`. Rewritten to idiom
//! standard v2 under Task IV5 (scoped volatile helpers,
//! FFI calls in their own scoped blocks, control flow in
//! safe code).
//!
//! What it does (traced from the body): a two-state
//! machine over the byte at `state_ptr`. State 0 enters
//! state 1 through the enter helper; state 1 enters
//! state 2 through the advance helper; state 2 is
//! terminal (returns 0). Any other state reports through
//! the diagnostic helper. Successful transitions return
//! 1. The helpers receive the table base read from
//! 0x14242DCC, offset by 0x2E8.

#![no_std]

extern "C" {
    fn ext_08267dd4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d31c8(_: u32, _: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d32dc(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Cell holding the table base.
const TABLE_BASE_CELL: u32 = 0x14242DCC;
/// Offset of the helpers' table from the base.
const TABLE_OFF: u32 = 0x2E8;

/// Volatile byte read at a raw address (the state byte
/// is caller memory).
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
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
pub extern "C" fn state_byte_transition__082cacec(state_ptr: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    let state = read_u8(state_ptr);
    let table = read_u32(TABLE_BASE_CELL).wrapping_add(TABLE_OFF);
    match state {
        1 => {
            unsafe { ext_082d31c8(table, state_ptr, 0, 0x1E, 1) };
            write_u8(state_ptr, 2);
            1
        }
        2 => 0,
        0 => {
            unsafe { ext_082d32dc(table, state_ptr, 0xA, TABLE_BASE_CELL) };
            write_u8(state_ptr, 1);
            1
        }
        _ => {
            unsafe { ext_08267dd4(0x0832E881, 0x083304F9, 0x33C, TABLE_BASE_CELL) };
            1
        }
    }
}

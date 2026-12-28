//! S865 stock function at 0x082cacec — Rust port (Task IR4
//! batch 1), refactored and renamed under Task IV (name:
//! Task IS2 decision for this record). Original: the Task
//! IJ3 readability rewrite in
//! `src/app/082c/app_fn_082cacec.c`.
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
    fn ext_082d31c8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d32dc(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn state_byte_transition__082cacec(state_ptr: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    // FFI calls and volatile accesses: the unsafe
    // boundary.
    unsafe {
        let state = core::ptr::read_volatile(state_ptr as *const u8) as u32;
        let table = core::ptr::read_volatile(0x14242DCC as *const u32).wrapping_add(0x2E8);
        match state {
            1 => {
                ext_082d31c8(table, state_ptr, 0, 0x1E);
                core::ptr::write_volatile(state_ptr as *mut u8, 2);
                1
            }
            2 => 0,
            0 => {
                ext_082d32dc(table, state_ptr, 0xA, 0x14242DCC);
                core::ptr::write_volatile(state_ptr as *mut u8, 1);
                1
            }
            _ => {
                ext_08267dd4(0x0832E881, 0x083304F9, 0x33C, 0x14242DCC);
                1
            }
        }
    }
}

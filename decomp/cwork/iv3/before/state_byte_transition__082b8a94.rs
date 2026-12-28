//! S865 stock function at 0x082b8a94 — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/082b/state_byte_transition__082b8a94.c`
//! (entry renamed by Task IS). Behaviour transcribed
//! statement by statement; proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR4 /
//! adjudication-ir4.json).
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

#[no_mangle]
pub extern "C" fn state_byte_transition__082b8a94(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses to the state
    // byte and the table cell: the unsafe boundary.
    unsafe {
        let state = core::ptr::read_volatile(a0 as *const u8) as u32;
        match state {
            1 => 0,
            0 => {
                let table = core::ptr::read_volatile(TABLE_CELL as *const u32);
                ext_082d31c8(table.wrapping_add(0x20C), a0, 3, 0x17);
                core::ptr::write_volatile(a0 as *mut u8, 1);
                1
            }
            other => {
                ext_08267dd4(0x0832E881, 0x0832FDF6, 0xD0, other);
                1
            }
        }
    }
}

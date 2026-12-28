//! S865 stock function at 0x082c5d40 — Rust port (Task IR5)
//! of the Task IJ3 readability rewrite in
//! `src/app/082c/app_fn_082c5d40.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: full (mechanics) — a state machine over
//! the state byte at a0, driven by the globals block whose
//! base word sits at 0x14242DCC: state 0 registers and
//! moves to 2, states 2 and 4 re-register with distinct
//! tags (0x2C / 0x2D) and advance to 3 and 5, state 3
//! either bails when the block's byte at +206 is set or
//! dispatches and moves to 4, state 5 is terminal, and
//! any other state raises the assert-style log call. The
//! discarded volatile reads of the block's byte at +5 in
//! states 2 and 4 are preserved.

#![no_std]

extern "C" {
    fn ext_08267dd4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d3114(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d31c8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d32dc(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Globals block base cell.
const W_CELL: u32 = 0x14242DCC;

#[no_mangle]
pub extern "C" fn state_byte_step__082c5d40(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses to the state byte
    // and the globals block, including the discarded
    // reads (they are observable): the unsafe boundary
    // (caller buffer, fixed address).
    unsafe {
        let w = core::ptr::read_volatile(W_CELL as *const u32);
        let st = core::ptr::read_volatile(a0 as *const u8) as u32;
        let base = w.wrapping_add(0x2E8);
        match st {
            0 => {
                core::ptr::write_volatile(w.wrapping_add(206) as *mut u8, 0);
                core::ptr::write_volatile(w.wrapping_add(208) as *mut u8, 2);
                ext_082d32dc(base, a0, 3, w);
                core::ptr::write_volatile(a0 as *mut u8, 2);
                1
            }
            2 => {
                let _ = core::ptr::read_volatile(w.wrapping_add(5) as *const u8);
                ext_082d31c8(base, a0, 1, 0x2C);
                core::ptr::write_volatile(a0 as *mut u8, 3);
                1
            }
            3 => {
                let b206 = core::ptr::read_volatile(w.wrapping_add(206) as *const u8) as u32;
                if b206 != 0 {
                    core::ptr::write_volatile(w.wrapping_add(208) as *mut u8, 0);
                    return 0;
                }
                ext_082d3114(a0, 9, 0, 2);
                core::ptr::write_volatile(a0 as *mut u8, 4);
                3
            }
            4 => {
                let _ = core::ptr::read_volatile(w.wrapping_add(5) as *const u8);
                ext_082d31c8(base, a0, 1, 0x2D);
                core::ptr::write_volatile(a0 as *mut u8, 5);
                1
            }
            5 => 0,
            _ => {
                ext_08267dd4(0x0832E881, 0x0832FF87, 0x15B2, w);
                1
            }
        }
    }
}

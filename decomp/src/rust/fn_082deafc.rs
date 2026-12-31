//! S865 stock function at 0x082deafc — Rust port (Task
//! IR8) of the Task IJ3 readability rewrite in
//! `src/app/082d/app_fn_082deafc.c`. Written to the Task
//! IX idiom standard v2: the length halfword, index
//! byte and slot word are read through the shared JD
//! volatile helpers, the one FFI call in its own unsafe
//! block, control flow in safe code. Proof is the
//! fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced
//! (the buffer's first halfword is its length; the
//! byte two before the buffer's end indexes a table of
//! 0x1B4-stride slots at 0x04025B98, and the slot's
//! +1552 word is handed to the callee with the slot's
//! coordinates; the first argument is returned), but
//! the table's meaning is not established, so the entry
//! keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_halfword_wide, read_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_082dea28(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309200(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082deafc(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let len = read_halfword_wide(a0);
    let end = len + a0;
    let idx = read_byte(end - 2);
    let slot = 0x1B4 * idx + 0x04025B98;
    let w = read_word(slot + 1552);
    unsafe { ext_082dea28(w, 0x1B4, 0x04025B98, slot) };
    // Task OY-B: re-applied OC P1D fix (was reverted) — stock
    // ends with a tail call to thunk 0x08309200.
    unsafe { ext_08309200(a0, 0, 0x04025B98, slot) }
}

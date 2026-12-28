//! S865 stock function at 0x082b109c — Rust port (Task IR7)
//! of the Task IJ2 readability rewrite in
//! `src/app/082b/state_byte_transition__082b109c.c`.
//! Written to the Task IX idiom standard v2: every
//! volatile access goes through the shared JD helpers,
//! each FFI call in its own unsafe block, control flow
//! in safe code. The state-0 arm's byte load at the
//! block +5 feeds no consumer in the C and is kept only
//! as a load — a dead volatile load, transcribed per
//! the IR6 precedent. Proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR7 / adjudication-ir7.json).
//!
//! Understanding: full — the state byte at the first
//! argument dispatches over the block at the cell
//! 0x14242404: state 0 runs a callee on the block
//! +0x20C with the constants 2 and 0x22, sets the state
//! to 1 and returns 1; state 1 reads the byte at the
//! block +158, selects 0x1A when it is zero (else 0),
//! runs a callee on the selection, the block and that
//! byte, and returns 0 when the result is nonzero, 2
//! when zero; any other state logs and returns 1. The
//! second and fourth arguments are unused.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_word, write_byte};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08267dd4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082b0938(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d31c8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn state_byte_transition__082b109c(a0: u32, _a1: u32, a2: u32, _a3: u32) -> u32 {
    let g = read_word(0x14242404);
    let b = read_byte(a0);
    if b == 0 {
        let _ = read_byte(g + 5);
        unsafe { ext_082d31c8(g + 0x20C, a0, 2, 0x22) };
        write_byte(a0, 1);
        return 1;
    }
    if b == 1 {
        let w = read_byte(g + 158);
        let sel = if w == 0 { 0x1A } else { 0 };
        let t = unsafe { ext_082b0938(sel, g, a2, w) };
        return if t != 0 { 0 } else { 2 };
    }
    unsafe { ext_08267dd4(0x0832E881, 0x0832FA22, 0x57B, b) };
    1
}

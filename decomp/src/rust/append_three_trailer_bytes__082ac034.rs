//! S865 stock function at 0x082ac034 — Rust port (Task IR7)
//! of the Task IJ3 readability rewrite in
//! `src/app/082a/append_three_trailer_bytes__082ac034.c`.
//! Written to the Task IX idiom standard v2: the volatile
//! accesses go through the shared JD helpers, the one
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR7
//! / adjudication-ir7.json).
//!
//! Understanding: full — the length halfword at the
//! second argument gives the end of the block; the
//! bytes 7, 0xFF and the low byte of the first argument
//! are stored at the end and the two following bytes,
//! a callee is run on the byte after those with the
//! third argument + 6, count 6 and the end address, and
//! the block pointer is returned.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_halfword_wide, write_byte};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082bba60(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn append_three_trailer_bytes__082ac034(a0: u32, block: u32, a2: u32, _a3: u32) -> u32 {
    let len = read_halfword_wide(block);
    let end = block + len;
    write_byte(end, 7);
    write_byte(end + 1, 0xFF);
    write_byte(end + 2, a0 as u8);
    unsafe { ext_08309de0(end + 3, a2 + 6, 6, end) };
    // SAFETY: FFI call to the chain-bound callee (stock's exit tail call).
    unsafe { ext_082bba60(block, a2, 6, end) }
}

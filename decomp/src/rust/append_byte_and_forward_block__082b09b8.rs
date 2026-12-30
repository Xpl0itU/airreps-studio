//! S865 stock function at 0x082b09b8 — Rust port (Task IR7)
//! of the Task IJ4 readability rewrite in
//! `src/app/082b/append_byte_and_forward_block__082b09b8.c`.
//! Written to the Task IX idiom standard v2: the volatile
//! accesses go through the shared JD helpers, each FFI
//! call in its own unsafe block, control flow in safe
//! code. Proof is the fw-opt adjudication of this source
//! through fw_opt_driver_rs.py (see RESULTS-IR7 /
//! adjudication-ir7.json).
//!
//! Understanding: full — a callee first appends to the
//! block at the second argument (arguments: the first
//! argument, 1, 0x11, the block); the block's length
//! halfword at its start then gives the offset at which
//! the byte 0x7B is stored, and a second callee is run
//! on the following byte with the fixed source
//! 0x142423B4, count 0x10 and the length; the block
//! pointer is returned.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_halfword_wide, write_byte};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_082cf634(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d11a0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn append_byte_and_forward_block__082b09b8(a0: u32, block: u32, _a2: u32, _a3: u32) -> u32 {
    unsafe { ext_082cf634(a0, 1, 0x11, block) };
    let h = read_halfword_wide(block);
    write_byte(block + h, 0x7B);
    unsafe { ext_08309de0(block + h + 1, 0x142423B4, 0x10, h) };
    // SAFETY: FFI call to the chain-bound callee (stock's exit tail call).
    unsafe { ext_082d11a0(block, 2, 0x10, h) }
}

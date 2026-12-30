//! S865 stock function at 0x082d4b00 — Rust port (Task
//! IR9) of the Task IJ3 readability rewrite in
//! `src/app/082d/get_buffer_write_header__082d4b00.c`.
//! Written to the Task IX idiom standard v2: all memory
//! access through the shared JD volatile helpers, the
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR9
//! / adjudication-ir9.json).
//!
//! Understanding: full — a buffer is obtained from the
//! allocator callee (kind 4, class 3); the header at
//! its head is stamped with the total length 12 as a
//! halfword, the byte 1 at +15, and the head halfword
//! of the record the first argument points to (through
//! its +680 word) at +16; the buffer pointer is
//! returned, or 0 when the allocation fails.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_halfword_wide, read_word, write_byte, write_halfword};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_082acbd0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082abc2c(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn get_buffer_write_header__082d4b00(
    a0: u32,
    _a1: u32,
    a2: u32,
    a3: u32,
) -> u32 {
    let p = unsafe { ext_082acbd0(4, 3, a2, a3) };
    if p == 0 {
        return 0;
    }
    write_halfword(p, 12);
    let q = p + 12;
    write_byte(q + 3, 1);
    let inner = read_word(a0 + 680);
    let hw = read_halfword_wide(inner);
    write_halfword(q + 4, hw as u16);
    // SAFETY: FFI call to the chain-bound callee (stock's exit tail call).
    unsafe { ext_082abc2c(p, 3, hw, q) }
}

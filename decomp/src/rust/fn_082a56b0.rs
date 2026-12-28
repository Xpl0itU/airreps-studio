//! S865 stock function at 0x082a56b0 — Rust port (Task
//! IR8) of the Task IJ3 readability rewrite in
//! `src/app/082a/app_fn_082a56b0.c`. Written to the Task
//! IX idiom standard v2: the fixed byte at 0x142422A4
//! and the callee-returned buffer's length halfword are
//! read through the shared JD volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR8
//! / adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! lookup callee returns a buffer or 0, the 0 case
//! returning 1; the buffer's first halfword is its
//! length, the byte at length + 6 receives the fixed
//! byte, and the byte and the end pointer are passed to
//! the two tail calls), but the buffer's meaning is not
//! established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_halfword_wide, write_byte};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_082abc2c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082abdb2(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082a56b0(a0: u32, _a1: u32, a2: u32, a3: u32) -> u32 {
    let p = unsafe { ext_082abdb2(0x0C09, 2, a2, a3) };
    if p == 0 {
        return 1;
    }
    let b = read_byte(0x142422A4 + 16);
    let len = read_halfword_wide(p);
    let end = len + p;
    write_byte(end + 6, b as u8);
    unsafe { ext_08309150(a0, 2, b, end) };
    unsafe { ext_082abc2c(p, 2, b, end) };
    0
}

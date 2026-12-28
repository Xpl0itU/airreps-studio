//! S865 stock function at 0x08264bd4 — Rust port (Task IR7)
//! of the Task IJ3 readability rewrite in
//! `src/app/0826/alloc_buffer_0x408_init__08264bd4.c`.
//! Written to the Task IX idiom standard v2: the
//! volatile stores go through the shared JD helpers,
//! each FFI call in its own unsafe block, control flow
//! in safe code. Proof is the fw-opt adjudication of
//! this source through fw_opt_driver_rs.py (see
//! RESULTS-IR7 / adjudication-ir7.json).
//!
//! Understanding: full — a buffer of 0x408 bytes is
//! allocated by a callee on the last three arguments
//! (null returns ~0); a second callee initialises it
//! over its full length, the word 0x80 is stored at
//! +1028, a third callee's result is stored as a
//! halfword at +1024, two more callees run over the
//! buffer with the constant 0x80, and 0 is returned.
//! The first argument is unused.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{write_halfword, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081cb184(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0822b1f4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309090(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083096b0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn alloc_buffer_0x408_init__08264bd4(_a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let p = unsafe { ext_083096b0(0x408, a1, a2, a3) };
    if p == 0 {
        return 0xFFFFFFFF;
    }
    unsafe { ext_082665c0(p, 0, 0x408, a3) };
    write_word(p + 1028, 0x80);
    let h = unsafe { ext_081cb184(p, 0, 0x408, 0x80) };
    write_halfword(p + 1024, h as u16);
    unsafe { ext_0822b1f4(p, 0, 0x408, 0x80) };
    unsafe { ext_08309090(p, 0, 0x408, 0x80) };
    0
}

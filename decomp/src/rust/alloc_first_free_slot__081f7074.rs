//! S865 stock function at 0x081f7074 — Rust port (Task
//! IR8) of the Task IJ2 readability rewrite in
//! `src/app/081f/alloc_first_free_slot__081f7074.c`.
//! Written to the Task IX idiom standard v2: the list
//! head and flag bytes are read through the shared JD
//! volatile helpers (the head word is reloaded after
//! the clear callee, as the C rewrite reloads it), the
//! scan is a bounded range loop in safe code, the one
//! FFI call in its own unsafe block. Proof is the
//! fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! Understanding: full — a ten-slot table at the head
//! word in 0x1423133C, slots of 20 bytes with a flag
//! byte at +16; the first slot whose flag is clear is
//! cleared through the callee, marked 1 through the
//! reloaded head, and returned; a null head or a full
//! table returns 0.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_word, write_byte};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const HEAD_CELL: u32 = 0x1423133C;

#[no_mangle]
pub extern "C" fn alloc_first_free_slot__081f7074(
    _a0: u32,
    _a1: u32,
    _a2: u32,
    _a3: u32,
) -> u32 {
    let head = read_word(HEAD_CELL);
    if head == 0 {
        return 0;
    }
    for i in 0..10u32 {
        let off = 20 * i;
        let b = read_byte(head + 0x10 + off);
        if b == 0 {
            unsafe { ext_082665c0(head + off, 0, 0x14, i) };
            let w = read_word(HEAD_CELL);
            write_byte(w + off + 16, 1);
            return w + off;
        }
    }
    0
}

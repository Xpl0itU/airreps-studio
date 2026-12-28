//! S865 stock function at 0x082abea4 — Rust port (Task
//! IR8) of the Task IJ2 readability rewrite in
//! `src/app/082a/get_buffer_write_header__082abea4.c`.
//! Written to the Task IX idiom standard v2: the header
//! fields are written through the shared JD volatile
//! helpers, the one FFI call in its own unsafe block,
//! control flow in safe code. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! Understanding: full — a buffer of 22 * first
//! argument + 0xF bytes is allocated (failure returns
//! the allocator's 0), its header halfword 0x0C and the
//! bytes 0x15, 0x17 and the first argument's low byte
//! are planted at +12/+13/+14, and the buffer is
//! returned.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{write_byte, write_halfword};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08309bb0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn get_buffer_write_header__082abea4(
    a0: u32,
    _a1: u32,
    a2: u32,
    a3: u32,
) -> u32 {
    let v = unsafe { ext_08309bb0(22 * a0 + 0x0F, 2, a2, a3) };
    if v == 0 {
        return v;
    }
    write_halfword(v, 0x0C);
    write_byte(v + 12, 0x15);
    write_byte(v + 13, 0x17);
    write_byte(v + 14, a0 as u8);
    v
}

//! S865 stock function at 0x081cc200 — Rust port (Task
//! NV-B) of the C source of record in
//! `decomp/src/app/081c/leaf_movs_str_str_strb.c`. Idiom standard v2; proof via
//! fw_opt_driver_rs.py (see RESULTS-NVB).
//!
//! Understanding: full (mechanics) — zeroes the words at +0x24/+0x48 and the bytes at +0x18/+0x19/+0x20/+0xf of the record at a0, and masks the byte at +0xe with 2; returns a0.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, write_byte, write_word};

#[no_mangle]
pub extern "C" fn leaf_movs_str_str_strb__081cc200(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    write_word(a0 + 0x24, 0);
    write_word(a0 + 0x48, 0);
    write_byte(a0 + 0x18, 0);
    write_byte(a0 + 0x19, 0);
    write_byte(a0 + 0x20, 0);
    let b = read_byte(a0 + 0x0E);
    write_byte(a0 + 0x0E, (b & 2) as u8);
    write_byte(a0 + 0x0F, 0);
    a0
}

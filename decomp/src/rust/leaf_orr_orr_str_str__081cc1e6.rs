//! S865 stock function at 0x081cc1e6 — Rust port (Task
//! NV-B) of the C source of record in
//! `decomp/src/app/081c/leaf_orr_orr_str_str.c`. Idiom standard v2; proof via
//! fw_opt_driver_rs.py (see RESULTS-NVB).
//!
//! Understanding: full (mechanics) — stores a2|(a1<<8) at +0x24, a3|0x100 at +0x48, byte 3 at +0x18, and sets bit 0 of the byte at +0xe of the record at a0; returns a0.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, write_byte, write_word};

#[no_mangle]
pub extern "C" fn leaf_orr_orr_str_str__081cc1e6(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let word_24 = a2 | (a1 << 8);
    let word_48 = a3 | 0x100;
    write_word(a0 + 0x24, word_24);
    write_word(a0 + 0x48, word_48);
    write_byte(a0 + 0x18, 3);
    let b = read_byte(a0 + 0x0E);
    write_byte(a0 + 0x0E, (b | 1) as u8);
    a0
}

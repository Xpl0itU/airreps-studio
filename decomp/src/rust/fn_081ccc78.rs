//! S865 stock function at 0x081ccc78 — Rust port (Task
//! NV-B) of the C source of record in
//! `decomp/src/app/081c/app_fn_081ccc78.c`. Idiom standard v2; proof via
//! fw_opt_driver_rs.py (see RESULTS-NVB).
//!
//! Understanding: partial — rejects (returns ~1) when a0 exceeds 0x15; otherwise, for the entry from the table at 0x0830C368 + (a0<<2), zeroes the word at +8, shifts the word at +40 by the byte at +5 (shared arm_lsl; the C's sh_lsl carry cell is written but never read) and stores the result at +80; returns 0. The render's frame never escapes and is not materialised.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{arm_lsl, read_byte, read_word, write_word};

const ENTRY_TABLE: u32 = 0x0830C368;

#[no_mangle]
pub extern "C" fn fn_081ccc78(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    if a0 > 0x15 {
        return !1u32;
    }
    let entry = read_word(ENTRY_TABLE + (a0 << 2));
    write_word(entry + 8, 0);
    let word = read_word(entry + 40);
    let shift = read_byte(entry + 5);
    let shifted = arm_lsl(word, shift);
    write_word(entry + 80, shifted);
    0
}

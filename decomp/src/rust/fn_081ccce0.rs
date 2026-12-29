//! S865 stock function at 0x081ccce0 — Rust port (Task
//! NV-B) of the C source of record in
//! `decomp/src/app/081c/app_fn_081ccce0.c`. Idiom standard v2; proof via
//! fw_opt_driver_rs.py (see RESULTS-NVB).
//!
//! Understanding: partial — rejects (returns ~1) when a0 exceeds 0x15; otherwise stores byte 1 at +7 of the entry from the table at 0x0830C368 + (a0<<2) and returns 0. The render's frame never escapes and is not materialised.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_word, write_byte};

const ENTRY_TABLE: u32 = 0x0830C368;

#[no_mangle]
pub extern "C" fn fn_081ccce0(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    if a0 > 0x15 {
        return !1u32;
    }
    let entry = read_word(ENTRY_TABLE + (a0 << 2));
    write_byte(entry + 7, 1);
    0
}

//! S865 stock function at 0x081cc7f0 — Rust port (Task
//! NV-B) of the C source of record in
//! `decomp/src/app/081c/app_fn_081cc7f0.c`. Idiom standard v2; proof via
//! fw_opt_driver_rs.py (see RESULTS-NVB).
//!
//! Understanding: partial — loads the entry pointer from the table at 0x0830C368 + (a0<<2), zeroes its words at +8/+4/+0/+12/+28/+48/+52/+24 (render order), stores 0x8000 at +16, and returns a0. The render's frame never escapes and is not materialised.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_word, write_word};

const TABLE: u32 = 0x0830C368;

#[no_mangle]
pub extern "C" fn fn_081cc7f0(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let entry = read_word(TABLE + (a0 << 2));
    write_word(entry + 8, 0);
    write_word(entry + 4, 0);
    write_word(entry, 0);
    write_word(entry + 12, 0);
    write_word(entry + 28, 0);
    write_word(entry + 48, 0);
    write_word(entry + 52, 0);
    write_word(entry + 24, 0);
    write_word(entry + 16, 0x8000);
    a0
}

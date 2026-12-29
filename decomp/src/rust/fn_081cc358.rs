//! S865 stock function at 0x081cc358 — Rust port (Task
//! NV-B) of the C source of record in
//! `decomp/src/app/081c/app_fn_081cc358.c`. Idiom standard v2; proof via
//! fw_opt_driver_rs.py (see RESULTS-NVB).
//!
//! Understanding: partial — zeroes twenty word fields of the record at a0, in the render's store order; returns a0. The render's frame never escapes and is not materialised.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::write_word;

#[no_mangle]
pub extern "C" fn fn_081cc358(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    write_word(a0 + 28, 0);
    write_word(a0 + 36, 0);
    write_word(a0 + 8, 0);
    write_word(a0 + 12, 0);
    write_word(a0 + 20, 0);
    write_word(a0 + 24, 0);
    write_word(a0 + 32, 0);
    write_word(a0 + 44, 0);
    write_word(a0 + 52, 0);
    write_word(a0 + 56, 0);
    write_word(a0 + 64, 0);
    write_word(a0 + 48, 0);
    write_word(a0 + 68, 0);
    write_word(a0 + 72, 0);
    write_word(a0 + 76, 0);
    write_word(a0 + 80, 0);
    write_word(a0 + 84, 0);
    write_word(a0 + 88, 0);
    write_word(a0 + 96, 0);
    write_word(a0 + 92, 0);
    a0
}

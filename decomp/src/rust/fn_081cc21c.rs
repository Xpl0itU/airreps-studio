//! S865 stock function at 0x081cc21c — Rust port (Task
//! NV-B) of the C source of record in
//! `decomp/src/app/081c/app_fn_081cc21c.c`. Idiom standard v2; proof via
//! fw_opt_driver_rs.py (see RESULTS-NVB).
//!
//! Understanding: partial — stores the constant 0x01010801 as a word at a0+20 and returns a0. The render's frame is written by no read and never escapes, so it is not materialised.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::write_word;

#[no_mangle]
pub extern "C" fn fn_081cc21c(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    write_word(a0 + 20, 0x01010801);
    a0
}

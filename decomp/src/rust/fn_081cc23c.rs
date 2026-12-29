//! S865 stock function at 0x081cc23c — Rust port (Task
//! NV-B) of the C source of record in
//! `decomp/src/app/081c/app_fn_081cc23c.c`. Idiom standard v2; proof via
//! fw_opt_driver_rs.py (see RESULTS-NVB).
//!
//! Understanding: partial — stores one of two constants as a word at a0+20, selected by whether a1 is zero (0x01000801) or not (0x00010801); returns a0. The render's frame never escapes and is not materialised.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::write_word;

#[no_mangle]
pub extern "C" fn fn_081cc23c(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    let value = if a1 != 0 { 0x00010801 } else { 0x01000801 };
    write_word(a0 + 20, value);
    a0
}

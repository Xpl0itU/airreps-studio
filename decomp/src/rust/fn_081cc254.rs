//! S865 stock function at 0x081cc254 — Rust port (Task
//! NV-B) of the C source of record in
//! `decomp/src/app/081c/app_fn_081cc254.c`. Idiom standard v2; proof via
//! fw_opt_driver_rs.py (see RESULTS-NVB).
//!
//! Understanding: partial — maps the low 7 bits of the word at a0+16 to a small code: values above 8 dispatch on 0x10/0x20/0x40, values 1..8 dispatch through the render's decrement-and-switch (case 0 also tests bit 0x10 of the word at a0+40). The render's frame never escapes and is not materialised.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::read_word;

#[no_mangle]
pub extern "C" fn fn_081cc254(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let v = read_word(a0 + 16) & 0x7F;
    if v > 8 {
        if v == 0x20 {
            return 7;
        }
        if v == 0x40 {
            return 8;
        }
        if v == 0x10 {
            return 6;
        }
        return 0;
    }
    if v == 0 {
        return 0;
    }
    match v - 1 {
        0 => {
            let w = read_word(a0 + 40);
            if w & 0x10 != 0 {
                3
            } else {
                1
            }
        }
        1 => 5,
        3 => 4,
        7 => 2,
        _ => 0,
    }
}

//! S865 stock function at 0x081cc444 — Rust port (Task
//! NV-B) of the C source of record in
//! `decomp/src/app/081c/app_fn_081cc444.c`. Idiom standard v2; proof via
//! fw_opt_driver_rs.py (see RESULTS-NVB).
//!
//! Understanding: partial — NVIC-style enable: when the low byte of a0 is at most 0x24, stores the bit (low byte & 0x1F) into the word at 0xE000E100 + ((a0>>5)<<2) and returns 0; otherwise returns ~2. The render's frame never escapes and is not materialised.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::write_word;

const NVIC_BASE: u32 = 0xE000E100;

#[no_mangle]
pub extern "C" fn fn_081cc444(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let low = a0 & 0xFF;
    if low > 0x24 {
        return !2u32;
    }
    let bit = 1u32 << (low & 0x1F);
    write_word(NVIC_BASE + ((a0 >> 5) << 2), bit);
    0
}

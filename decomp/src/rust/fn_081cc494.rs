//! S865 stock function at 0x081cc494 — Rust port (Task
//! NV-B) of the C source of record in
//! `decomp/src/app/081c/app_fn_081cc494.c`. Idiom standard v2; proof via
//! fw_opt_driver_rs.py (see RESULTS-NVB).
//!
//! Understanding: partial — NVIC-style pending test: when the low byte of a0 is at most 0x24, reads the word at 0xE000E100 + (((a0>>5)+0x40)<<2) and returns 1 when the bit (low byte & 0x1F) is set, else 0; above 0x24 returns 0xFF. The sh_lsr carry cell is written but never read. The render's frame never escapes and is not materialised.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{arm_lsr, read_word};

const NVIC_BASE: u32 = 0xE000E100;

#[no_mangle]
pub extern "C" fn fn_081cc494(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let low = a0 & 0xFF;
    if low > 0x24 {
        return 0xFF;
    }
    let index = arm_lsr(a0, 5).wrapping_add(0x40);
    let word = read_word(NVIC_BASE + (index << 2));
    let bit = 1u32 << (low & 0x1F);
    if word & bit != 0 {
        1
    } else {
        0
    }
}

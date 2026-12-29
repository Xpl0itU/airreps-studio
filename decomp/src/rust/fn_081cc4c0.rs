//! S865 stock function at 0x081cc4c0 — Rust port (Task
//! NV-B) of the C source of record in
//! `decomp/src/app/081c/app_fn_081cc4c0.c`. Idiom standard v2; proof via
//! fw_opt_driver_rs.py (see RESULTS-NVB).
//!
//! Understanding: partial — like fn_081cc444 but the target word index is (a0>>5)+0x60. The sh_lsr carry cell is written but never read. The render's frame never escapes and is not materialised.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{arm_lsr, write_word};

const NVIC_BASE: u32 = 0xE000E100;

#[no_mangle]
pub extern "C" fn fn_081cc4c0(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let low = a0 & 0xFF;
    if low > 0x24 {
        return !2u32;
    }
    let index = arm_lsr(a0, 5).wrapping_add(0x60);
    let bit = 1u32 << (low & 0x1F);
    write_word(NVIC_BASE + (index << 2), bit);
    0
}

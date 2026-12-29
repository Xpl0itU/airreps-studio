//! S865 stock function at 0x081cc9ac — Rust port (Task
//! NV-B) of the C source of record in
//! `decomp/src/app/081c/app_fn_081cc9ac.c`. Idiom standard v2; proof via
//! fw_opt_driver_rs.py (see RESULTS-NVB).
//!
//! Understanding: partial — computes (a0-8) & 0xFF: when it exceeds 3, stores 1<<(a0-12) (ARM shift semantics via the shared arm_lsl) at 0xC9000010 and returns a0-12; otherwise stores 1<<(a0-8) at 0xA00A0010 and returns a0. The render's frame never escapes and is not materialised.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{arm_lsl, write_word};

#[no_mangle]
pub extern "C" fn fn_081cc9ac(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let shifted_base = a0.wrapping_sub(8);
    if (shifted_base & 0xFF) > 3 {
        let result = a0.wrapping_sub(12);
        write_word(0xC9000010, arm_lsl(1, result));
        result
    } else {
        write_word(0xA00A0010, arm_lsl(1, shifted_base));
        a0
    }
}

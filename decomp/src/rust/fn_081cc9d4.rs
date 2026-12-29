//! S865 stock function at 0x081cc9d4 — Rust port (Task
//! NV-B) of the C source of record in
//! `decomp/src/app/081c/app_fn_081cc9d4.c`. Idiom standard v2; proof via
//! fw_opt_driver_rs.py (see RESULTS-NVB).
//!
//! Understanding: partial — tests two adjacent bits of a mask word: the mask address and the bit position come from a0 (a0 <= 7: mask at 0xA0010000, bit 2*a0; a0 >= 8 with (a0-8)&0xFF <= 3: mask at 0xA00A0000, bit 2*(a0-8); larger: mask at 0xC9000000, bit 2*(a0-12)). Returns 0 when the first bit is set, 1 when only the second is clear, 0 when the second is set. Shifts use the shared arm_lsl (the C's sh_lsl carry cell is written but never read); the render's frame save/restore is dead and not materialised.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{arm_lsl, read_word};

#[inline(always)]
fn test_bits(value: u32, mask_addr: u32) -> u32 {
    let word = read_word(mask_addr);
    let shifted = arm_lsl(value, 1);
    let first = arm_lsl(1, shifted);
    if first & word != 0 {
        return 0;
    }
    let word2 = read_word(mask_addr);
    let second = arm_lsl(1, shifted.wrapping_add(1));
    if second & word2 == 0 {
        1
    } else {
        0
    }
}

#[no_mangle]
pub extern "C" fn fn_081cc9d4(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    if a0 > 7 {
        let reduced = a0.wrapping_sub(8);
        if (reduced & 0xFF) > 3 {
            return test_bits(a0.wrapping_sub(12), 0xC9000000);
        }
        return test_bits(reduced, 0xA00A0000);
    }
    test_bits(a0, 0xA0010000)
}

//! S865 stock function at 0x081cc5f4 — Rust port (Task
//! NV-B) of the C source of record in
//! `decomp/src/app/081c/app_fn_081cc5f4.c`. Idiom standard v2; proof via
//! fw_opt_driver_rs.py (see RESULTS-NVB).
//!
//! Understanding: partial — rejects (returns ~1) when a0 exceeds 0x1C; otherwise classifies a1 through ext_081cc714. For a1 == 0 it stores byte 0 at *(0x040243CC) + ((a0+0x80)<<2) + 2. For a1 != 0 it writes the entry at *(0x040243CC) + (a0<<2): word 0 at +512, bytes 1 at +514/+515, calls ext_08308fc0, then stores the classification at +512 and byte 1 at +515. Returns 0. The sh_lsl carry cell is written but never read; the render's frame save/restore is dead and not materialised.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{arm_lsl, read_word, write_byte, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081cc714(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08308fc0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const TABLE_PTR: u32 = 0x040243CC;

#[no_mangle]
pub extern "C" fn fn_081cc5f4(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    if a0 > 0x1C {
        return !1u32;
    }
    let class = unsafe { ext_081cc714(a1, a1, a2, a3) };
    if a1 == 0 {
        let base_word = read_word(TABLE_PTR);
        let addr = base_word.wrapping_add(arm_lsl(a0.wrapping_add(0x80), 2));
        write_byte(addr + 2, 0);
        return 0;
    }
    let base_word = read_word(TABLE_PTR);
    let entry = base_word.wrapping_add(arm_lsl(a0, 2));
    write_word(entry + 512, 0);
    write_byte(entry + 514, 1);
    write_byte(entry + 515, 1);
    unsafe { ext_08308fc0(0x7D, a1, a2, base_word) };
    let entry2 = read_word(TABLE_PTR).wrapping_add(a0 << 2);
    write_word(entry2 + 512, class);
    write_byte(entry2 + 515, 1);
    0
}

//! S865 stock function at 0x081cc568 — Rust port (Task
//! NV-B) of the C source of record in
//! `decomp/src/app/081c/app_fn_081cc568.c`. Idiom standard v2; proof via
//! fw_opt_driver_rs.py (see RESULTS-NVB).
//!
//! Understanding: partial — rejects (returns ~1) when a0 exceeds 0x1C or a1 exceeds 4; otherwise stores the bit (a0 & 0x1F) at two (a1-selected) offsets of the entry at *(0x040243CC) + ((a0>>5)<<2) (plus a third store at +144 for a1 2/3), then calls ext_08308fc0 with (0x64, a1, the table base word, the entry address) and returns 0. The sh_lsl/sh_lsr carry cells are written but never read. The render's frame save/restore is dead and not materialised.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{arm_lsr, read_word, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08308fc0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const TABLE_PTR: u32 = 0x040243CC;

#[no_mangle]
pub extern "C" fn fn_081cc568(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    if a0 > 0x1C {
        return !1u32;
    }
    let bit = 1u32 << (a0 & 0x1F);
    let base_word = read_word(TABLE_PTR);
    let entry = base_word.wrapping_add(arm_lsr(a0, 5) << 2);
    match a1 {
        0 => {
            write_word(entry + 104, bit);
            write_word(entry + 176, bit);
        }
        1 => {
            write_word(entry + 104, bit);
            write_word(entry + 168, bit);
        }
        2 => {
            write_word(entry + 112, bit);
            write_word(entry + 176, bit);
            write_word(entry + 144, bit);
        }
        3 => {
            write_word(entry + 112, bit);
            write_word(entry + 168, bit);
            write_word(entry + 144, bit);
        }
        4 => {
            write_word(entry + 112, bit);
            write_word(entry + 136, bit);
        }
        _ => return !1u32,
    }
    unsafe { ext_08308fc0(0x64, a1, base_word, entry) };
    0
}

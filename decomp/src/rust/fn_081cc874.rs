//! S865 stock function at 0x081cc874 — Rust port (Task
//! NV-B) of the C source of record in
//! `decomp/src/app/081c/app_fn_081cc874.c`. Idiom standard v2; proof via
//! fw_opt_driver_rs.py (see RESULTS-NVB).
//!
//! Understanding: partial — walks the table at 0x0830C330 with counter 1,3,5,7 (stops at 9): for each entry index read from the table, when the byte at 0x14209200 + index is 1 and the corresponding bit of the word at 0xA00A0000 is set, it marks the object from the table at 0x0830C340 (0x8000 at +24, bit cleared at +16) and, when the handler word at 0x142091E0 + (index<<3) is nonzero, calls it indirectly with (0, the word at that slot + 4, index, the slot address). The sh_lsl carry cell is written but never read; the render's frame save/restore is dead and not materialised.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{arm_lsl, read_byte, read_word, write_word};

const INDEX_TABLE: u32 = 0x0830C330;
const BYTE_TABLE: u32 = 0x14209200;
const MASK_ADDR: u32 = 0xA00A0000;
const OBJECT_TABLE: u32 = 0x0830C340;
const HANDLER_TABLE: u32 = 0x142091E0;

#[no_mangle]
pub extern "C" fn fn_081cc874(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let mut result = a0;
    let mut counter: u32 = 1;
    let mut cursor = INDEX_TABLE;
    loop {
        if counter == 9 {
            return result;
        }
        let index = read_word(cursor);
        cursor = cursor.wrapping_add(4);
        let byte = read_byte(BYTE_TABLE + index);
        if byte == 1 {
            let mask = read_word(MASK_ADDR);
            let shifted = arm_lsl(byte, counter);
            if shifted & mask != 0 {
                let object = read_word(OBJECT_TABLE + (index << 2));
                write_word(object + 24, 0x8000);
                let w = read_word(object + 16);
                write_word(object + 16, w & !0x8000u32);
                let handler = read_word(HANDLER_TABLE + (index << 3));
                if handler != 0 {
                    let slot = HANDLER_TABLE.wrapping_add(arm_lsl(index, 3));
                    let arg1 = read_word(slot + 4);
                    // One scoped block for the transmuted
                    // indirect call, as in the C render.
                    result = unsafe {
                        let f: extern "C" fn(u32, u32, u32, u32) -> u32 =
                            core::mem::transmute(handler);
                        f(0, arg1, index, slot)
                    };
                }
            }
        }
        counter = counter.wrapping_add(2);
    }
}

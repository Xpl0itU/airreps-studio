//! S865 stock function at 0x081cee8c - Rust port (Task NV-D)
//! of `decomp/src/app/081c/scan_loop_app_3.c` (readable C,
//! no sim frame in the source of record).

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::read_word;

#[no_mangle]
pub extern "C" fn fn_081cee8c(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let mut cursor = a0.wrapping_add(4);
    let mut acc: u32 = 0;
    loop {
        let r2 = read_word(cursor.wrapping_sub(4));
        cursor = cursor.wrapping_add(8);
        if r2 == 0 {
            return acc;
        }
        let r1 = read_word(cursor.wrapping_sub(8));
        acc = r1.wrapping_mul(r2).wrapping_add(acc);
    }
}

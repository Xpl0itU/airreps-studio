//! S865 stock function at 0x081cc2ac — Rust port (Task
//! NV-B) of the C source of record in
//! `decomp/src/app/081c/app_fn_081cc2ac.c`. Idiom standard v2; proof via
//! fw_opt_driver_rs.py (see RESULTS-NVB).
//!
//! Understanding: partial — picks an index from a0 (5 -> 1, 6 -> 2, else 0), loads a table entry from 0x0830C24C, classifies it through ext_081cc254 and maps the class to a return (the index for most classes, the class itself for 0/4, an error constant above 8; class 5 also calls ext_081cb3e8). The render's frame save/restore is dead and not materialised.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::read_word;

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081cb3e8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081cc254(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const TABLE: u32 = 0x0830C24C;

#[no_mangle]
pub extern "C" fn fn_081cc2ac(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    let index = if a0 == 5 {
        1
    } else if a0 == 6 {
        2
    } else {
        0
    };
    let entry = read_word(TABLE + (index << 2));
    let class = unsafe { ext_081cc254(entry, a1, a2, TABLE) };
    if class > 8 {
        return 0x06000CEBu32.wrapping_add(0x3A);
    }
    match class {
        0 | 4 => class,
        5 => {
            unsafe { ext_081cb3e8(index, 1, a2, TABLE) };
            index
        }
        _ => index,
    }
}

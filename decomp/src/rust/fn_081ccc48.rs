//! S865 stock function at 0x081ccc48 — Rust port (Task
//! NV-B) of the C source of record in
//! `decomp/src/app/081c/app_fn_081ccc48.c`. Idiom standard v2; proof via
//! fw_opt_driver_rs.py (see RESULTS-NVB).
//!
//! Understanding: partial — rejects (returns ~1) when a0 exceeds 0x15; otherwise reads the byte at 0x0830C350 + a0, passes it to ext_081cc9d4, stores 0x8000 at +8 of the entry from the table at 0x0830C368 + (a0<<2), and returns 0. The render's frame save/restore is dead and not materialised.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_word, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081cc9d4(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const BYTE_TABLE: u32 = 0x0830C350;
const ENTRY_TABLE: u32 = 0x0830C368;

#[no_mangle]
pub extern "C" fn fn_081ccc48(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    if a0 > 0x15 {
        return !1u32;
    }
    let byte = read_byte(BYTE_TABLE + a0);
    unsafe { ext_081cc9d4(byte, a1, a2, BYTE_TABLE) };
    let entry = read_word(ENTRY_TABLE + (a0 << 2));
    write_word(entry + 8, 0x8000);
    0
}

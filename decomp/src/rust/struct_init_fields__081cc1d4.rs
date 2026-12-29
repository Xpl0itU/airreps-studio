//! S865 stock function at 0x081cc1d4 — Rust port (Task
//! NV-B) of the C source of record in
//! `decomp/src/app/081c/struct_init_fields_app_2.c`. Idiom standard v2; proof via
//! fw_opt_driver_rs.py (see RESULTS-NVB).
//!
//! Understanding: full (mechanics) — initialises fields of the record at obj: word 0 at +0x48, byte 1 at +0x20, byte 3 at +0x19 and +0xf; returns obj.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{write_byte, write_word};

#[no_mangle]
pub extern "C" fn struct_init_fields__081cc1d4(obj: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    write_word(obj + 0x48, 0);
    write_byte(obj + 0x20, 1);
    write_byte(obj + 0x19, 3);
    write_byte(obj + 0x0F, 3);
    obj
}

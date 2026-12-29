//! S865 stock function at 0x081cffcc — Rust port (Task
//! NC2-A) of the C source of record in
//! `src/app/081c/app_fn_081cffcc.c` (gen_band render).
//! Idiom standard v2; proof via fw_opt_driver_rs.py
//! (see RESULTS-NC2A).
//!
//! Understanding: partial — CCNI init: it reads the
//! signed byte at 0x14206D60 and increments it; only
//! when the incremented value is zero does it run
//! the registration sequence — the byte's
//! sign-extended value is stored at +8 of both CCNI
//! blocks (0xA2200000 and 0xA2210000), IRQ19 (0x13)
//! is registered with handler 0x081D0075 through the
//! two NVIC helpers (the caller's third argument
//! passes through), the flag byte is cleared and 0
//! is returned. Otherwise the sign-extended byte is
//! returned and nothing is written.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_sbyte_wide, write_byte_wide, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081cc4e8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081cc444(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const FLAG_BYTE: u32 = 0x14206D60;
const CCNI_BLOCK: u32 = 0xA2200000;
const IRQ19: u32 = 0x13;
const HANDLER: u32 = 0x081D0075;

#[no_mangle]
pub extern "C" fn fn_081cffcc(_a0: u32, _a1: u32, a2: u32, _a3: u32) -> u32 {
    let byte = read_sbyte_wide(FLAG_BYTE);
    if byte.wrapping_add(1) == 0 {
        write_word(CCNI_BLOCK + 8, byte);
        write_word(CCNI_BLOCK + 0x10000 + 8, byte);
        unsafe { ext_081cc4e8(IRQ19, HANDLER, a2, CCNI_BLOCK + 0x10000) };
        unsafe { ext_081cc444(IRQ19, HANDLER, a2, CCNI_BLOCK + 0x10000) };
        write_byte_wide(FLAG_BYTE, 0);
        0
    } else {
        byte
    }
}

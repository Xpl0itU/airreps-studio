//! S865 stock function at 0x081d053c — Rust port (Task
//! NC2-A) of the C source of record in
//! `src/app/081d/app_fn_081d053c.c` (gen_band render).
//! Idiom standard v2; proof via fw_opt_driver_rs.py
//! (see RESULTS-NC2A).
//!
//! Understanding: partial — CCNI per-channel
//! registration: the word 1 is stored into the
//! registration table at 0x0428FCDC indexed by the
//! first argument (word stride). Only when the
//! first argument equals 1 does it also program
//! the pulse block: the second argument and the
//! channel go to 0xA2230010/+20, the constant
//! 0x011C011B then 0x001C001B go to 0xA2090064,
//! +24 first receives the channel and is then
//! cleared. The first argument is returned.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::write_word;

const REG_TABLE: u32 = 0x0428FCDC;
const PULSE_BLOCK: u32 = 0xA2230000;
const PULSE_SINK: u32 = 0xA2090000;

#[no_mangle]
pub extern "C" fn fn_081d053c(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    write_word(REG_TABLE.wrapping_add(a0 << 2), 1);
    if a0 == 1 {
        write_word(PULSE_BLOCK + 16, a1);
        write_word(PULSE_BLOCK + 20, a0);
        write_word(PULSE_BLOCK + 24, a0);
        write_word(PULSE_SINK + 100, 0x011C011B);
        write_word(PULSE_SINK + 100, 0x011C011Bu32.wrapping_sub(0x01000100));
        write_word(PULSE_BLOCK + 24, 0);
    }
    a0
}

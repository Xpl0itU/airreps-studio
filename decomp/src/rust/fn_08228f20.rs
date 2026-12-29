//! S865 stock function at 0x08228f20 — Rust port (Task
//! NC2-A) of the C source of record in
//! `src/app/0822/app_fn_08228f20.c` (Task FQ gen_band
//! render). Idiom standard v2; proof via
//! fw_opt_driver_rs.py (see RESULTS-NC2A).
//!
//! Understanding: full — setter on the +EAUDIO
//! context struct at 0x142352D4: stores the argument
//! as a word at +4, sets the flag bytes at +8 and
//! +0 to 1 (in that order), returns 0.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{write_byte_wide, write_word};

const CONTEXT: u32 = 0x142352D4;

#[no_mangle]
pub extern "C" fn fn_08228f20(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    write_word(CONTEXT + 4, a0);
    write_byte_wide(CONTEXT + 8, 1);
    write_byte_wide(CONTEXT, 1);
    0
}

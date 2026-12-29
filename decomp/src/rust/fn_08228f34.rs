//! S865 stock function at 0x08228f34 — Rust port (Task
//! NC2-A) of the C source of record in
//! `src/app/0822/app_fn_08228f34.c` (Task FQ gen_band
//! render). Idiom standard v2; proof via
//! fw_opt_driver_rs.py (see RESULTS-NC2A).
//!
//! Understanding: full — clear/test accessor on the
//! +EAUDIO context struct at 0x142352D4: when the
//! flag byte at +8 is non-zero, the flag bytes at
//! +0 and +8 are cleared and 0 is returned; when it
//! is zero, nothing is written and -1 is returned.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, write_byte_wide};

const CONTEXT: u32 = 0x142352D4;

#[no_mangle]
pub extern "C" fn fn_08228f34(_a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    if read_byte(CONTEXT + 8) != 0 {
        write_byte_wide(CONTEXT, 0);
        write_byte_wide(CONTEXT + 8, 0);
        0
    } else {
        0xFFFF_FFFF
    }
}

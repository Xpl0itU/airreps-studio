//! S865 stock function at 0x0826537c — Rust port (Task
//! NC2-A) of the C source of record in
//! `src/app/0826/app_fn_0826537c.c` (Task FQ gen_band
//! render). Idiom standard v2; proof via
//! fw_opt_driver_rs.py (see RESULTS-NC2A).
//!
//! Understanding: full — getter for the HFP codec
//! state byte at 0x14208504: returns the byte,
//! zero-extended.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::read_byte;

const CODEC_STATE: u32 = 0x14208504;

#[no_mangle]
pub extern "C" fn fn_0826537c(_a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    read_byte(CODEC_STATE)
}

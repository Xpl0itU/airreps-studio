//! S865 stock function at 0x08265370 — Rust port (Task
//! NC2-A) of the C source of record in
//! `src/app/0826/app_fn_08265370.c` (Task FQ gen_band
//! render). Idiom standard v2; proof via
//! fw_opt_driver_rs.py (see RESULTS-NC2A).
//!
//! Understanding: full — setter for the HFP codec
//! state byte at 0x14208504: the argument's low byte
//! is stored; the full argument is returned.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::write_byte_wide;

const CODEC_STATE: u32 = 0x14208504;

#[no_mangle]
pub extern "C" fn fn_08265370(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    write_byte_wide(CODEC_STATE, a0);
    a0
}

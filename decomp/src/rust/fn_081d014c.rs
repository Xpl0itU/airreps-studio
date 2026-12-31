//! S865 stock function at 0x081d014c — Rust port (Task
//! NC2-A) of the C source of record in
//! `src/app/081d/app_fn_081d014c.c` (Task FV gen_band
//! render). Idiom standard v2; proof via
//! fw_opt_driver_rs.py (see RESULTS-NC2A).
//!
//! Understanding: partial — the CCNI channel-8
//! callback's flag set: the byte at 0x14209798 is
//! set to 1, and the value 0x060032DC + 0x38 is
//! returned (the render's log-argument registers
//! are set up but no call is rendered). Transcribed
//! exactly as rendered.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::write_byte_wide;

const FLAG_BYTE: u32 = 0x14209798;

extern "C" {
    fn ext_08267e20(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081d014c(_a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    write_byte_wide(FLAG_BYTE, 1);
    unsafe { ext_08267e20(0x060032DCu32.wrapping_add(0x38), 0x060032DC, 0x52, FLAG_BYTE) }
}

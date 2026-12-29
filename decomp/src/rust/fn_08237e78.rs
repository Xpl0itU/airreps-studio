//! S865 stock function at 0x08237e78 — Rust port (Task
//! NC2-A) of the C source of record in
//! `src/app/0823/app_fn_08237e78.c` (gen_band render).
//! Idiom standard v2; proof via fw_opt_driver_rs.py
//! (see RESULTS-NC2A).
//!
//! Understanding: full — a GVOICE_RECORDER helper:
//! for the device index (first argument minus 1) it
//! takes the 0x6C-stride entry of the table at
//! 0x14235738; when the first argument is zero or
//! the entry's first byte is zero it returns -1,
//! otherwise it copies the entry's timing words at
//! +100 and +104 into the caller's two out words
//! (second and third arguments) and returns 0.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_word, write_word};

const TABLE: u32 = 0x14235738;
const ENTRY_STRIDE: u32 = 0x6C;

#[no_mangle]
pub extern "C" fn fn_08237e78(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    if a0 == 0 {
        return 0xFFFF_FFFF;
    }
    let entry = TABLE.wrapping_add(ENTRY_STRIDE.wrapping_mul(a0.wrapping_sub(1)));
    if read_byte(entry) == 0 {
        return 0xFFFF_FFFF;
    }
    let timing0 = read_word(entry + 100);
    write_word(a1, timing0);
    let timing1 = read_word(entry + 104);
    write_word(a2, timing1);
    0
}

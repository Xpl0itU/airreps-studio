//! S865 stock function at 0x081ce3d8 — Rust port (Task
//! NV-C) of the C source of record in
//! `src/app/081c/app_fn_081ce3d8.c`. Written to the
//! Task IX idiom standard v2: the volatile word
//! read-modify-writes and the byte store go through
//! the shared JD volatile helpers, the FFI call in
//! its own unsafe block, control flow in safe code.
//! Proof is the fw-opt adjudication of this source
//! through fw_opt_driver_rs.py (see RESULTS-NVC /
//! adjudication-nvc.json).
//!
//! Understanding: partial — reports the value through
//! the log callee; when the value is nonzero it sets
//! bits in the device block at 0xA2020000 (+640 and
//! +648); it always stores the value's low byte at
//! 0x1420947C and returns the log callee's result.
//! The meaning is not established, so the entry keeps
//! its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_word, write_byte_wide, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const DEVICE_BLOCK: u32 = 0xA2020000;
const STATE_BYTE: u32 = 0x1420947C;

#[no_mangle]
pub extern "C" fn fn_081ce3d8(val: u32, _arg1: u32, _arg2: u32, _arg3: u32) -> u32 {
    let res = unsafe { ext_08309260(0x08339318, 0x060027BE, 1, val) };
    if val != 0 {
        write_word(DEVICE_BLOCK + 640, read_word(DEVICE_BLOCK + 640) | 0x100);
        write_word(DEVICE_BLOCK + 648, read_word(DEVICE_BLOCK + 648) | 0x1);
        write_word(DEVICE_BLOCK + 648, read_word(DEVICE_BLOCK + 648) | 0x100);
        write_word(DEVICE_BLOCK + 648, read_word(DEVICE_BLOCK + 648) | 0x10000);
    }
    write_byte_wide(STATE_BYTE, val);
    res
}

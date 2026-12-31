//! S865 stock function at 0x082aeb40 — Rust port (Task
//! IR9) of the Task IJ4 readability rewrite in
//! `src/app/082a/index_code_table_write.c`. Written to
//! the Task IX idiom standard v2: the byte stores go
//! through the shared JD volatile helpers, control
//! flow in safe code. Proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR9 / adjudication-ir9.json).
//!
//! Understanding: full — an index in 0..=4 selects a
//! code byte from the table (0x13, 0x1D, 0x12, 0x10,
//! 0x15); the code and a zero byte are stored at the
//! output pointer and the index is returned. An index
//! above 4 returns the fixed pointer 0x0832E881
//! without touching the output.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::write_byte;

extern "C" {
    fn ext_08267dd4(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn index_code_table_write(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    let val = match a0 {
        0 => 0x13,
        1 => 0x1D,
        2 => 0x12,
        3 => 0x10,
        4 => 0x15,
        // Task OI: stock tail-branches to 0x08267dd4 with
        // (0x0832E881, 0x0832F9D8, 0xED, entry a3); the
        // port returned the pointer. See the C twin.
        _ => return unsafe { ext_08267dd4(0x0832E881, 0x0832F9D8, 0xED, _a3) },
    };
    write_byte(a1, val);
    write_byte(a1 + 1, 0);
    a0
}

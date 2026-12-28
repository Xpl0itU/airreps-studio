//! S865 stock function at 0x082097c8 — Rust port (Task IR7)
//! of the Task IJ3 readability rewrite in
//! `src/app/0820/table_find_by_halfword__082097c8.c`.
//! Written to the Task IX idiom standard v2: the
//! volatile accesses go through the shared JD helpers,
//! the one FFI call in its own unsafe block, control
//! flow in safe code. The table extent comes from
//! memory (a count byte), so no slice is formed; the
//! walk is the C's index loop over 0x27-byte entries
//! through the helpers. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR7 /
//! adjudication-ir7.json).
//!
//! Understanding: full — the count byte at 0x142329E0
//! and the base word at 0x142329DC give a table of
//! 0x27-byte entries; the first entry whose leading
//! halfword equals the first argument is returned by
//! address; when none matches, a log callee runs and 0
//! is returned.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_halfword_wide, read_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The table's count cell and base cell.
const COUNT_CELL: u32 = 0x142329E0;
const BASE_CELL: u32 = 0x142329DC;
/// Entry stride in bytes.
const ENTRY_STRIDE: u32 = 0x27;

#[no_mangle]
pub extern "C" fn table_find_by_halfword__082097c8(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let count = read_byte(COUNT_CELL);
    let base = read_word(BASE_CELL);
    let mut i: u32 = 0;
    while count > i {
        let entry = ENTRY_STRIDE * i + base;
        let h = read_halfword_wide(entry);
        if h == a0 {
            return entry;
        }
        i += 1;
    }
    unsafe { ext_08309260(0x08338CA4, 0x0606BCE5, 1, a0) };
    0
}

//! S865 stock function at 0x083644d0 — Rust port (Task IR7)
//! of the Task IJ3 readability rewrite in
//! `src/app/0836/indexed_entry_flag_check.c`. Written to
//! the Task IX idiom standard v2: the volatile accesses
//! go through the shared JD helpers, no callees, control
//! flow in safe code. Proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR7 / adjudication-ir7.json).
//!
//! Understanding: full — when bit 2 of the byte at the
//! first argument +12 is clear the answer is 1. Else
//! bits 4..9 of the halfword at +12 index a table of
//! 25-byte entries whose base is the word at
//! 0x04026C30+0x1A48; when bit 0 of the entry byte at
//! +6 is set the answer is 1, and the byte at +23 is
//! the answer clamped to 1 when nonzero.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_halfword_wide, read_word};

/// The cell holding the entry table's base.
const TABLE_BASE_CELL: u32 = 0x04026C30 + 0x1A48;
/// Entry stride in bytes.
const ENTRY_STRIDE: u32 = 25;

#[no_mangle]
pub extern "C" fn indexed_entry_flag_check__083644d0(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let b12 = read_byte(a0 + 12);
    if (b12 & 4) == 0 {
        return 1;
    }
    let h12 = read_halfword_wide(a0 + 12);
    let idx = (h12 >> 4) & 0x3F;
    let base = read_word(TABLE_BASE_CELL);
    let entry = idx * ENTRY_STRIDE + base;
    let f6 = read_byte(entry + 6);
    if (f6 & 1) != 0 {
        return 1;
    }
    let v = read_byte(entry + 23);
    if v != 0 { 1 } else { v }
}

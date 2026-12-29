//! S865 stock function at 0x082b5eee — Rust port (Task
//! IR9) of the Task IJ2 readability rewrite in
//! `src/app/082b/distribute_offsets_four_records.c`.
//! Written to the Task IX idiom standard v2: all
//! memory access through the shared JD volatile
//! helpers, control flow in safe code. Proof is the
//! fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR9 /
//! adjudication-ir9.json).
//!
//! Understanding: full — the four record pointers in
//! the array at the object's +12 each contribute the
//! word at their +68 to a sum; the object's +80 cell
//! is seeded with the sum scaled by (count - 1) and
//! then, record by record, each non-null record's +68
//! word is folded into the running cell, the running
//! value is stamped at the record's +64, the count
//! byte at its +25, and the original sum at its +60.
//! Returns the object pointer.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_word, write_byte_wide, write_word};

#[no_mangle]
pub extern "C" fn distribute_offsets_four_records(
    a0: u32,
    a1: u32,
    _a2: u32,
    _a3: u32,
) -> u32 {
    write_word(a0 + 80, 0);
    let mut acc = 0u32;
    let end = a0 + 0x1C;
    let mut p = a0 + 0x0C;
    while p != end {
        let w = read_word(p);
        if w != 0 {
            acc = acc.wrapping_add(read_word(w + 68));
        }
        p += 4;
    }
    write_word(a0 + 80, acc.wrapping_mul(a1.wrapping_sub(1)));
    let mut p = a0 + 0x0C;
    while p != end {
        let w = read_word(p);
        if w != 0 {
            let cur = read_word(a0 + 80).wrapping_add(read_word(w + 68));
            write_word(a0 + 80, cur);
            write_word(w + 64, cur);
            write_byte_wide(w + 25, a1);
            write_word(w + 60, acc);
        }
        p += 4;
    }
    a0
}

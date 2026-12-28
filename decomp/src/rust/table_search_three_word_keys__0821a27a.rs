//! S865 stock function at 0x0821a27a — Rust port (Task
//! IR8) of the Task IJ3 readability rewrite in
//! `src/app/0821/table_search_three_word_keys__0821a27a.c`.
//! Written to the Task IX idiom standard v2: the table
//! walk is a bounded range loop in safe code, the three
//! key words are read through the shared JD volatile
//! helpers, no unsafe outside the helpers. Proof is the
//! fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! Understanding: full — six 0x20-stride entries, three
//! key words each at +28/+32/+36; a word equal to the
//! search key returns the entry base + 0xC, no match
//! returns 0. The entry keeps its descriptive registry
//! name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::read_word;

#[no_mangle]
pub extern "C" fn table_search_three_word_keys__0821a27a(
    a0: u32,
    a1: u32,
    _a2: u32,
    _a3: u32,
) -> u32 {
    for i in 0..6u32 {
        let entry = a0 + 0x20 * i;
        if read_word(entry + 28) == a1 {
            return a0 + (i << 5) + 0xC;
        }
        if read_word(entry + 32) == a1 {
            return a0 + (i << 5) + 0xC;
        }
        if read_word(entry + 36) == a1 {
            return a0 + (i << 5) + 0xC;
        }
    }
    0
}

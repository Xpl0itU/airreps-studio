//! S865 stock function at 0x081ceac8 — Rust port (Task
//! IR8) of the Task IJ readability rewrite in
//! `src/app/081c/table_bit_mask_apply.c`. Written to
//! the Task IX idiom standard v2: the record fields are
//! read through the shared JD volatile helpers, the
//! shift helper's yield-0-for-amounts-of-32-and-above
//! behaviour is the explicit guarded shift the C
//! rewrite already spells out, no unsafe outside the
//! helpers. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR8
//! / adjudication-ir8.json).
//!
//! Understanding: full — an index above 0x17 returns
//! !1; otherwise the 0x16-stride record at
//! 0x0830C4AF + 0x16*index supplies a shift-amount byte
//! at +19 (0xFF skips the write entirely) and a
//! halfword at +17 that, offset by 0xA20C0008, addresses
//! the word receiving the single-bit mask. Returns 0.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_halfword_wide, write_word};

#[no_mangle]
pub extern "C" fn table_bit_mask_apply(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    if a0 > 0x17 {
        return !1u32;
    }
    let rec = 0x16 * a0 + 0x0830C4AF;
    let shift = read_byte(rec + 19);
    if shift != 0xFF {
        let mask = if shift < 32 { 1u32 << shift } else { 0 };
        let target = read_halfword_wide(rec + 17);
        write_word(target + 0xA20C0008, mask);
    }
    0
}

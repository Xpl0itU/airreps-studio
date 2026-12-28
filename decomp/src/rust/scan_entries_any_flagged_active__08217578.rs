//! S865 stock function at 0x08217578 — Rust port (Task IR7)
//! of the Task IJ4 readability rewrite in
//! `src/app/0821/scan_entries_any_flagged_active__08217578.c`.
//! Written to the Task IX idiom standard v2: every
//! volatile access goes through the shared JD helpers,
//! each FFI call in its own unsafe block, control flow
//! in safe code. The halfword flag test is the render's
//! own shift form — the halfword shifted left 0x1E and
//! tested as a signed word, its bit-1 test — transcribed
//! literally. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR7
//! / adjudication-ir7.json).
//!
//! Understanding: full — a callee resolves the table
//! base from all four arguments; the entries from
//! base +0x1D8 to base +0x718, striding 0xA8, are
//! scanned for one whose halfword flag at +10 has bit 1
//! set and whose word at +112 is nonzero; the scan
//! stops at the first hit, the found flag (1 or 0) is
//! logged through a callee and returned.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_halfword_wide, read_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_082186b0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn scan_entries_any_flagged_active__08217578(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let base = unsafe { ext_082186b0(a0, a1, a2, a3) };
    let mut p = base + 0x1D8;
    let end = base + 0x718;
    let mut found = 0u32;
    while p != end {
        if ((read_halfword_wide(p + 10) << 0x1E) as i32) < 0 && read_word(p + 112) != 0 {
            found = 1;
            break;
        }
        p += 0xA8;
    }
    unsafe { ext_08309260(0x08339484, 0x0607A594, 2, found) };
    found
}

//! S865 stock function at 0x082d4d18 — Rust port (Task IR7)
//! of the Task IJ2 readability rewrite in
//! `src/app/082d/init_fixed_struct_links.c`. Written to
//! the Task IX idiom standard v2: the stores are the
//! C's own straight-line volatile store sequence
//! through the shared JD helpers, no callees, control
//! flow in safe code. Proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR7 / adjudication-ir7.json).
//!
//! Understanding: full — the fixed struct at 0x04297350
//! has its link words initialised in the C's store
//! order: +316 and +320 point at +316, +228 at +308,
//! +268 at +228, +272 at +308, +312 at +228, +232 at
//! +268, and +308 at +268. The first argument is
//! returned; the other three are unused.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::write_word;

/// The fixed struct base.
const BASE: u32 = 0x04297350;

#[no_mangle]
pub extern "C" fn init_fixed_struct_links__082d4d18(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    write_word(BASE + 316, BASE + 316);
    write_word(BASE + 320, BASE + 316);
    write_word(BASE + 228, BASE + 308);
    write_word(BASE + 268, BASE + 228);
    write_word(BASE + 272, BASE + 308);
    write_word(BASE + 312, BASE + 228);
    write_word(BASE + 232, BASE + 268);
    write_word(BASE + 308, BASE + 268);
    a0
}

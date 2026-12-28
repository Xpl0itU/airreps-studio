//! S865 stock function at 0x081d9e5c — Rust port (Task IR4)
//! of the Task IJ readability rewrite in
//! `src/app/081d/map_arg_one_to_four_else_neg1__081d9e5c.c`
//! (entry renamed by Task IS). Behaviour transcribed
//! statement by statement; proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR4 /
//! adjudication-ir4.json). Rewritten to idiom standard
//! v2 under Task IV4 (the entry parameters take their
//! clean names through the same gate; the body was
//! already entirely safe Rust).
//!
//! Understanding: full — a pure mapping: the first
//! argument 1 maps to 4, everything else to -1. No
//! memory is touched, so the port is entirely safe
//! Rust with no unsafe block.

#![no_std]

#[no_mangle]
pub extern "C" fn map_arg_one_to_four_else_neg1__081d9e5c(
    value: u32,
    _unused1: u32,
    _unused2: u32,
    _unused3: u32,
) -> u32 {
    if value == 1 {
        4
    } else {
        0xFFFFFFFF
    }
}

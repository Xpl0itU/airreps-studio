//! S865 stock function at 0x0825dc38 — Rust port (Task
//! NC2-A) of the C source of record in
//! `src/app/0825/app_fn_0825dc38.c` (gen_band render,
//! promoted Task NC1B). Idiom standard v2; proof via
//! fw_opt_driver_rs.py (see RESULTS-NC2A).
//!
//! Understanding: partial — a spatial-audio config
//! helper: it calls the parameter callee with its
//! arguments unchanged, then stores one of two
//! single-precision bit patterns at 0x1423B388 —
//! 0x41B7FFFF when the callee returned zero,
//! 0xC1B7FFFF otherwise (the two patterns differ
//! only in the sign bit) — and returns the callee's
//! result. The patterns are stored as raw words,
//! exactly as the render stores them.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::write_word;

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08225ed0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const CONFIG_WORD: u32 = 0x1423B388;
const PATTERN_ZERO: u32 = 0x41B7FFFF;
const PATTERN_NONZERO: u32 = 0xC1B7FFFF;

#[no_mangle]
pub extern "C" fn fn_0825dc38(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let res = unsafe { ext_08225ed0(a0, a1, a2, a3) };
    let pattern = if res != 0 { PATTERN_NONZERO } else { PATTERN_ZERO };
    write_word(CONFIG_WORD, pattern);
    res
}

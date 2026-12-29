//! S865 stock function at 0x081cc354 — Rust port (Task
//! NV-B) of the C source of record in
//! `decomp/src/app/081c/field32_load_off0x50.c`. Idiom standard v2; proof via
//! fw_opt_driver_rs.py (see RESULTS-NVB).
//!
//! Understanding: full (mechanics) — performs the volatile word load at a0+0x50 (its fault behaviour on a bad a0 is part of the semantics) and returns a0 unchanged.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::read_word;

#[no_mangle]
pub extern "C" fn field32_load_off0x50__081cc354(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let _loaded = read_word(a0 + 0x50);
    a0
}

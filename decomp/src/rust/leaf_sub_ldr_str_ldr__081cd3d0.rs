//! S865 stock function at 0x081cd3d0 — Rust port (Task
//! NV-C) of the C source of record in
//! `src/app/081c/leaf_sub_ldr_str_ldr.c`. Written to
//! the Task IX idiom standard v2: the word access at
//! the caller's block + 12 goes through the shared JD
//! volatile helpers, control flow in safe code. Proof
//! is the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-NVC /
//! adjudication-nvc.json).
//!
//! Understanding: the entry keeps its registry clean
//! name — reads the word at the first argument + 12,
//! keeps it as the return value, then stores the same
//! word back with its low bit cleared.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_word, write_word};

#[no_mangle]
pub extern "C" fn leaf_sub_ldr_str_ldr__081cd3d0(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let slot = read_word(a0.wrapping_add(0xC));
    let cleared = read_word(a0.wrapping_add(0xC)) & !1u32;
    write_word(a0.wrapping_add(0xC), cleared);
    slot
}

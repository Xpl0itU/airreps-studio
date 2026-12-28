//! S865 stock function at 0x081e7d04 — Rust port (Task IR7)
//! of the Task IJ4 readability rewrite in
//! `src/app/081e/app_fn_081e7d04.c`. Written to the Task
//! IX idiom standard v2: every volatile access goes
//! through the shared JD helpers, each FFI call in its
//! own unsafe block, control flow in safe code. Proof
//! is the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR7 /
//! adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced
//! (the slot address is 0x1C * the first argument plus
//! the word at the fixed block 0x14230368 +8, computed
//! before any guard; a null second or third argument,
//! or the limit word at +4 not exceeding the first
//! argument, returns ~4; a null table pointer at +0
//! logs and returns ~0; otherwise a callee runs, the
//! slot's words at +4 and +8 are stored through the
//! second and third arguments, a final callee runs on
//! them, and 0 is returned), but the table's role is
//! not established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_word, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081e5f68(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081e60e0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081e6128(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The fixed table block.
const BLOCK: u32 = 0x14230368;

#[no_mangle]
pub extern "C" fn fn_081e7d04(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    let slot = 0x1C * a0 + read_word(BLOCK + 8);
    if a1 == 0 || a2 == 0 {
        return !4;
    }
    let lim = read_word(BLOCK + 4);
    if lim <= a0 {
        return !4;
    }
    let p = read_word(BLOCK);
    if p == 0 {
        unsafe { ext_081e5f68(0x0601B8CA, 1, 0x51, 0) };
        return 0xFFFFFFFF;
    }
    let u = unsafe { ext_081e60e0(a0, a1, lim, p) };
    write_word(a1, read_word(slot + 4));
    let w = read_word(slot + 8);
    write_word(a2, w);
    unsafe { ext_081e6128(u, a1, lim, w) };
    0
}

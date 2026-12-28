//! S865 stock function at 0x081e3044 — Rust port (Task IR7)
//! of the Task IJ3 readability rewrite in
//! `src/app/081e/app_fn_081e3044.c`. Written to the Task
//! IX idiom standard v2: every volatile access goes
//! through the shared JD helpers, with the C's reload
//! pattern transcribed exactly (each source word is
//! re-read where the C re-reads it), no callees,
//! control flow in safe code. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR7 /
//! adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! field shuffle from the second argument's block to
//! the first's: the +12 word lands at +12 and +0/+4,
//! the +16 word at +8 and summed with +12 at +16, the
//! +4 word at +40/+28/+32 and summed with +8 at +44,
//! the +8 word at +36; the words at +20/+56/+48/+60/
//! +64/+68/+72 are zeroed and +24/+52 set to ~0; the
//! first argument is returned), but the blocks' layout
//! roles are not established, so the entry keeps its
//! fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_word, write_word};

#[no_mangle]
pub extern "C" fn fn_081e3044(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    let mut w12 = read_word(a1 + 12);
    write_word(a0 + 12, w12);
    let mut w16 = read_word(a1 + 16);
    write_word(a0 + 16, w12 + w16);
    w16 = read_word(a1 + 16);
    write_word(a0 + 8, w16);
    w12 = read_word(a1 + 12);
    write_word(a0, w12);
    write_word(a0 + 4, w12);
    write_word(a0 + 20, 0);
    write_word(a0 + 24, 0xFFFFFFFF);
    let mut w4 = read_word(a1 + 4);
    write_word(a0 + 40, w4);
    let mut w8 = read_word(a1 + 8);
    write_word(a0 + 44, w4 + w8);
    w8 = read_word(a1 + 8);
    write_word(a0 + 36, w8);
    w4 = read_word(a1 + 4);
    write_word(a0 + 28, w4);
    write_word(a0 + 32, w4);
    write_word(a0 + 56, 0);
    write_word(a0 + 52, 0xFFFFFFFF);
    write_word(a0 + 48, 0);
    write_word(a0 + 60, 0);
    write_word(a0 + 64, 0);
    write_word(a0 + 68, 0);
    write_word(a0 + 72, 0);
    a0
}

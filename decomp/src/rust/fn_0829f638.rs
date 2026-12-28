//! S865 stock function at 0x0829f638 — Rust port (Task IR7)
//! of the Task IJ3 readability rewrite in
//! `src/app/0829/app_fn_0829f638.c`. Written to the Task
//! IX idiom standard v2: every volatile access goes
//! through the shared JD helpers, each FFI call in its
//! own unsafe block, control flow in safe code. Proof
//! is the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR7 /
//! adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced
//! (the record at the first argument is measured by its
//! leading halfword; the byte three before its end is
//! passed to a callee with the record end; a zero
//! result logs with code 0x546; the word at the global
//! cell 0x14242DCC +56 is checked and a zero logs with
//! code 0x547; a final callee runs on the first
//! callee's result, the record and that word; 0 is
//! returned; the fourth argument is unused), but the
//! record's role is not established, so the entry keeps
//! its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_halfword_wide, read_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08267dd4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d0ab0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d0d90(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0829f638(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    let len = read_halfword_wide(a0);
    let end = len + a0;
    let b = read_byte(end - 3);
    let t = unsafe { ext_082d0ab0(b, a1, a2, end) };
    if t == 0 {
        unsafe { ext_08267dd4(0x0832E881, 0x0832EE9A, 0x546, end) };
    }
    let w = read_word(0x14242DCC + 56);
    if w == 0 {
        unsafe { ext_08267dd4(0x0832E881, 0x0832EE9A, 0x547, w) };
    }
    unsafe { ext_082d0d90(t, 0, a0, w) };
    0
}

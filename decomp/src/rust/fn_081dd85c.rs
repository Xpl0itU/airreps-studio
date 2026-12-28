//! S865 stock function at 0x081dd85c — Rust port (Task
//! IR8) of the Task IJ3 readability rewrite in
//! `src/app/081d/app_fn_081dd85c.c`. Written to the Task
//! IX idiom standard v2: the fixed block at 0x1420A7F8
//! is read through the shared JD volatile helpers, the
//! fixed call chain is transcribed call for call in the
//! C's order (every call takes 0 as its fourth argument
//! — the render loads that register from its zero link
//! save, as the rewrite's header records — and the
//! chain's second argument after the branch is the word
//! at block +12 on both arms), each FFI call in its own
//! unsafe block, control flow in safe code. Proof is
//! the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! branch on the block's first byte selects which word
//! accompanies the middle calls, then a fixed tail of
//! notify/report calls runs and 0 is returned), but the
//! chain's meaning is not established, so the entry
//! keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081d0eee(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081db650(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081de284(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081de2f4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081de7d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081de81c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081de850(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081de8fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081dec90(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081dedf8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309280(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309e10(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0830a300(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const G: u32 = 0x1420A7F8;

#[no_mangle]
pub extern "C" fn fn_081dd85c(_a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    unsafe { ext_0830a300(0x08339318, 0x06010BF9, 1, 0) };
    unsafe { ext_081de2f4(0, 1, 1, 0) };
    let b = read_byte(G);
    let w12;
    if b != 0 {
        unsafe { ext_081de850(2, 1, 1, 0) };
        w12 = read_word(G + 12);
        unsafe { ext_081de81c(0, w12, 1, 0) };
    } else {
        let w8 = read_word(G + 8);
        unsafe { ext_081de7d0(w8, 1, 1, 0) };
        w12 = read_word(G + 12);
        unsafe { ext_081de81c(1, w12, 1, 0) };
        unsafe { ext_081de850(0, w12, 1, 0) };
    }
    let mut t = unsafe { ext_081de8fc(1, w12, 1, 0) };
    t = unsafe { ext_081de284(t, w12, 1, 0) };
    unsafe { ext_081db650(1, w12, 1, 0) };
    unsafe { ext_081dec90(1, w12, 1, 0) };
    unsafe { ext_081dedf8(0, w12, 1, 0) };
    unsafe { ext_081de2f4(1, 0, 1, 0) };
    unsafe { ext_08309280(0xA, 0, 1, 0) };
    unsafe { ext_081d0eee(1, 0, 1, 0) };
    unsafe { ext_08309280(0x7D0, 0, 1, 0) };
    unsafe { ext_08309e10(0x08339318, 0x06010C49, 0, 0) };
    unsafe { ext_081de2f4(0, 1, 0, 0) };
    unsafe { ext_081dedf8(0, 1, 0, 0) };
    unsafe { ext_081de2f4(0, 0, 0, 0) };
    0
}

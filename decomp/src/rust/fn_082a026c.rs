//! S865 stock function at 0x082a026c — Rust port (Task IR7)
//! of the Task IJ4 readability rewrite in
//! `src/app/082a/app_fn_082a026c.c`. Written to the Task
//! IX idiom standard v2: every volatile access goes
//! through the shared JD helpers (re-reads the C makes
//! are re-reads here), each FFI call in its own unsafe
//! block, control flow in safe code. Proof is the
//! fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR7 /
//! adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced
//! (the first argument's length halfword gives a first
//! record end; a callee runs on the byte three before
//! it; a lookup callee with the constants 0x15 and 0xD
//! returns a second record — null returns 1 — whose
//! own length halfword gives its end; the byte at its
//! end +2 is cleared, a halfword reached through the
//! first callee's result +680 is stored at its end +3,
//! and three callees run over the second record end,
//! the second record and the first argument with the
//! constant 0x060C43CE; 0 is returned), but the
//! records' roles are not established, so the entry
//! keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_halfword_wide, read_word, write_byte, write_halfword};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081fd344(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082abc2c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082abd14(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d0ab0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082a026c(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    let end = read_halfword_wide(a0) + a0;
    let u = unsafe { ext_082d0ab0(read_byte(end - 3), a1, a2, end) };
    let v = unsafe { ext_082abd14(0x15, 0xD, a2, end) };
    if v == 0 {
        return 1;
    }
    let e2 = read_halfword_wide(v) + v;
    write_byte(e2 + 2, 0);
    let h = read_halfword_wide(read_word(u + 680));
    write_halfword(e2 + 3, h as u16);
    unsafe { ext_08309de0(e2 + 5, read_halfword_wide(a0) + a0 + 2, 0x12, e2) };
    unsafe { ext_081fd344(0, 0x060C43CE, 0, e2) };
    unsafe { ext_082abc2c(v, 0x060C43CE, 0, e2) };
    unsafe { ext_08309150(a0, 0x060C43CE, 0, e2) };
    0
}

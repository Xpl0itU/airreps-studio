//! S865 stock function at 0x081dbc1c — Rust port (Task IR7)
//! of the Task IJ3 readability rewrite in
//! `src/app/081d/app_fn_081dbc1c.c`. Written to the Task
//! IX idiom standard v2: every volatile access goes
//! through the shared JD helpers, the global pointer is
//! reloaded before each step exactly as the C reloads
//! it, each FFI call in its own unsafe block, control
//! flow in safe code. Proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR7 / adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced
//! (through the global pointer cell 0x14206D88: the
//! word at the pointed-to block +4 is OR-ed with
//! 0x00160000 and a callee notified; the word at +116
//! is then accumulated from its first read in three
//! steps — OR 0x2000, OR 0x3000, OR 0x3100 — each
//! stored back and reported to a callee with the codes
//! 0x32, 0x41 and 5; the word 0x00010002 is stored at
//! +112 and the last callee's result returned; no
//! argument is used), but the block's role is not
//! established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_word, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081db890(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08308fc0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The global pointer cell.
const GP: u32 = 0x14206D88;

#[no_mangle]
pub extern "C" fn fn_081dbc1c(_a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let mut base = read_word(GP);
    let w = read_word(base + 4);
    let w2 = w | 0x00160000;
    write_word(base + 4, w2);
    unsafe { ext_081db890(0, 0, base, w2) };
    base = read_word(GP);
    let v = read_word(base + 116);
    let v1 = v | 0x2000;
    write_word(base + 116, v1);
    unsafe { ext_08308fc0(0x32, 0, v1, base) };
    base = read_word(GP);
    let v2 = v | 0x3000;
    write_word(base + 116, v2);
    unsafe { ext_08308fc0(0x41, 0, v2, base) };
    base = read_word(GP);
    let v3 = v | 0x3100;
    write_word(base + 116, v3);
    let u = unsafe { ext_08308fc0(5, 0, v3, base) };
    base = read_word(GP);
    write_word(base + 112, 0x00010002);
    u
}

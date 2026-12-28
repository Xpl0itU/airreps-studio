//! S865 stock function at 0x081dece0 — Rust port (Task IR7)
//! of the Task IJ4 readability rewrite in
//! `src/app/081d/app_fn_081dece0.c`. Written to the Task
//! IX idiom standard v2: the volatile accesses go
//! through the shared JD helpers, each FFI call in its
//! own unsafe block, the five-code loop iterates the
//! constant table in place (read-only data, as the C's
//! static const), control flow in safe code. Proof is
//! the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR7 /
//! adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced
//! (against the register block at 0xA2080000: two
//! callees run, the register value is taken from the
//! word at +80 with bit 13 cleared and masked to 16
//! bits, a sequence of callees then runs with the value
//! OR-ed with 0x2000 and then 0x3000, and five code
//! words — 0x22, 0x23, 0x27, 0x25, 0x2D — are each
//! stored to +132 and paired with the same two callees
//! in order, the running result threading through; a
//! final callee runs with code 0x32 and the last code,
//! and 0 is returned; the first two arguments are
//! unused), but the registers' roles are not
//! established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_word, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081de118(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081de12c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081de158(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081de1dc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081dec34(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08308fc0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The register block base.
const BASE: u32 = 0xA2080000;
/// The five code words, in the C's order.
const CODES: [u32; 5] = [0x22, 0x23, 0x27, 0x25, 0x2D];

#[no_mangle]
pub extern "C" fn fn_081dece0(_a0: u32, _a1: u32, a2: u32, a3: u32) -> u32 {
    let v = unsafe { ext_081de12c(6, 1, a2, a3) };
    unsafe { ext_081de1dc(v, 1, a2, a3) };
    let x = (read_word(BASE + 80) & !0x2000) & 0xFFFF;
    unsafe { ext_081dec34(0, x | 0x2000, a2, a3) };
    unsafe { ext_08308fc0(0x64, x | 0x2000, a2, a3) };
    unsafe { ext_081dec34(0, x | 0x3000, a2, a3) };
    let mut y = unsafe { ext_08308fc0(5, x | 0x3000, a2, a3) };
    y = unsafe { ext_081de158(y, x | 0x3000, a2, a3) };
    for code in CODES {
        write_word(BASE + 132, code);
        y = unsafe { ext_081de118(y, x | 0x3000, a2, code) };
        y = unsafe { ext_081de158(y, x | 0x3000, a2, code) };
    }
    unsafe { ext_08308fc0(0x32, x | 0x3000, a2, 0x2D) };
    0
}

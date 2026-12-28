//! S865 stock function at 0x08359d14 — Rust port (Task IR7)
//! of the Task IJ2 readability rewrite in
//! `src/app/0835/app_fn_08359d14.c`. Written to the Task
//! IX idiom standard v2: the volatile reads go through
//! the shared JD helpers, each FFI call in its own
//! unsafe block, the count-leading-zeros is the core
//! intrinsic (IX table: COMPATIBLE, standing practice;
//! on u32 it yields 32 for zero, the C's explicit
//! case), control flow in safe code. Proof is the
//! fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR7 /
//! adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! record pointer is loaded from the block at
//! 0x0402445C +36, a word is read at its +564, two
//! callees run over the record and the fixed block
//! 0x14245A68, and the result is whether the second
//! callee's return has any high bit set: its
//! leading-zero count shifted right by 5), but the
//! record's role is not established, so the entry
//! keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::read_word;

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_0835e66c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e938(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08359d14(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let w = read_word(0x0402445C + 36);
    let p = read_word(w + 564);
    unsafe { ext_0835e66c(a0, w + 0x1E8, 0x14245A68, 0x0402445C) };
    let v = unsafe { ext_0835e938(p + 0x1C, 0x14245A68, 0x14245A68, 0x0402445C) };
    v.leading_zeros() >> 5
}

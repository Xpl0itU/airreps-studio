//! S865 stock function at 0x082091d8 — Rust port (Task
//! IR8) of the Task IJ readability rewrite in
//! `src/app/0820/app_fn_082091d8.c`. Written to the Task
//! IX idiom standard v2: the halfword at the second
//! argument's +1 is read through the shared JD volatile
//! helper (twice, as the C rewrite reads it twice — the
//! callee in between may change it), each FFI call in
//! its own unsafe block, control flow in safe code.
//! Proof is the fw-opt adjudication of this source
//! through fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! halfword feeds a lookup callee; the reloaded halfword
//! is logged and, when the lookup returned nonzero,
//! passed with the result to a follow-up callee; the
//! render overwrites the last result with 0, so 0 is
//! returned on every path), but the exchange's meaning
//! is not established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::read_halfword_wide;

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08208720(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08209174(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082091d8(_a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let w = read_halfword_wide(a1 + 1);
    let v = unsafe { ext_08208720(w, a1, a2, a3) };
    let w2 = read_halfword_wide(a1 + 1);
    unsafe { ext_08309260(0x083392FC, 0x0606B29C, 1, w2) };
    if v != 0 {
        unsafe { ext_08209174(v, 0x0606B29C, 1, w2) };
    }
    0
}

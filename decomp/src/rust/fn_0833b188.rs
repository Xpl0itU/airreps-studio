//! S865 stock function at 0x0833b188 — Rust port (Task
//! IR9) of the Task IJ2 readability rewrite in
//! `src/app/0833/app_fn_0833b188.c`. Written to the Task
//! IX idiom standard v2: each FFI call in its own
//! unsafe block, control flow in safe code. Proof is
//! the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR9 /
//! adjudication-ir9.json).
//!
//! Understanding: partial — the mechanics are traced
//! (two callees run in sequence over the same
//! arguments; the first callee's result is returned),
//! but the record's meaning is not established, so the
//! entry keeps its fn_ name.

#![no_std]

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_0833a40c(_: u32, _: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0833a504(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0833fef0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0833b188(a0: u32, a1: u32, a2: u32, a3: u32,
                              a4: u32) -> u32 {
    let v1 = unsafe { ext_0833a504(a0, a1, a2, a3) };
    // Task OY-B: re-applied OC P1D fix (was reverted) — forward
    // the arg5 halfword, then tail-call thunk 0x0833fef0.
    unsafe { ext_0833a40c(a0, a1, a2, a3, a4 & 0xFFFF) };
    unsafe { ext_0833fef0(v1, a1, a2, a3) }
}

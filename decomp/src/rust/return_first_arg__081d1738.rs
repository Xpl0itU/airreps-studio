//! S865 stock function at 0x081d1738 — Rust port (Task IR7)
//! of the Task IJ2 readability rewrite in
//! `src/app/081d/return_first_arg.c`. Written to the Task
//! IX idiom standard v2: no volatile accesses, no
//! callees, no unsafe anywhere — the render's switch on
//! the entry value only shuffled caller-saved registers
//! per arm and returned the entry value on every arm,
//! as the IJ2 header records it, so the body is the
//! return alone. Proof is the fw-opt adjudication of
//! this source through fw_opt_driver_rs.py (see
//! RESULTS-IR7 / adjudication-ir7.json).
//!
//! Understanding: full — the function returns its first
//! argument unchanged on every path; the other three
//! arguments are unused.

#![no_std]

#[no_mangle]
pub extern "C" fn return_first_arg__081d1738(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    a0
}

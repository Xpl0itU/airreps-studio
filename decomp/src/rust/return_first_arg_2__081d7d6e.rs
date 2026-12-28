//! S865 stock function at 0x081d7d6e — Rust port (Task IR7)
//! of the Task IJ readability rewrite in
//! `src/app/081d/return_first_arg_2.c`. Written to the
//! Task IX idiom standard v2: no volatile accesses, no
//! callees, no unsafe anywhere — the render's whole
//! body was a dead load of the constant 3 into a
//! caller-saved register followed by the return of the
//! first argument, as the IJ header records it, so the
//! body is the return alone. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR7 /
//! adjudication-ir7.json).
//!
//! Understanding: full — the function returns its first
//! argument unchanged; the other three arguments are
//! unused. (The stock body is 1402 bytes of render
//! scaffolding around that return.)

#![no_std]

#[no_mangle]
pub extern "C" fn return_first_arg_2__081d7d6e(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    a0
}

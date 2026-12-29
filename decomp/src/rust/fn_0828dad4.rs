//! S865 stock function at 0x0828dad4 — Rust port (Task NC2-B)
//! of the C source of record in
//! `src/app/0828/app_fn_0828dad4.c`.
//! Written to the Task IX idiom standard v2: memory
//! access through the shared JD volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see
//! RESULTS-NC2B / adjudication-nc2b.json).
//!
//! Understanding: partial — A2DP/AVDTP handler as rendered, register-faithful: a null argument returns the error sentinel after the 0x082832EC tail call; a +157 byte of 0x15 logs and returns the sentinel; any other +157 value runs 0x0828F2D0 and then 0x0828F584 (or 0x0828F258 when 0x0828F2D0 returns zero), stores 0x15 at +157, and returns that call's result after the tail call.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, write_byte};

extern "C" {
    fn ext_081fc310(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832ec(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828f258(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828f2d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828f584(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0828dad4(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // SAFETY: FFI call to the chain-bound callee.
    let first = unsafe { ext_082832d0(a0, a1, a2, a3) };
    if a0 == 0 {
        // SAFETY: FFI call to the chain-bound callee.
        unsafe { ext_082832ec(first, a1, a2, a3) };
        return 0x03FFFFF1;
    }
    let state = read_byte(a0 + 157);
    // SAFETY: FFI call to the chain-bound callee.
    let logged = unsafe { ext_081fc310(0x0830F7CE, 0x0603619E, 3, a0) };
    if state == 0x15 {
        // SAFETY: FFI call to the chain-bound callee.
        unsafe { ext_082832ec(logged, 0x0603619E, 3, state) };
        return 0x03FFFFF1;
    }
    // SAFETY: FFI call to the chain-bound callee.
    let probed = unsafe { ext_0828f2d0(a0, 0x0603619E, 3, state) };
    let acted = if probed == 0 {
        // SAFETY: FFI call to the chain-bound callee.
        unsafe { ext_0828f258(a0, 0x0603619E, 3, state) }
    } else {
        // SAFETY: FFI call to the chain-bound callee.
        unsafe { ext_0828f584(a0, 0x0603619E, 3, state) }
    };
    write_byte(a0 + 157, 0x15);
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_082832ec(acted, 0x0603619E, 3, 0x15) };
    acted
}

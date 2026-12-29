//! S865 stock function at 0x0828d8c8 — Rust port (Task NC2-B)
//! of the C source of record in
//! `src/app/0828/app_fn_0828d8c8.c`.
//! Written to the Task IX idiom standard v2: memory
//! access through the shared JD volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see
//! RESULTS-NC2B / adjudication-nc2b.json).
//!
//! Understanding: partial — A2DP signalling handler as rendered, register-faithful: resolves the channel through 0x082832D0 and 0x0827A440 (a zero result returns the error sentinel after the 0x082832EC tail call); a non-zero result goes through 0x0828F14E and a log call, and only when the masked result (result & 0xFD) equals 1 are the fields at +156/+158/+140 written and the channel stored at the argument pointer — then 0x0828F5A4 runs when the unmasked result equals 1, else the return is 0. Every path ends with the 0x082832EC tail call carrying the registers the render holds at that point.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{write_byte, write_halfword, write_word};

extern "C" {
    fn ext_081fc310(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0827a440(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832ec(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828f14e(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828f5a4(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0828d8c8(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_082832d0(a0, a1, a2, a3) };
    // SAFETY: FFI call to the chain-bound callee.
    let found = unsafe { ext_0827a440(a1, 0x19, a2, a3) };
    if found == 0 {
        // SAFETY: FFI call to the chain-bound callee.
        unsafe { ext_082832ec(found, 0x19, a2, a3) };
        return 0x03FFFFF1;
    }
    // SAFETY: FFI call to the chain-bound callee.
    let field = unsafe { ext_0828f14e(found, 0x19, a2, a3) };
    // SAFETY: FFI call to the chain-bound callee.
    let logged = unsafe { ext_081fc310(0x0830F7CE, 0x06036353, 2, a3) };
    if (field & 0xFD) != 1 {
        // SAFETY: FFI call to the chain-bound callee.
        unsafe { ext_082832ec(logged, 0x06036353, 2, field & 0xFD) };
        return 0x03FFFFF1;
    }
    write_byte(found + 158, a2 as u8);
    write_halfword(found + 156, 0x1101);
    write_halfword(found + 140, a3 as u16);
    write_word(a0, found);
    if field == 1 {
        // SAFETY: FFI call to the chain-bound callee.
        let linked = unsafe { ext_0828f5a4(found, a2, 2, 0x1101) };
        // SAFETY: FFI call to the chain-bound callee.
        unsafe { ext_082832ec(linked, a2, 2, 0x1101) };
        return linked;
    }
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_082832ec(logged, 0x06036353, 2, 0x1101) };
    0
}

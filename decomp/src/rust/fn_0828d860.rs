//! S865 stock function at 0x0828d860 — Rust port (Task NC2-B)
//! of the C source of record in
//! `src/app/0828/app_fn_0828d860.c`.
//! Written to the Task IX idiom standard v2: memory
//! access through the shared JD volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see
//! RESULTS-NC2B / adjudication-nc2b.json).
//!
//! Understanding: partial — A2DP predicate as rendered: returns 1 when the state helper 0x0828E364 returns non-zero; otherwise returns 0xFF when the state helper 0x0828E3A0 returns zero and 0 when it returns non-zero.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

extern "C" {
    fn ext_0828e364(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828e3a0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0828d860(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // SAFETY: FFI call to the chain-bound callee.
    let first = unsafe { ext_0828e364(a0, a1, a2, a3) };
    if first != 0 {
        return 1;
    }
    // SAFETY: FFI call to the chain-bound callee.
    let second = unsafe { ext_0828e3a0(first, a1, a2, a3) };
    if second == 0 {
        0xFF
    } else {
        0
    }
}

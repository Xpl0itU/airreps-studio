//! S865 stock function at 0x0828d87c — Rust port (Task NC2-B)
//! of the C source of record in
//! `src/app/0828/app_fn_0828d87c.c`.
//! Written to the Task IX idiom standard v2: memory
//! access through the shared JD volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see
//! RESULTS-NC2B / adjudication-nc2b.json).
//!
//! Understanding: partial — A2DP signalling handler as rendered: logs through 0x081FC310, chains 0x082832D0, 0x0828D694 and the flag getter 0x0828E358; when the getter returns zero it logs again, calls 0x082832EC and returns the error sentinel 0x03FFFFF1; otherwise it calls the alloc wrapper 0x0828D77C and 0x082832EC and returns 0. Register-faithful argument carry, as rendered.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

extern "C" {
    fn ext_081fc310(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832ec(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828d694(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828d77c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828e358(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0828d87c(a0: u32, _a1: u32, _a2: u32, a3: u32) -> u32 {
    // SAFETY: FFI call to the chain-bound callee.
    let v = unsafe { ext_081fc310(0x0830F7CE, 0x060363FD, 0, a3) };
    // SAFETY: FFI call to the chain-bound callee.
    let v = unsafe { ext_082832d0(v, 0x060363FD, 0, a3) };
    // SAFETY: FFI call to the chain-bound callee.
    let v = unsafe { ext_0828d694(v, 0x060363FD, 0, a3) };
    // SAFETY: FFI call to the chain-bound callee.
    let flag = unsafe { ext_0828e358(v, 0x060363FD, 0, a3) };
    if flag == 0 {
        // SAFETY: FFI call to the chain-bound callee.
        let v = unsafe { ext_081fc310(0x0830F7CE, 0x060363B2, flag, a3) };
        // SAFETY: FFI call to the chain-bound callee.
        unsafe { ext_082832ec(v, 0x060363B2, flag, a3) };
        return 0x03FFFFF1;
    }
    // SAFETY: FFI call to the chain-bound callee.
    let v = unsafe { ext_0828d77c(a0, 0x060363FD, 0, a3) };
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_082832ec(v, 0x060363FD, 0, a3) };
    0
}

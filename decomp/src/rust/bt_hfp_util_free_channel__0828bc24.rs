//! S865 stock function at 0x0828bc24 — Rust port (Task NC2-B)
//! of the C source of record in
//! `src/app/0828/bt_hfp_util_free_channel__0828bc24.c`.
//! Written to the Task IX idiom standard v2: memory
//! access through the shared JD volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see
//! RESULTS-NC2B / adjudication-nc2b.json).
//!
//! Understanding: full — frees an HFP channel block: a null channel returns the error sentinel 0x03FFFFF1 untouched; otherwise the 0x68-byte block is zeroed through the helper at 0x0828380C, the free is reported through the helper at 0x0828298C (arguments 8, channel, tag string at 0x0832DACA, 0x56) and 0 is returned.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

extern "C" {
    fn ext_0828380c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828298c(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn bt_hfp_util_free_channel__0828bc24(
    a0: u32,
    _a1: u32,
    _a2: u32,
    a3: u32,
) -> u32 {
    if a0 == 0 {
        return 0x03FFFFF1;
    }
    // SAFETY: FFI call to the chain-bound callee; the
    // four register arguments are the C prototype's.
    unsafe { ext_0828380c(a0, 0, 0x68, a3) };
    // SAFETY: FFI call to the chain-bound callee; the
    // four register arguments are the C prototype's.
    unsafe { ext_0828298c(8, a0, 0x0832DACA, 0x56) };
    0
}

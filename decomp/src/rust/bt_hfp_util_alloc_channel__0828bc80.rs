//! S865 stock function at 0x0828bc80 — Rust port (Task NC2-B)
//! of the C source of record in
//! `src/app/0828/bt_hfp_util_alloc_channel__0828bc80.c`.
//! Written to the Task IX idiom standard v2: memory
//! access through the shared JD volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see
//! RESULTS-NC2B / adjudication-nc2b.json).
//!
//! Understanding: full — allocates an HFP channel block from the pool helper at 0x082828F4 (pool 8, tag string at 0x0832DAB0, size class 0x3F), logs the result through 0x081FC2E4, and for a non-null block zeroes its 0x68 bytes through 0x0828380C and initialises it through 0x0828BC5C; returns the block (or null).

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082828f4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828380c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828bc5c(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn bt_hfp_util_alloc_channel__0828bc80(
    _a0: u32,
    _a1: u32,
    _a2: u32,
    a3: u32,
) -> u32 {
    // SAFETY: FFI call to the chain-bound callee.
    let block = unsafe { ext_082828f4(8, 0x0832DAB0, 0x3F, a3) };
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_081fc2e4(0x0832D44F, 0x0602FF5D, 1, block) };
    if block == 0 {
        return block;
    }
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_0828380c(block, 0, 0x68, block) };
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_0828bc5c(block, 0, 0x68, block) };
    block
}

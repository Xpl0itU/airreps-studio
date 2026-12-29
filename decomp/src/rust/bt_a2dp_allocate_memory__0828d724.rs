//! S865 stock function at 0x0828d724 — Rust port (Task NC2-B)
//! of the C source of record in
//! `src/app/0828/bt_a2dp_allocate_memory__0828d724.c`.
//! Written to the Task IX idiom standard v2: memory
//! access through the shared JD volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see
//! RESULTS-NC2B / adjudication-nc2b.json).
//!
//! Understanding: partial — bt_a2dp_allocate_memory as rendered: pool-allocates a stream block through 0x082828F4 (tag string at 0x0832DDD8, size class 0x50), initialises a non-null block through 0x082665C0 with the second argument, logs twice through 0x081FC310, and returns the block. The render's frame stores are dead and are not ported.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

extern "C" {
    fn ext_081fc310(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082828f4(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn bt_a2dp_allocate_memory__0828d724(a0: u32, a1: u32, _a2: u32, a3: u32) -> u32 {
    // SAFETY: FFI call to the chain-bound callee.
    let block = unsafe { ext_082828f4(a0, 0x0832DDD8, 0x50, a3) };
    if block != 0 {
        // SAFETY: FFI call to the chain-bound callee.
        unsafe { ext_082665c0(block, 0, a1, a3) };
    }
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_081fc310(0x0830F7CE, 0x0603652A, 4, 0x60) };
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_081fc310(0x0830F7CE, 0x060364D3, 3, a0) };
    block
}

//! S865 stock function at 0x0828d7dc — Rust port (Task NC2-B)
//! of the C source of record in
//! `src/app/0828/bt_a2dp_remove_a2dp_node__0828d7dc.c`.
//! Written to the Task IX idiom standard v2: memory
//! access through the shared JD volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see
//! RESULTS-NC2B / adjudication-nc2b.json).
//!
//! Understanding: partial — as rendered: logs through 0x081FC310, returns the log result for a null node, and returns 7 otherwise. The stock tail call to 0x0828298C is not modelled by the C source of record and is not ported.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

extern "C" {
    fn ext_081fc310(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828298c(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn bt_a2dp_remove_a2dp_node__0828d7dc(
    a0: u32,
    _a1: u32,
    _a2: u32,
    _a3: u32,
) -> u32 {
    // SAFETY: FFI call to the chain-bound callee.
    let res = unsafe { ext_081fc310(0x0830F7CE, 0x06036496, 1, a0) };
    if a0 == 0 {
        return res;
    }
    // SAFETY: FFI call to the chain-bound callee (stock's exit tail call).
    unsafe { ext_0828298c(7, a0, 0x0832DDF0, 0x5F) }
}

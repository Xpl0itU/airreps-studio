//! S865 stock function at 0x0828e328 — Rust port (Task NC2-B)
//! of the C source of record in
//! `src/app/0828/app_fn_0828e328.c`.
//! Written to the Task IX idiom standard v2: memory
//! access through the shared JD volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see
//! RESULTS-NC2B / adjudication-nc2b.json).
//!
//! Understanding: partial — as rendered: stores the first argument's low byte at 0x14208789 and the second argument's low byte at 0x1420878C, then returns the log helper 0x081FC2E4's result called with (0x0830F7CE, 0x0603584C, 2, first argument). The render's frame spills are dead and are not ported.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::write_byte;

extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0828e328(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    write_byte(0x14208789, a0 as u8);
    write_byte(0x1420878C, a1 as u8);
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_081fc2e4(0x0830F7CE, 0x0603584C, 2, a0) }
}

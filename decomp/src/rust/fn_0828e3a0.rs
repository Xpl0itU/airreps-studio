//! S865 stock function at 0x0828e3a0 — Rust port (Task NC2-B)
//! of the C source of record in
//! `src/app/0828/app_fn_0828e3a0.c`.
//! Written to the Task IX idiom standard v2: memory
//! access through the shared JD volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see
//! RESULTS-NC2B / adjudication-nc2b.json).
//!
//! Understanding: partial — A2DP state helper as rendered: reads the flag bytes at 0x1420878D and 0x14241901, logs through 0x081FC2E4 with the second byte as its last argument, and returns the string constant 0x0832DED8 when both bytes are non-zero, else 0.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::read_byte;

extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0828e3a0(_a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let flag = read_byte(0x1420878D);
    let state = read_byte(0x14241901);
    let result = if flag != 0 && state != 0 { 0x0832DED8 } else { 0 };
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_081fc2e4(0x0830F7CE, 0x06035789, 2, state) };
    result
}

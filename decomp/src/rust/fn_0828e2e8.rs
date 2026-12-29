//! S865 stock function at 0x0828e2e8 — Rust port (Task NC2-B)
//! of the C source of record in
//! `src/app/0828/app_fn_0828e2e8.c`.
//! Written to the Task IX idiom standard v2: memory
//! access through the shared JD volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see
//! RESULTS-NC2B / adjudication-nc2b.json).
//!
//! Understanding: partial — A2DP state/log helper as rendered: updates the state bytes at 0x14241900/0x14241901 from the first argument (1 sets the first byte to 1; 0 sets the second byte to 1; any other value clears both), then returns the log helper 0x081FC2E4's result called with the first state byte as its last argument.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, write_byte};

extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const STATE_BYTE_0: u32 = 0x14241900;
const STATE_BYTE_1: u32 = 0x14241901;

#[no_mangle]
pub extern "C" fn fn_0828e2e8(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    if a0 == 1 {
        write_byte(STATE_BYTE_0, a0 as u8);
    } else if a0 == 0 {
        write_byte(STATE_BYTE_1, 1);
    } else {
        write_byte(STATE_BYTE_0, 0);
        write_byte(STATE_BYTE_1, 0);
    }
    let first = read_byte(STATE_BYTE_0);
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_081fc2e4(0x0830F7CE, 0x0603588D, 2, first) }
}

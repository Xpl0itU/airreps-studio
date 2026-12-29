//! S865 stock function at 0x0828e358 — Rust port (Task NC2-B)
//! of the C source of record in
//! `src/app/0828/app_fn_0828e358.c`.
//! Written to the Task IX idiom standard v2: memory
//! access through the shared JD volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see
//! RESULTS-NC2B / adjudication-nc2b.json).
//!
//! Understanding: full — the A2DP global-flag byte getter: returns the byte at 0x1420878D.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::read_byte;

const A2DP_FLAG_BYTE: u32 = 0x1420878D;

#[no_mangle]
pub extern "C" fn fn_0828e358(_a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    read_byte(A2DP_FLAG_BYTE)
}

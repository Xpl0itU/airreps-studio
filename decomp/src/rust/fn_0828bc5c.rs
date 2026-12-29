//! S865 stock function at 0x0828bc5c — Rust port (Task NC2-B)
//! of the C source of record in
//! `src/app/0828/app_fn_0828bc5c.c`.
//! Written to the Task IX idiom standard v2: memory
//! access through the shared JD volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see
//! RESULTS-NC2B / adjudication-nc2b.json).
//!
//! Understanding: full — HFP channel-block initialiser: zeroes fields +0x38/+0x56/+0x58/+0x64, sets the +0x52 halfword and +0x5a byte to 1, and stores the handler word 0x0828A2C9 at +0x40; returns the block pointer.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{write_byte, write_halfword, write_word};

#[no_mangle]
pub extern "C" fn fn_0828bc5c(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    write_byte(a0 + 88, 0);
    write_halfword(a0 + 86, 0);
    write_word(a0 + 56, 0);
    write_byte(a0 + 100, 0);
    write_halfword(a0 + 82, 1);
    write_byte(a0 + 90, 1);
    write_word(a0 + 64, 0x0828A2C9);
    a0
}

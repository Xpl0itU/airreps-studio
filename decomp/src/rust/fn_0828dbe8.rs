//! S865 stock function at 0x0828dbe8 — Rust port (Task NC2-B)
//! of the C source of record in
//! `src/app/0828/app_fn_0828dbe8.c`.
//! Written to the Task IX idiom standard v2: memory
//! access through the shared JD volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see
//! RESULTS-NC2B / adjudication-nc2b.json).
//!
//! Understanding: partial — A2DP/AVDTP handler as rendered, register-faithful: unless the +156 byte is 3 and the +157 byte is not 0x14 it logs and returns the error sentinel after the 0x082832EC tail call; on the acting path it calls 0x0828F65C, stores 0x14 at +157 and returns 0 when that call returns 0 or 0x03FFFFF9, and returns the call result otherwise.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, write_byte};

extern "C" {
    fn ext_081fc310(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832ec(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828f65c(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0828dbe8(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_082832d0(a0, a1, a2, a3) };
    let field156 = read_byte(a0 + 156);
    let field157 = read_byte(a0 + 157);
    if !(field156 == 3 && field157 != 0x14) {
        // SAFETY: FFI call to the chain-bound callee.
        let logged = unsafe { ext_081fc310(0x0830F7CE, 0x06036083, 2, field156) };
        // SAFETY: FFI call to the chain-bound callee.
        unsafe { ext_082832ec(logged, 0x06036083, 2, field156) };
        return 0x03FFFFF1;
    }
    // SAFETY: FFI call to the chain-bound callee.
    let acted = unsafe { ext_0828f65c(a0, a1, field157, field156) };
    if acted == 0 || acted == 0x03FFFFF9 {
        write_byte(a0 + 157, 0x14);
        // SAFETY: FFI call to the chain-bound callee.
        unsafe { ext_082832ec(acted, a1, field157, 0x14) };
        return 0;
    }
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_082832ec(acted, a1, field157, 0x03FFFFF9) };
    acted
}

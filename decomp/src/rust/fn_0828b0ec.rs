//! S865 stock function at 0x0828b0ec — Rust port (Task NC2-B)
//! of the C source of record in
//! `src/app/0828/app_fn_0828b0ec.c`.
//! Written to the Task IX idiom standard v2: memory
//! access through the shared JD volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see
//! RESULTS-NC2B / adjudication-nc2b.json).
//!
//! Understanding: partial — HFP channel dispatch as rendered: logs the channel through 0x081FC2E4, then returns the log result when the channel's +0x58 byte is zero and the channel pointer itself otherwise. The render's two handler branches return the same value and are folded.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::read_byte;

extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08285acc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08285cd8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0828b0ec(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // SAFETY: FFI call to the chain-bound callee.
    let res = unsafe { ext_081fc2e4(0x0832D44F, 0x06030186, 2, a0) };
    let flag = read_byte(a0 + 88);
    if flag == 0 {
        res
    } else if flag <= 3 {
        unsafe { ext_08285acc(a0, 0x06030186, 2, a0) }
    } else {
        unsafe { ext_08285cd8(a0, 0x06030186, 2, a0) }
    }
}

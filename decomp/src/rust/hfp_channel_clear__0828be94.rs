//! S865 stock function at 0x0828be94 — Rust port (Task NC2-B)
//! of the C source of record in
//! `src/app/0828/hfp_channel_clear__0828be94.c`.
//! Written to the Task IX idiom standard v2: memory
//! access through the shared JD volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see
//! RESULTS-NC2B / adjudication-nc2b.json).
//!
//! Understanding: partial — as rendered: logs through 0x081FC2E4, returns the log result for a null channel, otherwise zeroes the 0x68-byte channel block through 0x0828380C and returns 8. The stock tail call to 0x0828298C is not modelled by the C source of record and is not ported.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828298c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828380c(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn hfp_channel_clear__0828be94(a0: u32, _a1: u32, _a2: u32, a3: u32) -> u32 {
    // SAFETY: FFI call to the chain-bound callee.
    let res = unsafe { ext_081fc2e4(0x0832D44F, 0x0602FDED, 1, a0) };
    if a0 == 0 {
        return res;
    }
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_0828380c(a0, 0, 0x68, a3) };
    // SAFETY: FFI tail call to the chain-bound callee.
    unsafe { ext_0828298c(8, a0, 0x0832DAFB, 0x144) }
}

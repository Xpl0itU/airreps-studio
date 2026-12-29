//! S865 stock function at 0x0828d6b4 — Rust port (Task NC2-B)
//! of the C source of record in
//! `src/app/0828/app_fn_0828d6b4.c`.
//! Written to the Task IX idiom standard v2: memory
//! access through the shared JD volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see
//! RESULTS-NC2B / adjudication-nc2b.json).
//!
//! Understanding: partial — A2DP handler as rendered: derives a base pointer 0x94 below the argument, queries it through 0x0827A028 and logs through 0x081FC310; when the argument's +9 byte is not 0x10 it returns 0; otherwise it builds an event through 0x0828E3DC, logs again, and returns the build result — calling 0x08281BD8 first when the result is 0x03FFFFF2, and returning 0 instead when the result is 0x03FFFFF9.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::read_byte;

extern "C" {
    fn ext_081fc310(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0827a028(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08281bd8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828e3dc(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0828d6b4(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let base = a0 - 0x94;
    // SAFETY: FFI call to the chain-bound callee.
    let query = unsafe { ext_0827a028(base, a1, a2, a3) };
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_081fc310(0x0830F7CE, 0x06035B92, 1, base) };
    if read_byte(a0 + 9) != 0x10 {
        return 0;
    }
    // SAFETY: FFI call to the chain-bound callee.
    let built = unsafe { ext_0828e3dc(base, query, a2, a3) };
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_081fc310(0x0830F7CE, 0x06035B3D, 1, built) };
    if built == 0x03FFFFF2 {
        // SAFETY: FFI call to the chain-bound callee.
        unsafe { ext_08281bd8(a0, 0x06035B3D, 1, 0x03FFFFF2) };
        return built;
    }
    if built == 0x03FFFFF9 {
        return 0;
    }
    built
}

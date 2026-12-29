//! S865 stock function at 0x0828f154 — Rust port (Task
//! NC2-C) of the C source of record in
//! `src/app/0828/app_fn_0828f154.c`. Written to the
//! Task IX idiom standard v2: the global store goes
//! through the shared JD volatile helper, the FFI
//! call in its own unsafe block, control flow in safe
//! code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see
//! RESULTS-NC2C / adjudication-nc2c.json).
//!
//! Understanding: partial — the mechanics are traced
//! (the memset callee zeroes 0x10 bytes at the fixed
//! A2DP global 0x14241904, the second argument is
//! stored at the global's +4, and the memset callee's
//! result is returned), but the global's meaning is
//! not established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::write_word;

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const A2DP_GLOBAL: u32 = 0x14241904;

#[no_mangle]
pub extern "C" fn fn_0828f154(_a0: u32, a1: u32, _a2: u32, a3: u32) -> u32 {
    let res = unsafe { ext_082665c0(A2DP_GLOBAL, 0, 0x10, a3) };
    write_word(A2DP_GLOBAL + 4, a1);
    res
}

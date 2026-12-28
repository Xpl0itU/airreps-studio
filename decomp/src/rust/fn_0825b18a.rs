//! S865 stock function at 0x0825b18a — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/0825/app_fn_0825b18a.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a0's nibbles steer one callee: the high nibble selects
//! the second argument (0 -> 2, 2 -> 0, else 1) and the
//! callee's result is returned only when the low nibble
//! exceeds 2, else 0), but what the nibble code means is
//! not established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_0825a3ec(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0825b18a(a0: u32, _a1: u32, a2: u32, a3: u32) -> u32 {
    let lo = a0 & 0x0F;
    let hi = a0 >> 4;
    let arg = if hi == 0 {
        2
    } else if hi == 2 {
        0
    } else {
        1
    };
    // FFI call: the unsafe boundary.
    unsafe {
        let v = ext_0825a3ec(0, arg, a2, a3);
        if lo > 2 {
            v
        } else {
            0
        }
    }
}

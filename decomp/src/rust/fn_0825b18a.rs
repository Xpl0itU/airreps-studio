//! S865 stock function at 0x0825b18a — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/0825/app_fn_0825b18a.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV4 (the FFI call in its
//! own scoped block, control flow in safe code).
//!
//! Understanding: partial — the mechanics are fully traced
//! (the input word's nibbles steer one callee: the high
//! nibble selects the second argument (0 -> 2, 2 -> 0,
//! else 1) and the callee's result is returned only when
//! the low nibble exceeds 2, else 0), but what the nibble
//! code means is not established, so the entry keeps its
//! fn_ name.

#![no_std]

extern "C" {
    fn ext_0825a3ac(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0825a3ec(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0825b18a(code: u32, _unused1: u32, fwd2: u32, fwd3: u32) -> u32 {
    let low_nibble = code & 0x0F;
    let high_nibble = code >> 4;
    let selected = if high_nibble == 0 {
        2
    } else if high_nibble == 2 {
        0
    } else {
        1
    };
    // FFI call: the unsafe boundary.
    let result = unsafe { ext_0825a3ec(0, selected, fwd2, fwd3) };
    if low_nibble > 2 {
        result
    } else {
        unsafe { ext_0825a3ac(0, low_nibble, fwd2, fwd3) }
    }
}

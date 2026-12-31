//! S865 stock function at 0x081e4da8 — Rust port (Task
//! IR8) of the Task IJ2 readability rewrite in
//! `src/app/081e/app_fn_081e4da8.c`. Written to the Task
//! IX idiom standard v2: the arm selection (value first,
//! one call per arm) follows the standard's
//! value-selection row — the two arms differ in the
//! call's fourth argument and in the tag the success
//! path returns, both selected before the call; the one
//! FFI call per arm in its own unsafe block, control
//! flow in safe code. Proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR8 / adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced
//! (the first argument less 8 selects the arm: within
//! 1, the callee receives a zero fourth argument and
//! the success tag is 0x0601A201; beyond, it receives
//! the third argument and the tag is 0x0601A243; a zero
//! callee result returns 0, otherwise the tag + 0x40),
//! but the tags' meaning is not established, so the
//! entry keeps its fn_ name.

#![no_std]

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081e2974(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08267e20(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081e4da8(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    let d = a0 - 8;
    let v = a0 & 0xFF;
    // OC Phase 1 (NX R1 F9): the success path tail-calls
    // the error handler 0x08267e20 with (tag + 0x40, tag,
    // line, r3 as set before the call).
    let (ret, tag, line, r3pre) = if d > 1 {
        (
            unsafe { ext_081e2974(v, 0x0831181A, a1, a2) },
            0x0601A243u32,
            0x3DDu32,
            a2,
        )
    } else {
        (
            unsafe { ext_081e2974(v, 0x0831181A, a1, 0) },
            0x0601A201u32,
            0x3D8u32,
            0u32,
        )
    };
    if ret == 0 {
        return 0;
    }
    unsafe { ext_08267e20(tag + 0x40, tag, line, r3pre) }
}

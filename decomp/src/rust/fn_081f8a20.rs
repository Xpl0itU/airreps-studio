//! S865 stock function at 0x081f8a20 — Rust port (Task IR7)
//! of the Task IJ2 readability rewrite in
//! `src/app/081f/app_fn_081f8a20.c`. Written to the Task
//! IX idiom standard v2: the one volatile access goes
//! through the shared JD helper, the one FFI call in
//! its own unsafe block, control flow in safe code.
//! Proof is the fw-opt adjudication of this source
//! through fw_opt_driver_rs.py (see RESULTS-IR7 /
//! adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced
//! (the halfword at the first argument +4, less 0x1E00,
//! less 7, must fall in [0, 8] or 0 is returned; the
//! exact-zero case runs a resolver callee and returns
//! 0; every other in-range value returns the first
//! argument), but the key's meaning is not established,
//! so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::read_halfword_wide;

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081f85e8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f8688(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f8778(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f88c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f8926(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f8978(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f89ba(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f89de(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08267e20(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081f8a20(a0: u32, _a1: u32, a2: u32, _a3: u32) -> u32 {
    let key = read_halfword_wide(a0 + 4).wrapping_sub(0x1E00);
    let d = key.wrapping_sub(7);
    if d > 8 {
        return 0;
    }
    if d == 0 {
        unsafe { ext_08267e20(0x06026210 + 0x46, 0x06026210, 0x233, d) };
        return 0;
    }
    // OC Phase 1 (NX R1 F14): stock's tbb arms for
    // d = 1..8 tail-branch to the eight handlers with
    // (a0, a2, a2, d).
    match d {
        1 => unsafe { ext_081f85e8(a0, a2, a2, d) },
        2 => unsafe { ext_081f8688(a0, a2, a2, d) },
        3 => unsafe { ext_081f8778(a0, a2, a2, d) },
        4 => unsafe { ext_081f88c0(a0, a2, a2, d) },
        5 => unsafe { ext_081f8926(a0, a2, a2, d) },
        6 => unsafe { ext_081f8978(a0, a2, a2, d) },
        7 => unsafe { ext_081f89ba(a0, a2, a2, d) },
        _ => unsafe { ext_081f89de(a0, a2, a2, d) },
    }
}

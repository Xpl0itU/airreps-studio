//! S865 stock function at 0x0828f28c — Rust port (Task
//! NC2-C) of the C source of record in
//! `src/app/0828/app_fn_0828f28c.c`. Written to the
//! Task IX idiom standard v2: each FFI call in its
//! own unsafe block, control flow in safe code.
//! Proof is the fw-opt adjudication of this source
//! through fw_opt_driver_rs.py (see RESULTS-NC2C /
//! adjudication-nc2c.json).
//!
//! Understanding: partial — the mechanics are traced
//! (callee 0x08282c98 runs twice, on the first
//! argument's low halfword tagged with 0x3C000000
//! and on the same tag over the argument + 0x60; the
//! first result is logged through 0x081fc310 with
//! message 0x060350FF; the function returns 1 when
//! either callee result is nonzero, else 0), but the
//! tag's meaning is not established, so the entry
//! keeps its fn_ name.

#![no_std]

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081fc310(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08282c98(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0828f28c(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let first = unsafe { ext_08282c98((a0 & 0xFFFF) | 0x3C000000, a1, a2, a3) };
    let second_tag = ((a0.wrapping_add(0x60) & 0xFFFF) | 0x3C000000) as u32;
    let second = unsafe { ext_08282c98(second_tag, a1, a2, a3) };
    unsafe { ext_081fc310(0x0830F7D5, 0x060350FF, 2, first) };
    if first != 0 || second != 0 {
        1
    } else {
        0
    }
}

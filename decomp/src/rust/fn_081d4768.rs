//! S865 stock function at 0x081d4768 — Rust port (Task IR7)
//! of the Task IJ2 readability rewrite in
//! `src/app/081d/app_fn_081d4768.c`. Written to the Task
//! IX idiom standard v2: no memory accesses, each FFI
//! call in its own unsafe block, control flow in safe
//! code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR7
//! / adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced
//! (the first argument is range-checked as a 16-bit
//! offset from 0x9C4 against 0x79E, out of range returns
//! the constant 0x08339318; in range, two callees
//! transform the value under 16-bit masks, a third is
//! notified, and a log callee's result is returned),
//! but the transform's purpose is not established, so
//! the entry keeps its fn_ name.

#![no_std]

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081d1588(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d4730(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d4bb8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081d4768(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    let d = a0.wrapping_sub(0x9C4) & 0xFFFF;
    if d > 0x79E {
        return 0x08339318;
    }
    let t = unsafe { ext_081d4730(a0, a1, 0x79E, d) };
    let v = unsafe { ext_081d4bb8(t & 0xFFFF, 0, 0x3FF, d) };
    let w = v & 0xFFFF;
    unsafe { ext_081d1588(0x302, 0x3FF, 0, w) };
    unsafe { ext_08309260(0x08339318, 0x06007F83, 2, a0) }
}

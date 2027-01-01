//! S865 stock function at 0x0833e464 — Rust port (Task IR7)
//! of the Task IJ readability rewrite in
//! `src/app/0833/app_fn_0833e464.c`. Written to the Task
//! IX idiom standard v2: each FFI call in its own unsafe
//! block, control flow in safe code. The render's final
//! byte load at the first argument +70 feeds no consumer
//! and is kept only as a load, as the IJ header records
//! it — a dead volatile load, transcribed per the IR6
//! precedent. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR7
//! / adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced
//! (on a null first argument a first callee runs with
//! the constants 0x06016561, 0x06016527 and 0x71D, and
//! the second callee then receives 0 in place of the
//! first argument, as the render's register overwrite
//! leaves it; otherwise the second callee receives all
//! four arguments; its result is returned when the
//! byte at the first argument +70 is nonzero, and the
//! 0x833ec54 tail runs when it is zero — the OZ P1-L8
//! restoration, see the fix comment at the exit), but
//! the callees' roles are not established, so the
//! entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::read_byte;

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_0833e424(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083401c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0833ec54(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0833e464(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let v: u32;
    let t1: u32;
    let t2: u32;
    if a0 == 0 {
        unsafe { ext_083401c0(0x06016561, 0x06016527, 0x71D, a3) };
        v = unsafe { ext_0833e424(0, 0x06016527, 0x71D, a3) };
        t1 = 0x06016527;
        t2 = 0x71D;
    } else {
        v = unsafe { ext_0833e424(a0, a1, a2, a3) };
        t1 = a1;
        t2 = a2;
    }
    // OZ P1-L8 fix (ASM-AUDIT-P1K7 §3): the byte load is
    // stock's exit test, not a dead load — when the byte
    // at a0 + 70 is zero, stock restores its frame and
    // tail-calls 0x833ec54 with r0 = a0, r1/r2 left by
    // the 0x833e424 call (the values above) and r3 = the
    // byte itself. The target reads r0 only (it writes
    // r1/r2/r3 before use), so t1/t2 and the byte are
    // stock-state carries. Restore the tail as
    // call-and-return.
    let b = read_byte(a0 + 70);
    if b != 0 {
        return v;
    }
    unsafe { ext_0833ec54(a0, t1, t2, b) }
}

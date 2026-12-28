//! S865 stock function at 0x08358b58 — Rust port (Task IR7)
//! of the Task IJ3 readability rewrite in
//! `src/app/0835/app_fn_08358b58.c`. Written to the Task
//! IX idiom standard v2: the volatile accesses go
//! through the shared JD helpers (the sign-extended
//! byte read has no shared form and is a private helper
//! below — the second private copy in the tree after
//! fn_0822f010, flagged in RESULTS-IR7 as a JD2 shared-
//! home candidate), each FFI call in its own unsafe
//! block, control flow in safe code. Proof is the
//! fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR7 /
//! adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced
//! (the sign-extended first byte at the first argument
//! gates everything: negative returns the first
//! argument itself; otherwise the byte at +3 and the
//! sign value feed a callee, a zero result returns 0,
//! a second callee runs on its result, and the first
//! byte is rewritten with its high bits set before the
//! second callee's result is returned), but the bytes'
//! roles are not established, so the entry keeps its
//! fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, write_byte};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08361ef0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0836240c(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// One volatile sign-extended byte read (the C's
/// `*(volatile int8_t *)` load). No shared JD helper has
/// this body; it is private to this port.
#[inline(always)]
fn read_sbyte(addr: u32) -> i32 {
    unsafe { core::ptr::read_volatile(addr as *const i8) as i32 }
}

#[no_mangle]
pub extern "C" fn fn_08358b58(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    let s = read_sbyte(a0);
    if s < 0 {
        return a0;
    }
    let b3 = read_byte(a0 + 3);
    let t = unsafe { ext_0836240c(b3, 2, 2, s as u32) };
    if t == 0 {
        return 0;
    }
    let u = unsafe { ext_08361ef0(t, a1, 2, s as u32) };
    let b0 = read_byte(a0);
    write_byte(a0, (b0 | !0x7F) as u8);
    u
}

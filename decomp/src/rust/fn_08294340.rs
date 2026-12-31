//! S865 stock function at 0x08294340 — Rust port (Task IR7)
//! of the Task IJ readability rewrite in
//! `src/app/0829/app_fn_08294340.c`. Written to the Task
//! IX idiom standard v2: the volatile accesses go
//! through the shared JD helpers (the halfword before
//! the first argument is read twice, as the C reads
//! it), each FFI call in its own unsafe block, control
//! flow in safe code. Proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR7 / adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! callee runs on all four arguments; the halfword at
//! the first argument -2 feeds a log-style callee; the
//! halfword is read again and the final callee receives
//! the first argument less the second read, with the
//! first read as its last argument), but the halfword's
//! role is not established, so the entry keeps its
//! fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::read_halfword_wide;

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0826be5c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832ec(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08294340(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    unsafe { ext_082832d0(a0, a1, a2, a3) };
    let h = read_halfword_wide(a0 - 2);
    unsafe { ext_081fc2e4(0x0830F7C8, 0x0602A89D, 1, h) };
    let h2 = read_halfword_wide(a0 - 2);
    // Task OI: stock calls 0x0826be5c, then tail-branches
    // to 0x082832ec with (result, 0x0602A89D, 1, h); the
    // port tail-called 0x0826be5c itself. See the C twin.
    let v = unsafe { ext_0826be5c(a0 - h2, 0x0602A89D, 1, h) };
    unsafe { ext_082832ec(v, 0x0602A89D, 1, h) }
}

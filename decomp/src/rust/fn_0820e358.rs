//! S865 stock function at 0x0820e358 — Rust port (Task
//! IR8) of the Task IJ4 readability rewrite in
//! `src/app/0820/app_fn_0820e358.c`. Written to the Task
//! IX idiom standard v2: the result byte is read through
//! the shared JD volatile helper (twice, as the C
//! rewrite reads it twice — the log call in between may
//! change it), each FFI call in its own unsafe block,
//! control flow in safe code. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! mode dispatch on the first argument: mode 1 forwards
//! to one callee; mode 2 runs a lookup whose result's
//! +8 byte selects between two follow-up callees or
//! zeroes the result; a tail log call runs on every
//! path and the tracked result is returned), but the
//! modes' meaning is not established, so the entry
//! keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::read_byte;

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_0820e828(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08218f24(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082221a8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0820e358(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let mut val = 0u32;
    if a0 == 1 {
        val = unsafe { ext_0820e828(0x00000001, a1, a2, a3) };
    } else if a0 == 2 {
        let u = unsafe { ext_082221a8(a0, a1, a2, a3) };
        val = u;
        if u != 0 {
            let mut b = read_byte(u + 8);
            unsafe { ext_08309260(0x08339484, 0x06071D0E, 0x00000001, b) };
            b = read_byte(val + 8);
            if b == 0 || b == 3 {
                val = unsafe { ext_08218f24(a1, 0x06071D0E, 0x00000001, b) };
            } else if b == 1 || b == 4 {
                val = unsafe { ext_0820e828(0x00000002, a1, 0x00000001, b) };
            } else {
                val = 0;
            }
        }
    }
    unsafe { ext_08309260(0x08339484, 0x06071D4C, 0x00000003, a0) };
    val
}

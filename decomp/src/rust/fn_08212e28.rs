//! S865 stock function at 0x08212e28 — Rust port (Task
//! IR8) of the Task IJ3 readability rewrite in
//! `src/app/0821/app_fn_08212e28.c`. Written to the Task
//! IX idiom standard v2: the sign-extended byte load is
//! the shared JD read_sbyte_wide helper (taking its
//! shared home with this port, under JD's discipline;
//! the i32-returning read_sbyte is its sibling form),
//! the word load goes through the shared JD volatile
//! helper, each FFI call in its own unsafe block,
//! control flow in safe code. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! lookup result's +164 word addresses a record whose
//! +8 signed byte, sign-extended, keys the follow-up
//! callee; either zero along the way returns
//! 0x03FFFFF1; the follow-up's result is logged and
//! returned), but the records' meaning is not
//! established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_sbyte_wide, read_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_0820e708(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08212ec4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08212e28(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let t = unsafe { ext_08212ec4(a0, a1, a2, a3) };
    if t == 0 {
        return 0x03FFFFF1;
    }
    let w = read_word(t + 164);
    if w == 0 {
        return 0x03FFFFF1;
    }
    let sb = read_sbyte_wide(w + 8);
    let u = unsafe { ext_0820e708(sb, a0, a1, w) };
    unsafe { ext_08309260(0x08339484, 0x0607605A, 1, u) };
    u
}

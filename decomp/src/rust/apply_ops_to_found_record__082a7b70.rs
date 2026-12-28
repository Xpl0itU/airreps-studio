//! S865 stock function at 0x082a7b70 — Rust port (Task IR7)
//! of the Task IJ4 readability rewrite in
//! `src/app/082a/app_fn_082a7b70.c`. Written to the Task
//! IX idiom standard v2: the one volatile access goes
//! through the shared JD helpers, each FFI call in its
//! own unsafe block, control flow in safe code. Proof
//! is the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR7 /
//! adjudication-ir7.json).
//!
//! Understanding: full — a lookup callee is run with
//! the constants 0x2018 and 9 and the last two
//! arguments; a null result returns 1. Otherwise the
//! record's end is computed from its length halfword
//! (+6), and three callees are run in order with the
//! constant 8 and the last two arguments: the first on
//! the record end, the second on the first argument,
//! the third on the record start; 0 is returned.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::read_halfword_wide;

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08298fc4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082abc2c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082abdb2(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn apply_ops_to_found_record__082a7b70(a0: u32, _a1: u32, a2: u32, a3: u32) -> u32 {
    let v = unsafe { ext_082abdb2(0x2018, 9, a2, a3) };
    if v == 0 {
        return 1;
    }
    let e = v + read_halfword_wide(v) + 6;
    unsafe { ext_08298fc4(e, 8, a2, a3) };
    unsafe { ext_08309150(a0, 8, a2, a3) };
    unsafe { ext_082abc2c(v, 8, a2, a3) };
    0
}

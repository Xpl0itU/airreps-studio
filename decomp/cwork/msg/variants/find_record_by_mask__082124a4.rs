//! S865 stock function at 0x082124a4 — Rust port (Task
//! IR8) of the Task IJ4 readability rewrite in
//! `src/app/0821/find_record_by_mask__082124a4.c`.
//! Written to the Task IX idiom standard v2: the mask
//! halfwords are read through the shared JD volatile
//! helpers, the four-record scan is a bounded range
//! loop in safe code, the one FFI call in its own
//! unsafe block. Proof is the fw-opt adjudication of
//! this source through fw_opt_driver_rs.py (see
//! RESULTS-IR8 / adjudication-ir8.json).
//!
//! Understanding: full — a lookup callee's result is
//! returned when its +18 halfword mask intersects the
//! first argument; otherwise four records of stride
//! 0xAC from 0x14232D58 are scanned with the same test,
//! the callee's own record skipped when it equals the
//! record pointer, and 0 returned when nothing matches.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::read_halfword_wide;

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08212ec4(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn find_record_by_mask__082124a4(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let v = unsafe { ext_08212ec4(a0, a1, a2, a3) };
    if v != 0 {
        let h = read_halfword_wide(v + 18);
        if (a0 & h) != 0 {
            return v;
        }
    }
    // MS-G restatement: the walking pointer as an indexed
    // form of the same four table entries, same order.
    for k in 0..4u32 {
        let p = 0x14232D58u32.wrapping_add(k * 0xAC);
        if v != p {
            let h = read_halfword_wide(p + 18);
            if (a0 & h) != 0 {
                return p;
            }
        }
    }
    0
}

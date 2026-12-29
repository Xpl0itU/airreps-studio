//! S865 stock function at 0x082d2250 — Rust port (Task
//! IR9) of the Task IJ2 readability rewrite in
//! `src/app/082d/app_fn_082d2250.c`. Written to the Task
//! IX idiom standard v2: the flag byte read goes
//! through the shared JD volatile helpers, each FFI
//! call in its own unsafe block, control flow in safe
//! code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR9
//! / adjudication-ir9.json).
//!
//! Understanding: partial — the mechanics are traced
//! (two unconditional callees run; when the second
//! reports zero and the flag byte at 0x14242750 has
//! its top bit set, a probe callee's result selects
//! between two handler callees — one of them through
//! an extra dispatch callee when the probe returns
//! exactly 1 and the dispatch succeeds — and a nonzero
//! handler result is announced through a final callee;
//! a closing callee always runs; returns 0), but the
//! record's meaning is not established, so the entry
//! keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::read_byte;

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_082abc2c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082b1a5c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082b1a84(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082b2b8c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d1d94(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d20d8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d2224(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const FLAG_BYTE: u32 = 0x14242404 + 844;

#[no_mangle]
pub extern "C" fn fn_082d2250(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    unsafe { ext_082b2b8c(a0, a1, a2, a3) };
    let v = unsafe { ext_082b1a84(0x14242C64, a1, a2, a3) };
    if v == 0 {
        let bit = read_byte(FLAG_BYTE);
        if bit & 0x80 != 0 {
            let t = unsafe { ext_082b1a5c(a0, a1, a2, a3) };
            let res = if t == 1 {
                let u = unsafe { ext_082d2224(a0, a1, a2, a3) };
                if u != 0 {
                    unsafe { ext_082d20d8(a0, a1, a2, a3) }
                } else {
                    unsafe { ext_082d1d94(a0, t, a2, a3) }
                }
            } else {
                unsafe { ext_082d1d94(a0, t, a2, a3) }
            };
            if res != 0 {
                unsafe { ext_082abc2c(res, a1, a2, a3) };
            }
        }
    }
    unsafe { ext_08309150(a0, a1, a2, a3) };
    0
}

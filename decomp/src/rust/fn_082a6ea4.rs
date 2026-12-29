//! S865 stock function at 0x082a6ea4 — Rust port (Task
//! IR9) of the Task IJ readability rewrite in
//! `src/app/082a/app_fn_082a6ea4.c`. Written to the Task
//! IX idiom standard v2: the head halfword read goes
//! through the shared JD volatile helpers, each FFI
//! call in its own unsafe block, control flow in safe
//! code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR9
//! / adjudication-ir9.json).
//!
//! Understanding: partial — the mechanics are traced
//! (the object's head halfword gives an offset: the
//! address a0 + w + 3 is handed, with length 8, to
//! three callees in sequence after a callee allocates
//! against kind 0x2001; returns 0, or 1 when the
//! allocation fails), but the record's meaning is not
//! established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::read_halfword_wide;

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_082abc2c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082abdb2(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082a6ea4(a0: u32, _a1: u32, a2: u32, a3: u32) -> u32 {
    let w = read_halfword_wide(a0);
    let v = unsafe { ext_082abdb2(0x2001, 1, a2, a3) };
    if v == 0 {
        return 1;
    }
    let addr3 = a0.wrapping_add(w).wrapping_add(3);
    unsafe { ext_08309de0(0x14242337, addr3, 8, a3) };
    unsafe { ext_08309150(a0, addr3, 8, a3) };
    unsafe { ext_082abc2c(v, addr3, 8, a3) };
    0
}

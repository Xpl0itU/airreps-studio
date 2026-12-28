//! S865 stock function at 0x08248088 — Rust port (Task IR7)
//! of the Task IJ readability rewrite in
//! `src/app/0824/app_fn_08248088.c`. Written to the Task
//! IX idiom standard v2: the volatile stores go through
//! the shared JD helpers, each FFI call in its own
//! unsafe block, control flow in safe code. Proof is
//! the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR7 /
//! adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! logging callee and a second callee run on the first
//! argument with the constants 1 and 0x19; on a null
//! first argument the cell 0x1423ADC0 is zeroed and the
//! second callee's result returned; otherwise two more
//! callees chain on the constants 4, 1 and 0x19, the
//! chained result plus the first argument is stored to
//! the cell and returned; the middle arguments are
//! unused), but the callees' roles are not established,
//! so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::write_word;

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_0824079c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08240854(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309ea0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The result cell.
const CELL: u32 = 0x1423ADC0;

#[no_mangle]
pub extern "C" fn fn_08248088(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    unsafe { ext_08309260(0x08339008, 0x060A2A1C, 1, a0) };
    let v = unsafe { ext_08240854(1, 0x19, 1, a0) };
    if a0 == 0 {
        write_word(CELL, 0);
        return v;
    }
    let mut t = unsafe { ext_0824079c(0, 4, 1, 0x19) };
    t = unsafe { ext_08309ea0(t, 4, 1, 0x19) };
    let total = t + a0;
    write_word(CELL, total);
    total
}

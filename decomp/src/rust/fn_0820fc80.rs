//! S865 stock function at 0x0820fc80 — Rust port (Task
//! IR8) of the Task IJ2 readability rewrite in
//! `src/app/0820/app_fn_0820fc80.c`. Written to the Task
//! IX idiom standard v2: the result record's bytes are
//! read and written through the shared JD volatile
//! helpers (the +16 word load is a dead load in the C,
//! kept as a volatile read as the rewrite keeps it),
//! each FFI call in its own unsafe block, control flow
//! in safe code. Proof is the fw-opt adjudication of
//! this source through fw_opt_driver_rs.py (see
//! RESULTS-IR8 / adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! lookup result's +9 byte is logged; its +14 flag
//! byte's bit 1 decides: already set returns the log
//! result, clear sets the bit and returns 4 — including
//! on the lookup-failure path, where the report callee
//! runs first and the byte reads run on the zero
//! result, as the C leaves them), but the record's
//! meaning is not established, so the entry keeps its
//! fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_word, write_byte};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_0820fc38(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08267e20(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0820fc80(a0: u32, a1: u32, _a2: u32, a3: u32) -> u32 {
    let v = unsafe { ext_0820fc38(a0, a1, _a2, a3) };
    if v == 0 {
        unsafe { ext_08267e20(0x06074154 + 0x51, 0x06074154, 0x21C, a3) };
    }
    let b9 = read_byte(v + 9);
    let ret = unsafe { ext_08309260(0x08339484, 0x060741A9, 1, b9) };
    let b14 = read_byte(v + 14);
    if (b14 & 2) != 0 {
        return ret;
    }
    write_byte(v + 14, (b14 | 2) as u8);
    // OC Phase 1 (NX R1 F15): stock ends in bx r3 through
    // the function pointer at v + 16 with (4, v, entry
    // a1, the pointer itself in the r3 slot).
    let t = read_word(v + 16);
    let fp: extern "C" fn(u32, u32, u32, u32) -> u32 =
        unsafe { core::mem::transmute(t) };
    fp(4, v, a1, t)
}

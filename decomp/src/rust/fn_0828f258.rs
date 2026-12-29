//! S865 stock function at 0x0828f258 — Rust port (Task
//! NC2-C) of the C source of record in
//! `src/app/0828/app_fn_0828f258.c`. Written to the
//! Task IX idiom standard v2: the stream-field store
//! goes through the shared JD volatile helper, each
//! FFI call in its own unsafe block, control flow in
//! safe code. The render tracks the argument
//! registers across the log call (the second callee
//! receives the log call's own argument set); the
//! port keeps that tracking. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-NC2C /
//! adjudication-nc2c.json).
//!
//! Understanding: partial — the mechanics are traced
//! (halfword 0xE00 is stored at the stream's +42, the
//! log callee reports message 0x06035149 with the
//! stream pointer as its value argument, callee
//! 0x08279f7c then runs with that same argument set,
//! and its result is returned — except the error
//! word 0x03FFFFF9, which is returned as 0), but the
//! record's meaning is not established, so the entry
//! keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::write_halfword_wide;

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081fc310(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08279f7c(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0828f258(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    write_halfword_wide(a0 + 42, 0xE00);
    unsafe { ext_081fc310(0x0830F7D5, 0x06035149, 1, a0) };
    let res = unsafe { ext_08279f7c(a0, 0x06035149, 1, a0) };
    if res == 0x03FFFFF9 {
        0
    } else {
        res
    }
}

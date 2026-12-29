//! S865 stock function at 0x0828e4c8 — Rust port (Task
//! NC2-C) of the C source of record in
//! `src/app/0828/app_fn_0828e4c8.c`. Written to the
//! Task IX idiom standard v2: each FFI call in its own
//! unsafe block, control flow in safe code. Proof is
//! the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-NC2C /
//! adjudication-nc2c.json).
//!
//! Understanding: partial — the mechanics are traced
//! (a null first argument logs message 0x06035A62
//! through the log callee and returns the argument
//! unchanged; otherwise the list-search callee runs
//! with key 0x19 — a miss logs message 0x06035A20 and
//! returns 0, a hit returns 0x3A), but the record's
//! meaning is not established, so the entry keeps its
//! fn_ name.

#![no_std]

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081fc33c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0827a440(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const LOG_CONTEXT: u32 = 0x0830F7CE;

#[no_mangle]
pub extern "C" fn fn_0828e4c8(a0: u32, _a1: u32, a2: u32, a3: u32) -> u32 {
    if a0 == 0 {
        unsafe { ext_081fc33c(LOG_CONTEXT, 0x06035A62, 0, a3) };
        return a0;
    }
    let found = unsafe { ext_0827a440(a0, 0x19, a2, a3) };
    if found == 0 {
        unsafe { ext_081fc33c(LOG_CONTEXT, 0x06035A20, 0, a3) };
        return found;
    }
    0x3A
}

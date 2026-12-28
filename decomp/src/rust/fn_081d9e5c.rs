//! S865 stock function at 0x081d9e5c — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/081d/app_fn_081d9e5c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! The C body returns 4 when its first argument is 1
//! and 0xFFFFFFFF otherwise; the other arguments are
//! unused (the wide ledger span covers neighbouring
//! data, not this body).

#![no_std]

#[no_mangle]
pub extern "C" fn fn_081d9e5c(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    if a0 == 1 {
        4
    } else {
        0xFFFFFFFF
    }
}

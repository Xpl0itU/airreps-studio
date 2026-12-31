//! S865 stock function at 0x0823ca1c — Rust port (Task IR2)
//! of the Task IJ4 readability rewrite in
//! `src/app/0823/app_fn_0823ca1c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json). Rewritten to
//! idiom standard v2 under Task IV3 (each FFI call its
//! own scoped block).
//!
//! Name evidence (the C header's own description): four
//! registration calls to ext_081d1078 run in order with
//! fixed handler addresses; the probe result then
//! selects between the constant 0x08339238 and 0. No
//! argument is used.

#![no_std]

extern "C" {
    fn ext_081d1078(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0823c74c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn register_four_handlers__0823ca1c(_a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    unsafe { ext_081d1078(0, 0x0823C811, 0, 0x01) };
    unsafe { ext_081d1078(0x01, 0x0823C871, 0, 0x01) };
    unsafe { ext_081d1078(0x03, 0x0823CCE1, 0, 0x01) };
    unsafe { ext_081d1078(0x04, 0x0823CCE5, 0, 0x01) };
    let v = unsafe { ext_0823c74c(0x0823C965, 0x0823CCE5, 0, 0x01) };
    if v != 0 {
        // Task OY-B: re-applied OC P1B fix (was reverted) — stock
        // tail-calls the log veneer 0x08309260 on this path.
        return unsafe { ext_08309260(0x08339238, 0x0609D290, 0, 1) };
    }
    0
}

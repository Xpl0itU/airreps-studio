//! S865 stock function at 0x081ddc9c — Rust port (Task IR5)
//! of the Task IJ4 readability rewrite in
//! `src/app/081d/app_fn_081ddc9c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a guarded operation: arguments out of range return
//! -1; otherwise a bracket pair of calls with flag 1 then
//! 0 wraps the middle callee, whose result is returned),
//! but what the bracket or the operation is is not
//! established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081de2f4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081dea30(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081ddc9c(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls only: the unsafe boundary.
    unsafe {
        if a0 > 2 || a1 == 0 {
            return 0xFFFFFFFF;
        }
        ext_081de2f4(0, 1, a2, a3);
        let v = ext_081dea30(a0, 0, a1, a3);
        ext_081de2f4(0, 0, a1, a3);
        v
    }
}

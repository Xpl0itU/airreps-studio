//! S865 stock function at 0x081ed070 — Rust port (Task IR2)
//! of the Task IJ3 readability rewrite in
//! `src/app/081e/app_fn_081ed070.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

extern "C" {
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081ed070(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // The FFI call is the unsafe boundary.
    unsafe {
        ext_08309260(0x083393DC, 0x060215B9, 1, a0);
    }
    let m = a0 & 3;
    if m == 3 {
        return 3;
    }
    if a0 & 1 != 0 {
        return 1;
    }
    a0 & 2
}

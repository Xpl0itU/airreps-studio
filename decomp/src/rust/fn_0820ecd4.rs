//! S865 stock function at 0x0820ecd4 — Rust port (Task IR3)
//! of the Task IJ3 readability rewrite in
//! `src/app/0820/app_fn_0820ecd4.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_08267e20(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0820ecd4(a0: u32, a1: u32, _a2: u32, a3: u32) -> u32 {
    // FFI calls and the volatile store: the unsafe
    // boundary. The null path still falls through to the
    // log call and the store, as in the C.
    unsafe {
        if a0 == 0 {
            ext_08267e20(0x06072A47 + 0x4D, 0x06072A47, 0x112, a3);
        }
        let r = ext_08309260(0x08339484, 0x06072A9B, 2, a0);
        core::ptr::write_volatile(a0.wrapping_add(12) as *mut u8, a1 as u8);
        r
    }
}

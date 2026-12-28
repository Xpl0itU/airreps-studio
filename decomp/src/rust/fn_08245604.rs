//! S865 stock function at 0x08245604 — Rust port (Task IR3)
//! of the Task IJ4 readability rewrite in
//! `src/app/0824/app_fn_08245604.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_08244c20(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08244e84(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08244f34(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08245604(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile loads: the unsafe boundary.
    unsafe {
        ext_08244e84(
            0,
            core::ptr::read_volatile(a0.wrapping_add(162) as *const u8) as u32,
            a2,
            a3,
        );
        ext_08244f34(
            0,
            core::ptr::read_volatile(a0.wrapping_add(163) as *const u8) as u32,
            0,
            core::ptr::read_volatile(a0 as *const u8) as u32,
        );
        ext_08244c20(0, 1, a1, 0);
        0
    }
}

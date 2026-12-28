//! S865 stock function at 0x08303694 — Rust port (Task IR2)
//! of the Task IJ3 readability rewrite in
//! `src/app/0830/app_fn_08303694.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).
//!
//! Name evidence: the body is a fixed initialisation
//! store sequence over the register block at
//! 0x14247Bxx, in the render's order and widths (the C
//! header's own description), and returns its first
//! argument unchanged.

#![no_std]

#[no_mangle]
pub extern "C" fn init_register_block__08303694(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // Volatile stores at fixed addresses: the unsafe
    // boundary, mirroring the C's widths and order.
    unsafe {
        core::ptr::write_volatile(0x14247BDC as *mut u32, 0);
        core::ptr::write_volatile(0x14247BE0 as *mut u32, 0);
        core::ptr::write_volatile(0x14247BE8 as *mut u32, 0);
        core::ptr::write_volatile(0x14247BEC as *mut u32, 0x55000);
        core::ptr::write_volatile(0x14247BFC as *mut u32, 0);
        core::ptr::write_volatile(0x14247C00 as *mut u32, 0);
        core::ptr::write_volatile(0x14247BD0 as *mut u32, 0);
        core::ptr::write_volatile(0x14247BD4 as *mut u32, 0);
        core::ptr::write_volatile(0x14247BC4 as *mut u32, 0);
        core::ptr::write_volatile(0x14247BCC as *mut u32, 0);
        core::ptr::write_volatile(0x14247BF0 as *mut u32, 0);
        core::ptr::write_volatile(0x14247BD8 as *mut u8, 0);
        core::ptr::write_volatile(0x14247BE4 as *mut u8, 5);
        core::ptr::write_volatile(0x14247BF8 as *mut u32, 0);
        core::ptr::write_volatile(0x14247BF4 as *mut u8, 0);
        core::ptr::write_volatile(0x14247BC8 as *mut u8, 1);
        core::ptr::write_volatile(0x14247BC0 as *mut u8, 1);
    }
    a0
}

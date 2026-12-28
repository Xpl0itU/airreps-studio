//! S865 stock function at 0x0836248c — Rust port (Task IR2)
//! of the Task IJ4 readability rewrite in
//! `src/app/0836/app_fn_0836248c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

#[no_mangle]
pub extern "C" fn fn_0836248c(buf: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // Volatile accesses at fixed addresses and through
    // the caller's buffer: the unsafe boundary, mirroring
    // the C's widths and order.
    unsafe {
        core::ptr::write_volatile(0x14246034 as *mut u32, 0x03);
        let link = core::ptr::read_volatile(0x50000024 as *const u32);
        core::ptr::write_volatile(0x14246030 as *mut u32, link);
        let end = (core::ptr::read_volatile(buf as *const u16) as u32).wrapping_add(buf);
        let b = core::ptr::read_volatile(end.wrapping_sub(2) as *const u8);
        core::ptr::write_volatile(end.wrapping_sub(3) as *mut u8, b);
        core::ptr::write_volatile(end.wrapping_sub(2) as *mut u8, 7);
    }
    buf
}

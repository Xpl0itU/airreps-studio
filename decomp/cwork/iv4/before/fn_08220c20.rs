//! S865 stock function at 0x08220c20 — Rust port (Task IR5)
//! of the Task IJ3 readability rewrite in
//! `src/app/0822/app_fn_08220c20.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (the byte at a0 + 6, offset by 0x1860, keys a callee
//! probe; a log call follows unconditionally, and the
//! result maps the probe's zero to 0 and any nonzero to
//! the error word 0x03FFFFF1), but what the probe checks
//! is not established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081e640c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08220c20(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and the volatile byte read: the unsafe
    // boundary (caller buffer).
    unsafe {
        let b = core::ptr::read_volatile(a0.wrapping_add(6) as *const u8) as u32;
        let t = ext_081e640c(b.wrapping_add(0x1860), a1, a2, a3);
        ext_08309260(0x08338C88, 0x06084570, 4, a0);
        if t == 0 {
            0
        } else {
            0x03FFFFF1
        }
    }
}

//! S865 stock function at 0x082a0c48 — Rust port (Task IR3)
//! of the Task IJ2 readability rewrite in
//! `src/app/082a/app_fn_082a0c48.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_082d189e(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d18d0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082a0c48(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile accesses: the unsafe boundary.
    unsafe {
        let b = core::ptr::read_volatile(a0.wrapping_add(4) as *const u8) as u32;
        let v = ext_082d189e(b, 3, a2, a3);
        // The C's signed (0x271 * a1) / 1000; the divisor
        // is the constant 1000, so no Rust division panic
        // path is reachable.
        let q = ((0x271u32.wrapping_mul(a1) as i32) / 1000) as u32;
        ext_082d18d0(v, q, a0.wrapping_add(0x84), 1000);
        let w = core::ptr::read_volatile(a0.wrapping_add(132) as *const u32);
        if w != 0 {
            1
        } else {
            0
        }
    }
}

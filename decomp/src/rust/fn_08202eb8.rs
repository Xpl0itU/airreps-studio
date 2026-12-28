//! S865 stock function at 0x08202eb8 — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/0820/app_fn_08202eb8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a setup call and a log call precede a lookup keyed by
//! the low byte of a1: indices 0..4 read a byte from the
//! fixed table at 0x0830FDD3, larger indices fall back to
//! a3 as the pointer with value 0; the lookup result is
//! returned unless it is nonzero with a nonzero word at
//! +20, in which case the byte value is returned), but
//! what the lookup or the table represents is not
//! established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08202d60(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0830a0c0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Fixed byte table for indices 0..4.
const TABLE: u32 = 0x0830FDD3;

#[no_mangle]
pub extern "C" fn fn_08202eb8(_a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile reads of the table and the
    // lookup result: the unsafe boundary.
    unsafe {
        ext_0830a0c0(0, 0x14232028, a2, a3);
        let r0v = ext_08309260(0x08338C50, 0x0606283F, 0, a3);
        let idx = a1 & 0xFF;
        let (val, ptr) = if idx <= 4 {
            (
                core::ptr::read_volatile(TABLE.wrapping_add(idx) as *const u8) as u32,
                TABLE,
            )
        } else {
            (0, a3)
        };
        let v = ext_08202d60(r0v, idx, 0, ptr);
        if v == 0 {
            return v;
        }
        if core::ptr::read_volatile(v.wrapping_add(20) as *const u32) == 0 {
            return v;
        }
        val
    }
}

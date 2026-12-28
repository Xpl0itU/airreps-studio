//! S865 stock function at 0x082cc010 — Rust port (Task IR3)
//! of the Task IJ4 readability rewrite in
//! `src/app/082c/app_fn_082cc010.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

#[no_mangle]
pub extern "C" fn fn_082cc010(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    // Volatile accesses: the unsafe boundary.
    unsafe {
        let b = core::ptr::read_volatile(a1.wrapping_add(808) as *const u8) as u32;
        if b != 1 {
            return a0;
        }
        core::ptr::write_volatile(a1.wrapping_add(809) as *mut u8, b as u8);
        let h = core::ptr::read_volatile(a0 as *const u16) as u32;
        let v = (core::ptr::read_volatile(h.wrapping_add(a0) as *const u8) as u32) >> 1;
        core::ptr::write_volatile(a1.wrapping_add(811) as *mut u8, v as u8);
        let mut ret = a0;
        let mut out: u32 = 0;
        if v > 0x7B {
            ret = a0.wrapping_add(
                core::ptr::read_volatile(a0 as *const u16) as u32,
            );
            out = core::ptr::read_volatile(ret.wrapping_add(1) as *const u8) as u32;
        }
        core::ptr::write_volatile(a1.wrapping_add(812) as *mut u8, out as u8);
        ret
    }
}

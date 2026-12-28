//! S865 stock function at 0x082dec90 — Rust port (Task IR3)
//! of the Task IJ2 readability rewrite in
//! `src/app/082d/app_fn_082dec90.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

#[no_mangle]
pub extern "C" fn fn_082dec90(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // Volatile accesses: the unsafe boundary.
    unsafe {
        let p = a0.wrapping_add(core::ptr::read_volatile(a0 as *const u16) as u32);
        let b = core::ptr::read_volatile(p.wrapping_sub(2) as *const u8) as u32;
        let h1 = core::ptr::read_volatile(p.wrapping_add(2) as *const u16);
        let dst = 0x1B4u32.wrapping_mul(b).wrapping_add(0x04025B98);
        core::ptr::write_volatile(dst.wrapping_add(1676) as *mut u16, h1);
        core::ptr::write_volatile(
            dst.wrapping_add(1678) as *mut u16,
            core::ptr::read_volatile(p.wrapping_add(4) as *const u16),
        );
        a0
    }
}

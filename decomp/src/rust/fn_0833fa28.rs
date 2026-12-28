//! S865 stock function at 0x0833fa28 — Rust port (Task IR3)
//! of the Task IJ2 readability rewrite in
//! `src/app/0833/app_fn_0833fa28.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_0833f950(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0833fa28(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI call and volatile accesses: the unsafe boundary.
    // The C loads the word at 0x14206DA0 and discards it
    // before the tail call; the load is kept.
    unsafe {
        let p = core::ptr::read_volatile(0x14206DA8 as *const u32);
        core::ptr::write_volatile(p.wrapping_add(20) as *mut u32, 1);
        let q = core::ptr::read_volatile(0x1422F668 as *const u32);
        if q == 0 {
            return a0;
        }
        core::ptr::write_volatile(0x1422F668 as *mut u32, 0);
        let _t = core::ptr::read_volatile(0x14206DA0 as *const u32);
        ext_0833f950(0x3E8, 1, 1, 0x14206DA0)
    }
}

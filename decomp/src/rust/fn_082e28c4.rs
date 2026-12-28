//! S865 stock function at 0x082e28c4 — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/082e/app_fn_082e28c4.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082e28c4(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile accesses: the unsafe
    // boundary. The fourth argument of the second and
    // third release calls is the 0 the C leaves in the
    // register after the first clear, transcribed
    // literally.
    unsafe {
        let ab = a0 as *mut u8;
        let mut p = core::ptr::read_volatile(ab.add(296) as *const u32);
        if p != 0 {
            ext_08309150(p, a1, a2, a3);
            core::ptr::write_volatile(ab.add(296) as *mut u32, 0);
        }
        p = core::ptr::read_volatile(ab.add(300) as *const u32);
        if p != 0 {
            ext_08309150(p, a1, a2, 0);
            core::ptr::write_volatile(ab.add(300) as *mut u32, 0);
        }
        p = core::ptr::read_volatile(ab.add(304) as *const u32);
        if p == 0 {
            return 0;
        }
        let r = ext_08309150(p, a1, a2, 0);
        core::ptr::write_volatile(ab.add(304) as *mut u32, 0);
        r
    }
}

//! S865 stock function at 0x08255fd8 — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/0825/app_fn_08255fd8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_08255d18(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08256fe4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08255fd8(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile byte accesses at the
    // caller-supplied address in a1: the unsafe boundary.
    // The byte is read once for the first call and again
    // into b, exactly as the C reads it.
    unsafe {
        let first = core::ptr::read_volatile(a1 as *const u8) as u32;
        let s = ext_08309260(0x08338F98, 0x060B1811, 1, first);
        let b = core::ptr::read_volatile(a1 as *const u8) as u32;
        if b == 6 {
            return s;
        }
        if b > 2 {
            core::ptr::write_volatile(a1 as *mut u8, 6);
            ext_08255d18(3, 0x060B1811, 1, 6);
            return a2;
        }
        ext_08256fe4(a0, 0x060B1811, 1, b);
        ext_08255d18(1, 0x060B1811, 1, b);
        0
    }
}

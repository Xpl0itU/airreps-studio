//! S865 stock function at 0x081e9ff8 — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/081e/app_fn_081e9ff8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_08221b84(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081e9ff8(a0: u32, _a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile byte accesses: the unsafe
    // boundary. The byte at a2 is a fresh read of the
    // state cell, as in the C.
    unsafe {
        let t = ext_08309260(0x083388D0, 0x0601E01A, 3, a0);
        if a0 != 0 {
            return 0;
        }
        if a3 == 0 {
            return 1;
        }
        let v = ext_08221b84(t, 0x0601E01A, 3, a0);
        core::ptr::write_volatile(0x14230958 as *mut u8, v as u8);
        ext_08309260(0x083388D0, 0x0601E076, 1, v);
        let back = core::ptr::read_volatile(0x14230958 as *const u8);
        core::ptr::write_volatile(a2 as *mut u8, back);
        1
    }
}

//! S865 stock function at 0x082b8a94 — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/082b/app_fn_082b8a94.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_08267dd4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d31c8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082b8a94(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses: the unsafe
    // boundary. The return value is 0 only for the
    // state byte 1, and 1 on both other arms.
    unsafe {
        let b = core::ptr::read_volatile(a0 as *const u8) as u32;
        if b == 1 {
            return 0;
        }
        if b != 0 {
            ext_08267dd4(0x0832E881, 0x0832FDF6, 0xD0, b);
            return 1;
        }
        let tbl = core::ptr::read_volatile(0x14242404 as *const u32);
        ext_082d31c8(tbl.wrapping_add(0x20C), a0, 3, 0x17);
        core::ptr::write_volatile(a0 as *mut u8, 1);
        1
    }
}

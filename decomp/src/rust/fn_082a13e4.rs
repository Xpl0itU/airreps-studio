//! S865 stock function at 0x082a13e4 — Rust port (Task IR4)
//! of the Task IJ readability rewrite in
//! `src/app/082a/app_fn_082a13e4.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_082d0ab0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d0d90(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d2fdc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082a13e4(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses: the unsafe
    // boundary. The retry sequence and the converging
    // final calls follow the C exactly.
    unsafe {
        let p = (core::ptr::read_volatile(a0 as *const u16) as u32).wrapping_add(a0);
        let b = core::ptr::read_volatile((p as *mut u8).wrapping_sub(3)) as u32;
        let v = ext_082d0ab0(b, a1, a2, p);
        let x1 = v.wrapping_add(0x2B0);
        let mut r = ext_082d2fdc(0x21, x1, a2, p);
        if r == 0 {
            r = ext_082d2fdc(0x17, x1, a2, p);
        }
        if r == 0 {
            r = ext_082d2fdc(0x31, x1, a2, p);
        }
        if r == 0 {
            ext_08309150(a0, x1, a2, p);
            return 0;
        }
        let b46 = core::ptr::read_volatile((v as *mut u8).add(46)) as u32;
        if b46 != 0 {
            ext_082d0d90(v, 0, a0, b46);
            return 0;
        }
        ext_08309150(a0, x1, a2, b46);
        0
    }
}

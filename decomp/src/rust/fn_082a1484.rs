//! S865 stock function at 0x082a1484 — Rust port (Task IR4)
//! of the Task IJ3 readability rewrite in
//! `src/app/082a/app_fn_082a1484.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_082d0ab0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d0d90(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082a1484(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses: the unsafe
    // boundary.
    unsafe {
        let len = core::ptr::read_volatile(a0 as *const u16) as u32;
        let end = len.wrapping_add(a0);
        let b = core::ptr::read_volatile((end as *mut u8).wrapping_sub(3)) as u32;
        let t = ext_082d0ab0(b, a1, a2, end);
        let f = core::ptr::read_volatile((t as *mut u8).add(5)) as u32;
        if f == 1 {
            ext_082d0d90(t, 0x44, a0, f);
        } else {
            ext_08309150(a0, a1, a2, f);
        }
        0
    }
}

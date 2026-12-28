//! S865 stock function at 0x082c84b0 — Rust port (Task IR2)
//! of the Task IJ2 readability rewrite in
//! `src/app/082c/app_fn_082c84b0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

extern "C" {
    fn ext_081fd344(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08267dd4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d261e(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082c84b0(rec: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses through the caller's
    // record: the unsafe boundary, mirroring the C.
    unsafe {
        let b = core::ptr::read_volatile(rec as *const u8) as u32;
        ext_081fd344(0, 0x060C8C8C, 1, b);
        let b2 = core::ptr::read_volatile(rec as *const u8) as u32;
        if b2 != 0 {
            ext_08267dd4(0x0832E881, 0x0832FF87, 0x23BF, b2);
            return 0;
        }
        let w = core::ptr::read_volatile(0x14242DCC as *const u32);
        let arg1 = (core::ptr::read_volatile(rec.wrapping_add(1) as *const u8) as u32) | 0xFE;
        let t = ext_082d261e(w.wrapping_add(0x334), arg1, 0x18, 1);
        if t == 0 {
            return 0;
        }
        ext_08309150(t, arg1, 0x18, 1);
        2
    }
}

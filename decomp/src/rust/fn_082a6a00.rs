//! S865 stock function at 0x082a6a00 — Rust port (Task IR2)
//! of the Task IJ2 readability rewrite in
//! `src/app/082a/app_fn_082a6a00.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

extern "C" {
    fn ext_082abc2c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082abdb2(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082a6a00(a0: u32, _a1: u32, a2: u32, ctx: u32) -> u32 {
    // FFI calls and the one volatile halfword read at the
    // looked-up block: the unsafe boundary, mirroring the C.
    unsafe {
        let t = ext_082abdb2(0x1003, 9, a2, ctx);
        if t == 0 {
            return 1;
        }
        let dst = (core::ptr::read_volatile(t as *const u16) as u32)
            .wrapping_add(t)
            .wrapping_add(6);
        ext_08309de0(dst, 0x142423D0, 8, ctx);
        ext_08309150(a0, 0x142423D0, 8, ctx);
        ext_082abc2c(t, 0x142423D0, 8, ctx);
        0
    }
}

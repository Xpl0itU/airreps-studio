//! S865 stock function at 0x082096c0 — Rust port (Task IR3)
//! of the Task IJ4 readability rewrite in
//! `src/app/0820/app_fn_082096c0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_08274d3c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082096c0(_a0: u32, _a1: u32, _a2: u32, ctx: u32) -> u32 {
    // FFI calls are the unsafe boundary.
    unsafe {
        ext_08309260(0x08338CA4, 0x0606BA01, 0, ctx);
        let v = ext_08274d3c(0, 1, 0, ctx);
        if v == 0 {
            return 0;
        }
        ext_08309260(0x08338CA4, 0x0606BA49, 1, v)
    }
}

//! S865 stock function at 0x08254a44 — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/0825/app_fn_08254a44.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_08218f24(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08235a94(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08253258(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309e10(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08254a44(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI calls: the unsafe boundary.
    unsafe {
        ext_08309e10(0x08339008, 0x060AFB4F, 1, a0);
        ext_08218f24(a0, 0x060AFB4F, 1, a0);
        let v = ext_08235a94(a0, 0x060AFB4F, 1, a0);
        ext_08253258(a0, 0x060AFB4F, 1, a0);
        let r: u32 = if v != 0 { 1 } else { 0 };
        0u32.wrapping_sub(r)
    }
}

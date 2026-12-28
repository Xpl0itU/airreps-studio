//! S865 stock function at 0x08294ecc — Rust port (Task IR2)
//! of the Task IJ3 readability rewrite in
//! `src/app/0829/app_fn_08294ecc.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08285974(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08294ecc(a0: u32, _a1: u32, _a2: u32, ctx: u32) -> u32 {
    // FFI calls are the unsafe boundary.
    let t = unsafe { ext_08285974(0, a0, 0x082947F5, ctx) };
    let mut v: u32 = 0;
    if t != 0 {
        // The C's signed halfword multiply: 9 * (int16)t + 1.
        v = (9i32 * ((t & 0xFFFF) as u16 as i16 as i32) + 1) as u32;
    }
    unsafe {
        ext_081fc2e4(0x0830F7C8, 0x0602A008, 1, v);
    }
    v
}

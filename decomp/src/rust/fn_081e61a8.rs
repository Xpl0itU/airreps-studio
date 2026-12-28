//! S865 stock function at 0x081e61a8 — Rust port (Task IR3)
//! of the Task IJ3 readability rewrite in
//! `src/app/081e/app_fn_081e61a8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_083090b0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309630(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309e10(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081e61a8(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and the volatile load: the unsafe boundary.
    unsafe {
        let t = ext_08309630(a0, a1, a2, a3);
        if t != 2 {
            return t;
        }
        let w = core::ptr::read_volatile(0x14230360 as *const u32);
        let u = ext_083090b0(w, 0xFFFFFFFF, a2, 0x14230360);
        if u != 0 {
            return u;
        }
        ext_08309e10(0x0833936C, 0x0601B480, u, 0x14230360);
        0x0601B4BEu32.wrapping_add(0x36)
    }
}

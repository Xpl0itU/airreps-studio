//! S865 stock function at 0x082827a8 — Rust port (Task IR3)
//! of the Task IJ3 readability rewrite in
//! `src/app/0828/app_fn_082827a8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fc7fc(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082827a8(a0: u32, a1: u32, _a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile loads: the unsafe boundary.
    // The word before the first argument is reloaded for
    // the second test, as in the C.
    unsafe {
        let sum = a1.wrapping_add(a3);
        let w = core::ptr::read_volatile(a0.wrapping_sub(4) as *const u32);
        if (w & !0xC0000000u32) <= sum {
            ext_081fc2e4(0x0830F7AC, 0x06029882, 4, a0);
        }
        let w2 = core::ptr::read_volatile(a0.wrapping_sub(4) as *const u32)
            & !0xC0000000u32;
        if sum >= w2 {
            ext_081fc7fc(0, 0x060DF461 + 0x45, 0x060DF461, 0x29A);
        }
        a0.wrapping_add(a1)
    }
}

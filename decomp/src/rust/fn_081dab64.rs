//! S865 stock function at 0x081dab64 — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/081d/app_fn_081dab64.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_081da890(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081daa04(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083095a0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083098a0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081dab64(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and the one volatile byte store: the
    // unsafe boundary.
    unsafe {
        let v = ext_081da890(a0, a1, a2, a3).wrapping_add(0x64);
        if v == 0 {
            return v;
        }
        ext_083095a0(0x92, a1, a2, a3);
        let t = ext_081daa04(a0, a1, a2, a3);
        ext_083098a0(0x92, a1, a2, a3);
        core::ptr::write_volatile(0x1420A385 as *mut u8, 0);
        t
    }
}

//! S865 stock function at 0x08233574 — Rust port (Task IR3)
//! of the Task IJ4 readability rewrite in
//! `src/app/0823/app_fn_08233574.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_08309850(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0830a080(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08233574(_a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    const GLOBAL: u32 = 0x14235540;
    // The global is reloaded before each use, as the C
    // performs it; FFI calls are the unsafe boundary.
    unsafe {
        let g = core::ptr::read_volatile(GLOBAL as *const u32);
        if g == 0 {
            return 0;
        }
        if ext_0830a080(g, a1, a2, a3) == 0 {
            return 0;
        }
        ext_08309850(core::ptr::read_volatile(GLOBAL as *const u32), 3, 0, 0);
        let w = ext_08309850(core::ptr::read_volatile(GLOBAL as *const u32), 5, 0, 0);
        core::ptr::write_volatile(GLOBAL as *mut u32, 0);
        w
    }
}

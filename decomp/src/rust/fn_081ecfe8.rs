//! S865 stock function at 0x081ecfe8 — Rust port (Task IR)
//! of the Task IJ2 readability rewrite in
//! `src/app/081e/app_fn_081ecfe8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR / adjudication-ir.json).

#![no_std]

extern "C" {
    fn ext_0823ac40(a0: u32, a1: u32, a2: u32, a3: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081ecfe8(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    if a0 == 0 || a1 == 0 || a2 == 0 {
        return 3;
    }
    if a3 != 0 {
        return 2;
    }
    // FFI call: the chain binds ext_0823ac40 to the stock
    // callee; the call itself is the unsafe boundary.
    let ret = unsafe { ext_0823ac40(a0, a1, a2, a3) };
    if ret != 0 {
        return 1;
    }
    // Volatile word access through the caller-supplied
    // address in a2, exactly as the C performs it.
    let p = a2 as *mut u32;
    unsafe {
        let w = core::ptr::read_volatile(p);
        core::ptr::write_volatile(p, w.wrapping_sub(0x1000));
    }
    0
}

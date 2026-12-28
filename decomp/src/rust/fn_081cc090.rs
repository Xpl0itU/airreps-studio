//! S865 stock function at 0x081cc090 — Rust port (Task IR3)
//! of the Task IJ2 readability rewrite in
//! `src/app/081c/app_fn_081cc090.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

#[no_mangle]
pub extern "C" fn fn_081cc090(value: u32, dest: u32, _a2: u32, _a3: u32) -> u32 {
    if value > 5 {
        return value;
    }
    // Volatile byte stores through the caller's pointer:
    // the unsafe boundary, as in the C.
    unsafe {
        core::ptr::write_volatile(dest as *mut u8, (value & 1) as u8);
        core::ptr::write_volatile(dest.wrapping_add(1) as *mut u8, (value >> 1) as u8);
    }
    value
}

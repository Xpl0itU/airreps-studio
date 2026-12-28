//! S865 stock function at 0x0826369c — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/0826/app_fn_0826369c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Understanding: partial — the mechanics are fully
//! traced (logs, returns the log result unless the
//! word at 0x142404B8 equals the argument, in which
//! case it sets the byte at 0x142404AE and returns a
//! second callee's result), but the check's meaning
//! is not established, so the entry keeps its fn_
//! name.

#![no_std]

extern "C" {
    fn ext_0824079c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0826369c(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses to the fixed
    // cells: the unsafe boundary.
    unsafe {
        let logged = ext_08309260(0x08338C18, 0x060BFFD3, 2, a0);
        if core::ptr::read_volatile(0x142404B8 as *const u32) != a0 {
            return logged;
        }
        core::ptr::write_volatile(0x142404AE as *mut u8, 1);
        ext_0824079c(0, 4, 1, 0x14)
    }
}

//! S865 stock function at 0x082155ec — Rust port (Task IR6)
//! of the Task IJ4 readability rewrite in
//! `src/app/0821/app_fn_082155ec.c`. Written to the Task
//! IX idiom standard v2: a scoped volatile helper for
//! the flag store, each FFI call in its own unsafe
//! block. (This record was Task IR2's single discard;
//! the port here is a fresh v2 transcription gated on
//! its own figures — see RESULTS-IR6.) Proof is the
//! fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: partial — the mechanics are traced
//! (a zero first argument first raises a log call; the
//! main callee runs with a 0xFF lead argument; the
//! fixed flag byte is set; the callee's result is
//! announced and returned), but the callee's work is not
//! established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08215484(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08267e20(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Fixed flag byte set after the main callee runs.
const FLAG_BYTE: u32 = 0x1423315C;

/// One volatile byte write.
#[inline(always)]
unsafe fn write_byte(addr: u32, value: u8) {
    core::ptr::write_volatile(addr as *mut u8, value)
}

#[no_mangle]
pub extern "C" fn fn_082155ec(a0: u32, _a1: u32, a2: u32, a3: u32) -> u32 {
    if a0 == 0 {
        unsafe { ext_08267e20(0x06078934u32.wrapping_add(0x46), 0x06078934, 0x152, a3) };
    }
    let v = unsafe { ext_08215484(0xFF, a0, a2, a3) };
    unsafe { write_byte(FLAG_BYTE, 1) };
    unsafe { ext_08309260(0x08339484, 0x06078980, 2, v) };
    v
}

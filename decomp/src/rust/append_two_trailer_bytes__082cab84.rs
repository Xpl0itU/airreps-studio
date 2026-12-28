//! S865 stock function at 0x082cab84 — Rust port (Task IR5)
//! of the Task IJ4 readability rewrite in
//! `src/app/082c/append_two_trailer_bytes__082cab84.c`
//! (entry renamed by Task IS). Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: full — appends two trailer bytes to the
//! length-prefixed buffer at a2: the byte (a1 | ~1) at the
//! current end and 0x11 after it, then a callee runs with
//! the two end positions kept distinct — the length
//! halfword is reloaded after the first store, exactly as
//! the C renders it, because the first store can land on
//! the header. Returns a2.

#![no_std]

extern "C" {
    fn ext_082cab0c(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn append_two_trailer_bytes__082cab84(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    // FFI call and volatile accesses to the caller
    // buffer: the unsafe boundary.
    unsafe {
        let e1 = (core::ptr::read_volatile(a2 as *const u16) as u32).wrapping_add(a2);
        core::ptr::write_volatile(e1 as *mut u8, (a1 | !1u32) as u8);
        let e2 = (core::ptr::read_volatile(a2 as *const u16) as u32).wrapping_add(a2);
        core::ptr::write_volatile(e2.wrapping_add(1) as *mut u8, 0x11);
        ext_082cab0c(a0.wrapping_add(0x91), e1.wrapping_add(2), e1, e2);
        a2
    }
}

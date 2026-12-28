//! S865 stock function at 0x082ade88 — Rust port (Task IR2)
//! of the Task IJ4 readability rewrite in
//! `src/app/082a/app_fn_082ade88.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).
//!
//! Name evidence: the body clears a scatter of bytes (and
//! one word) around the table base 0x04025B98, interleaved
//! with calls to the clear callee, and returns the tail
//! call's result. No argument is used.

#![no_std]

extern "C" {
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn clear_table_bytes__082ade88(_a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    const BASE: u32 = 0x04025B98;
    // Volatile byte/word clears at fixed addresses, plus
    // the ext_ calls: the unsafe boundary, mirroring the
    // C's access mix.
    unsafe {
        let p = BASE.wrapping_add(0x1025);
        core::ptr::write_volatile(p.wrapping_add(1) as *mut u8, 0);
        core::ptr::write_volatile(p.wrapping_add(2) as *mut u8, 0);
        core::ptr::write_volatile(p.wrapping_add(3) as *mut u8, 0);
        core::ptr::write_volatile(BASE.wrapping_add(0x1025) as *mut u8, 0);
        core::ptr::write_volatile(BASE.wrapping_add(0x1031) as *mut u8, 0);
        core::ptr::write_volatile(BASE.wrapping_add(0x102E) as *mut u8, 0);
        core::ptr::write_volatile(BASE.wrapping_add(0x102B) as *mut u8, 0);
        ext_082665c0(0x04026BC4, 0, 0x02, 0x102B);
        core::ptr::write_volatile(BASE.wrapping_add(0x1030) as *mut u8, 0);
        core::ptr::write_volatile(BASE.wrapping_add(0x102F) as *mut u8, 0);
        core::ptr::write_volatile(BASE.wrapping_add(0x1024) as *mut u8, 0);
        ext_082665c0(0x142460A8, 0, 0x0438, 0x1024);
        core::ptr::write_volatile(BASE.wrapping_add(0x1033) as *mut u8, 0);
        core::ptr::write_volatile(BASE.wrapping_add(0x1034) as *mut u32, 0);
        core::ptr::write_volatile(BASE.wrapping_add(0x1038) as *mut u8, 0);
        core::ptr::write_volatile(0x14245374 as *mut u8, 0);
        ext_082665c0(0x14245388, 0, 0x16, 0x14245374)
    }
}

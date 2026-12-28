//! S865 stock function at 0x082864c4 — Rust port (Task IR3)
//! of the Task IJ4 readability rewrite in
//! `src/app/0828/app_fn_082864c4.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

#[no_mangle]
pub extern "C" fn fn_082864c4(dst: u32, src: u32, a2: u32, _a3: u32) -> u32 {
    // Volatile accesses through the caller's pointers:
    // the unsafe boundary, as in the C. The halfword/word
    // stores at dst+2/dst+4 are unaligned-capable in the
    // original and done with write_unaligned here.
    unsafe {
        let b0 = core::ptr::read_volatile(src as *const u8);
        core::ptr::write_volatile(dst as *mut u8, b0);
        let b1 = core::ptr::read_volatile(src.wrapping_add(1) as *const u8);
        core::ptr::write_volatile(dst.wrapping_add(1) as *mut u8, b1);
        let c = core::ptr::read_volatile(src.wrapping_add(2) as *const u8) as u32;
        let mut v = c >> 1;
        let next: u32;
        if c & 1 == 0 {
            v |= (core::ptr::read_volatile(src.wrapping_add(3) as *const u8) as u32) << 7;
            next = src.wrapping_add(4);
        } else {
            next = src.wrapping_add(3);
        }
        core::ptr::write_unaligned(dst.wrapping_add(2) as *mut u16, v as u16);
        core::ptr::write_unaligned(dst.wrapping_add(4) as *mut u32, next);
        let tail = core::ptr::read_volatile(
            a2.wrapping_add(src).wrapping_sub(1) as *const u8,
        );
        core::ptr::write_volatile(dst.wrapping_add(8) as *mut u8, tail);
        0
    }
}

//! S865 stock function at 0x082dc472 — Rust port (Task IR2)
//! of the Task IJ4 readability rewrite in
//! `src/app/082d/app_fn_082dc472.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).
//!
//! Name evidence (the C header's own description): the
//! body is a record copy from the second argument to
//! the first, mixing direct field copies with four
//! block-copy callees; the return value is the last
//! block copy's result.

#![no_std]

extern "C" {
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn copy_record__082dc472(dst: u32, src: u32, _a2: u32, _a3: u32) -> u32 {
    // Volatile field accesses through the two caller
    // records, plus the block-copy calls: the unsafe
    // boundary, mirroring the C's widths and order.
    unsafe {
        let w = core::ptr::read_volatile(src as *const u32);
        core::ptr::write_volatile(dst as *mut u32, w);
        ext_08309de0(dst.wrapping_add(4), src.wrapping_add(4), 0x03, w);
        let b7 = core::ptr::read_volatile(dst.wrapping_add(7) as *const u8);
        core::ptr::write_volatile(dst.wrapping_add(7) as *mut u8, b7 | 0x01);
        let s7 = core::ptr::read_volatile(src.wrapping_add(7) as *const u8);
        core::ptr::write_volatile(dst.wrapping_add(8) as *mut u8, s7);
        let s8 = core::ptr::read_volatile(src.wrapping_add(8) as *const u8);
        core::ptr::write_volatile(dst.wrapping_add(9) as *mut u8, s8);
        let h = core::ptr::read_volatile(src.wrapping_add(10) as *const u16);
        core::ptr::write_volatile(dst.wrapping_add(10) as *mut u16, h);
        ext_08309de0(dst.wrapping_add(0x0C), src.wrapping_add(0x0C), 0x05, h as u32);
        let s17 = core::ptr::read_volatile(src.wrapping_add(17) as *const u8);
        core::ptr::write_volatile(dst.wrapping_add(17) as *mut u8, s17);
        let h2 = core::ptr::read_volatile(src.wrapping_add(18) as *const u16);
        core::ptr::write_volatile(dst.wrapping_add(18) as *mut u16, h2);
        ext_08309de0(dst.wrapping_add(0x14), src.wrapping_add(0x14), 0x08, h2 as u32);
        let res = ext_08309de0(dst.wrapping_add(0x1C), src.wrapping_add(0x1C), 0x10, h2 as u32);
        let w44 = core::ptr::read_volatile(src.wrapping_add(44) as *const u32);
        core::ptr::write_volatile(dst.wrapping_add(44) as *mut u32, w44);
        let s48 = core::ptr::read_volatile(src.wrapping_add(48) as *const u8);
        core::ptr::write_volatile(dst.wrapping_add(48) as *mut u8, s48);
        let w52 = core::ptr::read_volatile(src.wrapping_add(52) as *const u32);
        core::ptr::write_volatile(dst.wrapping_add(52) as *mut u32, w52);
        let s56 = core::ptr::read_volatile(src.wrapping_add(56) as *const u8);
        core::ptr::write_volatile(dst.wrapping_add(56) as *mut u8, s56);
        let s57 = core::ptr::read_volatile(src.wrapping_add(57) as *const u8);
        core::ptr::write_volatile(dst.wrapping_add(60) as *mut u16, s57 as u16);
        res
    }
}

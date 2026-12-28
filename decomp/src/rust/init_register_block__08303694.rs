//! S865 stock function at 0x08303694 — Rust port (Task IR2),
//! refactored under Task IV to the human-written bar.
//! Original: the Task IJ3 readability rewrite in
//! `src/app/0830/app_fn_08303694.c`.
//!
//! What it does (traced from the body; the port's original
//! name evidence): a fixed initialisation store sequence
//! over the register block at 0x14247Bxx — zeroed words,
//! the 0x55000 word at +0xEC offset position in the
//! sequence, byte 5 at 0x14247BE4, bytes 1 at 0x14247BC8
//! and 0x14247BC0 — in the render's order and widths.
//! Returns its first argument unchanged.

#![no_std]

#[no_mangle]
pub extern "C" fn init_register_block__08303694(passthrough: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    // Volatile stores at fixed addresses: the unsafe
    // boundary, mirroring the C's widths and order.
    unsafe {
        core::ptr::write_volatile(0x14247BDC as *mut u32, 0);
        core::ptr::write_volatile(0x14247BE0 as *mut u32, 0);
        core::ptr::write_volatile(0x14247BE8 as *mut u32, 0);
        core::ptr::write_volatile(0x14247BEC as *mut u32, 0x55000);
        core::ptr::write_volatile(0x14247BFC as *mut u32, 0);
        core::ptr::write_volatile(0x14247C00 as *mut u32, 0);
        core::ptr::write_volatile(0x14247BD0 as *mut u32, 0);
        core::ptr::write_volatile(0x14247BD4 as *mut u32, 0);
        core::ptr::write_volatile(0x14247BC4 as *mut u32, 0);
        core::ptr::write_volatile(0x14247BCC as *mut u32, 0);
        core::ptr::write_volatile(0x14247BF0 as *mut u32, 0);
        core::ptr::write_volatile(0x14247BD8 as *mut u8, 0);
        core::ptr::write_volatile(0x14247BE4 as *mut u8, 5);
        core::ptr::write_volatile(0x14247BF8 as *mut u32, 0);
        core::ptr::write_volatile(0x14247BF4 as *mut u8, 0);
        core::ptr::write_volatile(0x14247BC8 as *mut u8, 1);
        core::ptr::write_volatile(0x14247BC0 as *mut u8, 1);
    }
    passthrough
}

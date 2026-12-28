//! S865 stock function at 0x082d52e8 — Rust port (Task IR2),
//! refactored under Task IV to the human-written bar.
//! Original: the readability rewrite in
//! `src/app/082d/app_fn_082d52e8.c`.
//!
//! What it does (traced from the body): clears the fixed
//! block at 0x142451B4 (0x114 bytes) through the clear
//! helper, then initialises fields: 0x0030EA60 at +16,
//! halfword 0xFF at +66, halfword 0xC0 at +20, and at +8
//! the counter word at 0xB0010000 + 260 rounded down to a
//! multiple of 0xC0. Returns the clear helper's result.
//! Only `ctx` is used, forwarded to the clear helper.

#![no_std]

extern "C" {
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082d52e8(_unused0: u32, _unused1: u32, _unused2: u32, ctx: u32) -> u32 {
    // The FFI call and volatile accesses at fixed
    // addresses: the unsafe boundary, mirroring the C's
    // widths and order.
    unsafe {
        let cleared = ext_082665c0(0x142451B4, 0, 0x114, ctx);
        core::ptr::write_volatile((0x142451B4u32 + 16) as *mut u32, 0x0030EA60);
        core::ptr::write_volatile((0x142451B4u32 + 66) as *mut u16, 0xFF);
        core::ptr::write_volatile((0x142451B4u32 + 20) as *mut u16, 0xC0);
        let counter = core::ptr::read_volatile((0xB0010000u32 + 260) as *const u32);
        core::ptr::write_volatile(
            (0x142451B4u32 + 8) as *mut u32,
            (counter / 0xC0) * 0xC0,
        );
        cleared
    }
}

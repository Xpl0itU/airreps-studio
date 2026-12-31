//! S865 stock function at 0x0836248c — Rust port (Task IR2),
//! refactored under Task IV to the human-written bar.
//! Original: the Task IJ4 readability rewrite in
//! `src/app/0836/app_fn_0836248c.c`.
//!
//! What it does (traced from the body): writes 3 to the
//! fixed word at 0x14246034, copies the link word at
//! 0x50000024 to 0x14246030, then edits the tail of the
//! caller's buffer: the byte at end-2 (end = buffer +
//! halfword at buffer) is copied to end-3 and replaced by
//! 7. Returns the buffer.

#![no_std]

extern "C" {
    fn ext_0835ee90(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0836248c(buf: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    // Volatile accesses at fixed addresses and through
    // the caller's buffer: the unsafe boundary, mirroring
    // the C's widths and order.
    let (end, tail) = unsafe {
        core::ptr::write_volatile(0x14246034 as *mut u32, 0x03);
        let link = core::ptr::read_volatile(0x50000024 as *const u32);
        core::ptr::write_volatile(0x14246030 as *mut u32, link);
        let end = (core::ptr::read_volatile(buf as *const u16) as u32).wrapping_add(buf);
        let tail = core::ptr::read_volatile(end.wrapping_sub(2) as *const u8);
        core::ptr::write_volatile(end.wrapping_sub(3) as *mut u8, tail);
        core::ptr::write_volatile(end.wrapping_sub(2) as *mut u8, 7);
        (end, tail)
    };
    // OC fix (NX R3 F20): stock tail-calls 0x0835EE90
    // (buf, 7, copied byte, end); its result is the
    // return.
    unsafe { ext_0835ee90(buf, 7, tail as u32, end) }
}

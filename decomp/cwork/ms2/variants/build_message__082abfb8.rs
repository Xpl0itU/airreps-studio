//! S865 stock function at 0x082abfb8 — Rust port (Task IR3),
//! refactored under Task IV to the human-written bar.
//! Original: the Task IJ4 readability rewrite in
//! `src/app/082a/app_fn_082abfb8.c`.
//!
//! What it does (traced from the body): asks the allocator
//! helper for a message buffer (request 0x12, kind 2),
//! returns 0 if none, else fills the header: halfword 0x000C
//! at +0, bytes 0x08/0x04 at +12/+13, the caller's byte at
//! +14, the caller's halfword (unaligned) at +15, and the
//! low byte of `tail_byte` at +17. Returns the buffer.

#![no_std]

extern "C" {
    fn ext_08309bb0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn build_message__082abfb8(
    field_byte: u32,
    field_half: u32,
    tail_byte: u32,
    ctx: u32,
) -> u32 {
    // FFI call: the unsafe boundary.
    let buf = unsafe { ext_08309bb0(0x12, 2, tail_byte, ctx) };
    if buf == 0 {
        return 0;
    }
    // Caller-buffer stores: the unsafe boundary (volatile, as
    // in the C; the +15 halfword store is unaligned-capable,
    // also as in the C).
    unsafe {
        core::ptr::write_volatile(buf as *mut u16, 0x000Cu16);
        // MS2 merged store: the bytes 0x08/0x04 at
        // +12/+13 are the halfword 0x0408.
        core::ptr::write_volatile(buf.wrapping_add(12) as *mut u16, 0x0408u16);
        core::ptr::write_volatile(buf.wrapping_add(14) as *mut u8, field_byte as u8);
        core::ptr::write_unaligned(buf.wrapping_add(15) as *mut u16, field_half as u16);
        core::ptr::write_volatile(buf.wrapping_add(17) as *mut u8, tail_byte as u8);
    }
    buf
}

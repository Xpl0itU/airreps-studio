//! S865 stock function at 0x082b3e56 — Rust port (Task IR2),
//! refactored under Task IV batch 2. Original: the Task IJ3
//! readability rewrite in `src/app/082b/app_fn_082b3e56.c`.
//!
//! What it does (traced from the body): assembles a buffer
//! in place. It first forwards the source record's byte at
//! +4 to a setup callee with the buffer, then reads the
//! buffer's length halfword, stores the third argument at
//! buf + 4, writes byte 1 at buf + len, copies five bytes
//! from src_rec + 0x51 to buf + len + 1 via a second
//! callee, and finally copies the halfword at
//! src_rec + 102 to buf + len + 6. It returns the buffer
//! pointer. The fourth argument is unused.

#![no_std]

extern "C" {
    fn ext_082cf634(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d11a0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082b3e56(buf: u32, src_rec: u32, word_val: u32, _unused3: u32) -> u32 {
    // Volatile read of the source record's tag byte and
    // the setup call: the unsafe boundary, as in the C.
    // The chain binds each ext_ name to the stock callee.
    unsafe {
        let tag = core::ptr::read_volatile(src_rec.wrapping_add(4) as *const u8) as u32;
        ext_082cf634(tag, 1, 8, buf);
    }
    // Volatile read of the buffer's length halfword: the
    // unsafe boundary.
    let len = unsafe { core::ptr::read_volatile(buf as *const u16) } as u32;
    let end = buf.wrapping_add(len);
    // Volatile stores into the caller's buffer and the
    // five-byte copy call, in the C's order: the unsafe
    // boundary.
    unsafe {
        core::ptr::write_volatile(buf.wrapping_add(4) as *mut u32, word_val);
        core::ptr::write_volatile(end as *mut u8, 1);
        ext_08309de0(end.wrapping_add(1), src_rec.wrapping_add(0x51), 5, len);
    }
    // Volatile halfword copy into the buffer tail: the
    // unsafe boundary.
    unsafe {
        let tail = core::ptr::read_volatile(src_rec.wrapping_add(102) as *const u16);
        core::ptr::write_volatile(end.wrapping_add(6) as *mut u16, tail);
    }
    // Task OI: stock exits through the submit tail
    // (buf, 2, 5, len) to 0x082d11a0; the port returned
    // the buffer. See the C twin.
    unsafe { ext_082d11a0(buf, 2, 5, len) }
}

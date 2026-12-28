//! S865 stock function at 0x082b08f8 — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/082b/append_bytes_and_forward_block__082b08f8.c`
//! (entry renamed by Task IS). Behaviour transcribed
//! statement by statement; proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR4 /
//! adjudication-ir4.json).
//!
//! Understanding: full (mechanics) — after a first
//! callee call, appends a five-byte tail at the end
//! of the caller's length-prefixed buffer (length in
//! the leading halfword): bytes 0x75, 2, 0x48, 0x44,
//! 0x54 at offsets +0, +1, +2, +3, +4 past the length,
//! written in the C's order (+0, +2, +3, +1, +4), and
//! forwards the following block from 0x142423CC
//! through the submit callee. Returns the buffer.

#![no_std]

extern "C" {
    fn ext_082cf634(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Source of the forwarded block.
const FORWARD_SRC: u32 = 0x142423CC;

#[no_mangle]
pub extern "C" fn append_bytes_and_forward_block__082b08f8(
    a0: u32,
    buf: u32,
    _a2: u32,
    _a3: u32,
) -> u32 {
    // FFI calls and volatile accesses over the
    // caller-supplied buffer: the unsafe boundary
    // (a raw address of unprovable extent).
    unsafe {
        ext_082cf634(a0, 1, 9, buf);
        let len = core::ptr::read_volatile(buf as *const u16) as u32;
        let tail = (buf + len) as *mut u8;
        core::ptr::write_volatile(tail, 0x75);
        core::ptr::write_volatile(tail.add(2), 0x48);
        core::ptr::write_volatile(tail.add(3), 0x44);
        core::ptr::write_volatile(tail.add(1), 2);
        core::ptr::write_volatile(tail.add(4), 0x54);
        ext_08309de0(buf + len + 5, FORWARD_SRC, 4, 0x54);
        buf
    }
}

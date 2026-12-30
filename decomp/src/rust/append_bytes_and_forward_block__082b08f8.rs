//! S865 stock function at 0x082b08f8 — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/082b/append_bytes_and_forward_block__082b08f8.c`
//! (entry renamed by Task IS). Behaviour transcribed
//! statement by statement; proof is the fw-opt
//! adjudication of this source through fw_opt_driver_rs.py
//! (see RESULTS-IR4 /
//! adjudication-ir4.json). Rewritten to idiom standard
//! v2 under Task IV3 (scoped volatile helpers, control
//! flow in safe code).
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
    fn ext_082d11a0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Source of the forwarded block.
const FORWARD_SRC: u32 = 0x142423CC;
// Tail offsets past the buffer length, in the C's
// write order below.
const TAIL_OFF_0: u32 = 0;
const TAIL_OFF_1: u32 = 1;
const TAIL_OFF_2: u32 = 2;
const TAIL_OFF_3: u32 = 3;
const TAIL_OFF_4: u32 = 4;

/// Volatile halfword read at a raw address (the
/// caller-supplied buffer is a raw address of
/// unprovable extent).
#[inline(always)]
fn read_u16(addr: u32) -> u16 {
    unsafe { core::ptr::read_volatile(addr as *const u16) }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

#[no_mangle]
pub extern "C" fn append_bytes_and_forward_block__082b08f8(
    fwd0: u32,
    buf: u32,
    _a2: u32,
    _a3: u32,
) -> u32 {
    unsafe { ext_082cf634(fwd0, 1, 9, buf) };
    let len = read_u16(buf) as u32;
    let tail = buf + len;
    write_u8(tail + TAIL_OFF_0, 0x75);
    write_u8(tail + TAIL_OFF_2, 0x48);
    write_u8(tail + TAIL_OFF_3, 0x44);
    write_u8(tail + TAIL_OFF_1, 2);
    write_u8(tail + TAIL_OFF_4, 0x54);
    unsafe { ext_08309de0(tail + 5, FORWARD_SRC, 4, 0x54) };
    // SAFETY: FFI call to the chain-bound callee (stock's exit tail call).
    unsafe { ext_082d11a0(buf, 2, 4, 0x54) }
}

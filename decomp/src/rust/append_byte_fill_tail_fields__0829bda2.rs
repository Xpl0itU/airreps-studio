//! S865 stock function at 0x0829bda2 — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/0829/append_byte_fill_tail_fields__0829bda2.c`
//! (entry renamed by Task IS). Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV3 (scoped volatile
//! helpers, control flow in safe code).
//!
//! Understanding: full — appends to the length-prefixed
//! buffer at the second argument: a notification call
//! carries the byte at the source + 4, the marker byte
//! 0x11 is stored at the buffer's current end (halfword
//! length at the buffer), and the tail fields at
//! end + 4/+8/+10/+12 are filled from a callee result
//! and the halfwords at source + 88/+90/+92. Returns
//! the buffer argument.

#![no_std]

extern "C" {
    fn ext_0829b5ce(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082bb550(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d11a0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Source field offsets (sparse layout, so the offsets
// survive as named constants per v2 §3).
const SRC_BYTE_4: u32 = 4;
const SRC_HALF_88: u32 = 88;
const SRC_HALF_90: u32 = 90;
const SRC_HALF_92: u32 = 92;
// Tail field offsets past the buffer end.
const TAIL_WORD_4: u32 = 4;
const TAIL_HALF_8: u32 = 8;
const TAIL_HALF_10: u32 = 10;
const TAIL_HALF_12: u32 = 12;

/// Volatile byte read at a raw address (the caller
/// buffers are raw addresses of unprovable extent).
#[inline(always)]
fn read_u8(addr: u32) -> u8 {
    unsafe { core::ptr::read_volatile(addr as *const u8) }
}

/// Volatile halfword read at a raw address.
#[inline(always)]
fn read_u16(addr: u32) -> u16 {
    unsafe { core::ptr::read_volatile(addr as *const u16) }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

/// Volatile word store at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

/// Volatile halfword store at a raw address.
#[inline(always)]
fn write_u16(addr: u32, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
}

#[no_mangle]
pub extern "C" fn append_byte_fill_tail_fields__0829bda2(src: u32, buf: u32, _a2: u32, ctx: u32) -> u32 {
    let b4 = read_u8(src.wrapping_add(SRC_BYTE_4)) as u32;
    unsafe { ext_0829b5ce(b4, 1, buf, ctx) };
    let h = read_u16(buf) as u32;
    let q = buf.wrapping_add(h);
    write_u8(q, 0x11);
    let v = unsafe { ext_082bb550(src, 0, 0x11, h) };
    write_u32(q.wrapping_add(TAIL_WORD_4), v);
    write_u16(q.wrapping_add(TAIL_HALF_8), read_u16(src.wrapping_add(SRC_HALF_88)));
    write_u16(q.wrapping_add(TAIL_HALF_10), read_u16(src.wrapping_add(SRC_HALF_90)));
    write_u16(q.wrapping_add(TAIL_HALF_12), read_u16(src.wrapping_add(SRC_HALF_92)));
    // OZ P1-L7 fix (ASM-AUDIT-P1K6 §2.3): stock's sole exit
    // tail-calls the finaliser 0x82d11a0 (r0 = buf, r1 = 0);
    // its result is the return. See the C twin.
    unsafe { ext_082d11a0(buf, 0, _a2, ctx) }
}

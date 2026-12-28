//! S865 stock function at 0x082cf578 — Rust port (Task IR2),
//! refactored under Task IV to the human-written bar.
//! Original: the Task IJ3 readability rewrite in
//! `src/app/082c/app_fn_082cf578.c`. Rewritten to idiom
//! standard v2 under Task IV3 (scoped volatile helpers
//! with named offsets, control flow in safe code).
//!
//! What it does (traced from the body; the port's original
//! name evidence): takes a fresh block from the allocator
//! helper (request 0x1D, kind 1), returns 0 if none,
//! clears its first 0x14 bytes through the clear helper,
//! and fills the fields: tag halfword 0x1C at +0, halfword
//! 1 at +16, the two argument bytes at +26/+27, and the
//! packed byte (pack_flag | pack_word << 1) at +0x1C.
//! The block goes to the final callee; returns 1.

#![no_std]

extern "C" {
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d11a0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309bb0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Block field offsets (the layout is the C's write
// order; roles beyond position are unestablished, so
// the names stay mechanical).
const HALF_0: u32 = 0;
const HALF_16: u32 = 16;
const BYTE_26: u32 = 26;
const BYTE_27: u32 = 27;
const BYTE_1C: u32 = 0x1C;

/// Volatile halfword store at a raw address (the fresh
/// block is a raw address of unprovable extent).
#[inline(always)]
fn write_u16(addr: u32, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

#[no_mangle]
pub extern "C" fn build_record__082cf578(byte0: u32, byte1: u32, pack_word: u32, pack_flag: u32) -> u32 {
    let block = unsafe { ext_08309bb0(0x1D, 1, pack_word, pack_flag) };
    if block == 0 {
        return 0;
    }
    unsafe { ext_082665c0(block, 0, 0x14, pack_flag) };
    let packed = pack_flag | (pack_word << 1);
    write_u16(block + HALF_0, 0x1C);
    write_u16(block.wrapping_add(HALF_16), 1);
    write_u8(block.wrapping_add(BYTE_26), byte0 as u8);
    write_u8(block.wrapping_add(BYTE_27), byte1 as u8);
    write_u8(block.wrapping_add(BYTE_1C), packed as u8);
    unsafe { ext_082d11a0(block, 1, packed, 0x1C) };
    1
}

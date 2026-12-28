//! S865 stock function at 0x082cf578 — Rust port (Task IR2),
//! refactored under Task IV to the human-written bar.
//! Original: the Task IJ3 readability rewrite in
//! `src/app/082c/app_fn_082cf578.c`.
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

#[no_mangle]
pub extern "C" fn build_record__082cf578(byte0: u32, byte1: u32, pack_word: u32, pack_flag: u32) -> u32 {
    // FFI calls and volatile field stores into the fresh
    // block: the unsafe boundary, mirroring the C.
    unsafe {
        let block = ext_08309bb0(0x1D, 1, pack_word, pack_flag);
        if block == 0 {
            return 0;
        }
        ext_082665c0(block, 0, 0x14, pack_flag);
        let packed = pack_flag | (pack_word << 1);
        core::ptr::write_volatile(block as *mut u16, 0x1C);
        core::ptr::write_volatile(block.wrapping_add(16) as *mut u16, 1);
        core::ptr::write_volatile(block.wrapping_add(26) as *mut u8, byte0 as u8);
        core::ptr::write_volatile(block.wrapping_add(27) as *mut u8, byte1 as u8);
        core::ptr::write_volatile(block.wrapping_add(0x1C) as *mut u8, packed as u8);
        ext_082d11a0(block, 1, packed, 0x1C);
        1
    }
}

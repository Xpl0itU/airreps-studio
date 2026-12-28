//! S865 stock function at 0x082a6a00 — Rust port (Task IR2),
//! refactored under Task IV to the human-written bar.
//! Original: the readability rewrite in
//! `src/app/082a/app_fn_082a6a00.c`.
//!
//! What it does (traced from the body): looks a block up
//! through the lookup helper (request 0x1003, kind 9,
//! keyed by `key`); a failed lookup returns 1. The
//! destination is the block plus its first halfword plus
//! 6; an 8-byte copy from the fixed source 0x142423D0 to
//! the destination runs through the copy helper, the
//! block is registered through the second helper with
//! `target`, and released through the third. Returns 0.

#![no_std]

extern "C" {
    fn ext_082abc2c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082abdb2(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082a6a00(target: u32, _unused1: u32, key: u32, ctx: u32) -> u32 {
    // FFI calls and the one volatile halfword read at the
    // looked-up block: the unsafe boundary, mirroring the C.
    unsafe {
        let block = ext_082abdb2(0x1003, 9, key, ctx);
        if block == 0 {
            return 1;
        }
        let dest = (core::ptr::read_volatile(block as *const u16) as u32)
            .wrapping_add(block)
            .wrapping_add(6);
        ext_08309de0(dest, 0x142423D0, 8, ctx);
        ext_08309150(target, 0x142423D0, 8, ctx);
        ext_082abc2c(block, 0x142423D0, 8, ctx);
        0
    }
}

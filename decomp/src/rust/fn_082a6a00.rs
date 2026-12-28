//! S865 stock function at 0x082a6a00 — Rust port (Task IR2),
//! refactored under Task IV to the human-written bar.
//! Original: the readability rewrite in
//! `src/app/082a/app_fn_082a6a00.c`. Rewritten to idiom
//! standard v2 under Task IV4 (scoped volatile helpers,
//! FFI calls in their own scoped blocks, control flow
//! in safe code).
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

/// The fixed source block for the copy/register calls.
const SOURCE_BLOCK: u32 = 0x142423D0;

/// Volatile halfword read at a raw address (the
/// looked-up block's first halfword, read through the
/// C's volatile discipline).
#[inline(always)]
fn read_u16(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

#[no_mangle]
pub extern "C" fn fn_082a6a00(target: u32, _unused1: u32, key: u32, ctx: u32) -> u32 {
    // FFI calls: each is its own scoped block.
    let block = unsafe { ext_082abdb2(0x1003, 9, key, ctx) };
    if block == 0 {
        return 1;
    }
    let dest = read_u16(block).wrapping_add(block).wrapping_add(6);
    unsafe { ext_08309de0(dest, SOURCE_BLOCK, 8, ctx) };
    unsafe { ext_08309150(target, SOURCE_BLOCK, 8, ctx) };
    unsafe { ext_082abc2c(block, SOURCE_BLOCK, 8, ctx) };
    0
}

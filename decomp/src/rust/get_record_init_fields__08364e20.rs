//! S865 stock function at 0x08364e20 — Rust port (Task IR4
//! batch 1), refactored under Task IV to the human-written
//! bar; entry name per the Task IS decision for this
//! record.
//! Original: the readability rewrite in
//! `src/app/0836/app_fn_08364e20.c`. Rewritten to idiom
//! standard v2 under Task IV3 (scoped volatile helpers
//! with named offsets, control flow in safe code).
//!
//! What it does (traced from the body): allocates a block
//! of `payload_size` + 0x1C bytes through the allocator
//! helper, returns 0 if none, clears the first 0x14 bytes
//! and the 4 bytes at +0x18 through the clear helper, then
//! writes the header: size halfword 0x1C at +0 and +18,
//! halfword 0 at +8, `payload_size` at +16, byte 2 at +12.
//! Returns the block.

#![no_std]

extern "C" {
    fn ext_08346e74(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08366578(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Header field offsets in the fresh block (the layout
// is the C's write order; roles beyond position are
// unestablished, so the names stay mechanical).
const HALF_0: u32 = 0;
const HALF_8: u32 = 8;
const BYTE_12: u32 = 12;
const HALF_16: u32 = 16;
const HALF_18: u32 = 18;
/// The trailing clear runs at block + 0x18.
const CLEAR_OFF_18: u32 = 0x18;

/// Volatile halfword store at a raw address (the
/// callee-supplied block is a raw address of
/// unprovable extent).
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
pub extern "C" fn get_record_init_fields__08364e20(
    payload_size: u32,
    _unused1: u32,
    alloc_ctx: u32,
    ctx: u32,
) -> u32 {
    let block = unsafe { ext_08346e74(payload_size.wrapping_add(0x1C), 1, alloc_ctx, ctx) };
    if block == 0 {
        return 0;
    }
    unsafe { ext_08366578(block, 0, 0x14, ctx) };
    write_u16(block + HALF_0, 0x1C);
    write_u16(block + HALF_18, 0x1C);
    unsafe { ext_08366578(block.wrapping_add(CLEAR_OFF_18), 0, 4, 0x1C) };
    write_u16(block + HALF_8, 0);
    write_u16(block + HALF_16, payload_size as u16);
    write_u8(block + BYTE_12, 2);
    block
}

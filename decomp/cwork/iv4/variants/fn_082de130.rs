//! S865 stock function at 0x082de130 — Rust port (Task IR3),
//! refactored under Task IV to the human-written bar.
//! Original: the readability rewrite in
//! `src/app/082d/app_fn_082de130.c`. Rewritten to idiom
//! standard v2 under Task IV4 (scoped volatile helpers
//! with named offsets, control flow in safe code).
//!
//! What it does (traced from the body): the record's
//! first halfword is its length; the destination word is
//! read from record + len + 4 and filled from the
//! record's tail fields (0x14 halfword at +0, byte 2 at
//! +12, the tail halfword at +14, the tail byte at +13),
//! the same word is mirrored to the fixed block
//! 0x04297350 + 8, whose flag byte at +13 is masked with
//! !7 and whose +16/+18 fields are zeroed; a flag byte at
//! 0x04025B98 + 94 is set. Returns the end pointer.

#![no_std]

// The fixed mirror block and the flag cell.
const MIRROR_BLOCK: u32 = 0x04297350;
const FLAG_CELL: u32 = 0x04025B98 + 94;

/// Volatile halfword read at a raw address (the
/// record's tail fields, read through the C's volatile
/// discipline).
#[inline(always)]
fn read_u16(addr: u32) -> u16 {
    unsafe { core::ptr::read_volatile(addr as *const u16) }
}

/// Volatile byte read at a raw address.
#[inline(always)]
fn read_u8(addr: u32) -> u8 {
    unsafe { core::ptr::read_volatile(addr as *const u8) }
}

/// Volatile word read at a raw address.
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile halfword store at a raw address.
#[inline(always)]
fn write_u16(addr: u32, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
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

#[no_mangle]
pub extern "C" fn fn_082de130(record: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    let len = read_u16(record) as u32;
    let end = record.wrapping_add(len);
    let dest = read_u32(end.wrapping_add(4));
    write_u16(dest, 0x14);
    write_u8(dest.wrapping_add(12), 2);
    write_u16(dest.wrapping_add(14), read_u16(end.wrapping_add(2)));
    write_u8(dest.wrapping_add(13), read_u8(end.wrapping_add(1)));
    write_u32(MIRROR_BLOCK.wrapping_add(8), read_u32(end.wrapping_add(4)));
    let flags = read_u8(MIRROR_BLOCK.wrapping_add(13)) as u32;
    write_u8(MIRROR_BLOCK.wrapping_add(13), (flags & !7u32) as u8);
    write_u16(MIRROR_BLOCK.wrapping_add(16), 0);
    write_u8(MIRROR_BLOCK.wrapping_add(18), 0);
    write_u8(FLAG_CELL, 1);
    // The end pointer is returned, as in the C.
    end
}

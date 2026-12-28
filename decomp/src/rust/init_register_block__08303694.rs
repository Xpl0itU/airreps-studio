//! S865 stock function at 0x08303694 — Rust port (Task IR2),
//! refactored under Task IV to the human-written bar.
//! Original: the Task IJ3 readability rewrite in
//! `src/app/0830/app_fn_08303694.c`. Rewritten to idiom
//! standard v2 under Task IV3 (scoped volatile helpers;
//! the fixed-address store sequence in safe code).
//!
//! What it does (traced from the body; the port's original
//! name evidence): a fixed initialisation store sequence
//! over the register block at 0x14247Bxx — zeroed words,
//! the 0x55000 word at +0xEC offset position in the
//! sequence, byte 5 at 0x14247BE4, bytes 1 at 0x14247BC8
//! and 0x14247BC0 — in the render's order and widths.
//! Returns its first argument unchanged. The addresses
//! are distinct registers, so they stay literal in the
//! sequence; the helpers carry the unsafe.

#![no_std]

/// Volatile word store at a fixed address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

/// Volatile byte store at a fixed address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

#[no_mangle]
pub extern "C" fn init_register_block__08303694(passthrough: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    write_u32(0x14247BDC, 0);
    write_u32(0x14247BE0, 0);
    write_u32(0x14247BE8, 0);
    write_u32(0x14247BEC, 0x55000);
    write_u32(0x14247BFC, 0);
    write_u32(0x14247C00, 0);
    write_u32(0x14247BD0, 0);
    write_u32(0x14247BD4, 0);
    write_u32(0x14247BC4, 0);
    write_u32(0x14247BCC, 0);
    write_u32(0x14247BF0, 0);
    write_u8(0x14247BD8, 0);
    write_u8(0x14247BE4, 5);
    write_u32(0x14247BF8, 0);
    write_u8(0x14247BF4, 0);
    write_u8(0x14247BC8, 1);
    write_u8(0x14247BC0, 1);
    passthrough
}

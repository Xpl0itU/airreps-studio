//! S865 stock function at 0x081cf78c — Rust port (Task IR3)
//! of the Task IJ3 readability rewrite in
//! the superseded C rewrite (see git history). Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json). Rewritten to
//! idiom standard v2 under Task IV3 (scoped volatile
//! helpers with named offsets, control flow in safe
//! code).
//!
//! Understanding: partial (mechanics, from the shipped
//! port) — writes four constant words into the struct
//! at the second argument, then stores four constant
//! bytes through the pointer held at struct + 176
//! (reloaded before each store, as the C performs it)
//! and one byte through the pointer at struct + 172.

#![no_std]

// Struct field offsets (sparse layout, so the offsets
// survive as named constants per v2 §3).
const WORD_188: u32 = 188;
const WORD_216: u32 = 216;
const WORD_220: u32 = 220;
const WORD_224: u32 = 224;
const PTR_172: u32 = 172;
const PTR_176: u32 = 176;
// Byte offsets through the reloaded pointer.
const INNER_BYTE_20: u32 = 20;
const INNER_BYTE_21: u32 = 21;
const INNER_BYTE_22: u32 = 22;
const INNER_BYTE_23: u32 = 23;
const INNER2_BYTE_6: u32 = 6;

/// Volatile word read at a raw address (the caller's
/// struct is a raw address of unprovable extent).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile word store at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

#[no_mangle]
pub extern "C" fn init_struct_fields(_a0: u32, obj: u32, _a2: u32, _a3: u32) -> u32 {
    write_u32(obj.wrapping_add(WORD_188), 0x01000300);
    write_u32(obj.wrapping_add(WORD_220), 0x142011D1);
    write_u32(obj.wrapping_add(WORD_224), 0x142019A9);
    write_u32(obj.wrapping_add(WORD_216), 0x14201921);
    // The pointer at +176 is reloaded before each byte
    // store, as the C performs it.
    let p = read_u32(obj.wrapping_add(PTR_176));
    let q = read_u32(obj.wrapping_add(PTR_172));
    write_u8(p.wrapping_add(INNER_BYTE_22), 0xFF);
    let p = read_u32(obj.wrapping_add(PTR_176));
    write_u8(p.wrapping_add(INNER_BYTE_23), 0x38);
    let p = read_u32(obj.wrapping_add(PTR_176));
    write_u8(p.wrapping_add(INNER_BYTE_20), 0x42);
    let p = read_u32(obj.wrapping_add(PTR_176));
    write_u8(p.wrapping_add(INNER_BYTE_21), 0x48);
    write_u8(q.wrapping_add(INNER2_BYTE_6), 0x38);
    0
}

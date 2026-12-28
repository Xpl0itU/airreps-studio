//! S865 stock function at 0x08361c0c — Rust port (Task IR5)
//! of the Task IJ4 readability rewrite in
//! `src/app/0836/app_fn_08361c0c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped volatile
//! helpers, control flow in safe code).
//!
//! Understanding: partial — the mechanics are fully traced
//! (builds a record at the buffer reached through the
//! globals word at 0x04025B98 + 236: length halfword 0xC
//! at its head, marker bytes at +9/+10, a byte from the
//! first argument's record at +12, the globals word at
//! +232 stored at +20, and six tail bytes copied in order
//! from the record reached through the first argument
//! plus 12), but what the record represents is not
//! established, so the entry keeps its fn_ name.
//! Returns the buffer base. No callee is involved.

#![no_std]

/// Globals block base.
const G: u32 = 0x04025B98;
/// Globals offsets: the buffer pointer word and the
/// word stored into the built record.
const G_BUFFER_PTR_OFF: u32 = 236;
const G_STORED_WORD_OFF: u32 = 232;
/// Record offsets (from the buffer base / the +12
/// cursor, mechanical).
const REC_LENGTH_OFF: u32 = 0;
const REC_CURSOR_OFF: u32 = 12;
/// Source record offsets.
const SRC_PTR_OFF: u32 = 12;
const SRC_HEAD_BYTE_OFF: u32 = 0;
const SRC_TAIL_OFF: u32 = 6;

/// Volatile byte read at a raw address (the globals
/// block and the caller records are raw memory).
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile word read at a raw address.
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

/// Volatile halfword store at a raw address.
#[inline(always)]
fn write_u16(addr: u32, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
}

/// Volatile word store at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn fn_08361c0c(source: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    let base = read_u32(G.wrapping_add(G_BUFFER_PTR_OFF));
    let dst = base.wrapping_add(REC_CURSOR_OFF);
    write_u16(base.wrapping_add(REC_LENGTH_OFF), 0xC);
    write_u8(dst.wrapping_sub(3), 0xFF);
    write_u8(dst.wrapping_sub(2), 0);
    let src = read_u32(source.wrapping_add(SRC_PTR_OFF));
    write_u8(dst, 0);
    write_u8(dst.wrapping_add(1), read_u8(source.wrapping_add(SRC_HEAD_BYTE_OFF)) as u8);
    write_u32(dst.wrapping_add(8), read_u32(G.wrapping_add(G_STORED_WORD_OFF)));
    // Six tail bytes, copied in order from the source
    // record's +6 onward to the built record's +14
    // onward (dst + 2 + k), as in the C.
    for k in 0..6u32 {
        write_u8(
            dst.wrapping_add(2 + k),
            read_u8(src.wrapping_add(SRC_TAIL_OFF + k)) as u8,
        );
    }
    base
}

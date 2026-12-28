//! S865 stock function at 0x082e8370 — Rust port (Task IR2)
//! of the Task IJ readability rewrite in
//! `src/app/082e/app_fn_082e8370.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json). Rewritten to
//! idiom standard v2 under Task IV4 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, the
//! packing logic in safe code).
//!
//! Name evidence: the body packs fields from the five
//! bytes at the third argument into an accumulator
//! (b0<<6, b1<<4, b3<<2, b4<<1, b2) and stores the fields
//! and the packed word into the record at the second
//! argument, returning a signed adjustment value.

#![no_std]

extern "C" {
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082e7920(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Record offsets: the word fields, the byte fields,
// the packed-word slot and the send base.
const WORD_OFF_4: u32 = 4;
const WORD_OFF_8: u32 = 8;
const BYTE_OFF_12: u32 = 12;
const BYTE_OFF_13: u32 = 13;
const PACKED_OFF_532: u32 = 532;
const SEND_OFF: u32 = 0x228;

/// Volatile byte read at a raw address (the caller's
/// byte array, read through the C's volatile
/// discipline).
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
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
pub extern "C" fn pack_byte_fields__082e8370(
    out_cell: u32,
    rec: u32,
    bytes: u32,
    ctx: u32,
) -> u32 {
    if out_cell == 0 || rec == 0 || bytes == 0 {
        return 0xFFFFFFFF;
    }
    // FFI calls: each is its own scoped block.
    unsafe { ext_082665c0(rec, 0, 0x468, ctx) };
    let b0 = read_u8(bytes);
    write_u32(out_cell, 0);
    let (mut acc, mut adj, mut x1);
    if b0 > 3 {
        acc = 0;
        adj = !5u32;
        x1 = !1u32;
    } else {
        acc = (b0 << 6) & 0xFF;
        x1 = 0;
        adj = !3u32;
    }
    let b1 = read_u8(bytes.wrapping_add(1));
    if b1 <= 3 {
        acc |= b1 << 4;
        write_u32(rec, (b1 + 1) << 2);
        acc &= 0xFF;
        adj = x1;
    }
    let b3 = read_u8(bytes.wrapping_add(3));
    if b3 > 3 {
        adj = adj.wrapping_sub(8);
    } else {
        acc |= b3 << 2;
        x1 = if b3 != 0 { 2 } else { 1 };
        acc &= 0xFF;
        write_u8(rec.wrapping_add(BYTE_OFF_12), b3 as u8);
        write_u32(rec.wrapping_add(WORD_OFF_4), x1);
    }
    let b4 = read_u8(bytes.wrapping_add(4));
    let le1 = b4 <= 1;
    if le1 {
        acc |= b4 << 1;
        write_u8(rec.wrapping_add(BYTE_OFF_13), b4 as u8);
    }
    let b2 = read_u8(bytes.wrapping_add(2));
    if le1 {
        acc &= 0xFF;
    } else {
        adj = adj.wrapping_sub(0x20);
    }
    if b2 <= 1 {
        x1 = (b2 + 1) << 2;
        acc |= b2;
        write_u32(rec.wrapping_add(WORD_OFF_8), x1);
    } else {
        adj = adj.wrapping_sub(0x10);
    }
    if (adj as i32) < 0 {
        return adj;
    }
    write_u32(rec.wrapping_add(PACKED_OFF_532), acc);
    unsafe { ext_082e7920(rec.wrapping_add(SEND_OFF), x1, b2, acc) };
    write_u32(out_cell, rec);
    adj
}

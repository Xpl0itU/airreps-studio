//! S865 stock function at 0x082de19c — Rust port (Task IR5)
//! of the Task IJ4 readability rewrite in
//! `src/app/082d/app_fn_082de19c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a one-shot build guarded by the flag byte at
//! 0x04025B98 + 224: an object is obtained from the
//! callee, its record at +12 is filled byte by byte from
//! the two register blocks at 0xB0010188 and 0xB0010190,
//! fields from the length-prefixed buffer at the first
//! argument and the callee's result are published into the
//! globals block, and the flag is set last), but what the
//! record or the object represents is not established, so
//! the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08308bd0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309180(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Globals block base.
const BASE: u32 = 0x04025B98;
/// First register block.
const BLK1: u32 = 0xB0010188;
/// Second register block.
const BLK2: u32 = 0xB0010190;
/// Globals offsets (mechanical).
const FLAG_OFF_224: u32 = 224;
const BYTE_OFF_225: u32 = 225;
const WORD_OFF_228: u32 = 228;
const WORD_OFF_236: u32 = 236;
const WORD_OFF_240: u32 = 240;
const WORD_OFF_244: u32 = 244;
const HALF_OFF_250: u32 = 250;
const HALF_OFF_252: u32 = 252;
const HALF_OFF_254: u32 = 254;
const HALF_OFF_256: u32 = 256;
/// Object offsets: the record pointer, and the fields
/// stamped through the published pointer.
const REC_PTR_OFF_12: u32 = 12;
const OBJ_BYTE_OFF_28: u32 = 28;
const OBJ_HALF_OFF_50: u32 = 50;
const OBJ_HALF_OFF_24: u32 = 24;

/// Volatile byte read at a raw address (the globals
/// block, register blocks and caller buffer are raw
/// memory).
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile halfword read at a raw address.
#[inline(always)]
fn read_u16(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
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
pub extern "C" fn fn_082de19c(buffer: u32, fwd1: u32, fwd2: u32, fwd3: u32) -> u32 {
    let flag = read_u8(BASE.wrapping_add(FLAG_OFF_224));
    if flag != 0 {
        return buffer;
    }
    let end = read_u16(buffer).wrapping_add(buffer);
    let obtained = unsafe { ext_08309180(0x40, fwd1, fwd2, fwd3) };
    let record = read_u32(obtained.wrapping_add(REC_PTR_OFF_12));
    // The C's byte-by-byte fills, in its order: six
    // bytes from BLK1 into record + 6.., then five from
    // BLK2 into record + 0.., with record + 5 the
    // constant 1. Task NV (2026-12-30): unrolled to the
    // C's own straight-line shape — the loop form
    // re-derived both addresses per byte (snapshot 4:
    // 1.6576x the C leg).
    write_u8(record.wrapping_add(6), read_u8(BLK1) as u8);
    write_u8(record.wrapping_add(7), read_u8(BLK1.wrapping_add(1)) as u8);
    write_u8(record.wrapping_add(8), read_u8(BLK1.wrapping_add(2)) as u8);
    write_u8(record.wrapping_add(9), read_u8(BLK1.wrapping_add(3)) as u8);
    write_u8(record.wrapping_add(10), read_u8(BLK1.wrapping_add(4)) as u8);
    write_u8(record.wrapping_add(11), read_u8(BLK1.wrapping_add(5)) as u8);
    write_u8(record, read_u8(BLK2) as u8);
    write_u8(record.wrapping_add(1), read_u8(BLK2.wrapping_add(1)) as u8);
    write_u8(record.wrapping_add(2), read_u8(BLK2.wrapping_add(2)) as u8);
    write_u8(record.wrapping_add(3), read_u8(BLK2.wrapping_add(3)) as u8);
    write_u8(record.wrapping_add(4), read_u8(BLK2.wrapping_add(4)) as u8);
    write_u8(record.wrapping_add(5), 1);
    write_u32(BASE.wrapping_add(WORD_OFF_228), obtained);
    write_u32(BASE.wrapping_add(WORD_OFF_236), read_u32(end.wrapping_add(4)));
    let byte_at_1 = read_u8(end.wrapping_add(1));
    write_u8(BASE.wrapping_add(BYTE_OFF_225), byte_at_1 as u8);
    let byte_at_blk2_3 = read_u8(BLK2.wrapping_add(3));
    let byte_at_blk2_4 = read_u8(BLK2.wrapping_add(4));
    let produced = unsafe {
        ext_08308bd0(read_u8(obtained), byte_at_blk2_3, byte_at_blk2_4, byte_at_1)
    };
    write_u16(BASE.wrapping_add(HALF_OFF_256), read_u16(end.wrapping_add(2)) as u16);
    write_u16(BASE.wrapping_add(HALF_OFF_254), read_u16(end.wrapping_add(8)) as u16);
    write_u16(BASE.wrapping_add(HALF_OFF_250), flag as u16);
    write_u32(BASE.wrapping_add(WORD_OFF_240), produced);
    write_u32(BASE.wrapping_add(WORD_OFF_244), produced);
    write_u16(BASE.wrapping_add(HALF_OFF_252), flag as u16);
    // The published pointer is reloaded before each
    // stamp, as in the C.
    let published = read_u32(BASE.wrapping_add(WORD_OFF_228));
    write_u8(published.wrapping_add(OBJ_BYTE_OFF_28), 1);
    let published = read_u32(BASE.wrapping_add(WORD_OFF_228));
    write_u16(published.wrapping_add(OBJ_HALF_OFF_50), flag as u16);
    let published = read_u32(BASE.wrapping_add(WORD_OFF_228));
    write_u16(published.wrapping_add(OBJ_HALF_OFF_24), flag as u16);
    write_u8(BASE.wrapping_add(FLAG_OFF_224), 1);
    produced
}

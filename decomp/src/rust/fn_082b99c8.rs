//! S865 stock function at 0x082b99c8 — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/082b/app_fn_082b99c8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV6 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).
//!
//! Understanding: partial — the mechanics are fully traced
//! (assembles a 5-byte record at a0 + (halfword at a0):
//! a marker byte 0x24, a clamped signed difference byte, a
//! flags byte whose low two bits are equality tests of
//! signed bytes from the a1-relative block against a
//! reference byte, a copied signed byte, and a byte
//! averaging a signed byte with a tenth of a global
//! halfword), but what the record encodes is not
//! established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081fd344(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082cf634(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d2fec(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d11a0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Fixed globals: the reference signed byte at
/// GLOBAL_REF + 122 and the averaged signed halfword at
/// GLOBAL_AVG + 130.
const GLOBAL_REF: u32 = 0x14242404;
const GLOBAL_REF_OFF_122: u32 = 122;
const GLOBAL_AVG: u32 = 0x142422A4;
const GLOBAL_AVG_OFF_130: u32 = 130;
/// Field-block offsets (bytes): the byte at +4 handed
/// to the first callee, the base delta byte at +135, the
/// flag byte at +428, the pointer at +0x1D4 handed to the
/// second callee, and the copied signed byte at +133.
/// Base-relative offsets: the reference byte at +120 and
/// the differenced bytes at +122/+124/+130.
const FIELDS_OFF_BYTE_4: u32 = 4;
const FIELDS_OFF_BASE_DELTA: u32 = 135;
const FIELDS_OFF_FLAG_428: u32 = 428;
const FIELDS_OFF_PTR_1D4: u32 = 0x1D4;
const FIELDS_OFF_BYTE_133: u32 = 133;
const BASE_OFF_REF_120: u32 = 120;
const BASE_OFF_BYTE_122: u32 = 122;
const BASE_OFF_BYTE_124: u32 = 124;
const BASE_OFF_BYTE_130: u32 = 130;
/// Record offsets from the record base (the first
/// argument plus its head halfword).
const REC_OFF_FLAGS: u32 = 1;
const REC_OFF_COPIED: u32 = 2;
const REC_OFF_AVERAGED: u32 = 3;
const REC_OFF_CLAMPED: u32 = 4;

/// Volatile signed byte read at a raw address (the
/// caller blocks and the fixed globals are raw memory).
#[inline(always)]
fn read_i8(addr: u32) -> i32 {
    unsafe { core::ptr::read_volatile(addr as *const i8) as i32 }
}

/// Volatile byte read at a raw address.
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile halfword read at a raw address.
#[inline(always)]
fn read_u16(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

/// Volatile signed halfword read at a raw address.
#[inline(always)]
fn read_i16(addr: u32) -> i32 {
    unsafe { core::ptr::read_volatile(addr as *const i16) as i32 }
}

/// Volatile byte write at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

#[no_mangle]
pub extern "C" fn fn_082b99c8(record: u32, fields: u32, _unused2: u32, _unused3: u32) -> u32 {
    // FFI call in its own scoped block.
    unsafe { ext_082cf634(read_u8(fields.wrapping_add(FIELDS_OFF_BYTE_4)), 0, 5, record) };
    let base7 = fields.wrapping_add(read_u8(fields.wrapping_add(FIELDS_OFF_BASE_DELTA)));
    let h = read_u16(record);
    let s8 = read_i8(base7.wrapping_add(BASE_OFF_REF_120));
    let out = record.wrapping_add(h);
    write_u8(out, 0x24);
    // FFI call in its own scoped block.
    let t = unsafe { ext_082d2fec(0x18, fields.wrapping_add(FIELDS_OFF_PTR_1D4), 0x24, h) };
    let byte4 = if t != 0 {
        0xFF
    } else {
        let c122 = read_i8(GLOBAL_REF.wrapping_add(GLOBAL_REF_OFF_122));
        let b428 = read_u8(fields.wrapping_add(FIELDS_OFF_FLAG_428));
        let sub = read_i8(base7.wrapping_add(BASE_OFF_BYTE_130));
        let adj = if b428 != 0 { !0x27i32 } else { c122 };
        let diff = sub.wrapping_sub(adj);
        if diff <= 0 {
            0
        } else {
            diff as u32
        }
    };
    write_u8(out.wrapping_add(REC_OFF_CLAMPED), byte4 as u8);
    let cur = read_u8(out.wrapping_add(REC_OFF_CLAMPED));
    // FFI call in its own scoped block.
    unsafe { ext_081fd344(0, 0x060C707B, 1, cur) };
    let d1 = read_i8(base7.wrapping_add(BASE_OFF_BYTE_124)).wrapping_sub(s8);
    let bit0 = if d1 == 0 { 1 } else { 0 };
    let b1 = read_u8(out.wrapping_add(REC_OFF_FLAGS));
    write_u8(out.wrapping_add(REC_OFF_FLAGS), ((b1 & !1) | (bit0 & 1)) as u8);
    let d2 = read_i8(base7.wrapping_add(BASE_OFF_BYTE_122)).wrapping_sub(s8);
    let bit1 = if d2 == 0 { 1 } else { 0 };
    let b1b = read_u8(out.wrapping_add(REC_OFF_FLAGS));
    write_u8(out.wrapping_add(REC_OFF_FLAGS), ((b1b & 1) | (bit1 << 1)) as u8);
    write_u8(
        out.wrapping_add(REC_OFF_COPIED),
        read_i8(fields.wrapping_add(FIELDS_OFF_BYTE_133)) as u8,
    );
    let avg = read_i16(GLOBAL_AVG.wrapping_add(GLOBAL_AVG_OFF_130)) / 10;
    write_u8(out.wrapping_add(REC_OFF_AVERAGED), s8.wrapping_add(avg) as u8);
    // SAFETY: FFI call to the chain-bound callee (stock's exit tail call).
    unsafe { ext_082d11a0(record, 2, 0xA, avg as u32) }
}

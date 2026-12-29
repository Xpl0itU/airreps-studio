//! S865 stock function at 0x0827902c — Rust port (Task IR5)
//! of the Task IJ readability rewrite in
//! `src/app/0827/app_fn_0827902c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV6 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).
//!
//! Understanding: partial — the mechanics are fully traced
//! (gated on the byte at a0 + 118: fields of the object at
//! a0 are scattered into the record at the cursor word in
//! a1 + 12 — a head halfword, two bytes, a byte at +32 and
//! overlapping halfwords at +33/+35 — five fixed segment
//! copies through the same callee follow, and the cursor
//! is advanced by 0x2D), but what the record assembles is
//! not established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08283798(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Source object offsets (bytes): the gate byte at +118,
/// the traced field bytes at +24/+25, the byte at +40
/// handed to the trace call, the byte at +55, and the
/// halfwords at +4/+61/+63.
const SRC_OFF_GATE: u32 = 118;
const SRC_OFF_HALF_4: u32 = 4;
const SRC_OFF_BYTE_24: u32 = 24;
const SRC_OFF_BYTE_25: u32 = 25;
const SRC_OFF_BYTE_40: u32 = 40;
const SRC_OFF_BYTE_55: u32 = 55;
const SRC_OFF_HALF_61: u32 = 61;
const SRC_OFF_HALF_63: u32 = 63;
/// Cursor word offset in the second argument's block,
/// and the cursor advance per record.
const CURSOR_OFF: u32 = 12;
const CURSOR_STEP: u32 = 0x2D;
/// Record offsets (bytes) for the scattered fields.
const REC_OFF_BYTE_2: u32 = 2;
const REC_OFF_BYTE_3: u32 = 3;
const REC_OFF_BYTE_32: u32 = 32;
const REC_OFF_HALF_33: u32 = 33;
const REC_OFF_HALF_35: u32 = 35;

/// Volatile byte read at a raw address (the caller
/// objects are raw memory).
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile halfword read at a raw address.
#[inline(always)]
fn read_u16(addr: u32) -> u16 {
    unsafe { core::ptr::read_volatile(addr as *const u16) }
}

/// Volatile word read at a raw address.
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile byte write at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

/// Volatile halfword write at a raw address.
#[inline(always)]
fn write_u16(addr: u32, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
}

/// Volatile word write at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

/// One of the five fixed segment copies through the
/// shared callee (FFI call in its own scoped block).
#[inline(always)]
fn copy_segment(dst: u32, src: u32, len: u32, w: u32) {
    unsafe { ext_08283798(dst, src, len, w) };
}

#[no_mangle]
pub extern "C" fn fn_0827902c(src_obj: u32, cursor_block: u32, _unused2: u32, _unused3: u32) -> u32 {
    if read_u8(src_obj.wrapping_add(SRC_OFF_GATE)) == 0 {
        return 0;
    }
    let dst = read_u32(cursor_block.wrapping_add(CURSOR_OFF));
    let b40 = read_u8(src_obj.wrapping_add(SRC_OFF_BYTE_40));
    // FFI call in its own scoped block.
    unsafe { ext_081fc2e4(0x0830F803, 0x060463A0, 6, b40) };
    write_u16(dst, read_u16(src_obj.wrapping_add(SRC_OFF_HALF_4)));
    write_u8(
        dst.wrapping_add(REC_OFF_BYTE_2),
        read_u8(src_obj.wrapping_add(SRC_OFF_BYTE_24)) as u8,
    );
    write_u8(
        dst.wrapping_add(REC_OFF_BYTE_3),
        read_u8(src_obj.wrapping_add(SRC_OFF_BYTE_25)) as u8,
    );
    write_u8(
        dst.wrapping_add(REC_OFF_BYTE_32),
        read_u8(src_obj.wrapping_add(SRC_OFF_BYTE_55)) as u8,
    );
    write_u16(
        dst.wrapping_add(REC_OFF_HALF_33),
        read_u16(src_obj.wrapping_add(SRC_OFF_HALF_61)),
    );
    let w63 = read_u16(src_obj.wrapping_add(SRC_OFF_HALF_63)) as u32;
    write_u16(dst.wrapping_add(REC_OFF_HALF_35), w63 as u16);
    copy_segment(dst.wrapping_add(0x25), src_obj.wrapping_add(0x6C), 8, w63);
    copy_segment(dst.wrapping_add(4), src_obj.wrapping_add(0x1B), 7, w63);
    copy_segment(dst.wrapping_add(0x0B), src_obj.wrapping_add(0x22), 7, w63);
    copy_segment(dst.wrapping_add(0x12), src_obj.wrapping_add(0x29), 7, w63);
    copy_segment(dst.wrapping_add(0x19), src_obj.wrapping_add(0x30), 7, w63);
    let w = read_u32(cursor_block.wrapping_add(CURSOR_OFF));
    write_u32(cursor_block.wrapping_add(CURSOR_OFF), w.wrapping_add(CURSOR_STEP));
    0
}

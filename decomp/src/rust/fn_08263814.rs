//! S865 stock function at 0x08263814 — Rust port (Task IR5)
//! of the Task IJ4 readability rewrite in
//! `src/app/0826/app_fn_08263814.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV6 (scoped volatile
//! helpers, FFI call in its own scoped block, control
//! flow in safe code).
//!
//! Understanding: partial — the mechanics are fully traced
//! (builds a record in the frame at +896 from three
//! constant blobs in flash — 24, 8+6 and 16+4 bytes copied
//! in 8-byte steps with the C's exact trailing copies —
//! plus a header word/halfword from 0x0832919D, two hex
//! ASCII renderings of a0 stored twice each, fixed field
//! constants and self-referential pointers, then hands the
//! record to the callee), but what the record describes is
//! not established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08274ccc(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Constant blob addresses in flash: the header source
/// at 0x0832919D and the three copied blobs.
const HEADER_SRC: u32 = 0x0832919D;
const BLOB_A: u32 = 0x0830B11A;
const BLOB_B: u32 = 0x0830B132;
const BLOB_C: u32 = 0x0830B141;
/// Frame offsets (bytes): the record base at +896 and
/// the field offsets written around it.
const FRAME_OFF_RECORD: u32 = 896;
const FRAME_OFF_WORD_904: u32 = 904;
const FRAME_OFF_HALF_908: u32 = 908;
const FRAME_OFF_BYTE_909: u32 = 909;
const FRAME_OFF_HALF_912: u32 = 912;
const FRAME_OFF_WORD_916: u32 = 916;
const FRAME_OFF_BYTE_920: u32 = 920;
const FRAME_OFF_HALF_924: u32 = 924;
const FRAME_OFF_WORD_928: u32 = 928;
const FRAME_OFF_BYTE_932: u32 = 932;
const FRAME_OFF_BYTE_949: u32 = 949;
const FRAME_OFF_BYTE_950: u32 = 950;
const FRAME_OFF_BYTE_971: u32 = 971;
const FRAME_OFF_BYTE_972: u32 = 972;
const FRAME_OFF_BYTE_998: u32 = 998;
/// Record-relative offsets of the three blob copies.
const REC_OFF_BLOB_A: u32 = 0x50;
const REC_OFF_BLOB_B: u32 = 0x28;
const REC_OFF_BLOB_C: u32 = 0x38;

/// Volatile word read at a raw address (the constant
/// blobs and the frame record are raw memory).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile halfword read at a raw address.
#[inline(always)]
fn read_u16(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

/// Volatile word write at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

/// Volatile halfword write at a raw address.
#[inline(always)]
fn write_u16(addr: u32, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
}

/// Volatile byte write at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

/// One 8-byte copy step of the C's blob copies: two
/// volatile word transfers, in the C's order.
#[inline(always)]
fn copy8(dst: u32, src: u32) {
    write_u32(dst, read_u32(src));
    write_u32(dst.wrapping_add(4), read_u32(src.wrapping_add(4)));
}

/// Zero the frame's first 1024 bytes, as in the C (the
/// frame is the chain's frame model; one scoped block).
#[inline(always)]
fn zero_frame(bp: *mut u8) {
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
}

/// Volatile word write into the frame at a byte offset.
#[inline(always)]
fn frame_write_u32(bp: *mut u8, off: u32, value: u32) {
    unsafe { core::ptr::write_volatile(bp.add(off as usize) as *mut u32, value) }
}

/// Volatile halfword write into the frame at a byte
/// offset.
#[inline(always)]
fn frame_write_u16(bp: *mut u8, off: u32, value: u16) {
    unsafe { core::ptr::write_volatile(bp.add(off as usize) as *mut u16, value) }
}

/// Volatile byte write into the frame at a byte offset.
#[inline(always)]
fn frame_write_u8(bp: *mut u8, off: u32, value: u8) {
    unsafe { core::ptr::write_volatile(bp.add(off as usize), value) }
}

#[no_mangle]
pub extern "C" fn fn_08263814(value: u32, _unused1: u32, fwd2: u32, _unused3: u32) -> u32 {
    // The C's 2048-byte frame; only the helpers above
    // touch it, exactly as the C does. Only the first
    // 1024 bytes of the frame are zeroed, as in the C.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    zero_frame(bp);
    let fbase = bp as u32;
    let rec = fbase.wrapping_add(FRAME_OFF_RECORD);
    frame_write_u32(bp, FRAME_OFF_WORD_904, read_u32(HEADER_SRC));
    frame_write_u16(bp, FRAME_OFF_HALF_908, read_u16(HEADER_SRC.wrapping_add(4)) as u16);
    let mut src = BLOB_A;
    let mut dst = rec.wrapping_add(REC_OFF_BLOB_A);
    loop {
        copy8(dst, src);
        dst = dst.wrapping_add(8);
        src = src.wrapping_add(8);
        if src == BLOB_A + 0x18 {
            break;
        }
    }
    frame_write_u8(bp, FRAME_OFF_BYTE_920, 0);
    frame_write_u8(bp, FRAME_OFF_BYTE_932, 0);
    src = BLOB_B;
    dst = rec.wrapping_add(REC_OFF_BLOB_B);
    loop {
        copy8(dst, src);
        dst = dst.wrapping_add(8);
        src = src.wrapping_add(8);
        if src == BLOB_B + 0x08 {
            break;
        }
    }
    write_u32(dst, read_u32(src));
    write_u16(dst.wrapping_add(4), read_u16(src.wrapping_add(4)) as u16);
    src = BLOB_C;
    dst = rec.wrapping_add(REC_OFF_BLOB_C);
    loop {
        copy8(dst, src);
        dst = dst.wrapping_add(8);
        src = src.wrapping_add(8);
        if src == BLOB_C + 0x10 {
            break;
        }
    }
    write_u32(dst, read_u32(src));
    // Hex ASCII of value, with the C's exact digit arms
    // (the high arm tests the whole byte).
    let mut hi = value >> 4;
    let mut lo = value & 0xF;
    hi = hi.wrapping_add(if value <= 0x9F { 0x30 } else { 0x37 });
    lo = lo.wrapping_add(if lo <= 9 { 0x30 } else { 0x37 });
    frame_write_u8(bp, FRAME_OFF_BYTE_950, lo as u8);
    frame_write_u8(bp, FRAME_OFF_BYTE_972, lo as u8);
    frame_write_u16(bp, FRAME_OFF_HALF_912, 0x0F);
    frame_write_u16(bp, FRAME_OFF_HALF_924, 0x15);
    frame_write_u8(bp, FRAME_OFF_BYTE_949, hi as u8);
    frame_write_u8(bp, FRAME_OFF_BYTE_971, hi as u8);
    frame_write_u32(bp, FRAME_OFF_RECORD, rec.wrapping_add(0x1C));
    frame_write_u8(bp, FRAME_OFF_BYTE_998, value as u8);
    frame_write_u32(bp, FRAME_OFF_WORD_916, BLOB_B);
    frame_write_u32(bp, FRAME_OFF_WORD_928, rec.wrapping_add(REC_OFF_BLOB_C));
    frame_write_u8(bp, FRAME_OFF_BYTE_909, value as u8);
    // FFI call in its own scoped block.
    unsafe { ext_08274ccc(value, rec.wrapping_add(8), fwd2, rec.wrapping_add(0x10)) }
}

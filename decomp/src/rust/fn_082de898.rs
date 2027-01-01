//! S865 stock function at 0x082de898 — Rust port (Task IR)
//! of the Task IJ2 readability rewrite in
//! `src/app/082d/app_fn_082de898.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR / adjudication-ir.json). Rewritten to
//! idiom standard v2 under Task IV6 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).

#![no_std]

extern "C" {
    fn ext_081fd344(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08308dc0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309200(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309a90(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309ba0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309e80(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Table base; the table pointer is this plus the
/// scaled header byte.
const TBL_BASE: u32 = 0x04025B98;
/// Table offsets (bytes): the word at +1404, the word
/// at +1412 and the word slot at +1552.
const TBL_OFF_WORD_1404: u32 = 1404;
const TBL_OFF_WORD_1412: u32 = 1412;
const TBL_OFF_SLOT_1552: u32 = 1552;
/// Header offsets (bytes): the length halfword at +0,
/// the word at +4, the bytes at +8/+9/+10.
const HDR_OFF_LEN: u32 = 0;
const HDR_OFF_WORD_4: u32 = 4;
const HDR_OFF_BYTE_8: u32 = 8;
const HDR_OFF_BYTE_9: u32 = 9;
const HDR_OFF_BYTE_10: u32 = 10;
/// Destination offsets (bytes).
const DST_OFF_BYTE_10: u32 = 10;
const DST_OFF_BYTE_11: u32 = 11;
/// Object offsets (bytes).
const OBJ_OFF_WORD_0: u32 = 0;
const OBJ_OFF_BYTE_8: u32 = 8;
const OBJ_OFF_BYTE_10: u32 = 10;
const OBJ_OFF_BYTE_11: u32 = 11;
const OBJ_OFF_BYTE_14: u32 = 14;
const OBJ_OFF_HALF_16: u32 = 16;
const OBJ_OFF_HALF_18: u32 = 18;
const OBJ_OFF_WORD_20: u32 = 20;
const OBJ_OFF_HALF_26: u32 = 26;
const OBJ_OFF_BYTE_28: u32 = 28;
/// Result-record offsets (bytes).
const RES_OFF_BYTE_0: u32 = 0;
const RES_OFF_WORD_4: u32 = 4;
const RES_OFF_BYTE_8: u32 = 8;
const RES_OFF_WORD_16: u32 = 16;
const RES_OFF_BYTE_21: u32 = 21;
const RES_OFF_BYTE_22: u32 = 22;
const RES_OFF_WORD_28: u32 = 28;
const RES_OFF_BYTE_32: u32 = 32;
const RES_OFF_WORD_44: u32 = 44;
const RES_OFF_WORD_48: u32 = 48;
const RES_OFF_BYTE_57: u32 = 57;
/// Table-base direct offsets (bytes).
const TBL_OFF_FLAG_1092: u32 = 0x1092;
const TBL_OFF_COUNT_100E: u32 = 0x100E;

/// Volatile byte read at a raw address (the header,
/// table, destination, object and result record are
/// raw memory).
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

#[no_mangle]
pub extern "C" fn fn_082de898(hdr_base: u32, fwd1: u32, fwd2: u32, fwd3: u32) -> u32 {
    // Every field load/store below is the C's volatile
    // access, in the C's order (several fields are
    // deliberately reloaded after calls). FFI calls:
    // each is its own scoped block.
    let h0 = read_u16(hdr_base.wrapping_add(HDR_OFF_LEN));
    let hdr = hdr_base.wrapping_add(h0);
    let bm2 = read_u8(hdr.wrapping_sub(2));
    let prod = 0x1B4u32.wrapping_mul(bm2);
    let tbl = prod.wrapping_add(TBL_BASE);
    let arg = prod.wrapping_add(0x578).wrapping_add(TBL_BASE);
    let w1412 = read_u32(tbl.wrapping_add(TBL_OFF_WORD_1412));
    // FFI call in its own scoped block.
    let res1 = unsafe { ext_08308dc0(w1412.wrapping_add(0x48), fwd1, fwd2, fwd3) };
    let dst = read_u32(tbl.wrapping_add(TBL_OFF_WORD_1404));
    // FFI call in its own scoped block.
    let obj = unsafe { ext_08309ba0(res1, fwd1, fwd2, fwd3) };
    let mut b9 = read_u8(hdr.wrapping_add(HDR_OFF_BYTE_9));
    let nib = b9 & 0xF;
    let mut t = read_u8(dst.wrapping_add(DST_OFF_BYTE_11));
    write_u8(dst.wrapping_add(DST_OFF_BYTE_11), ((t & !0xF) | nib) as u8);
    t = read_u8(dst.wrapping_add(DST_OFF_BYTE_10));
    write_u8(dst.wrapping_add(DST_OFF_BYTE_10), ((t & !0xF) | nib) as u8);
    let scaled = nib.wrapping_sub(4).wrapping_mul(10);
    write_u32(obj.wrapping_add(OBJ_OFF_WORD_20), read_u32(tbl.wrapping_add(TBL_OFF_WORD_1404)));
    write_u32(obj.wrapping_add(OBJ_OFF_WORD_0), read_u32(tbl.wrapping_add(TBL_OFF_WORD_1412)));
    b9 = read_u8(hdr.wrapping_add(HDR_OFF_BYTE_9));
    let mut ob = read_u8(obj.wrapping_add(OBJ_OFF_BYTE_8));
    ob = (ob & !1) | ((b9 >> 4) & 1);
    write_u8(obj.wrapping_add(OBJ_OFF_BYTE_8), ob as u8);
    let b9b = read_u8(hdr.wrapping_add(HDR_OFF_BYTE_9));
    let mut ob2 = read_u8(obj.wrapping_add(OBJ_OFF_BYTE_8));
    let bit = (b9b >> 5) & 1;
    ob2 = (ob2 & !0x10) | ((bit << 4) & 0x10);
    ob2 = (ob2 & !0x20) | ((bit << 5) & 0x20);
    write_u16(obj.wrapping_add(OBJ_OFF_HALF_18), scaled as u16);
    write_u16(obj.wrapping_add(OBJ_OFF_HALF_16), scaled as u16);
    write_u8(obj.wrapping_add(OBJ_OFF_BYTE_8), ob2 as u8);
    write_u8(obj.wrapping_add(OBJ_OFF_BYTE_28), read_u8(hdr.wrapping_add(HDR_OFF_BYTE_10)) as u8);
    b9 = read_u8(hdr.wrapping_add(HDR_OFF_BYTE_9));
    write_u8(obj.wrapping_add(OBJ_OFF_BYTE_11), (b9 & 0xF) as u8);
    b9 = read_u8(hdr.wrapping_add(HDR_OFF_BYTE_9));
    write_u8(obj.wrapping_add(OBJ_OFF_BYTE_10), (b9 & 0xF) as u8);
    write_u16(obj.wrapping_add(OBJ_OFF_HALF_26), 0x101);
    write_u8(obj.wrapping_add(OBJ_OFF_BYTE_14), 1);
    // FFI call in its own scoped block.
    let res2 = unsafe { ext_08309a90(arg, 0x101, obj, fwd3) };
    write_u32(tbl.wrapping_add(TBL_OFF_SLOT_1552), res2);
    write_u8(res2.wrapping_add(RES_OFF_BYTE_0), 1);
    write_u8(res2.wrapping_add(RES_OFF_BYTE_8), 0);
    write_u32(res2.wrapping_add(RES_OFF_WORD_4), obj);
    write_u32(res2.wrapping_add(RES_OFF_WORD_28), arg);
    let b8 = read_u8(hdr.wrapping_add(HDR_OFF_BYTE_8));
    write_u8(res2.wrapping_add(RES_OFF_BYTE_22), b8 as u8);
    let w4 = read_u32(hdr.wrapping_add(HDR_OFF_WORD_4));
    // FFI call in its own scoped block.
    let res3 = unsafe { ext_08309e80(w4, b8, res1.wrapping_add(1), res1) };
    write_u32(res2.wrapping_add(RES_OFF_WORD_16), res3);
    write_u32(res2.wrapping_add(RES_OFF_WORD_44), res3);
    write_u8(res2.wrapping_add(RES_OFF_BYTE_21), 2);
    let w4b = read_u32(hdr.wrapping_add(HDR_OFF_WORD_4));
    write_u8(res2.wrapping_add(RES_OFF_BYTE_32), 0);
    write_u32(
        res2.wrapping_add(RES_OFF_WORD_48),
        w4b.wrapping_add(0x1E0) & !0xF0000000,
    );
    write_u8(TBL_BASE.wrapping_add(TBL_OFF_FLAG_1092), 1);
    let gb = read_u8(TBL_BASE);
    write_u8(res2.wrapping_add(RES_OFF_BYTE_57), 1);
    let msg = if gb == 0xFF { 0x060D0718 } else { 0x060D0763 };
    let _ = read_u8(TBL_BASE.wrapping_add(TBL_OFF_COUNT_100E));
    // FFI call in its own scoped block.
    unsafe { ext_081fd344(1, msg, 3, res1) };
    let cnt = read_u8(TBL_BASE.wrapping_add(TBL_OFF_COUNT_100E));
    write_u8(
        TBL_BASE.wrapping_add(TBL_OFF_COUNT_100E),
        cnt.wrapping_add(1) as u8,
    );
    // FFI call in its own scoped block.
    unsafe { ext_08309200(hdr_base, 0, 0x100E, cnt.wrapping_add(1)) };
    // OZ P1-L5B fix (ASM-AUDIT-P1K4 §2.11): stock's final
    // exit tail-calls the memset at 0x82665c0 with
    // r0 = 0x142453B4, r1 = 0, r2 = 0x50 (r3 = cnt + 1,
    // left by the log call above), filling the 0x50-byte
    // live global at 0x142453B4 with 0 and returning it;
    // the port returned the address without the fill.
    // Restored as call-and-return with the exact
    // tail-entry registers — the source form whose
    // compiled exit reproduces stock's own tail form
    // (the P1-C restoration shape), so the memset body
    // executes on both sides of the runner. The fill is
    // the callee's, never a slice fill.
    unsafe { ext_082665c0(0x142453B4, 0, 0x50, cnt.wrapping_add(1)) }
}

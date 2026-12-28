//! S865 stock function at 0x082ba988 — Rust port (Task IR6)
//! of the Task IJ3 readability rewrite in
//! `src/app/082b/app_fn_082ba988.c`. Written to the Task
//! IX idiom standard v2: the field copies factored into
//! scoped copy helpers — the word and halfword fields
//! sit at unaligned offsets in both records (the C's
//! own accesses are unaligned), so they use the
//! unaligned forms; the byte fields use the volatile
//! forms. All copies in the C's order. Proof is the
//! fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: partial — the mechanics are traced
//! (a straight shuffle of ten fields from the record's
//! tail at +360..+382 into the fixed block at scattered
//! packed offsets), but the fields' meanings are not
//! established, so the entry keeps its fn_ name.

#![no_std]

/// Fixed destination block receiving the packed
/// fields.
const DEST_BLOCK: u32 = 0x14242DB2;

/// Copy one unaligned word field: (src + src_off) ->
/// (dst + dst_off).
#[inline(always)]
unsafe fn copy_word(dst: u32, dst_off: u32, src: u32, src_off: u32) {
    let v = core::ptr::read_unaligned(src.wrapping_add(src_off) as *const u32);
    core::ptr::write_unaligned(dst.wrapping_add(dst_off) as *mut u32, v);
}

/// Copy one unaligned halfword field.
#[inline(always)]
unsafe fn copy_half(dst: u32, dst_off: u32, src: u32, src_off: u32) {
    let v = core::ptr::read_unaligned(src.wrapping_add(src_off) as *const u16);
    core::ptr::write_unaligned(dst.wrapping_add(dst_off) as *mut u16, v);
}

/// Copy one byte field (volatile, as the C).
#[inline(always)]
unsafe fn copy_byte(dst: u32, dst_off: u32, src: u32, src_off: u32) {
    let v = core::ptr::read_volatile(src.wrapping_add(src_off) as *const u8);
    core::ptr::write_volatile(dst.wrapping_add(dst_off) as *mut u8, v);
}

#[no_mangle]
pub extern "C" fn fn_082ba988(rec: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    unsafe { copy_word(DEST_BLOCK, 11, rec, 371) };
    unsafe { copy_half(DEST_BLOCK, 7, rec, 367) };
    unsafe { copy_half(DEST_BLOCK, 9, rec, 369) };
    unsafe { copy_byte(DEST_BLOCK, 2, rec, 362) };
    unsafe { copy_byte(DEST_BLOCK, 0, rec, 360) };
    unsafe { copy_byte(DEST_BLOCK, 1, rec, 361) };
    unsafe { copy_half(DEST_BLOCK, 3, rec, 363) };
    unsafe { copy_half(DEST_BLOCK, 5, rec, 365) };
    unsafe { copy_word(DEST_BLOCK, 19, rec, 379) };
    unsafe { copy_word(DEST_BLOCK, 15, rec, 375) };
    rec
}

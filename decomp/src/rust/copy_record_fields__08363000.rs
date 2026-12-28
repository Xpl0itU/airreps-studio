//! S865 stock function at 0x08363000 — Rust port (Task IR6)
//! of the Task IJ4 readability rewrite in
//! `src/app/0836/app_fn_08363000.c`. Written to the Task
//! IX idiom standard v2: the per-field copies factored
//! into scoped volatile copy helpers per width, the
//! block copies and calls in their own unsafe blocks,
//! all copies in the C's order. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: full — a field-by-field clone of the
//! source record into the destination record: four
//! block copies at fixed offsets, two bytes copied
//! through the pointer word each record carries at +4,
//! the enumerated word/halfword/byte fields, a
//! conditional tail group (fields at +420..+423 plus a
//! notify call) gated on the fixed flag byte, the
//! 0xFFFFFFFF marker stored at +408, and a final block
//! copy whose result is returned.

#![no_std]

extern "C" {
    fn ext_08342ba0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08366168(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Fixed flag byte gating the tail group.
const FLAG_BYTE: u32 = 0x142423EF;

/// Copy one byte field src + off -> dst + off
/// (volatile read then volatile write, as the C).
#[inline(always)]
unsafe fn copy_byte(dst: u32, src: u32, off: u32) {
    let v = core::ptr::read_volatile(src.wrapping_add(off) as *const u8);
    core::ptr::write_volatile(dst.wrapping_add(off) as *mut u8, v);
}

/// Copy one halfword field src + off -> dst + off.
#[inline(always)]
unsafe fn copy_half(dst: u32, src: u32, off: u32) {
    let v = core::ptr::read_volatile(src.wrapping_add(off) as *const u16);
    core::ptr::write_volatile(dst.wrapping_add(off) as *mut u16, v);
}

/// Copy one word field src + off -> dst + off.
#[inline(always)]
unsafe fn copy_word(dst: u32, src: u32, off: u32) {
    let v = core::ptr::read_volatile(src.wrapping_add(off) as *const u32);
    core::ptr::write_volatile(dst.wrapping_add(off) as *mut u32, v);
}

/// Copy one byte through the records' pointer words:
/// the byte at (src's word at +4) + off goes to (dst's
/// word at +4) + off. Both pointer words are read
/// fresh for each copy, exactly as the C's two
/// statements do.
#[inline(always)]
unsafe fn copy_indirect_byte(dst: u32, src: u32, off: u32) {
    let dst_ptr = core::ptr::read_volatile(dst.wrapping_add(4) as *const u32);
    let src_ptr = core::ptr::read_volatile(src.wrapping_add(4) as *const u32);
    let v = core::ptr::read_volatile(src_ptr.wrapping_add(off) as *const u8);
    core::ptr::write_volatile(dst_ptr.wrapping_add(off) as *mut u8, v);
}

/// One volatile byte read (the gate flag).
#[inline(always)]
unsafe fn read_byte(addr: u32) -> u8 {
    core::ptr::read_volatile(addr as *const u8)
}

/// One volatile word write (the +408 marker).
#[inline(always)]
unsafe fn write_word(addr: u32, value: u32) {
    core::ptr::write_volatile(addr as *mut u32, value)
}

#[no_mangle]
pub extern "C" fn copy_record_fields__08363000(dst: u32, src: u32, _a2: u32, a3: u32) -> u32 {
    unsafe { ext_08342ba0(dst.wrapping_add(0x102), src.wrapping_add(0x102), 0x12, a3) };
    unsafe { ext_08342ba0(dst.wrapping_add(0x114), src.wrapping_add(0x114), 8, a3) };
    unsafe { ext_08342ba0(dst.wrapping_add(0x11C), src.wrapping_add(0x11C), 0x1C, a3) };
    unsafe { ext_08342ba0(dst.wrapping_add(0x138), src.wrapping_add(0x138), 8, a3) };
    unsafe { copy_indirect_byte(dst, src, 8) };
    unsafe { copy_indirect_byte(dst, src, 15) };
    unsafe { copy_word(dst, src, 252) };
    unsafe { copy_byte(dst, src, 244) };
    unsafe { copy_byte(dst, src, 240) };
    unsafe { copy_byte(dst, src, 247) };
    unsafe { copy_byte(dst, src, 241) };
    unsafe { copy_byte(dst, src, 245) };
    unsafe { copy_byte(dst, src, 1) };
    unsafe { copy_byte(dst, src, 2) };
    unsafe { copy_half(dst, src, 364) };
    unsafe { copy_byte(dst, src, 362) };
    unsafe { copy_byte(dst, src, 363) };
    let flag = unsafe { read_byte(FLAG_BYTE) } as u32;
    if flag != 0 {
        unsafe { copy_half(dst, src, 420) };
        unsafe { copy_byte(dst, src, 422) };
        unsafe { copy_byte(dst, src, 423) };
        unsafe { ext_08366168(1, 0x060D282D, 2, flag) };
    }
    unsafe { write_word(dst.wrapping_add(408), 0xFFFF_FFFF) };
    unsafe { ext_08342ba0(dst.wrapping_add(0x150), src.wrapping_add(0x150), 6, 0xFFFF_FFFF) }
}

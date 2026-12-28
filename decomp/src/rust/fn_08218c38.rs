//! S865 stock function at 0x08218c38 — Rust port (Task IR6)
//! of the Task IJ2 readability rewrite in
//! `src/app/0821/app_fn_08218c38.c`. Written to the Task
//! IX idiom standard v2: scoped volatile helpers, the
//! bit extractions in safe code in the C's exact
//! read/write order (the source bytes at +5 and +6 are
//! each read twice, as the C reads them), the log call
//! in its own unsafe block. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: partial — the mechanics are traced
//! (a bit-field repack: the destination's byte 0 is the
//! constant 2, and its fields at +4, +6, +7, +8 and +12
//! are assembled from shifted and masked bits of the
//! source bytes at +3..+8; the top bit of the source
//! byte at +6 is then announced through the log
//! callee), but the fields' meanings are not
//! established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// One volatile byte read.
#[inline(always)]
unsafe fn read_byte(addr: u32) -> u8 {
    core::ptr::read_volatile(addr as *const u8)
}

/// One volatile byte write.
#[inline(always)]
unsafe fn write_byte(addr: u32, value: u8) {
    core::ptr::write_volatile(addr as *mut u8, value)
}

/// One volatile halfword write.
#[inline(always)]
unsafe fn write_half(addr: u32, value: u16) {
    core::ptr::write_volatile(addr as *mut u16, value)
}

/// One volatile word write.
#[inline(always)]
unsafe fn write_word(addr: u32, value: u32) {
    core::ptr::write_volatile(addr as *mut u32, value)
}

#[no_mangle]
pub extern "C" fn fn_08218c38(dst: u32, src: u32, _a2: u32, _a3: u32) -> u32 {
    let b6 = unsafe { read_byte(src.wrapping_add(6)) } as u32;
    unsafe { write_byte(dst, 2) };
    unsafe { write_byte(dst.wrapping_add(4), (b6 >> 7) as u8) };
    let b3 = unsafe { read_byte(src.wrapping_add(3)) } as u32;
    unsafe { write_byte(dst.wrapping_add(6), ((b3 >> 1) & 0x7F) as u8) };
    let b5 = unsafe { read_byte(src.wrapping_add(5)) } as u32;
    unsafe { write_byte(dst.wrapping_add(7), (b5 & 0xF) as u8) };
    let b5b = unsafe { read_byte(src.wrapping_add(5)) } as u32;
    let b4 = unsafe { read_byte(src.wrapping_add(4)) } as u32;
    let w = (b5b >> 4) | (b4 << 4);
    unsafe { write_half(dst.wrapping_add(8), w as u16) };
    let b6b = unsafe { read_byte(src.wrapping_add(6)) } as u32;
    let b7 = unsafe { read_byte(src.wrapping_add(7)) } as u32;
    let b8 = unsafe { read_byte(src.wrapping_add(8)) } as u32;
    let v = (b7 << 8) | ((b6b & 0x7F) << 16) | b8;
    unsafe { write_word(dst.wrapping_add(12), v) };
    unsafe { ext_08309260(0x08339484, 0x0607BD3E, 5, b6 >> 7) }
}

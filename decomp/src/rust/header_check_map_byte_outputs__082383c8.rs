//! S865 stock function at 0x082383c8 — Rust port (Task IR6)
//! of the Task IJ4 readability rewrite in
//! `src/app/0823/header_check_map_byte_outputs.c` (entry
//! under its Task IS name). Written to the Task IX
//! idiom standard v2: scoped volatile helpers, the byte
//! mapping as a `match`, control flow in safe code, no
//! callees. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: full — checks the header word at +4
//! against 0x01003E80 under the mask ~0x00FF0000, maps
//! the byte at +6 (0x20 -> 0x50, 0x40 -> 0xA0, 0x10 ->
//! 0x28), stores the mapped value through the third
//! argument and the constant 0x280 through the second,
//! and returns 0; any check failure returns
//! 0xFFFFFFFD (~2).

#![no_std]

/// The failure return (~2).
const FAIL_CODE: u32 = 0xFFFF_FFFD;

/// One volatile word read (the header word).
#[inline(always)]
unsafe fn read_word(addr: u32) -> u32 {
    core::ptr::read_volatile(addr as *const u32)
}

/// One volatile byte read (the mapped byte).
#[inline(always)]
unsafe fn read_byte(addr: u32) -> u8 {
    core::ptr::read_volatile(addr as *const u8)
}

/// One volatile word write (an output word).
#[inline(always)]
unsafe fn write_word(addr: u32, value: u32) {
    core::ptr::write_volatile(addr as *mut u32, value)
}

#[no_mangle]
pub extern "C" fn header_check_map_byte_outputs__082383c8(header: u32, dst_fixed: u32, dst_value: u32, _a3: u32) -> u32 {
    let w = unsafe { read_word(header.wrapping_add(4)) };
    if (w & !0x00FF0000) != 0x01003E80 {
        return FAIL_CODE;
    }
    let b = unsafe { read_byte(header.wrapping_add(6)) } as u32;
    // MS-G restatement: the three accepted bytes are the
    // single bits 0x10/0x20/0x40 and each output is
    // (b << 1) | (b >> 1) (0x28/0x50/0xA0); every other
    // byte fails, as before.
    if !matches!(b, 0x10 | 0x20 | 0x40) {
        return FAIL_CODE;
    }
    let out = (b << 1) | (b >> 1);
    unsafe { write_word(dst_value, out) };
    unsafe { write_word(dst_fixed, 0x280) };
    0
}

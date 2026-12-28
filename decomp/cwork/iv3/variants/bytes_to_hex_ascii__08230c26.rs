//! S865 stock function at 0x08230c26 — Rust port (Task IR5)
//! of the Task IJ3 readability rewrite in
//! `src/app/0823/bytes_to_hex_ascii__08230c26.c`
//! (entry renamed by Task IS). Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV3 (scoped volatile
//! helpers, the backward walk in safe code).
//!
//! Understanding: full — converts the len bytes at buf to
//! hex ASCII in the 2*len bytes ending where the output
//! region starts, walking both cursors backwards so the
//! text reads forwards. The digit offsets are the C's
//! exact pair: the low nibble tests itself against 9, the
//! high nibble's arm tests the whole byte against 0x9F.

#![no_std]

/// Volatile byte read at a raw address (the caller
/// buffer's extent is the caller's contract, as in
/// the C, so it is walked by cursors, never a slice).
#[inline(always)]
fn read_u8(addr: u32) -> u8 {
    unsafe { core::ptr::read_volatile(addr as *const u8) }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

#[no_mangle]
pub extern "C" fn bytes_to_hex_ascii__08230c26(buf: u32, len: u32, _a2: u32, _a3: u32) -> u32 {
    let mut dst = buf.wrapping_add(len << 1);
    let mut src = buf.wrapping_add(len);
    while src != buf {
        src = src.wrapping_sub(1);
        let b = read_u8(src) as u32;
        let lo = b & 0xF;
        let loch = lo.wrapping_add(if lo <= 9 { 0x30 } else { 0x37 });
        let hi = b >> 4;
        let hich = hi.wrapping_add(if b <= 0x9F { 0x30 } else { 0x37 });
        write_u8(dst.wrapping_sub(1), loch as u8);
        write_u8(dst.wrapping_sub(2), hich as u8);
        dst = dst.wrapping_sub(2);
    }
    buf
}

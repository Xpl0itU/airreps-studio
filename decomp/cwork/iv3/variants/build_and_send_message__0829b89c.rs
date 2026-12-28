//! S865 stock function at 0x0829b89c — Rust port (Task IR3)
//! of the Task IJ2 readability rewrite in
//! `src/app/0829/app_fn_0829b89c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json). Rewritten to
//! idiom standard v2 under Task IV3 (scoped helpers,
//! control flow in safe code).
//!
//! Understanding: full (mechanics, from the shipped
//! port) — obtains a buffer, derives the append point
//! from its header halfword, writes byte 6 there, the
//! source's byte 0 and byte 2 after it (byte 2 and the
//! field word through unaligned stores, as the append
//! point is header-derived), submits through the send
//! callee and returns 1; a failed allocation returns 0.

#![no_std]

extern "C" {
    fn ext_0829b5b2(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d11a0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Volatile halfword read at a raw address (the
/// obtained buffer is a raw address of unprovable
/// extent).
#[inline(always)]
fn read_u16(addr: u32) -> u16 {
    unsafe { core::ptr::read_volatile(addr as *const u16) }
}

/// Volatile byte read at a raw address.
#[inline(always)]
fn read_u8(addr: u32) -> u8 {
    unsafe { core::ptr::read_volatile(addr as *const u8) }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

/// Unaligned halfword store: the append point derives
/// from the header length, so the store is genuinely
/// unaligned-capable, as in the C.
#[inline(always)]
fn store_u16_unaligned(addr: u32, value: u16) {
    unsafe { core::ptr::write_unaligned(addr as *mut u16, value) }
}

/// Unaligned word store, as above.
#[inline(always)]
fn store_u32_unaligned(addr: u32, value: u32) {
    unsafe { core::ptr::write_unaligned(addr as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn build_and_send_message__0829b89c(src: u32, field_word: u32, _a2: u32, ctx: u32) -> u32 {
    let buf = unsafe { ext_0829b5b2(0xFF, 0, 8, ctx) };
    if buf == 0 {
        return 0;
    }
    let q = buf.wrapping_add(read_u16(buf) as u32);
    write_u8(q, 6);
    let b0 = read_u8(src);
    write_u8(q.wrapping_add(1), b0);
    let b2 = read_u8(src.wrapping_add(2));
    store_u16_unaligned(q.wrapping_add(2), b2 as u16);
    store_u32_unaligned(q.wrapping_add(4), field_word);
    unsafe { ext_082d11a0(buf, 0, q, b2 as u32) };
    1
}

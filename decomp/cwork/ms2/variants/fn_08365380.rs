//! S865 stock function at 0x08365380 — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/0836/app_fn_08365380.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).
//!
//! Understanding: partial — the mechanics are fully traced
//! (two length-prefixed buffers are chained: a flag bit is
//! set in the globals word at 0x04025B98 + 696, the word
//! at the second buffer's head + 1 — an unaligned read,
//! transcribed as the C renders it — is doubled into the
//! second buffer at +8 and a dispatch callee runs over
//! both; when the signed byte at +340 is negative the
//! doubled word is published at +656 and the dispatch
//! repeats against a fixed target), but what the buffers
//! carry is not established, so the entry keeps its fn_
//! name.

#![no_std]

extern "C" {
    fn ext_08342ba0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Globals block base.
const BASE: u32 = 0x04025B98;
/// Globals offsets (mechanical).
const FLAG_WORD_OFF_696: u32 = 696;
const SECOND_PTR_OFF_740: u32 = 740;
const SIGN_BYTE_OFF_340: u32 = 340;
const PUBLISH_WORD_OFF_656: u32 = 656;
const FIXED_TARGET_OFF: u32 = 0x284;

/// Volatile halfword read at a raw address (the caller
/// buffers are raw memory of unprovable extent).
#[inline(always)]
fn read_u16(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

/// Volatile word read at a raw address.
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile byte read at a raw address (MS2 shrink:
/// the C's signed-byte test is the byte's top bit).
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile word store at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn fn_08365380(buffer: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    let head_len = read_u16(buffer);
    let flag_word = read_u32(BASE.wrapping_add(FLAG_WORD_OFF_696));
    let second = read_u32(BASE.wrapping_add(SECOND_PTR_OFF_740));
    write_u32(BASE.wrapping_add(FLAG_WORD_OFF_696), flag_word | 0x00800000);
    let second_len = read_u16(second);
    let end = buffer.wrapping_add(head_len);
    let second_end = second.wrapping_add(second_len);
    let doubled = read_u32(end.wrapping_add(1)) << 1;
    write_u32(second_end.wrapping_add(8), doubled);
    let dispatch_arg = end.wrapping_add(6);
    let first_result = unsafe { ext_08342ba0(second_end.wrapping_add(0xC), dispatch_arg, 0xA, doubled) };
    let sign = read_u8(BASE.wrapping_add(SIGN_BYTE_OFF_340));
    if sign & 0x80 == 0 {
        return first_result;
    }
    let republished = read_u32(second_end.wrapping_add(8));
    write_u32(BASE.wrapping_add(PUBLISH_WORD_OFF_656), republished);
    unsafe { ext_08342ba0(BASE.wrapping_add(FIXED_TARGET_OFF), dispatch_arg, 0xA, republished) }
}

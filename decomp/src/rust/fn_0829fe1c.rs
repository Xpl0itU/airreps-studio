//! S865 stock function at 0x0829fe1c — Rust port (Task IR5)
//! of the Task IJ4 readability rewrite in
//! `src/app/0829/app_fn_0829fe1c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a companion validation of the length-prefixed buffer
//! at the first argument: the probe callee on the tag byte
//! three from the end and the state word at 0x14242DCC + 56
//! each raise a distinct log call when they come back
//! zero, then the dispatch callee runs with the state
//! word), but what the buffer or the state means is not
//! established, so the entry keeps its fn_ name. Returns 0
//! on every path.

#![no_std]

extern "C" {
    fn ext_08267dd4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d0ab0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d0d90(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Global state block.
const STATE: u32 = 0x14242DCC;
/// Offset of the tested state word within the block.
const STATE_WORD_OFF: u32 = 56;
/// The tag byte sits three bytes before the buffer end.
const TAG_BACK_OFF: u32 = 3;

/// Volatile halfword read at a raw address (the caller's
/// buffer is raw memory of unprovable extent).
#[inline(always)]
fn read_u16(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

/// Volatile byte read at a raw address.
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile word read at a raw address.
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

#[no_mangle]
pub extern "C" fn fn_0829fe1c(buffer: u32, fwd1: u32, fwd2: u32, _unused3: u32) -> u32 {
    let end = read_u16(buffer).wrapping_add(buffer);
    let tag = read_u8(end.wrapping_sub(TAG_BACK_OFF));
    let probe = unsafe { ext_082d0ab0(tag, fwd1, fwd2, end) };
    if probe == 0 {
        unsafe { ext_08267dd4(0x0832E881, 0x0832EE9A, 0x0901, end) };
    }
    let state_word = read_u32(STATE.wrapping_add(STATE_WORD_OFF));
    if state_word == 0 {
        unsafe { ext_08267dd4(0x0832E881, 0x0832EE9A, 0x0902, state_word) };
    }
    unsafe { ext_082d0d90(probe, 0, buffer, state_word) };
    0
}

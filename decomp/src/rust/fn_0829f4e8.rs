//! S865 stock function at 0x0829f4e8 — Rust port (Task IR5)
//! of the Task IJ3 readability rewrite in
//! `src/app/0829/app_fn_0829f4e8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).
//!
//! Understanding: partial — the mechanics are fully traced
//! (validates a length-prefixed buffer through a probe on
//! its tag byte three from the end; two global-state
//! checks at 0x14242DCC + 56/+60 can each raise a log call
//! that also replaces the forwarded argument pair, and
//! the +60 byte, when clear, gates a callee whose success
//! sets its bit 3 before the final dispatch), but what the
//! buffer or the state means is not established, so the
//! entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08267dd4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d0ab0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d4380(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Global state block.
const STATE: u32 = 0x14242DCC;
/// Offsets of the tested state word and gate byte.
const STATE_WORD_OFF_56: u32 = 56;
const STATE_BYTE_OFF_60: u32 = 60;
/// The tag byte sits three bytes before the buffer end.
const TAG_BACK_OFF: u32 = 3;

/// Volatile halfword read at a raw address (the caller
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

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

#[no_mangle]
pub extern "C" fn fn_0829f4e8(buffer: u32, fwd1: u32, fwd2: u32, _unused3: u32) -> u32 {
    let length = read_u16(buffer);
    let end = buffer.wrapping_add(length);
    let tag = read_u8(end.wrapping_sub(TAG_BACK_OFF));
    let probe = unsafe { ext_082d0ab0(tag, fwd1, fwd2, end) };
    let mut pair1 = fwd1;
    let mut pair2 = fwd2;
    if probe == 0 {
        unsafe { ext_08267dd4(0x0832E881, 0x0832EE9A, 0x49A, end) };
        pair1 = 0x0832EE9A;
        pair2 = 0x49A;
    }
    let state_word = read_u32(STATE.wrapping_add(STATE_WORD_OFF_56));
    if state_word == 0 {
        unsafe { ext_08267dd4(0x0832E881, 0x0832EE9A, 0x49B, state_word) };
        pair1 = 0x0832EE9A;
        pair2 = 0x49B;
    }
    let gate = read_u8(STATE.wrapping_add(STATE_BYTE_OFF_60));
    let mut last = gate;
    if gate == 0 {
        let gated = unsafe { ext_082d4380(tag, pair1, pair2, gate) };
        if gated == 0 {
            return 1;
        }
        let gate_again = read_u8(STATE.wrapping_add(STATE_BYTE_OFF_60));
        last = gate_again | 8;
        write_u8(STATE.wrapping_add(STATE_BYTE_OFF_60), last as u8);
    }
    unsafe { ext_08309150(buffer, pair1, pair2, last) };
    0
}

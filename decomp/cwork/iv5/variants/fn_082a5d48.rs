//! S865 stock function at 0x082a5d48 — Rust port (Task IR5)
//! of the Task IJ readability rewrite in
//! `src/app/082a/app_fn_082a5d48.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).
//!
//! Understanding: partial — the mechanics are fully traced
//! (the gate is the low bit of the halfword at the first
//! argument plus its head halfword plus 3: two
//! argument-shaping paths — a globals-publishing path when
//! a derived halfword pair is in range and ordered, a
//! fallback that patches a byte in the first callee's
//! result — leave different values in the last two calls'
//! argument registers), but what is being validated or
//! dispatched is not established, so the entry keeps its
//! fn_ name.

#![no_std]

extern "C" {
    fn ext_082abdb2(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082abc2c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Globals pair the publishing path stamps.
const GLOBALS_PAIR: u32 = 0x142422A4;
/// Halfword offsets: the gate halfword and the second
/// halfword from the buffer end; the published pair.
const GATE_HALF_OFF: u32 = 3;
const SECOND_HALF_OFF: u32 = 5;
const PAIR_HALF_OFF_2: u32 = 2;
const PAIR_HALF_OFF_4: u32 = 4;

/// Volatile halfword read at a raw address (the caller
/// buffer and the callee's result are raw memory).
#[inline(always)]
fn read_u16(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

/// Volatile halfword store at a raw address.
#[inline(always)]
fn write_u16(addr: u32, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

#[no_mangle]
pub extern "C" fn fn_082a5d48(buffer: u32, _unused1: u32, fwd2: u32, fwd3: u32) -> u32 {
    let head_half = read_u16(buffer);
    let probe = unsafe { ext_082abdb2(0x0C1E, 1, fwd2, fwd3) };
    if probe == 0 {
        return 1;
    }
    let end = buffer.wrapping_add(head_half);
    let gate_half = read_u16(end.wrapping_add(GATE_HALF_OFF));
    let mut tail1 = gate_half << 31;
    let mut tail2;
    let mut tail3;
    let mut publishing = false;
    let mut second_half = 0u32;
    if (gate_half & 1) == 0 {
        let ranged = gate_half.wrapping_sub(0x12) & 0xFFFF;
        tail1 = ranged;
        if ranged <= 0xFEE {
            second_half = read_u16(end.wrapping_add(SECOND_HALF_OFF));
            tail1 = second_half;
            if second_half > 0x10 && gate_half >= second_half {
                publishing = true;
            }
        }
    }
    if publishing {
        write_u16(GLOBALS_PAIR.wrapping_add(PAIR_HALF_OFF_2), gate_half as u16);
        write_u16(GLOBALS_PAIR.wrapping_add(PAIR_HALF_OFF_4), second_half as u16);
        tail2 = gate_half;
        tail3 = second_half;
    } else {
        let patched = read_u16(probe).wrapping_add(probe);
        write_u8(patched.wrapping_add(SECOND_HALF_OFF), 0x12);
        tail2 = 0x12;
        tail3 = patched;
    }
    unsafe { ext_08309150(buffer, tail1, tail2, tail3) };
    unsafe { ext_082abc2c(probe, tail1, tail2, tail3) };
    0
}

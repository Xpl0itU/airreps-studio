//! S865 stock function at 0x08245aa4 — Rust port (Task IR5)
//! of the Task IJ3 readability rewrite in
//! `src/app/0824/app_fn_08245aa4.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a fixed register-programming script over the block at
//! 0x1423A6B0, sibling of fn_08245a30: the byte pair stored
//! at +162/+163 is 0x50/6 only when the gate byte at
//! 0x1423A680 + 8 is nonzero and the gate word equals
//! 0xA, and 0x40/9 otherwise; constant halfwords and bytes
//! are interleaved with three callee passes), but what the
//! block configures is not established, so the entry keeps
//! its fn_ name. No argument is used.

#![no_std]

extern "C" {
    fn ext_0824554c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08245604(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082458c8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Gate block base.
const GATE: u32 = 0x1423A680;
/// Programmed block base.
const BLOCK: u32 = 0x1423A6B0;
/// Gate offsets: the gate byte and the byte forwarded
/// to the last callee.
const GATE_BYTE_OFF: u32 = 8;
const GATE_BYTE_OFF_20: u32 = 20;
/// Programmed-block offsets (mechanical).
const PAIR_BYTE_OFF_162: u32 = 162;
const PAIR_BYTE_OFF_163: u32 = 163;
const HALF_OFF_158: u32 = 158;
const BYTE_OFF_160: u32 = 160;
const HALF_OFF_950: u32 = 950;
const HALF_OFF_954: u32 = 954;
const BYTE_OFF_952: u32 = 952;
const HALF_OFF_10: u32 = 10;
const HALF_OFF_12: u32 = 12;

/// Volatile byte read at a raw address (the fixed
/// blocks are raw memory).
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

/// Volatile halfword store at a raw address.
#[inline(always)]
fn write_u16(addr: u32, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
}

#[no_mangle]
pub extern "C" fn fn_08245aa4(_unused0: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    let mut first = 0x40u32;
    let mut second = 9u32;
    let gate_byte = read_u8(GATE.wrapping_add(GATE_BYTE_OFF));
    if gate_byte != 0 {
        let gate_word = read_u32(GATE);
        if gate_word == 0xA {
            first = 0x50;
            second = 6;
        }
    }
    write_u8(BLOCK.wrapping_add(PAIR_BYTE_OFF_162), first as u8);
    write_u8(BLOCK.wrapping_add(PAIR_BYTE_OFF_163), second as u8);
    write_u16(BLOCK.wrapping_add(HALF_OFF_158), 1);
    write_u8(BLOCK.wrapping_add(BYTE_OFF_160), 1);
    unsafe { ext_08245604(BLOCK, 2, 0, 1) };
    write_u16(BLOCK.wrapping_add(HALF_OFF_950), 0x102);
    write_u16(BLOCK.wrapping_add(HALF_OFF_954), 0x0D3F);
    write_u8(BLOCK.wrapping_add(BYTE_OFF_952), 1);
    unsafe { ext_082458c8(BLOCK, 2, 0, 0x0D3F) };
    write_u16(BLOCK.wrapping_add(HALF_OFF_10), 0x101);
    write_u16(BLOCK.wrapping_add(HALF_OFF_12), 0x101);
    let byte_at_20 = read_u8(GATE.wrapping_add(GATE_BYTE_OFF_20));
    unsafe { ext_0824554c(BLOCK, byte_at_20, 0, 0x101) };
    0
}

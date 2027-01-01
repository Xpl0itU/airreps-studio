//! S865 stock function at 0x08267e78 — Rust port (Task IR5)
//! of the Task IJ readability rewrite in
//! `src/app/0826/app_fn_08267e78.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped volatile
//! helpers, control flow in safe code).
//!
//! Understanding: partial — the mechanics are fully traced
//! (dispatches on the state word at 0x14240558: state 1
//! performs three discarded volatile reads of the
//! neighbouring words, in the C's order, and returns the
//! constant 0x0832A20D; states 2 and 3 forward the words
//! at +16 and +4 to the callee; any other state returns
//! the first argument unchanged), but what the states
//! select is not established, so the entry keeps its fn_
//! name.

#![no_std]

extern "C" {
    fn ext_0826774c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08267818(_: u32, _: u32, _: u32, _: u32, _: u32, _: u32) -> u32;
}

/// State block base.
const STATE: u32 = 0x14240558;
/// Word offsets within the state block.
const WORD_OFF_4: u32 = 4;
const WORD_OFF_8: u32 = 8;
const WORD_OFF_12: u32 = 12;
const WORD_OFF_16: u32 = 16;

/// Volatile word read at a raw address (the state block
/// is raw memory at a fixed address).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

#[no_mangle]
pub extern "C" fn fn_08267e78(value: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    let state = read_u32(STATE);
    if state == 1 {
        // The three reads stay in the C's order; their
        // values are the tail callee's arguments.
        let word_at_8 = read_u32(STATE.wrapping_add(WORD_OFF_8));
        let word_at_12 = read_u32(STATE.wrapping_add(WORD_OFF_12));
        let word_at_4 = read_u32(STATE.wrapping_add(WORD_OFF_4));
        return unsafe { ext_0826774c(0x0832A20D, word_at_4, word_at_8, word_at_12) };
    }
    if state != 2 && state != 3 {
        return value;
    }
    let word_at_12 = read_u32(STATE.wrapping_add(WORD_OFF_12));
    let word_at_8 = read_u32(STATE.wrapping_add(WORD_OFF_8));
    let word_at_4 = read_u32(STATE.wrapping_add(WORD_OFF_4));
    let word_at_16 = read_u32(STATE.wrapping_add(WORD_OFF_16));
    unsafe { ext_08267818(0, word_at_16, 3, word_at_4, word_at_8, word_at_12) }
}

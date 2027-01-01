//! S865 stock function at 0x081ec070 — Rust port (Task IR5)
//! of the Task IJ readability rewrite in
//! `src/app/081e/app_fn_081ec070.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV4 (scoped volatile
//! helpers with named offsets, FFI calls in their own
//! scoped blocks, the indirect call in its own scoped
//! block, control flow in safe code).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a dispatch: the record fetched by the first callee
//! carries a handler word at +24; when present the
//! handler is called indirectly with itself as the fourth
//! argument, otherwise a fallback callee runs, and the
//! record's counters at +56/+60 (and +52 when the result
//! is below the third argument) are updated with the
//! outcome), but what the record or the handlers are is
//! not established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081ebc0c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081ebeb8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// The record's field offsets: the handler word and
// the three counters.
const HANDLER_OFF_24: u32 = 24;
const COUNTER_OFF_52: u32 = 52;
const COUNTER_OFF_56: u32 = 56;
const COUNTER_OFF_60: u32 = 60;

/// Volatile word read at a raw address (the fetched
/// record, read through the C's volatile discipline).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile word store at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn fn_081ec070(key_word: u32, fwd1: u32, limit: u32, fwd3: u32) -> u32 {
    // FFI call: the unsafe boundary.
    let record = unsafe { ext_081ebeb8(key_word & 0xFF, fwd1, limit, fwd3) };
    let result;
    if record != 0 {
        let handler_word = read_u32(record.wrapping_add(HANDLER_OFF_24));
        if handler_word != 0 {
            // Indirect call through the record's handler
            // word: the handler address is data, exactly
            // as in the C, and the call is its own scoped
            // block.
            result = unsafe {
                let handler: extern "C" fn(u32, u32, u32, u32) -> u32 =
                    core::mem::transmute(handler_word);
                handler(key_word, fwd1, limit, handler_word)
            };
        } else {
            result = unsafe { ext_081ebc0c(key_word, fwd1, limit, handler_word) };
        }
    } else {
        // OZ P1-L8 fix (ASM-AUDIT-P1K7 §2): stock makes
        // this call by BL and returns its result; the
        // port's tail expression compiled to a sibling
        // call, so the real 0x81ebc0c body ran with the
        // entry SP. Bind the result and take a volatile
        // post-call reload of a local anchor (P1-H form)
        // so the frame stays live across the call.
        let anchor = key_word;
        result = unsafe { ext_081ebc0c(key_word, fwd1, limit, fwd3) };
        let _ = read_u32((&anchor as *const u32) as u32);
    }
    if record == 0 {
        return result;
    }
    let counter56 = read_u32(record.wrapping_add(COUNTER_OFF_56));
    write_u32(record.wrapping_add(COUNTER_OFF_56), counter56.wrapping_add(1));
    let counter60 = read_u32(record.wrapping_add(COUNTER_OFF_60));
    write_u32(record.wrapping_add(COUNTER_OFF_60), counter60.wrapping_add(result));
    if result < limit {
        let counter52 = read_u32(record.wrapping_add(COUNTER_OFF_52));
        write_u32(record.wrapping_add(COUNTER_OFF_52), counter52.wrapping_add(1));
    }
    result
}

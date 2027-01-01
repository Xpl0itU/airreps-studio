//! S865 stock function at 0x082867b0 — Rust port (Task IR5)
//! of the Task IJ3 readability rewrite in
//! `src/app/0828/app_fn_082867b0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).
//!
//! Understanding: partial — the mechanics are fully traced
//! (an assert-style sequence over the object at the first
//! argument: null and empty-field cases raise log calls
//! but execution continues into the reads, exactly as the
//! C renders it; a lookup result then feeds a final call
//! whose middle arguments are the object twice unless the
//! lookup returned zero, in which case a log call ran and
//! its message pair is forwarded instead; the first
//! argument is returned on every path), but what the
//! object or the assertions protect is not established, so
//! the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081fc310(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fc7fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08281eba(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08281ef2(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08286768(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Offset of the tested field in the object.
const FIELD_WORD_OFF: u32 = 16;
/// Offset added to the field for the lookup callee.
const LOOKUP_OFF_0X2C: u32 = 0x2C;

/// Volatile word read at a raw address (the caller
/// object is raw memory; the null case is read through,
/// as in the C).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

#[no_mangle]
pub extern "C" fn fn_082867b0(object: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    if object == 0 {
        unsafe { ext_081fc7fc(0, 0x060E10F6u32.wrapping_add(0x51), 0x060E10F6, 0xF3) };
    }
    let field = read_u32(object.wrapping_add(FIELD_WORD_OFF));
    if field == 0 {
        unsafe { ext_081fc7fc(0, 0x060E1161u32.wrapping_add(0x51), 0x060E1161, 0xF5) };
    }
    unsafe { ext_081fc310(0x0830F7BF, 0x06039ED9, 2, object) };
    let lookup = unsafe { ext_08281ef2(field.wrapping_add(LOOKUP_OFF_0X2C), 0x08281EE9, object, object) };
    let mut mid2 = object;
    let mut mid3 = object;
    if lookup == 0 {
        unsafe { ext_081fc7fc(lookup, 0x060E11CCu32.wrapping_add(0x51), 0x060E11CC, 0xFC) };
        mid2 = 0x060E11CC;
        mid3 = 0xFC;
    }
    unsafe { ext_08281eba(lookup, 0, mid2, mid3) };
    // P1-L5A: stock exits by tail call to 0x8286768 with
    // r0 = object (the target reads r0 only).
    unsafe { ext_08286768(object, 0, mid2, mid3) }
}

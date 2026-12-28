//! S865 stock function at 0x082a13e4 — Rust port (Task IR4)
//! of the Task IJ readability rewrite in
//! `src/app/082a/app_fn_082a13e4.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV4 (scoped volatile
//! helpers, the probe keys as an array iteration, FFI
//! calls in their own scoped blocks, control flow in
//! safe code).
//!
//! Understanding: full (mechanics) — resolves a
//! record: the header halfword at the first argument
//! gives a pointer p into the record, the byte at
//! p - 3 keys a lookup whose result v anchors the
//! follow-up calls at v + 0x2B0. A probe callee is
//! tried with keys 0x21, 0x17, 0x31 in order until
//! one returns nonzero; if none does, the fallback
//! callee runs. When a probe succeeds, the byte at
//! v + 46 selects between the submit callee and the
//! fallback. Returns zero on every path.

#![no_std]

extern "C" {
    fn ext_082d0ab0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d0d90(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d2fdc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The anchor offset applied to the lookup result.
const ANCHOR_OFF: u32 = 0x2B0;
/// The selecting byte is at result + 46.
const FLAG_OFF_46: u32 = 46;
/// The probe keys, tried in order.
const PROBE_KEYS: [u32; 3] = [0x21, 0x17, 0x31];

/// Volatile halfword read at a raw address (the
/// caller-supplied record's header, read through the
/// C's volatile discipline).
#[inline(always)]
fn read_u16(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

/// Volatile byte read at a raw address.
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

#[no_mangle]
pub extern "C" fn lookup_with_fallbacks__082a13e4(record: u32, fwd1: u32, fwd2: u32, _unused3: u32) -> u32 {
    let header = read_u16(record);
    let rec = record.wrapping_add(header);
    let key = read_u8(rec.wrapping_sub(3));
    // FFI calls: each is its own scoped block.
    let found = unsafe { ext_082d0ab0(key, fwd1, fwd2, rec) };
    let anchor = found.wrapping_add(ANCHOR_OFF);
    let mut probe = 0u32;
    for &probe_key in PROBE_KEYS.iter() {
        probe = unsafe { ext_082d2fdc(probe_key, anchor, fwd2, rec) };
        if probe != 0 {
            break;
        }
    }
    if probe == 0 {
        unsafe { ext_08309150(record, anchor, fwd2, rec) };
        return 0;
    }
    let flag = read_u8(found.wrapping_add(FLAG_OFF_46));
    if flag != 0 {
        unsafe { ext_082d0d90(found, 0, record, flag) };
    } else {
        unsafe { ext_08309150(record, anchor, fwd2, flag) };
    }
    0
}

//! S865 stock function at 0x0835ea44 — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/0835/timestamp_pair_difference__0835ea44.c`
//! (entry renamed by Task IS). Behaviour transcribed
//! statement by statement; proof is the fw-opt
//! adjudication of this source through fw_opt_driver_rs.py
//! (see RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV3 (scoped volatile
//! helpers, the arithmetic in safe code).
//!
//! Understanding: full (mechanics) — computes the
//! difference of two timestamp-like pairs (a masked
//! word and a halfword at +4): the halfword delta is
//! normalised into a 0x9C4 modulus, its quotient folds
//! into the word delta, and the resulting pair is
//! written to the output argument. Returns the word
//! mask 0x0FFFFFFC.

#![no_std]

/// The halfword of each pair is at +4.
const HALF_OFF_4: u32 = 4;

/// Volatile halfword read at a raw address (the pairs
/// are caller buffers of unprovable extent).
#[inline(always)]
fn read_u16(addr: u32) -> u16 {
    unsafe { core::ptr::read_volatile(addr as *const u16) }
}

/// Volatile word read at a raw address.
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile word store at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

/// Volatile halfword store at a raw address.
#[inline(always)]
fn write_u16(addr: u32, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
}

#[no_mangle]
pub extern "C" fn timestamp_pair_difference__0835ea44(pair_a: u32, pair_b: u32, out_pair: u32, _a3: u32) -> u32 {
    // Access order as in the C: both halfwords first,
    // then both words.
    let dh = (read_u16(pair_a + HALF_OFF_4) as u32)
        .wrapping_sub(read_u16(pair_b + HALF_OFF_4) as u32);
    let w0 = read_u32(pair_a) & 0x0FFFFFFC;
    let w1 = read_u32(pair_b) & 0x0FFFFFFC;
    let dw = w0.wrapping_sub(w1);
    let t = dh.wrapping_add(0x9C4) & 0xFFFF;
    let v = dw.wrapping_sub(4).wrapping_add(t / 0x271);
    write_u32(out_pair, v & !0xF0000000);
    write_u16(out_pair + HALF_OFF_4, (t % 0x9C4) as u16);
    0x0FFFFFFC
}

//! S865 stock function at 0x082a0c48 — Rust port (Task IR3),
//! refactored under Task IV to the human-written bar.
//! Original: the readability rewrite in
//! `src/app/082a/app_fn_082a0c48.c`. Rewritten to idiom
//! standard v2 under Task IV4 (scoped volatile helpers,
//! FFI calls in their own scoped blocks, control flow
//! in safe code).
//!
//! What it does (traced from the body): reads the gate
//! byte at record + 4 and passes it (kind 3) to the first
//! helper; scales `scaled` by the C's signed
//! (0x271 * scaled) / 1000 and passes both results to the
//! second helper with record + 0x84; returns 1 when the
//! word at record + 132 is non-zero, else 0.

#![no_std]

extern "C" {
    fn ext_082d189e(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d18d0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The gate byte is at record + 4.
const GATE_OFF_4: u32 = 4;
/// The flag word is at record + 132 (0x84).
const WORD_OFF_132: u32 = 132;

/// Volatile byte read at a raw address (the caller's
/// record, read through the C's volatile discipline).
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
pub extern "C" fn fn_082a0c48(record: u32, scaled: u32, ctx2: u32, ctx3: u32) -> u32 {
    let gate = read_u8(record.wrapping_add(GATE_OFF_4));
    // FFI calls: each is its own scoped block.
    let first = unsafe { ext_082d189e(gate, 3, ctx2, ctx3) };
    // The C's signed (0x271 * scaled) / 1000; the divisor
    // is the constant 1000, so no Rust division panic
    // path is reachable.
    let quotient = ((0x271u32.wrapping_mul(scaled) as i32) / 1000) as u32;
    unsafe { ext_082d18d0(first, quotient, record.wrapping_add(WORD_OFF_132), 1000) };
    let flag_word = read_u32(record.wrapping_add(WORD_OFF_132));
    if flag_word != 0 {
        1
    } else {
        0
    }
}

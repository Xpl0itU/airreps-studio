//! S865 stock function at 0x082afe70 — Rust port (Task IR3),
//! refactored under Task IV to the human-written bar.
//! Original: the Task IJ readability rewrite in
//! `src/app/082a/app_fn_082afe70.c`. Rewritten to idiom
//! standard v2 under Task IV3 (scoped volatile helpers,
//! the shift walk in safe code).
//!
//! What it does (traced from the body): shifts the
//! caller's word range at `base` (byte_len bytes) left by
//! `shift` bits in place, carrying the overflow bits of
//! each word into the next; a trailing partial word
//! (byte_len & 3 bytes) is merged under a byte mask so
//! only its low bytes take the shifted value. Returns
//! `base`.

#![no_std]

// The C keeps the render's & 0xFF count masks verbatim:
// an ARM register-count shift by 32 or more yields 0,
// which is what these helpers state.
#[inline(always)]
fn lsl_ff(v: u32, n: u32) -> u32 {
    let n = n & 0xFF;
    if n >= 32 {
        0
    } else {
        v << n
    }
}

#[inline(always)]
fn lsr_ff(v: u32, n: u32) -> u32 {
    let n = n & 0xFF;
    if n >= 32 {
        0
    } else {
        v >> n
    }
}

/// Volatile word read at a raw address (the caller's
/// word range is a raw address of unprovable extent,
/// walked by cursor, never a slice).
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
pub extern "C" fn shift_words_left__082afe70(base: u32, byte_len: u32, shift: u32, _unused3: u32) -> u32 {
    let word_count = byte_len >> 2;
    let end = base.wrapping_add(word_count << 2);
    let mut carry: u32 = 0;
    let mut used: u32 = 0;
    let mut cursor = base;
    while cursor != end {
        let word = read_u32(cursor);
        write_u32(cursor, lsl_ff(word, shift) | carry);
        used = carry;
        carry = lsr_ff(word, 0x20u32.wrapping_sub(shift));
        cursor = cursor.wrapping_add(4);
    }
    let rem = byte_len & 3;
    if rem != 0 {
        let m = 1u32 << ((rem << 3) & 0xFF);
        let idx = ((word_count << 16) as i32) >> 16;
        let addr = base.wrapping_add((idx as u32) << 2);
        let word = read_u32(addr);
        let lo = m.wrapping_sub(1);
        write_u32(addr, (lsl_ff(word, shift) & lo) | (0u32.wrapping_sub(m) & word) | (used & lo));
    }
    base
}

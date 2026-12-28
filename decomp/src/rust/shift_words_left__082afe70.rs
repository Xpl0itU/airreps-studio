//! S865 stock function at 0x082afe70 — Rust port (Task IR3),
//! refactored under Task IV to the human-written bar.
//! Original: the Task IJ readability rewrite in
//! `src/app/082a/app_fn_082afe70.c`.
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

#[no_mangle]
pub extern "C" fn shift_words_left__082afe70(base: u32, byte_len: u32, shift: u32, _unused3: u32) -> u32 {
    // Volatile accesses over the caller's word range:
    // the unsafe boundary.
    unsafe {
        let word_count = byte_len >> 2;
        let end = base.wrapping_add(word_count << 2);
        let mut carry: u32 = 0;
        let mut used: u32 = 0;
        let mut cursor = base;
        while cursor != end {
            let word = core::ptr::read_volatile(cursor as *const u32);
            core::ptr::write_volatile(
                cursor as *mut u32,
                lsl_ff(word, shift) | carry,
            );
            used = carry;
            carry = lsr_ff(word, 0x20u32.wrapping_sub(shift));
            cursor = cursor.wrapping_add(4);
        }
        let rem = byte_len & 3;
        if rem != 0 {
            let m = 1u32 << ((rem << 3) & 0xFF);
            let idx = ((word_count << 16) as i32) >> 16;
            let addr = base.wrapping_add((idx as u32) << 2);
            let word = core::ptr::read_volatile(addr as *const u32);
            let lo = m.wrapping_sub(1);
            core::ptr::write_volatile(
                addr as *mut u32,
                (lsl_ff(word, shift) & lo) | (0u32.wrapping_sub(m) & word) | (used & lo),
            );
        }
        base
    }
}

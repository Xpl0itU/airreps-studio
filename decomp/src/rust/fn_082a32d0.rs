//! S865 stock function at 0x082a32d0 — Rust port (Task
//! IR9) of the Task IJ3 readability rewrite in
//! `src/app/082a/app_fn_082a32d0.c`. Written to the Task
//! IX idiom standard v2: all memory access through the
//! shared JD volatile helpers, the render's lsl32
//! helper taken from the shared module's arm_lsl (the
//! same body — the C's helper spells out the sh_lsl
//! semantics the shared helper documents), control
//! flow in safe code. The sign-extension steps are the
//! render's own. Proof is the fw-opt adjudication of
//! this source through fw_opt_driver_rs.py (see
//! RESULTS-IR9 / adjudication-ir9.json).
//!
//! Understanding: partial — the mechanics are traced
//! (two bits of a bit array in the fixed block at
//! 0x142422A4, indexed from the second argument, are
//! tested — the first at bit position (2*a1 mod 8's
//! even positions) of the byte at +112 + a1/4, the
//! second, unless a1 is 0x27, through the render's
//! negated-count shift — and a byte at the first
//! argument is stored: 0 when either tested bit is
//! set, 0x14 when neither is; the first argument is
//! returned), but the record's meaning is not
//! established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{arm_lsl, read_byte, write_byte};

const BLOCK: u32 = 0x142422A4;

/// Sign-extend the low byte of `x`, the render's
/// `(int32_t)(x << 24) >> 24` step.
#[inline(always)]
fn sign_extend_byte(x: u32) -> u32 {
    ((x << 24) as i32 >> 24) as u32
}

#[no_mangle]
pub extern "C" fn fn_082a32d0(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    let t = a1 << 1;
    let idx = BLOCK + (a1 >> 2);
    let mask = 1u32 << ((t & 6) & 0xFF);
    let b = read_byte(idx + 112);
    let mut acc = sign_extend_byte(b & mask);
    if a1 != 0x27 {
        let t2 = t.wrapping_add(1);
        let neg = 0u32.wrapping_sub(t2);
        let idx2 = BLOCK + (t2 >> 3);
        let mut cnt = t2 & 7;
        if (neg as i32) >= 0 {
            cnt = 0u32.wrapping_sub(neg & 7);
        }
        let mask2 = arm_lsl(1, cnt);
        let b2 = read_byte(idx2 + 112);
        acc = sign_extend_byte(acc | (b2 & mask2));
    }
    write_byte(a0, if acc != 0 { 0 } else { 0x14 });
    a0
}

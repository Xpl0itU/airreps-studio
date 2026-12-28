//! S865 stock function at 0x082edcaa — Rust port (Task IR7)
//! of the Task IJ2 readability rewrite in
//! `src/app/082e/app_fn_082edcaa.c`. Written to the Task
//! IX idiom standard v2: the C's sh_lsl/sh_asr helpers
//! become the private value-only helpers below — their
//! `_shc` carry side channel is written by every call
//! in the C but read nowhere in this record, so it is
//! not modelled; the ARM register-shift value semantics
//! (count masked to 8 bits, 0 yields the value, 1..31
//! shifts, 32 and above yields 0 for lsl and the sign
//! for asr) are reproduced exactly, per the IR2
//! precedent. Each FFI call in its own unsafe block,
//! control flow in safe code. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR7 /
//! adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! fixed-point pipeline over the two callee results:
//! both arguments are shifted by counts derived from
//! the opposite result, sign-extended from 16 bits,
//! multiplied by the constant (int16)0xF5DB with a
//! 0x4000 rounding offset, corrected by an arithmetic
//! shift and the constant 0x1EFC, multiplied by the
//! sign-extended halves, and combined under the
//! result difference shifted left 11 with rounding
//! arithmetic shifts), but the pipeline's purpose is
//! not established, so the entry keeps its fn_ name.

#![no_std]

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_082eb394(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The C's sh_lsl value semantics (its `_shc` carry
/// output is never read in this record and is not
/// modelled): count masked to 8 bits; 0 yields the
/// value, 1..31 shifts, 32 and above yields 0.
#[inline(always)]
fn arm_lsl(v: u32, n: u32) -> u32 {
    let n = n & 0xFF;
    if n == 0 {
        v
    } else if n < 32 {
        v << n
    } else {
        0
    }
}

/// The C's sh_asr value semantics (same `_shc` note):
/// count masked to 8 bits; 0 yields the value, 1..31
/// arithmetic-shifts, 32 and above yields the sign.
#[inline(always)]
fn arm_asr(v: u32, n: u32) -> u32 {
    let n = n & 0xFF;
    if n == 0 {
        v
    } else if n < 32 {
        ((v as i32) >> n) as u32
    } else {
        ((v as i32) >> 31) as u32
    }
}

#[no_mangle]
pub extern "C" fn fn_082edcaa(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let x = unsafe { ext_082eb394(a1, a1, a2, a3) };
    let y = unsafe { ext_082eb394(a0, a1, a2, a3) };
    let s1 = arm_lsl(a1, 0x0F_u32.wrapping_sub(x));
    let s2 = arm_lsl(a0, 0x0F_u32.wrapping_sub(y));
    let sx = ((s2 << 16) as i32) >> 16;
    let t2 = (((s2 & 0xFFFF) as i16 as i32) * -2597 + 0x4000) as u32;
    let sy = ((s1 << 16) as i32) >> 16;
    let t1 = (((s1 & 0xFFFF) as i16 as i32) * -2597 + 0x4000) as u32;
    let u2 = (0x1EFC + arm_asr(t2, 15)) & 0xFFFF;
    let u1 = (0x1EFC + arm_asr(t1, 15)) & 0xFFFF;
    let p2 = (sx * (u2 as i32)) as u32;
    let p1 = (sy * (u1 as i32)) as u32;
    let d = y.wrapping_sub(x);
    let left = (d << 0x0B) + arm_asr(p2 + 0x4000, 15);
    left - arm_asr(p1 + 0x4000, 15)
}

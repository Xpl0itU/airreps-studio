//! S865 stock function at 0x082ec2de — Rust port (Task IR),
//! refactored under Task IV batch 2 to idiom standard v2
//! (docs/rust-idiom-standard.md). Original: the Task IJ3
//! readability rewrite in `src/app/082e/app_fn_082ec2de.c`.
//!
//! What it does (traced from the body): a fixed-point
//! normalise/approximate/denormalise computation. A zero
//! input returns 0 and an input at or above 0x40000000
//! returns 0x7FFF. A callee's result minus 1 yields a field
//! (its bits 16.. shifted down arithmetic by 17) and a
//! scale (field − 7); the input is shifted by twice the
//! scale (left when the scale is non-positive, arithmetic
//! right otherwise, with ARM register-shift semantics for
//! the counts — see the helpers). The centred sample
//! (shifted − 0x8000, sign-extended from 16 bits) feeds a
//! short polynomial in fixed point (coefficients 0xFD68,
//! 0x6A3, 0xBC3, 0x2D29, 0x5A87 with >>15 renormalisation),
//! and the result is shifted back by the inverse scale
//! (left by field − 0xE when 7 − scale is non-positive,
//! arithmetic right otherwise) and returned. Arguments
//! 1..3 are forwarded to the callee only.

#![no_std]

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_082eb394(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// ARM register-shift semantics for byte shift amounts
// (the C's `<< (sh & 0xFF)` / `>> (sh & 0xFF)` on this
// target): a count of 32 or more yields 0 for logical
// shifts and full sign-fill for arithmetic shifts.
// Rust's shift operators mask the count to 5 bits
// instead, so the C's counts are reproduced explicitly.
#[inline(always)]
fn lsl32(x: u32, sh: u32) -> u32 {
    let s = sh & 0xFF;
    if s >= 32 { 0 } else { x << s }
}

#[inline(always)]
fn asr32(x: u32, sh: u32) -> u32 {
    let s = sh & 0xFF;
    if s >= 32 {
        if (x as i32) < 0 { 0xFFFF_FFFF } else { 0 }
    } else {
        ((x as i32) >> s) as u32
    }
}

#[no_mangle]
pub extern "C" fn fn_082ec2de(value: u32, word1: u32, word2: u32, word3: u32) -> u32 {
    if value == 0 {
        return 0;
    }
    if (value as i32) >= 0x40000000 {
        return 0x7FFF;
    }
    // The single FFI call in its own scoped block; all
    // arithmetic below is the C's wrapping fixed-point
    // sequence, constant by constant, in safe code.
    let biased = unsafe { ext_082eb394(value, word1, word2, word3) }.wrapping_sub(1);
    let field = (((biased << 16) as i32) >> 17) as u32;
    let scale = (field as i32).wrapping_sub(7);
    let mut scaled = value;
    if scale <= 0 {
        let shift = (scale as u32).wrapping_mul(0xFFFFFFFE);
        scaled = lsl32(scaled, shift);
    } else {
        let shift = ((scale << 1) as u32) & 0xFF;
        scaled = asr32(scaled, shift);
    }
    let centered = scaled.wrapping_sub(0x8000);
    let sample = ((centered << 16) as i32) >> 16;
    let product = sample.wrapping_mul((0xFD68u32 as i16) as i32);
    let coeff = (((product >> 15).wrapping_add(0x6A3)) & 0xFFFF) as u32;
    let mut acc = (sample as u32).wrapping_mul(coeff);
    acc = ((acc as i32) >> 15) as u32;
    acc = acc.wrapping_sub(0xBC3);
    acc = ((acc as i16 as i32).wrapping_mul(sample as i16 as i32)) as u32;
    acc = 0x2D29u32.wrapping_add(((acc as i32) >> 15) as u32);
    acc &= 0xFFFF;
    acc = (sample as u32).wrapping_mul(acc);
    let rounded = 0x5A87u32.wrapping_add(((acc as i32) >> 15) as u32);
    let mut out = (((rounded << 16) as i32) >> 16) as u32;
    let inv_scale = 7i32.wrapping_sub(scale);
    if inv_scale <= 0 {
        out = lsl32(out, field.wrapping_sub(0xE));
    } else {
        out = asr32(out, inv_scale as u32);
    }
    out
}

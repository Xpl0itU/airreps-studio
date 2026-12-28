//! S865 stock function at 0x082ec2de — Rust port (Task IR)
//! of the Task IJ3 readability rewrite in
//! `src/app/082e/app_fn_082ec2de.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR / adjudication-ir.json).

#![no_std]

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
pub extern "C" fn fn_082ec2de(value: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI call: the chain binds the ext_ name to the
    // stock callee. All arithmetic is the C's wrapping
    // fixed-point sequence, constant by constant.
    unsafe {
        if value == 0 {
            return 0;
        }
        if (value as i32) >= 0x40000000 {
            return 0x7FFF;
        }
        let t = ext_082eb394(value, a1, a2, a3).wrapping_sub(1);
        let e = (((t << 16) as i32) >> 17) as u32;
        let s = (e as i32).wrapping_sub(7);
        let mut x = value;
        if s <= 0 {
            let sh = (s as u32).wrapping_mul(0xFFFFFFFE);
            x = lsl32(x, sh);
        } else {
            let sh = ((s << 1) as u32) & 0xFF;
            x = asr32(x, sh);
        }
        let u = x.wrapping_sub(0x8000);
        let sx = ((u << 16) as i32) >> 16;
        let p1 = sx.wrapping_mul((0xFD68u32 as i16) as i32);
        let m1 = (((p1 >> 15).wrapping_add(0x6A3)) & 0xFFFF) as u32;
        let mut v = (sx as u32).wrapping_mul(m1);
        v = ((v as i32) >> 15) as u32;
        v = v.wrapping_sub(0xBC3);
        v = ((v as i16 as i32).wrapping_mul(sx as i16 as i32)) as u32;
        v = 0x2D29u32.wrapping_add(((v as i32) >> 15) as u32);
        v &= 0xFFFF;
        v = (sx as u32).wrapping_mul(v);
        let hi = 0x5A87u32.wrapping_add(((v as i32) >> 15) as u32);
        let mut y = (((hi << 16) as i32) >> 16) as u32;
        let s2 = 7i32.wrapping_sub(s);
        if s2 <= 0 {
            y = lsl32(y, e.wrapping_sub(0xE));
        } else {
            y = asr32(y, s2 as u32);
        }
        y
    }
}

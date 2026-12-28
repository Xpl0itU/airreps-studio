//! S865 stock function at 0x082edba0 — Rust port (Task IR3)
//! of the Task IJ4 readability rewrite in
//! `src/app/082e/app_fn_082edba0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_082ec2de(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082ec3ac(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082ed67c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082ed6ae(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// One arm of the C's fixed-point computation, with the
// two reduced values in (big, small) roles: the C's two
// arms are the same computation with x and y swapped.
// The signed shifts are the C's own (int32_t) casts.
#[inline(always)]
fn arm(big: i32, small: i32, a1: u32, a3: u32) -> u32 {
    unsafe {
        let t1 = ext_082ec3ac(big as u32, a1, a3, a3);
        let t2 = ext_082ec3ac(big as u32, a1, a3, a3);
        let mut s = (small as u32) << 0x0F;
        let lo = t2 & 0xFFFF;
        let s1 = ((small >> 1) as u32) as u32;
        let prod1 = s1.wrapping_mul(((t1 as i32) >> 0x10) as u32);
        let prod2 = lo.wrapping_mul(s1);
        let t3 = ext_082ec3ac(big as u32, a1, a3, a3);
        s &= 0xFFFF;
        let prod3 = s.wrapping_mul(((t3 as i32) >> 0x10) as u32);
        let acc = (((prod2 as i32) >> 0x0F) as u32)
            .wrapping_add(prod1 << 1)
            .wrapping_add(((prod3 as i32) >> 15) as u32);
        let cl = if (acc as i32) <= 0x7FFF { acc } else { 0x7FFF };
        ext_082ed67c(((cl as i16) as i32) as u32, a1, a3, a3)
    }
}

#[no_mangle]
pub extern "C" fn fn_082edba0(a0: u32, a1: u32, _a2: u32, a3: u32) -> u32 {
    // FFI calls are the unsafe boundary; the body is the
    // C's fixed-point arithmetic with no memory access.
    unsafe {
        let x0 = ext_082ed6ae(a0, a0, a3, a3);
        let y0 = ext_082ed6ae(a1, a1, a3, a3);
        let x = (ext_082ec2de(x0.wrapping_add(1), a1, a3, a3) as i16) as i32;
        let y = (ext_082ec2de(y0.wrapping_add(1), a1, a3, a3) as i16) as i32;
        let out: i32;
        if x > y {
            let w = arm(x, y, a1, a3);
            out = (((w << 15) as i32) >> 16) as i32;
        } else {
            let w = arm(y, x, a1, a3);
            out = (0x6488u32.wrapping_sub(((w as i32) >> 1) as u32)) as i16 as i32;
        }
        let res = (out as i16 as i32) * (0x517Du32 as i16 as i32);
        (res >> 0x0F) as u32
    }
}

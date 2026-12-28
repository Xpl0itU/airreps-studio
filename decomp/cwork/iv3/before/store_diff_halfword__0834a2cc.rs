//! S865 stock function at 0x0834a2cc — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/0834/app_fn_0834a2cc.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Understanding: full (mechanics) — takes the lookup
//! callee's result minus the base argument; when the
//! difference carries bits in 0x0FFF0000 it stores the
//! halfword 1 at the output struct + 4, otherwise it
//! stores the difference scaled by 1/4 and masked to
//! 14 bits, sign-corrected against the third argument,
//! as a halfword. The callee's result is returned
//! either way.

#![no_std]

extern "C" {
    fn ext_0834ae68(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Sign-extend the low 16 bits, the C's (x << 16) >> 16.
#[inline(always)]
fn sext16(x: u32) -> i32 {
    ((x << 16) as i32) >> 16
}

#[no_mangle]
pub extern "C" fn store_diff_halfword__0834a2cc(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI call and the volatile halfword store into
    // the caller-supplied struct: the unsafe boundary.
    unsafe {
        let value = ext_0834ae68(a3, a1, a2, a3);
        let diff = value.wrapping_sub(a1);
        let out = (a0 as *mut u8).add(4) as *mut u16;
        if (0x0FFF0000 & diff) != 0 {
            core::ptr::write_volatile(out, 1);
            return value;
        }
        let q = (diff >> 2) & 0x3FFF;
        let mut s = sext16(q.wrapping_sub(a2));
        if s >= 0 {
            s = sext16(q);
        }
        core::ptr::write_volatile(out, s as u16);
        value
    }
}

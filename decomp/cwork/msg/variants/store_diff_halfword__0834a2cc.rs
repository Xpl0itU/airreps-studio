//! S865 stock function at 0x0834a2cc — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/0834/app_fn_0834a2cc.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV3 (scoped volatile
//! helpers, control flow in safe code).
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

/// The stored halfword lives at output + 4.
const OUT_HALF_4: u32 = 4;

/// Sign-extend the low 16 bits, the C's (x << 16) >> 16.
#[inline(always)]
fn sext16(x: u32) -> i32 {
    ((x << 16) as i32) >> 16
}

/// Volatile halfword store at a raw address (the
/// caller-supplied output struct is a raw address of
/// unprovable extent).
#[inline(always)]
fn write_u16(addr: u32, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
}

#[no_mangle]
pub extern "C" fn store_diff_halfword__0834a2cc(out: u32, base: u32, sign_ref: u32, ctx: u32) -> u32 {
    let value = unsafe { ext_0834ae68(ctx, base, sign_ref, ctx) };
    let diff = value.wrapping_sub(base);
    let slot = out.wrapping_add(OUT_HALF_4);
    // MS-G restatement: one write site, the stored value
    // computed per branch (same value in each case).
    let stored: u16 = if (0x0FFF0000 & diff) != 0 {
        1
    } else {
        let q = (diff >> 2) & 0x3FFF;
        let mut s = sext16(q.wrapping_sub(sign_ref));
        if s >= 0 {
            s = sext16(q);
        }
        s as u16
    };
    write_u16(slot, stored);
    value
}

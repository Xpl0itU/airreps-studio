//! S865 stock function at 0x081cced4 — Rust port (Task
//! NV-C) of the gen_band sim render in
//! `src/app/081c/app_fn_081cced4.c`, transliterated
//! statement by statement to the Task IX idiom
//! standard v2: the 2048-byte frame is a MaybeUninit
//! buffer whose first 1024 bytes are zeroed by the
//! chain-honest volatile loop, register and flag
//! locals are plain locals, the render's shift helper
//! is a local #[inline(always)] function carrying the
//! render's carry cell (the render's one plain
//! register shift goes through it too — it models the
//! compiled C's ARM shift semantics exactly), frame
//! and volatile access go through the shared JD
//! helpers, each FFI call in its own unsafe block.
//! Proof is the fw-opt adjudication of this source
//! through fw_opt_driver_rs.py (see RESULTS-NVC /
//! adjudication-nvc.json).
//!
//! Understanding: partial — the render maps the first
//! argument through callees 0x081cd37e and 0x081ccebc;
//! a zero from the second or a mapped value above 3
//! returns 0xFFFFFFFE. Otherwise it indexes a
//! 16-byte-stride table at 0x040244E8: a byte at the
//! entry equal to 1, or a nonzero byte at entry + 12,
//! returns 0xFFFFFFFD. Otherwise it calls 0x082665c0
//! and 0x0830a3e0, clears bit 16 of the device word
//! at 0xA2000000 + 0x130000 + (arg << 8), clears the
//! (1 << arg) bit in two words at 0xA2130C00, clears
//! bit 0 of the device word + 12, passes the word at
//! 0x14206D28 + (arg << 2) through 0x081e10ac, stores
//! 1 at the table entry + 12 and the call result as a
//! byte at 0x14209468 + arg, and returns 0. The entry
//! keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{
    read_byte, read_frame_word, read_word, write_byte_wide, write_frame_word, write_word,
};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081ccebc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081cd37e(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081e10ac(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0830a3e0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The render's sh_lsl helper, with its carry cell:
/// count masked to 8 bits; 0 yields the value with
/// carry -1, 1..31 shifts, 32 yields 0, above yields
/// 0 with carry 0.
#[inline(always)]
fn sh_lsl(v: u32, n: u32, shc: &mut i32) -> u32 {
    let n = n & 0xFF;
    if n == 0 {
        *shc = -1;
        return v;
    }
    if n < 32 {
        *shc = ((v >> (32 - n)) & 1) as i32;
        return v << n;
    }
    if n == 32 {
        *shc = (v & 1) as i32;
        return 0;
    }
    *shc = 0;
    0
}

#[no_mangle]
pub extern "C" fn fn_081cced4(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let mut r0 = a0;
    let mut r1 = a1;
    let mut r2 = a2;
    let mut r3 = a3;
    let mut r4: u32 = 0;
    let mut r5: u32 = 0;
    let mut r6: u32 = 0;
    let mut r7: u32 = 0;
    let mut r12: u32;
    let lr_: u32 = 0;
    let mut res: u32;
    let mut f_n: i32;
    let mut f_z: i32;
    let mut f_c: i32;
    let mut f_v: i32;
    let mut shc: i32 = 0;
    // The render's 2048-byte frame, first 1024 bytes
    // zeroed by the volatile loop: the unsafe boundary.
    let mut frame = core::mem::MaybeUninit::<[u8; 2048]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    // Epilogue shared by every exit (L081ccf50).
    macro_rules! epilogue {
        () => {{
            r3 = read_frame_word(bp, 1000);
            r4 = read_frame_word(bp, 1004);
            r5 = read_frame_word(bp, 1008);
            r6 = read_frame_word(bp, 1012);
            r7 = read_frame_word(bp, 1016);
            let _ = (r3, r4, r5, r6, r7);
            return r0;
        }};
    }
    write_frame_word(bp, 1000, r3);
    write_frame_word(bp, 1004, r4);
    write_frame_word(bp, 1008, r5);
    write_frame_word(bp, 1012, r6);
    write_frame_word(bp, 1016, r7);
    write_frame_word(bp, 1020, lr_);
    r6 = r0;
    r0 = unsafe { ext_081cd37e(r0, r1, r2, r3) };
    r5 = r0;
    r0 = r6;
    r0 = unsafe { ext_081ccebc(r0, r1, r2, r3) };
    // Subtract 0 with the render's flag computation.
    let d: i64 = (r0 as i64) - (0x00000000u32 as i64);
    res = d as u32;
    f_c = (d >= 0) as i32;
    f_v = ((((r0 ^ 0x00000000u32) & (r0 ^ res)) >> 31) & 1) as i32;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (res, f_n, f_c, f_v);
    if f_z != 0 {
        // L081ccf52
        r0 = !0x00000001u32;
        epilogue!();
    }
    // L081ccee8: subtract 3 from r5 with the render's
    // flag computation.
    let d: i64 = (r5 as i64) - (0x00000003u32 as i64);
    res = d as u32;
    f_c = (d >= 0) as i32;
    f_v = ((((r5 ^ 0x00000003u32) & (r5 ^ res)) >> 31) & 1) as i32;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (res, f_n, f_v);
    if f_c != 0 && f_z == 0 {
        // L081ccf52
        r0 = !0x00000001u32;
        epilogue!();
    }
    // L081cceec
    r3 = 0x040244E8;
    r2 = sh_lsl(r5, 0x00000004, &mut shc);
    res = r2;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    if shc >= 0 {
        f_c = shc;
    }
    let _ = f_c;
    r5 = r3.wrapping_add(sh_lsl(r5, 4, &mut shc));
    r3 = read_byte(r3.wrapping_add(r2));
    // Subtract 1 from r3 with the render's flag
    // computation.
    let d: i64 = (r3 as i64) - (0x00000001u32 as i64);
    res = d as u32;
    f_c = (d >= 0) as i32;
    f_v = ((((r3 ^ 0x00000001u32) & (r3 ^ res)) >> 31) & 1) as i32;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (res, f_n, f_c, f_v);
    if f_z != 0 {
        // L081ccf58
        r0 = !0x00000002u32;
        epilogue!();
    }
    // L081ccefa
    r4 = read_byte(r5.wrapping_add(12));
    if r4 != 0 {
        // L081ccf58
        r0 = !0x00000002u32;
        epilogue!();
    }
    // L081ccefe
    r2 = 0x00000010;
    res = r2;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (res, f_n, f_z);
    r1 = r4;
    r0 = r5;
    r0 = unsafe { ext_082665c0(r0, r1, r2, r3) };
    r0 = unsafe { ext_0830a3e0(r0, r1, r2, r3) };
    r3 = sh_lsl(r6, 0x00000008, &mut shc);
    res = r3;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    if shc >= 0 {
        f_c = shc;
    }
    let _ = (res, f_n, f_z, f_c);
    r3 = r3.wrapping_add(0xA2000000);
    r3 = r3.wrapping_add(0x00130000);
    r7 = 0x00000001;
    res = r7;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (res, f_n, f_z);
    r2 = read_word(r3);
    r2 &= !0x00010000u32;
    write_word(r3, r2);
    r2 = 0xA2130C00;
    r0 = read_word(r2.wrapping_add(4));
    r12 = sh_lsl(r7, r6, &mut shc);
    r0 &= !r12;
    write_word(r2.wrapping_add(4), r0);
    r1 = read_word(r2.wrapping_add(20));
    r1 &= !r12;
    write_word(r2.wrapping_add(20), r1);
    r2 = read_word(r3.wrapping_add(12));
    r2 &= !0x00000001u32;
    write_word(r3.wrapping_add(12), r2);
    r3 = 0x14206D28;
    r0 = read_word(r3.wrapping_add(r6 << 2));
    r0 = unsafe { ext_081e10ac(r0, r1, r2, r3) };
    r3 = 0x14209468;
    write_byte_wide(r5.wrapping_add(12), r7);
    write_byte_wide(r3.wrapping_add(r6), r0);
    r0 = r4;
    epilogue!();
}

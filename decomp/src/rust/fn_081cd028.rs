//! S865 stock function at 0x081cd028 — Rust port (Task
//! NV-C) of the gen_band sim render in
//! `src/app/081c/app_fn_081cd028.c`, transliterated
//! statement by statement to the Task IX idiom
//! standard v2: the 2048-byte frame is a MaybeUninit
//! buffer whose first 1024 bytes are zeroed by the
//! chain-honest volatile loop, register and flag
//! locals are plain locals, the render's shift helper
//! is a local #[inline(always)] function carrying the
//! render's carry cell, frame and volatile access go
//! through the shared JD helpers, each FFI call in
//! its own unsafe block. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-NVC /
//! adjudication-nvc.json).
//!
//! Understanding: partial — the render maps the first
//! argument through callees 0x081cd37e and 0x081ccebc;
//! a zero from the second or a mapped value above 3
//! returns 0xFFFFFFFE, and a table byte at
//! 0x040244E8 + (map << 4) equal to 1 or a zero byte
//! at the entry + 12 returns 0xFFFFFFFC. A second
//! argument above 0x07C1F07B returns 0xFFFFFFFF.
//! Otherwise it programs the device block at
//! 0xA2000000 + 0x130000 + (arg << 8): passes the
//! saved argument block to 0x08309fb0, clears fields,
//! calls 0x08308f70 on the second argument, spins on
//! device words at 0xA2130C00 + 36 and + 32 until the
//! (1 << arg) bit clears, sets block fields (plus bit
//! 0x100 when the third argument is nonzero), marks
//! the table entry byte 1, calls 0x0830a390 on the
//! saved second argument and returns 0. The entry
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
    fn ext_08308f70(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309fb0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0830a390(_: u32, _: u32, _: u32, _: u32) -> u32;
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
pub extern "C" fn fn_081cd028(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let mut r0 = a0;
    let mut r1 = a1;
    let mut r2 = a2;
    let mut r3 = a3;
    let mut r4: u32 = 0;
    let mut r5: u32 = 0;
    let mut r6: u32 = 0;
    let mut r7: u32 = 0;
    let mut r8: u32 = 0;
    let mut r9: u32 = 0;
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
    // Epilogue shared by every exit (L081cd0c8).
    macro_rules! epilogue {
        () => {{
            r4 = read_frame_word(bp, 996);
            r5 = read_frame_word(bp, 1000);
            r6 = read_frame_word(bp, 1004);
            r7 = read_frame_word(bp, 1008);
            r8 = read_frame_word(bp, 1012);
            r9 = read_frame_word(bp, 1016);
            let _ = (r4, r5, r6, r7, r8, r9);
            return r0;
        }};
    }
    write_frame_word(bp, 984, r0);
    write_frame_word(bp, 988, r1);
    write_frame_word(bp, 992, r2);
    write_frame_word(bp, 996, r4);
    write_frame_word(bp, 1000, r5);
    write_frame_word(bp, 1004, r6);
    write_frame_word(bp, 1008, r7);
    write_frame_word(bp, 1012, r8);
    write_frame_word(bp, 1016, r9);
    write_frame_word(bp, 1020, lr_);
    r6 = r0;
    r8 = r1;
    r7 = r2;
    r0 = unsafe { ext_081cd37e(r0, r1, r2, r3) };
    r4 = r0;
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
        // L081cd0ce
        r0 = !0x00000001u32;
        epilogue!();
    }
    // L081cd042: subtract 3 from r4 with the render's
    // flag computation.
    let d: i64 = (r4 as i64) - (0x00000003u32 as i64);
    res = d as u32;
    f_c = (d >= 0) as i32;
    f_v = ((((r4 ^ 0x00000003u32) & (r4 ^ res)) >> 31) & 1) as i32;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (res, f_n, f_v);
    if f_c != 0 && f_z == 0 {
        // L081cd0ce
        r0 = !0x00000001u32;
        epilogue!();
    }
    // L081cd046
    r5 = 0x040244E8;
    r9 = r4 << (0x00000004u32 & 0xFF);
    r4 = r5.wrapping_add(sh_lsl(r4, 4, &mut shc));
    r3 = read_byte(r5.wrapping_add(r9));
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
        // L081cd0d4
        r0 = !0x00000003u32;
        epilogue!();
    }
    // L081cd058
    r3 = read_byte(r4.wrapping_add(12));
    // Subtract 0 from r3 with the render's flag
    // computation.
    let d: i64 = (r3 as i64) - (0x00000000u32 as i64);
    res = d as u32;
    f_c = (d >= 0) as i32;
    f_v = ((((r3 ^ 0x00000000u32) & (r3 ^ res)) >> 31) & 1) as i32;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (res, f_n, f_c, f_v);
    if f_z != 0 {
        // L081cd0d4
        r0 = !0x00000003u32;
        epilogue!();
    }
    // L081cd05e: subtract 0x07C1F07B from r8 with the
    // render's flag computation.
    r3 = 0x07C1F07B;
    let d: i64 = (r8 as i64) - (r3 as i64);
    res = d as u32;
    f_c = (d >= 0) as i32;
    f_v = ((((r8 ^ r3) & (r8 ^ res)) >> 31) & 1) as i32;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (res, f_n, f_v);
    if f_c != 0 && f_z == 0 {
        // L081cd0da
        r0 = 0xFFFFFFFF;
        epilogue!();
    }
    // L081cd064
    r4 = sh_lsl(r6, 0x00000008, &mut shc);
    res = r4;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    if shc >= 0 {
        f_c = shc;
    }
    let _ = (res, f_n, f_z, f_c);
    r4 = r4.wrapping_add(0xA2000000);
    r4 = r4.wrapping_add(0x00130000);
    r0 = (bp as u32).wrapping_add(984).wrapping_add(0x00000004);
    r0 = unsafe { ext_08309fb0(r0, r1, r2, r3) };
    r2 = 0;
    res = r2;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (res, f_n, f_z);
    write_word(r4.wrapping_add(12), r2);
    r3 = read_byte(r4);
    r3 &= 0x000000FE;
    write_byte_wide(r4, r3);
    r0 = r8;
    write_word(r4.wrapping_add(8), r2);
    r0 = unsafe { ext_08308f70(r0, r1, r2, r3) };
    r3 = 0xA2130C00;
    write_word(r4.wrapping_add(28), r0);
    r0 = 0x00000001;
    res = r0;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    r0 = sh_lsl(r0, r6, &mut shc);
    res = r0;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    if shc >= 0 {
        f_c = shc;
    }
    let _ = (res, f_n, f_z, f_c);
    r2 = r3;
    // L081cd092: spin until the masked device word is 0.
    loop {
        r1 = read_word(r3.wrapping_add(36));
        res = r1 & r0;
        f_n = (res >> 31) as i32;
        f_z = (res == 0) as i32;
        let _ = (res, f_n);
        if f_z != 0 {
            break;
        }
    }
    // L081cd098
    r3 = 0x00000001;
    res = r3;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (res, f_n, f_z);
    write_word(r4.wrapping_add(20), r3);
    write_word(r4.wrapping_add(4), r3);
    // L081cd09e: spin until the masked device word is 0.
    loop {
        r3 = read_word(r2.wrapping_add(32));
        r3 &= r0;
        res = r3;
        f_n = (res >> 31) as i32;
        f_z = (res == 0) as i32;
        let _ = (res, f_n);
        if f_z != 0 {
            break;
        }
    }
    // L081cd0a4
    r2 = 0x00000010;
    res = r2;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (res, f_n, f_z);
    write_word(r4.wrapping_add(8), r2);
    write_word(r4, r3);
    r3 = read_word(r4);
    if r7 != 0 {
        // L081cd0ae
        r3 |= 0x00000100;
    }
    // L081cd0b2
    r3 |= 0x00000001;
    write_word(r4, r3);
    r3 = 0x00000001;
    res = r3;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (res, f_n, f_z);
    write_word(r4.wrapping_add(12), r3);
    r0 = read_frame_word(bp, 988);
    write_byte_wide(r5.wrapping_add(r9), r3);
    r0 = unsafe { ext_0830a390(r0, r1, r2, r3) };
    r0 = 0;
    res = r0;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (res, f_n, f_z);
    epilogue!();
}

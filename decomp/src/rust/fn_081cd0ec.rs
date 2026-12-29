//! S865 stock function at 0x081cd0ec — Rust port (Task
//! NV-C) of the gen_band sim render in
//! `src/app/081c/app_fn_081cd0ec.c`, transliterated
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
//! returns 0xFFFFFFFE, and a table byte at
//! 0x040244E8 + (map << 4) equal to 1 or a zero byte
//! at the entry + 12 returns 0xFFFFFFFC. Otherwise it
//! passes the byte at 0x14209468 + arg to 0x08309db0,
//! sets the entry byte + 13, passes the saved
//! argument block to 0x08309fb0, programs the device
//! block at 0xA2000000 + 0x130000 + (arg << 8) (the
//! second argument stored at +28, bit 0x100 of the
//! base word set when the third argument is
//! nonzero), spins on the device word at 0xA2130C00 +
//! 32 until the (1 << arg) bit clears, marks the
//! table entry byte 1, calls 0x0830a390 on the saved
//! second argument and returns 0. The entry keeps
//! its fn_ name.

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
    fn ext_08309db0(_: u32, _: u32, _: u32, _: u32) -> u32;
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
pub extern "C" fn fn_081cd0ec(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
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
    let mut r10: u32 = 0;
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
    // Epilogue shared by every exit (L081cd184).
    macro_rules! epilogue {
        () => {{
            r4 = read_frame_word(bp, 992);
            r5 = read_frame_word(bp, 996);
            r6 = read_frame_word(bp, 1000);
            r7 = read_frame_word(bp, 1004);
            r8 = read_frame_word(bp, 1008);
            r9 = read_frame_word(bp, 1012);
            r10 = read_frame_word(bp, 1016);
            let _ = (r4, r5, r6, r7, r8, r9, r10);
            return r0;
        }};
    }
    write_frame_word(bp, 984, r0);
    write_frame_word(bp, 988, r1);
    write_frame_word(bp, 992, r4);
    write_frame_word(bp, 996, r5);
    write_frame_word(bp, 1000, r6);
    write_frame_word(bp, 1004, r7);
    write_frame_word(bp, 1008, r8);
    write_frame_word(bp, 1012, r9);
    write_frame_word(bp, 1016, r10);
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
        // L081cd18a
        r0 = !0x00000001u32;
        epilogue!();
    }
    // L081cd106: subtract 3 from r4 with the render's
    // flag computation.
    let d: i64 = (r4 as i64) - (0x00000003u32 as i64);
    res = d as u32;
    f_c = (d >= 0) as i32;
    f_v = ((((r4 ^ 0x00000003u32) & (r4 ^ res)) >> 31) & 1) as i32;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (res, f_n, f_v);
    if f_c != 0 && f_z == 0 {
        // L081cd18a
        r0 = !0x00000001u32;
        epilogue!();
    }
    // L081cd10a
    r3 = 0x040244E8;
    r10 = r4 << (0x00000004u32 & 0xFF);
    r9 = r3;
    r2 = read_byte(r3.wrapping_add(r10));
    // Subtract 1 from r2 with the render's flag
    // computation.
    let d: i64 = (r2 as i64) - (0x00000001u32 as i64);
    res = d as u32;
    f_c = (d >= 0) as i32;
    f_v = ((((r2 ^ 0x00000001u32) & (r2 ^ res)) >> 31) & 1) as i32;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (res, f_n, f_c, f_v);
    r4 = r3.wrapping_add(sh_lsl(r4, 4, &mut shc));
    if f_z != 0 {
        // L081cd190
        r0 = !0x00000003u32;
        epilogue!();
    }
    // L081cd11e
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
        // L081cd190
        r0 = !0x00000003u32;
        epilogue!();
    }
    // L081cd124
    r3 = 0x14209468;
    r5 = 0x00000001;
    res = r5;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (res, f_n, f_z);
    r0 = read_byte(r3.wrapping_add(r6));
    r0 = unsafe { ext_08309db0(r0, r1, r2, r3) };
    write_byte_wide(r4.wrapping_add(13), r5);
    r0 = (bp as u32).wrapping_add(984).wrapping_add(0x00000004);
    r0 = unsafe { ext_08309fb0(r0, r1, r2, r3) };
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
    r2 = 0;
    res = r2;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (res, f_n, f_z);
    write_word(r3.wrapping_add(12), r2);
    r2 = read_byte(r3);
    r1 = 0xA2130C00;
    r2 &= 0x000000FE;
    write_byte_wide(r3, r2);
    r2 = 0x0000000C;
    res = r2;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (res, f_n, f_z);
    write_word(r3.wrapping_add(8), r2);
    r0 = sh_lsl(r5, r6, &mut shc);
    write_word(r3.wrapping_add(28), r8);
    write_word(r3.wrapping_add(20), r5);
    write_word(r3.wrapping_add(4), r5);
    // L081cd15e: spin until the masked device word is 0.
    loop {
        r2 = read_word(r1.wrapping_add(32));
        r2 &= r0;
        res = r2;
        f_n = (res >> 31) as i32;
        f_z = (res == 0) as i32;
        let _ = (res, f_n);
        if f_z != 0 {
            break;
        }
    }
    // L081cd164
    write_word(r3, r2);
    r2 = read_word(r3);
    if r7 != 0 {
        // L081cd16a
        r2 |= 0x00000100;
    }
    // L081cd16e
    r2 |= 0x00000001;
    write_word(r3, r2);
    r2 = 0x00000001;
    res = r2;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (res, f_n, f_z);
    write_word(r3.wrapping_add(12), r2);
    r0 = read_frame_word(bp, 988);
    write_byte_wide(r9.wrapping_add(r10), r2);
    r0 = unsafe { ext_0830a390(r0, r1, r2, r3) };
    r0 = 0;
    res = r0;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (res, f_n, f_z);
    epilogue!();
}

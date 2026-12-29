//! S865 stock function at 0x081cce6c — Rust port (Task
//! NV-C) of the gen_band sim render in
//! `src/app/081c/app_fn_081cce6c.c`, transliterated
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
//! Understanding: partial — the render compares the
//! first argument against 0x15 (unsigned): above, it
//! returns 0xFFFFFFFE; at or below with a null second
//! argument it returns 0xFFFFFFFF; otherwise it
//! stores the second and third arguments as an
//! 8-byte entry at 0x14209208 indexed by the first
//! argument, reads the byte at 0x0830C350 + index and
//! calls 0x081ccab8 on it; a byte above 7 is passed
//! to 0x081cc984 instead of setting the bit
//! (1 << byte) at 0xA001000C; it returns 0. The entry
//! keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_frame_word, write_frame_word, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081cc984(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081ccab8(_: u32, _: u32, _: u32, _: u32) -> u32;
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
pub extern "C" fn fn_081cce6c(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    let mut r0 = a0;
    let r1 = a1;
    let r2 = a2;
    let mut r3: u32;
    let mut r4: u32 = 0;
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
    // L081cce6c: subtract 0x15 with the render's flag
    // computation.
    let d: i64 = (r0 as i64) - (0x00000015u32 as i64);
    res = d as u32;
    f_c = (d >= 0) as i32;
    f_v = ((((r0 ^ 0x00000015u32) & (r0 ^ res)) >> 31) & 1) as i32;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (f_n, f_v);
    write_frame_word(bp, 1016, r4);
    write_frame_word(bp, 1020, lr_);
    if f_c != 0 && f_z == 0 {
        // L081ccea2
        r0 = !0x00000001u32;
        // goto L081cce98
        r4 = read_frame_word(bp, 1016);
        let _ = r4;
        return r0;
    }
    // L081cce72
    if r1 == 0 {
        // L081ccea8
        r0 = 0xFFFFFFFF;
        r4 = read_frame_word(bp, 1016);
        let _ = r4;
        return r0;
    }
    // L081cce74
    r3 = 0x14209208;
    write_word(r3.wrapping_add(r0 << 3), r1);
    r3 = r3.wrapping_add(sh_lsl(r0, 3, &mut shc));
    write_word(r3.wrapping_add(4), r2);
    r3 = 0x0830C350;
    r4 = read_byte(r3.wrapping_add(r0));
    r0 = r4;
    r0 = unsafe { ext_081ccab8(r0, r1, r2, r3) };
    // Subtract 7 from r4 with the render's flag
    // computation.
    let d: i64 = (r4 as i64) - (0x00000007u32 as i64);
    res = d as u32;
    f_c = (d >= 0) as i32;
    f_v = ((((r4 ^ 0x00000007u32) & (r4 ^ res)) >> 31) & 1) as i32;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (res, f_n, f_v);
    if f_c != 0 && f_z == 0 {
        // L081cce9a
        r0 = r4;
        r0 = unsafe { ext_081cc984(r0, r1, r2, r3) };
        // goto L081cce96
        r0 = 0;
        res = r0;
        f_n = (res >> 31) as i32;
        f_z = (res == 0) as i32;
        let _ = (res, f_n, f_z);
        r4 = read_frame_word(bp, 1016);
        let _ = r4;
        return r0;
    }
    // L081cce8e
    r3 = 0xA001000C;
    r0 = 0x00000001;
    res = r0;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    r0 = sh_lsl(r0, r4, &mut shc);
    res = r0;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    if shc >= 0 {
        f_c = shc;
    }
    let _ = (f_c,);
    write_word(r3, r0);
    // L081cce96
    r0 = 0;
    res = r0;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (res, f_n, f_z);
    // L081cce98
    r4 = read_frame_word(bp, 1016);
    let _ = r4;
    r0
}

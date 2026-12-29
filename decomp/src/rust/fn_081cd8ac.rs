//! S865 stock function at 0x081cd8ac — Rust port (Task
//! NV-C) of the gen_band sim render in
//! `src/app/081c/app_fn_081cd8ac.c`, transliterated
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
//! Understanding: partial — the render calls
//! 0x081cd740 on the constant 0x17C841C0, feeds the
//! result through 0x08309b20 with code 0xF, then reads
//! a 3-bit field (bits 8..10) of the device word at
//! 0xA2020000 + 560: field 3 returns the call result
//! shifted right 1, field 4 returns it divided by 3,
//! field 2 returns it unchanged, and any other field
//! returns 0. The entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_frame_word, read_word, write_frame_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081cd740(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309b20(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The render's sh_lsr helper, with its carry cell:
/// count masked to 8 bits; 0 yields the value with
/// carry -1, 1..31 shifts, 32 yields 0, above yields
/// 0 with carry 0.
#[inline(always)]
fn sh_lsr(v: u32, n: u32, shc: &mut i32) -> u32 {
    let n = n & 0xFF;
    if n == 0 {
        *shc = -1;
        return v;
    }
    if n < 32 {
        *shc = ((v >> (n - 1)) & 1) as i32;
        return v >> n;
    }
    if n == 32 {
        *shc = ((v >> 31) & 1) as i32;
        return 0;
    }
    *shc = 0;
    0
}

#[no_mangle]
pub extern "C" fn fn_081cd8ac(_a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let mut r0: u32;
    let mut r1 = a1;
    let r2 = a2;
    let mut r3 = a3;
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
    write_frame_word(bp, 1016, r3);
    write_frame_word(bp, 1020, lr_);
    r0 = 0x17C841C0;
    r0 = unsafe { ext_081cd740(r0, r1, r2, r3) };
    r1 = r0;
    r0 = 0x0000000F;
    res = r0;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (res, f_n, f_z);
    r0 = unsafe { ext_08309b20(r0, r1, r2, r3) };
    r3 = 0xA2020000;
    r3 = read_word(r3.wrapping_add(560));
    r3 = (r3 >> 8) & 0x00000007;
    // Subtract 3 from r3 with the render's flag
    // computation.
    let d: i64 = (r3 as i64) - (0x00000003u32 as i64);
    res = d as u32;
    f_c = (d >= 0) as i32;
    f_v = ((((r3 ^ 0x00000003u32) & (r3 ^ res)) >> 31) & 1) as i32;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (res, f_n, f_c, f_v);
    if f_z != 0 {
        // L081cd8d6
        r0 = sh_lsr(r0, 0x00000001, &mut shc);
        res = r0;
        f_n = (res >> 31) as i32;
        f_z = (res == 0) as i32;
        if shc >= 0 {
            f_c = shc;
        }
        let _ = (res, f_n, f_z, f_c);
        r3 = read_frame_word(bp, 1016);
        let _ = r3;
        return r0;
    }
    // L081cd8ca: subtract 4 from r3 with the render's
    // flag computation.
    let d: i64 = (r3 as i64) - (0x00000004u32 as i64);
    res = d as u32;
    f_c = (d >= 0) as i32;
    f_v = ((((r3 ^ 0x00000004u32) & (r3 ^ res)) >> 31) & 1) as i32;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (res, f_n, f_c, f_v);
    if f_z != 0 {
        // L081cd8da
        r3 = 0x00000003;
        res = r3;
        f_n = (res >> 31) as i32;
        f_z = (res == 0) as i32;
        let _ = (res, f_n, f_z);
        r0 = if r3 != 0 { r0 / r3 } else { 0 };
        r3 = read_frame_word(bp, 1016);
        let _ = r3;
        return r0;
    }
    // L081cd8ce: subtract 2 from r3 with the render's
    // flag computation.
    let d: i64 = (r3 as i64) - (0x00000002u32 as i64);
    res = d as u32;
    f_c = (d >= 0) as i32;
    f_v = ((((r3 ^ 0x00000002u32) & (r3 ^ res)) >> 31) & 1) as i32;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (res, f_n, f_c, f_v);
    // IT block: under the live flags.
    if f_z == 0 {
        r0 = 0;
    }
    // L081cd8d4
    r3 = read_frame_word(bp, 1016);
    let _ = r3;
    r0
}

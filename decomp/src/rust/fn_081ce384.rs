//! S865 stock function at 0x081ce384 — Rust port (Task
//! NV-C) of the gen_band sim render in
//! `src/app/081c/app_fn_081ce384.c`, transliterated
//! statement by statement to the Task IX idiom
//! standard v2: the 2048-byte frame is a MaybeUninit
//! buffer whose first 1024 bytes are zeroed by the
//! chain-honest volatile loop, register and flag
//! locals are plain locals, frame and volatile access
//! go through the shared JD helpers, each FFI call in
//! its own unsafe block. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-NVC /
//! adjudication-nvc.json).
//!
//! Understanding: partial — the render sets five
//! bytes at 0x1420949C to 1, calls the callee at
//! 0x08309de0 on the frame record at frame + 900 with
//! length 0x6C, then walks the record two bytes at a
//! time (0x37 steps) feeding byte pairs to the callee
//! at 0x08308d50, finishes with a call to 0x081ce0e0
//! and returns 0. The entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_frame_word, write_byte_wide, write_frame_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081ce0e0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08308d50(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081ce384(_a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let mut r0: u32;
    let mut r1: u32;
    let mut r2: u32;
    let mut r3: u32;
    let mut r4: u32 = 0;
    let mut r5: u32 = 0;
    let lr_: u32 = 0;
    let mut res: u32;
    let mut f_n: i32;
    let mut f_z: i32;
    let mut f_c: i32;
    let mut f_v: i32;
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
    write_frame_word(bp, 1012, r4);
    write_frame_word(bp, 1016, r5);
    write_frame_word(bp, 1020, lr_);
    r3 = 0x1420949C;
    r1 = 0x0830A438;
    r2 = 0x00000001;
    res = r2;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    write_byte_wide(r3, r2);
    write_byte_wide(r3.wrapping_add(1), r2);
    write_byte_wide(r3.wrapping_add(2), r2);
    write_byte_wide(r3.wrapping_add(3), r2);
    write_byte_wide(r3.wrapping_add(4), r2);
    r0 = (bp as u32).wrapping_add(896).wrapping_add(0x00000004);
    r2 = 0x0000006C;
    res = r2;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    r0 = unsafe { ext_08309de0(r0, r1, r2, r3) };
    r4 = (bp as u32).wrapping_add(896).wrapping_add(0x00000004);
    r5 = 0x00000037;
    res = r5;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (res, f_n, f_z);
    loop {
        // L081ce3a4: decrement the counter with the
        // render's flag computation.
        let d: i64 = (r5 as i64) - (0x00000001u32 as i64);
        res = d as u32;
        f_c = (d >= 0) as i32;
        f_v = ((((r5 ^ 0x00000001u32) & (r5 ^ res)) >> 31) & 1) as i32;
        f_n = (res >> 31) as i32;
        f_z = (res == 0) as i32;
        let _ = (f_c, f_v);
        r5 = res;
        r5 &= 0x000000FF;
        res = r5;
        f_n = (res >> 31) as i32;
        f_z = (res == 0) as i32;
        r4 = r4.wrapping_add(0x00000002);
        if f_z != 0 {
            break;
        }
        // L081ce3ba
        r1 = read_byte(r4.wrapping_add(0xFFFFFFFFu32));
        r0 = read_byte(r4.wrapping_add(0xFFFFFFFEu32));
        r0 = unsafe { ext_08308d50(r0, r1, r2, r3) };
    }
    let _ = (res, f_n, f_z);
    // L081ce3b0
    r0 = unsafe { ext_081ce0e0(r0, r1, r2, r3) };
    r0 = r5;
    r4 = read_frame_word(bp, 1012);
    r5 = read_frame_word(bp, 1016);
    let _ = (r4, r5);
    r0
}

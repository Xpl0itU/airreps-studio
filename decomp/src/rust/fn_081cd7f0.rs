//! S865 stock function at 0x081cd7f0 — Rust port (Task
//! NV-C) of the gen_band sim render in
//! `src/app/081c/app_fn_081cd7f0.c`, transliterated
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
//! Understanding: partial — a straight-line register
//! programming sequence: it calls 0x0823c764 with 4,
//! then interleaves log-callee (0x08309260) reports
//! with reads of device blocks 0xA2040000 (+512/+516)
//! and 0xA00D0000 (+132/+136/+140), clearing bits
//! 9..12 of the word at 0xA00D0000 + 132 and adding
//! 0x200, then 0xC00 on later passes; the final log
//! call's result is returned. The entry keeps its
//! fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_frame_word, read_word, write_frame_word, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_0823c764(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081cd7f0(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let mut r0 = a0;
    let mut r1 = a1;
    let mut r2 = a2;
    let mut r3 = a3;
    let mut r4: u32 = 0;
    let mut r6: u32 = 0;
    let mut lr_: u32 = 0;
    let mut res: u32;
    let mut f_n: i32;
    let mut f_z: i32;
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
    write_frame_word(bp, 1000, r0);
    write_frame_word(bp, 1004, r1);
    write_frame_word(bp, 1008, r2);
    write_frame_word(bp, 1012, r4);
    write_frame_word(bp, 1016, r6);
    write_frame_word(bp, 1020, lr_);
    r0 = 0x00000004;
    res = r0;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (res, f_n, f_z);
    r0 = unsafe { ext_0823c764(r0, r1, r2, r3) };
    r6 = 0x06000F38;
    r4 = 0xA00D0000;
    r3 = r0;
    r1 = r6.wrapping_add(0x00000054);
    r0 = 0x08339318;
    r2 = 0x00000001;
    res = r2;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (res, f_n, f_z);
    r0 = unsafe { ext_08309260(r0, r1, r2, r3) };
    r2 = 0xA2040000;
    r0 = 0x08339318;
    r3 = read_word(r2.wrapping_add(512));
    r2 = read_word(r2.wrapping_add(516));
    write_frame_word(bp, 1000, r2);
    r1 = r6.wrapping_add(0x00000088);
    r2 = 0x00000002;
    res = r2;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (res, f_n, f_z);
    r0 = unsafe { ext_08309260(r0, r1, r2, r3) };
    r3 = read_word(r4.wrapping_add(132));
    r0 = 0x08339318;
    r3 &= !0x00001E00u32;
    write_word(r4.wrapping_add(132), r3);
    r3 = read_word(r4.wrapping_add(132));
    r3 = r3.wrapping_add(0x00000200);
    write_word(r4.wrapping_add(132), r3);
    r3 = read_word(r4.wrapping_add(136));
    r2 = read_word(r4.wrapping_add(140));
    write_frame_word(bp, 1000, r2);
    r1 = r6.wrapping_add(0x000000CD);
    r2 = 0x00000002;
    res = r2;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (res, f_n, f_z);
    r0 = unsafe { ext_08309260(r0, r1, r2, r3) };
    r3 = read_word(r4.wrapping_add(132));
    r0 = 0x08339318;
    r3 &= !0x00001E00u32;
    write_word(r4.wrapping_add(132), r3);
    r3 = read_word(r4.wrapping_add(132));
    r3 = r3.wrapping_add(0x00000C00);
    write_word(r4.wrapping_add(132), r3);
    r3 = read_word(r4.wrapping_add(136));
    r1 = r6.wrapping_add(0x00000122);
    r2 = 0x00000001;
    res = r2;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (res, f_n, f_z);
    r0 = unsafe { ext_08309260(r0, r1, r2, r3) };
    r3 = read_word(r4.wrapping_add(132));
    r0 = 0x08339318;
    r3 &= !0x00001E00u32;
    write_word(r4.wrapping_add(132), r3);
    r3 = read_word(r4.wrapping_add(136));
    r2 = 0x00000001;
    res = r2;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (res, f_n, f_z);
    r1 = r6.wrapping_add(0x0000016A);
    r4 = read_frame_word(bp, 1012);
    r6 = read_frame_word(bp, 1016);
    lr_ = read_frame_word(bp, 1020);
    let _ = (r4, r6, lr_);
    unsafe { ext_08309260(r0, r1, r2, r3) }
}

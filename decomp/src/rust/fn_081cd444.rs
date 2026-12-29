//! S865 stock function at 0x081cd444 — Rust port (Task
//! NV-C) of the gen_band sim render in
//! `src/app/081c/app_fn_081cd444.c`, transliterated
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
//! Understanding: partial — when the flag byte at
//! 0x14209474 is clear, the render runs a three-call
//! sequence (callees 0x081cc46c, 0x081cc4e8 with a
//! code pointer 0x081CD3E5 in the second argument,
//! and 0x081cc444, each with first argument 0xE) and
//! sets the flag byte to 1; it returns the entry
//! first argument. The entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_frame_word, write_byte_wide, write_frame_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081cc444(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081cc46c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081cc4e8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081cd444(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let mut r0 = a0;
    let mut r1 = a1;
    let r2 = a2;
    let mut r3 = a3;
    let mut r4: u32 = 0;
    let lr_: u32 = 0;
    let mut res: u32 = 0;
    let mut f_n: i32 = 0;
    let mut f_z: i32 = 0;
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
    write_frame_word(bp, 1016, r4);
    write_frame_word(bp, 1020, lr_);
    r4 = 0x14209474;
    r3 = read_byte(r4);
    if r3 == 0 {
        // L081cd44c
        r0 = 0x0000000E;
        res = r0;
        f_n = (res >> 31) as i32;
        f_z = (res == 0) as i32;
        r0 = unsafe { ext_081cc46c(r0, r1, r2, r3) };
        r1 = 0x081CD3E5;
        r0 = 0x0000000E;
        res = r0;
        f_n = (res >> 31) as i32;
        f_z = (res == 0) as i32;
        r0 = unsafe { ext_081cc4e8(r0, r1, r2, r3) };
        r0 = 0x0000000E;
        res = r0;
        f_n = (res >> 31) as i32;
        f_z = (res == 0) as i32;
        r0 = unsafe { ext_081cc444(r0, r1, r2, r3) };
        r3 = 0x00000001;
        res = r3;
        f_n = (res >> 31) as i32;
        f_z = (res == 0) as i32;
        write_byte_wide(r4, r3);
    }
    // L081cd464
    let _ = (res, f_n, f_z);
    r4 = read_frame_word(bp, 1016);
    let _ = r4;
    r0
}

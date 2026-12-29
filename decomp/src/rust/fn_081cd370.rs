//! S865 stock function at 0x081cd370 — Rust port (Task
//! NV-C) of the gen_band sim render in
//! `src/app/081c/app_fn_081cd370.c`, transliterated
//! statement by statement to the Task IX idiom
//! standard v2: the 2048-byte frame is a MaybeUninit
//! buffer whose first 1024 bytes are zeroed by the
//! chain-honest volatile loop, register and flag
//! locals are plain locals, frame word access goes
//! through the shared JD frame helpers, the FFI call
//! in its own unsafe block. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-NVC /
//! adjudication-nvc.json).
//!
//! Understanding: partial — the render saves the
//! argument registers at frame + 1008.., stores 1
//! into the saved first word, calls the callee at
//! 0x081cd560 with the entry arguments and returns
//! its result. The entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_frame_word, write_frame_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081cd560(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081cd370(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let mut r0 = a0;
    let r1 = a1;
    let r2 = a2;
    let r3 = a3;
    let mut r4: u32 = 0;
    let lr_: u32 = 0;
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
    write_frame_word(bp, 1008, r0);
    write_frame_word(bp, 1012, r1);
    write_frame_word(bp, 1016, r4);
    write_frame_word(bp, 1020, lr_);
    r4 = 1;
    res = r4;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (f_n, f_z);
    write_frame_word(bp, 1008, r4);
    r0 = unsafe { ext_081cd560(r0, r1, r2, r3) };
    r4 = read_frame_word(bp, 1016);
    let _ = r4;
    r0
}

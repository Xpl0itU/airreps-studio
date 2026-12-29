//! S865 stock function at 0x081cd36a — Rust port (Task
//! NV-C) of the gen_band sim render in
//! `src/app/081c/app_fn_081cd36a.c`, transliterated
//! statement by statement to the Task IX idiom
//! standard v2: the 2048-byte frame is a MaybeUninit
//! buffer whose first 1024 bytes are zeroed by the
//! chain-honest volatile loop, register and flag
//! locals are plain locals. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-NVC /
//! adjudication-nvc.json).
//!
//! Understanding: the render's single block sets a
//! dead register local to 0 (flags updated from it)
//! and returns the first argument unchanged; the
//! entry keeps its fn_ name.

#![no_std]

#[no_mangle]
pub extern "C" fn fn_081cd36a(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let r0 = a0;
    let mut r1: u32;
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
    r1 = 0;
    res = r1;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (r1, res, f_n, f_z);
    r0
}

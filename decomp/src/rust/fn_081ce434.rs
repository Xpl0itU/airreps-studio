//! S865 stock function at 0x081ce434 — Rust port (Task
//! NV-C) of the gen_band sim render in
//! `src/app/081c/app_fn_081ce434.c`, transliterated
//! statement by statement to the Task IX idiom
//! standard v2: the 2048-byte frame is a MaybeUninit
//! buffer whose first 1024 bytes are zeroed by the
//! chain-honest volatile loop, register and flag
//! locals are plain locals. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-NVC /
//! adjudication-nvc.json).
//!
//! Understanding: the render compares the first
//! argument against 1 (unsigned): above 1 it returns
//! the argument unchanged, otherwise it returns the
//! argument masked to its low byte. The entry keeps
//! its fn_ name.

#![no_std]

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081ce3d8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081ce434(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let mut r0 = a0;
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
    // L081ce434: subtract 1 with the render's flag
    // computation.
    let d: i64 = (r0 as i64) - (0x00000001u32 as i64);
    res = d as u32;
    f_c = (d >= 0) as i32;
    f_v = ((((r0 ^ 0x00000001u32) & (r0 ^ res)) >> 31) & 1) as i32;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (f_n, f_v);
    if !(f_c != 0 && f_z == 0) {
        // L081ce438 — OZ P1-G fix (ASM-AUDIT-P1F record 5,
        // item (a)): on the a0 <= 1 path stock tail-branches
        // to 0x081CE3D8 with r0 = uxtb(a0); the a0 > 1 path
        // keeps its plain return.
        // SAFETY: FFI call to the chain-bound tail target.
        r0 &= 0xFF;
        return unsafe { ext_081ce3d8(r0, a1, a2, a3) };
    }
    // L081ce43e
    r0
}

//! S865 stock function at 0x081cd7ec — Rust port (Task
//! NV-C) of the gen_band sim render in
//! `src/app/081c/app_fn_081cd7ec.c`, transliterated
//! statement by statement to the Task IX idiom
//! standard v2: the 2048-byte frame is a MaybeUninit
//! buffer whose first 1024 bytes are zeroed by the
//! chain-honest volatile loop, register and flag
//! locals are plain locals. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-NVC /
//! adjudication-nvc.json).
//!
//! Understanding: the render's single block returns
//! the first argument unchanged; the entry keeps its
//! fn_ name.

#![no_std]

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081e5a60(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081cd7ec(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let r0 = a0;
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
    let _ = r0;
    // OZ P1-G fix (ASM-AUDIT-P1F record 4, item (a)):
    // the record's only instruction is the tail branch
    // to 0x081E5A60 with the entry registers unchanged.
    // SAFETY: FFI call to the chain-bound tail target.
    unsafe { ext_081e5a60(a0, a1, a2, a3) }
}

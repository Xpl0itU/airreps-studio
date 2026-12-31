//! S865 stock function at 0x081ce4d0 — Rust port (Task
//! NV-C) of the gen_band sim render in
//! `src/app/081c/app_fn_081ce4d0.c`, transliterated
//! statement by statement to the Task IX idiom
//! standard v2: the 2048-byte frame is a MaybeUninit
//! buffer whose first 1024 bytes are zeroed by the
//! chain-honest volatile loop, register locals are
//! plain locals, the volatile byte access goes
//! through the shared JD helpers. Proof is the
//! fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-NVC /
//! adjudication-nvc.json).
//!
//! Understanding: the render's single block toggles
//! the low bit of the byte at the fixed address
//! 0x14206D4C and returns the toggled value; the
//! entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, write_byte_wide};

#[no_mangle]
pub extern "C" fn fn_081ce4d0(_a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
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
    let r3: u32 = 0x14206D4C;
    let r0 = read_byte(r3) ^ 0x00000001;
    write_byte_wide(r3, r0);
    r0
}

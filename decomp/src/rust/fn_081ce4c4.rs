//! S865 stock function at 0x081ce4c4 — Rust port (Task
//! NV-C) of the gen_band sim render in
//! `src/app/081c/app_fn_081ce4c4.c`, transliterated
//! statement by statement to the Task IX idiom
//! standard v2: the 2048-byte frame is a MaybeUninit
//! buffer whose first 1024 bytes are zeroed by the
//! chain-honest volatile loop, register locals are
//! plain locals, the volatile word load goes through
//! the shared JD helper. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-NVC /
//! adjudication-nvc.json).
//!
//! Understanding: the render's single block returns
//! the word at the fixed address 0x142094AC; the
//! entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::read_word;

#[no_mangle]
pub extern "C" fn fn_081ce4c4(_a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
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
    let r3: u32 = 0x142094AC;
    read_word(r3)
}

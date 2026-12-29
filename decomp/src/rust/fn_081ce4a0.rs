//! S865 stock function at 0x081ce4a0 — Rust port (Task
//! NV-C) of the gen_band sim render in
//! `src/app/081c/app_fn_081ce4a0.c`, transliterated
//! statement by statement to the Task IX idiom
//! standard v2: the 2048-byte frame is a MaybeUninit
//! buffer whose first 1024 bytes are zeroed by the
//! chain-honest volatile loop, register locals are
//! plain locals, volatile word access goes through
//! the shared JD helpers. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-NVC /
//! adjudication-nvc.json).
//!
//! Understanding: partial — when the word at
//! 0x142094AC is nonzero, its low nine bits are
//! merged into the device word at 0xA2060000 + 24
//! (bits 16..24) and that word's low bit is set; the
//! first argument is returned unchanged. The entry
//! keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_word, write_word};

#[no_mangle]
pub extern "C" fn fn_081ce4a0(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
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
    let mut r3: u32 = 0x142094AC;
    let r1 = read_word(r3);
    if r1 != 0 {
        r3 = 0xA2060000;
        let mut r2 = read_word(r3.wrapping_add(24));
        r2 = (r2 & !0x01FF0000u32) | ((r1 << 16) & 0x01FF0000);
        write_word(r3.wrapping_add(24), r2);
        r2 = read_word(r3.wrapping_add(24));
        r2 |= 0x00000001;
        write_word(r3.wrapping_add(24), r2);
    }
    r0
}

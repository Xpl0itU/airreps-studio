//! S865 stock function at 0x08258c5c — Rust port (Task
//! IR9) of the Task IJ2 readability rewrite in
//! `src/app/0825/app_fn_08258c5c.c`. Written to the Task
//! IX idiom standard v2: the 32-byte frame is zeroed by
//! the chain-honest volatile loop in one scoped block,
//! the frame read and the fixed-block store go through
//! the shared JD volatile helpers, each FFI call in its
//! own unsafe block, control flow in safe code. Proof
//! is the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR9 /
//! adjudication-ir9.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! callee fills the zeroed frame's record at +12; when
//! it reports success the frame byte at +23 is stored
//! into the fixed block at 0x1423B204 + 4; the outcome
//! is reported through the log callee, whose result is
//! returned), but the record's meaning is not
//! established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_frame_byte, write_byte};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_0821abdc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const FIXED_BLOCK: u32 = 0x1423B204;

#[no_mangle]
pub extern "C" fn fn_08258c5c(_a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    // The C's 32-byte local frame, zeroed before the
    // callee fills its record at +12.
    let mut frame = core::mem::MaybeUninit::<[u8; 32]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // Frame zeroing: one scoped block for the compound
    // raw operation (the volatile loop is the chain-
    // honest initialisation; see the v2 standard §2).
    unsafe {
        let mut zp = bp;
        while zp < bp.add(32) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    let ret = unsafe { ext_0821abdc((bp as u32) + 12, a1, a2, 0) };
    if ret == 0 {
        write_byte(FIXED_BLOCK + 4, read_frame_byte(bp, 23) as u8);
    }
    unsafe { ext_08309260(0x08339008, 0x060B4A9A, 2, ret) }
}

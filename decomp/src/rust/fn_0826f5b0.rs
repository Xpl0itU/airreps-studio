//! S865 stock function at 0x0826f5b0 — Rust port (Task
//! IR9) of the Task IJ2 readability rewrite in
//! `src/app/0826/app_fn_0826f5b0.c`. Written to the Task
//! IX idiom standard v2: the 8-byte frame is zeroed by
//! the chain-honest volatile loop in one scoped block,
//! the frame stores go through the shared JD frame
//! helpers, the unaligned word at the object's +57 is a
//! byte reconstruction over individually read bytes
//! (v2 §2), the FFI call in its own unsafe block,
//! control flow in safe code. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR9 /
//! adjudication-ir9.json).
//!
//! Understanding: partial — the mechanics are traced
//! (an 8-byte record is assembled in the frame from the
//! object's +4 halfword and the second argument, the
//! object's bytes at +89 and +90 are cleared, and the
//! record is submitted with the object's +57 word),
//! but the record's meaning is not established, so the
//! entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_halfword, write_byte, write_frame_halfword, write_frame_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081fd558(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0826f5b0(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    // The C's 8-byte local frame, zeroed before the
    // record is assembled in it.
    let mut frame = core::mem::MaybeUninit::<[u8; 8]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // Frame zeroing: one scoped block for the compound
    // raw operation (the volatile loop is the chain-
    // honest initialisation; see the v2 standard §2).
    unsafe {
        let mut zp = bp;
        while zp < bp.add(8) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    write_frame_halfword(bp, 0, read_halfword(a0 + 4));
    write_frame_word(bp, 2, a1);
    write_byte(a0 + 89, 0);
    write_byte(a0 + 90, 0);
    // The C's unaligned volatile word read at +57.
    let w = u32::from_le_bytes([
        read_byte(a0 + 57) as u8,
        read_byte(a0 + 58) as u8,
        read_byte(a0 + 59) as u8,
        read_byte(a0 + 60) as u8,
    ]);
    unsafe { ext_081fd558(w, 0, bp as u32, 0) }
}

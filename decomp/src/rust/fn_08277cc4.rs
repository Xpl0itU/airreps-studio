//! S865 stock function at 0x08277cc4 — Rust port (Task
//! IR9) of the Task IJ3 readability rewrite in
//! `src/app/0827/app_fn_08277cc4.c`. Written to the Task
//! IX idiom standard v2: the frame stores go through
//! the shared JD frame helpers, the halfword at the
//! fixed odd address 0x0830BDAB is a byte
//! reconstruction over individually read bytes (v2
//! §2), each FFI call in its own unsafe block, control
//! flow in safe code. Proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR9 / adjudication-ir9.json).
//!
//! Understanding: partial — the mechanics are traced
//! (a small record is built at frame +1006..1014: the
//! argument as a halfword at +1006, a fixed-address
//! halfword at +1012 whose low byte is then overwritten
//! with 2 and whose +1014 byte is cleared; a walker
//! callee runs over the record, and a submit callee
//! receives the record at +1012), but the record's
//! meaning is not established, so the entry keeps its
//! fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, write_frame_byte, write_frame_halfword};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08277c78(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08283798(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const FIXED_HALFWORD: u32 = 0x0830BDAB;

#[no_mangle]
pub extern "C" fn fn_08277cc4(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // The C's 2048-byte local frame; only the first
    // 1024 bytes are zeroed, as in the C.
    let mut frame = core::mem::MaybeUninit::<[u8; 2048]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // Frame zeroing: one scoped block for the compound
    // raw operation (the volatile loop is the chain-
    // honest initialisation; see the v2 standard §2).
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    write_frame_halfword(bp, 1006, a0 as u16);
    // The C's unaligned volatile halfword read at the
    // fixed odd address.
    let hw = u16::from_le_bytes([
        read_byte(FIXED_HALFWORD) as u8,
        read_byte(FIXED_HALFWORD + 1) as u8,
    ]);
    write_frame_halfword(bp, 1012, hw);
    write_frame_byte(bp, 1014, 0);
    // The C overwrites the stored halfword's low byte
    // with 2 after the store; the order stays.
    write_frame_byte(bp, 1012, 2);
    unsafe { ext_08283798((bp as u32) + 1013, (bp as u32) + 1006, 2, 0) };
    unsafe { ext_08277c78((bp as u32) + 1012, 3, 2, 0) }
}

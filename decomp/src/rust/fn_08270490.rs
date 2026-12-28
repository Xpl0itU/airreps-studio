//! S865 stock function at 0x08270490 — Rust port (Task
//! IR8) of the Task IJ readability rewrite in
//! `src/app/0827/app_fn_08270490.c`. Written to the Task
//! IX idiom standard v2: the three-word local buffer is
//! a fully initialised array whose address escapes only
//! as an integer FFI argument (the standard's buffer
//! pattern); the halfwords are read back out of its
//! storage through raw pointers after the call, as the
//! C reads them back out of its array; the output bytes
//! go through the shared JD volatile helper in the C's
//! order (out[17] before out[16]); the FFI call in its
//! own unsafe block, control flow in safe code. Proof
//! is the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! flag byte at 0x14208686 gates the body; the three
//! arguments are passed by buffer to the callee, and on
//! its success the buffer's second word's bytes are
//! scattered into the output block at 0x14208671; both
//! exits past the gate return 0x0832C278), but the
//! exchange's meaning is not established, so the entry
//! keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, write_byte};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08270438(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const FLAG_CELL: u32 = 0x14208686;
const OUT: u32 = 0x14208671;

#[no_mangle]
pub extern "C" fn fn_08270490(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    let fb = read_byte(FLAG_CELL);
    if fb != 0 {
        return 0;
    }
    let mut buf: [u32; 3] = [a0, a1, a2];
    let bp = buf.as_mut_ptr() as *mut u8;
    let v = unsafe { ext_08270438(bp as u32, a1, a2, fb) };
    if v != 0 {
        return 0x0832C278;
    }
    // The C's read-backs are plain (non-volatile) reads
    // of the buffer's storage after the call.
    let w0 = unsafe { core::ptr::read(bp.add(4) as *const u16) } as u32;
    write_byte(OUT + 17, w0 as u8);
    let w1 = unsafe { core::ptr::read(bp.add(6) as *const u16) } as u32;
    write_byte(OUT + 16, (w0 >> 8) as u8);
    write_byte(OUT + 19, (w1 >> 8) as u8);
    write_byte(OUT + 20, w1 as u8);
    0x0832C278
}

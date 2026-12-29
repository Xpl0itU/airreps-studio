//! S865 stock function at 0x082f7db4 — Rust port (Task
//! NC2-C) of the C source of record in
//! `src/app/082f/app_fn_082f7db4.c`. Written to the
//! Task IX idiom standard v2: the local frame is
//! accessed through the shared JD frame helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of
//! this source through fw_opt_driver_rs.py (see
//! RESULTS-NC2C / adjudication-nc2c.json).
//!
//! Understanding: partial — the mechanics are traced
//! (NVDM item 0xE1E5 is read through callee
//! 0x082357ec into the frame buffer at +16 with a
//! {9, 0} header at +12; a status word accumulates
//! bit 0 when the read failed or the first data word
//! is 0, bit 1 when the data word differs from the
//! header word 9 and bit 2 when the second read
//! through 0x082357e4 reports an error; the buffer at
//! +20 is then copied to the first argument through
//! 0x08309de0 with length 8, and a nonzero status is
//! reported through 0x08235958 with message
//! 0x0609860D and a {data, 9} record, whose result is
//! returned — a zero status returns the copy callee's
//! result directly), but the item's meaning is not
//! established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_frame_word, write_frame_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_082357e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082357ec(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08235958(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082f7db4(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let mut frame = core::mem::MaybeUninit::<[u8; 32]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    write_frame_word(bp, 12, 9);
    write_frame_word(bp, 16, 0);
    let read_res = unsafe { ext_082357ec(0xE1E5, (bp as u32) + 16, 9, 0) };
    let data = read_frame_word(bp, 16);
    let mut status = if read_res != 0 || data == 0 { 1 } else { 0 };
    if data != read_frame_word(bp, 12) {
        status |= 2;
    }
    let second = unsafe { ext_082357e4(0xE1E5, (bp as u32) + 20, (bp as u32) + 12, data) };
    let copied = unsafe { ext_08309de0(a0, (bp as u32) + 20, 8, data) };
    if second != 0 {
        status |= 4;
    }
    if status == 0 {
        return copied;
    }
    write_frame_word(bp, 4, read_frame_word(bp, 12));
    write_frame_word(bp, 0, read_frame_word(bp, 16));
    unsafe { ext_08235958(0, 0x0609860D, 3, status) }
}

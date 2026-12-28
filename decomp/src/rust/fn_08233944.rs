//! S865 stock function at 0x08233944 — Rust port (Task
//! IR8) of the Task IJ4 readability rewrite in
//! `src/app/0823/app_fn_08233944.c`. Written to the Task
//! IX idiom standard v2: the mode byte and the flag
//! byte are read and written through the shared JD
//! volatile helpers, each FFI call in its own unsafe
//! block, control flow in safe code. Proof is the
//! fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced
//! (only mode 1 does work: the mode byte is published
//! at 0x14235524 while a 0x408-byte object is allocated,
//! cleared and initialised, then the flag is cleared
//! and the object handed to the last callee; a failed
//! validation returns 0 early, a failed allocation
//! returns 0xFFFFFFFF, every other path returns 0), but
//! the object's meaning is not established, so the
//! entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, write_byte_wide, write_halfword, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_0822b1f4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082717c8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08308db0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309830(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309e90(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const FLAG: u32 = 0x14235524;

#[no_mangle]
pub extern "C" fn fn_08233944(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let b = read_byte(a0 + 16);
    let s = unsafe { ext_08308db0(0x0833905C, 0x08314E3F, 0x000001EA, 0x00000001) };
    if b != 1 {
        return 0;
    }
    write_byte_wide(FLAG, b);
    let v = unsafe { ext_082717c8(s, 0x08314E3F, 0x000001EA, 0x00000001) };
    if v == 0 {
        return 0;
    }
    let obj = unsafe { ext_08309830(0x00000408, 0x08314E3F, 0x000001EA, 0x00000001) };
    if obj == 0 {
        return 0xFFFFFFFF;
    }
    unsafe { ext_082665c0(obj, 0, 0x00000408, 0x00000001) };
    write_word(obj + 1028, 0x00000040);
    write_halfword(obj + 1024, 0);
    unsafe { ext_0822b1f4(obj, 0, 0x00000408, 0x00000040) };
    write_byte_wide(FLAG, 0);
    unsafe { ext_08309e90(obj, 0, 0x00000408, 0x00000040) };
    0
}

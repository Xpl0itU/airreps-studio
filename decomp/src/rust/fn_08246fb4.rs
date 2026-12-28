//! S865 stock function at 0x08246fb4 — Rust port (Task
//! IR8) of the Task IJ3 readability rewrite in
//! `src/app/0824/app_fn_08246fb4.c`. Written to the Task
//! IX idiom standard v2: the retained frame is a
//! `MaybeUninit` buffer zeroed by an explicit volatile
//! loop in one scoped block, the size word at frame
//! +1004 goes through the shared JD frame helper (its
//! address is passed to the callee), the compared bytes
//! are read through the shared JD volatile helpers,
//! each FFI call in its own unsafe block, control flow
//! in safe code. Proof is the fw-opt adjudication of
//! this source through fw_opt_driver_rs.py (see
//! RESULTS-IR8 / adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! 0x10-byte fetch into the frame cell from the record
//! at 0x1423AC10 must succeed and the record's first
//! two bytes must match the reference at 0x142077E8
//! +16/+17, else 0xFFFFFFFF; on a match the record's
//! third byte is stored through the first argument and
//! the fetch result, 0, is returned), but the records'
//! meaning is not established, so the entry keeps its
//! fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, write_byte_wide, write_frame_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081e63e0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const G: u32 = 0x1423AC10;
const H: u32 = 0x142077E8;

#[no_mangle]
pub extern "C" fn fn_08246fb4(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // The C's frame: 2048 bytes, the first 1024 zeroed
    // by its volatile prelude. The frame address escapes
    // only as an integer FFI argument.
    let mut storage = core::mem::MaybeUninit::<[u8; 2048]>::uninit();
    let frame = storage.as_mut_ptr() as *mut u8;
    unsafe {
        for off in 0..1024usize {
            core::ptr::write_volatile(frame.add(off), 0);
        }
    }
    let fbase = frame as u32;
    write_frame_word(frame, 1004, 0x10);
    let t = unsafe { ext_081e63e0(0xFC0C, G, fbase + 1004, 0x10) };
    if t != 0 {
        return 0xFFFFFFFF;
    }
    if read_byte(G) != read_byte(H + 16) {
        return 0xFFFFFFFF;
    }
    if read_byte(G + 1) != read_byte(H + 17) {
        return 0xFFFFFFFF;
    }
    let b2 = read_byte(G + 2);
    write_byte_wide(a0, b2);
    t
}

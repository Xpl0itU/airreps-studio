//! S865 stock function at 0x0820c6c8 — Rust port (Task
//! IR8) of the Task IJ4 readability rewrite in
//! `src/app/0820/app_fn_0820c6c8.c`. Written to the Task
//! IX idiom standard v2: the retained frame is a
//! `MaybeUninit` buffer zeroed by an explicit volatile
//! loop in one scoped block, the record at frame +968
//! and the byte record at frame +976 are built through
//! the shared JD frame helpers (frame words reloaded
//! through read_frame_word where the C reloads them),
//! each FFI call in its own unsafe block, control flow
//! in safe code. Proof is the fw-opt adjudication of
//! this source through fw_opt_driver_rs.py (see
//! RESULTS-IR8 / adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced
//! (the fourth argument is parked at frame +968 and a
//! lookup runs over its +16 slot; on the full path the
//! frame words at +984/+988/+992 are repacked into the
//! byte record at frame +976 and handed to the tail
//! callee; the return is 8 on the full path and on the
//! null-fourth-argument exit, 0 on every other early
//! exit), but the record's meaning is not established,
//! so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_frame_word, write_frame_byte, write_frame_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_082650c8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0820c6c8(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The C's frame: 2048 bytes, the first 1024 zeroed
    // by its volatile prelude. The frame address escapes
    // only as integer FFI arguments.
    let mut storage = core::mem::MaybeUninit::<[u8; 2048]>::uninit();
    let frame = storage.as_mut_ptr() as *mut u8;
    unsafe {
        for off in 0..1024usize {
            core::ptr::write_volatile(frame.add(off), 0);
        }
    }
    let fbase = frame as u32;
    write_frame_word(frame, 968, a3);
    unsafe { ext_08309260(0x08338940, 0x06070F16, 0x00000002, a0) };
    if a1 == 0 || a0 != 0 {
        return 0;
    }
    let v = unsafe { ext_082650c8(0x00000006, fbase + 968 + 0x00000010, 0x00000002, a0) };
    if v != 0 {
        return 0;
    }
    if a3 == 0 {
        return 8;
    }
    write_frame_word(frame, 976, read_frame_word(frame, 984));
    write_frame_byte(frame, 980, read_frame_word(frame, 988) as u8);
    let w = read_frame_word(frame, 992);
    write_frame_byte(frame, 981, w as u8);
    write_frame_byte(frame, 982, (w >> 8) as u8);
    write_frame_byte(frame, 983, (w >> 0x10) as u8);
    unsafe { ext_08309de0(a2, fbase + 968 + 0x00000008, 0x00000008, w >> 0x10) };
    unsafe { ext_08309260(0x08338940, 0x06070F62, 0x00000001, a2) };
    8
}

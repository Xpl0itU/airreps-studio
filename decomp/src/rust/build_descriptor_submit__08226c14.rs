//! S865 stock function at 0x08226c14 — Rust port (Task
//! IR8) of the Task IJ2 readability rewrite in
//! `src/app/0822/build_descriptor_submit__08226c14.c`.
//! Written to the Task IX idiom standard v2: the
//! retained frame is a `MaybeUninit` buffer zeroed by
//! an explicit volatile loop in one scoped block, the
//! descriptor fields are stored and read back through
//! the shared JD frame helpers — including the word at
//! frame +1024, above the zeroed half, which the C
//! rewrite reads verbatim rather than modelling (the
//! fn_082433ca precedent) — each FFI call in its own
//! unsafe block, control flow in safe code. Proof is
//! the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! descriptor is built in the frame at +908: a 0x10 word,
//! a zero byte, the caller's four arguments packed at
//! +913/+916/+920/+924, and the word found above the
//! frame's zeroed half stored at +928 and passed to the
//! submit callee with the descriptor's address), but
//! the descriptor's meaning is not established, so the
//! entry keeps the rewrite's descriptive name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{
    read_frame_word, write_frame_byte, write_frame_byte_wide, write_frame_word,
};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08226b20(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn build_descriptor_submit__08226c14(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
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
    unsafe { ext_08309260(0x08338908, 0x0608AED6, 0, a3) };
    write_frame_word(frame, 908, 0x10);
    write_frame_byte(frame, 912, 0);
    let above = read_frame_word(frame, 1024);
    write_frame_byte_wide(frame, 913, a0);
    write_frame_word(frame, 916, a1);
    write_frame_word(frame, 920, a2);
    write_frame_word(frame, 924, a3);
    write_frame_word(frame, 928, above);
    unsafe { ext_08226b20(0xFFFFFFFF, fbase + 908, 0, above) }
}

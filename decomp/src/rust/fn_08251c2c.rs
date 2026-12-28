//! S865 stock function at 0x08251c2c — Rust port (Task
//! IR8) of the Task IJ4 readability rewrite in
//! `src/app/0825/app_fn_08251c2c.c`. Written to the Task
//! IX idiom standard v2: the retained frame is a
//! `MaybeUninit` buffer zeroed by an explicit volatile
//! loop in one scoped block; the pointer frame −16 is
//! passed to three callees exactly as the C computes
//! it, the mode byte at the first argument's +16 is
//! loaded twice through the shared JD volatile helper
//! as the render loads it twice, the frame stores go
//! through the shared JD frame helpers, each FFI call
//! in its own unsafe block, control flow in safe code.
//! Proof is the fw-opt adjudication of this source
//! through fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! 0x408-byte block below the frame is cleared; the
//! mode byte is logged; mode 2 runs a computed-address
//! call chain and selects tag 0x40, any other mode
//! selects tag 0x80; the tag is stored at frame +1012
//! and passed to the last two callees, the middle
//! callee's result is stored as a halfword at frame
//! +1008, and 0 is returned), but the block's meaning
//! is not established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_word, write_frame_halfword, write_frame_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081cb184(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0822b1f4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08251c00(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08305484(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08251c2c(a0: u32, _a1: u32, _a2: u32, a3: u32) -> u32 {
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
    let below = fbase.wrapping_sub(16);
    unsafe { ext_082665c0(below, 0, 0x00000408, a3) };
    let b = read_byte(a0 + 16);
    unsafe { ext_08309260(0x08339008, 0x060AC6A8, 0x00000001, b) };
    let mut v1 = 0x060AC6A8u32;
    let tag;
    if read_byte(a0 + 16) == 2 {
        let w0 = read_word(a0);
        let s = (read_word(a0 + 8) + 1) + w0;
        let v = unsafe { ext_08305484(s, v1, 0x00000001, w0) };
        v1 = 0x060AC6EF;
        unsafe { ext_08309260(0x08339008, v1, 0x00000001, v) };
        unsafe { ext_08251c00(v, v1, 0x00000001, v) };
        tag = 0x00000040;
    } else {
        tag = 0x00000080;
    }
    write_frame_word(frame, 1012, tag);
    let t = unsafe { ext_081cb184(below, v1, 0x00000001, tag) };
    write_frame_halfword(frame, 1008, t as u16);
    unsafe { ext_0822b1f4(below, v1, 0x00000001, tag) };
    0
}

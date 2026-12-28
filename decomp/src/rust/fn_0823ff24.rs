//! S865 stock function at 0x0823ff24 — Rust port (Task
//! IR8) of the Task IJ4 readability rewrite in
//! `src/app/0823/app_fn_0823ff24.c`. Written to the Task
//! IX idiom standard v2: the retained frame is a
//! `MaybeUninit` buffer zeroed by an explicit volatile
//! loop in one scoped block; the entry arguments are
//! stored at frame +1000/1004/1008 with plain (non-
//! volatile) stores exactly as the C stores them — one
//! scoped block for the three — and the word at frame
//! +1004 is reloaded for the last callee through the
//! shared JD frame helper; the path-dependent argument
//! registers are tracked in v1/v3 as the C rewrite
//! tracks them, the 64-bit difference is formed in
//! i64 as the rewrite forms it, each FFI call in its
//! own unsafe block, control flow in safe code. Proof
//! is the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced
//! (the first callee's result is kept unless the first
//! argument's head word is zero, which forces
//! 0xFFFFFFFF, or the check callee accepts, which
//! zeroes it, or it rejects, which replaces it with the
//! 64-bit difference between the head record's +36 word
//! and the result; the last callee always runs with the
//! reloaded frame word and the tracked registers), but
//! the records' meaning is not established, so the
//! entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_frame_word, read_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_083096d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309b70(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309cb0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0830a280(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0823ff24(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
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
    // The C's plain argument stores at frame
    // +1000/1004/1008 (non-volatile in the rewrite).
    unsafe {
        core::ptr::write(frame.add(1000) as *mut u32, a0);
        core::ptr::write(frame.add(1004) as *mut u32, a1);
        core::ptr::write(frame.add(1008) as *mut u32, a2);
    }
    let fbase = frame as u32;
    let mut res = unsafe { ext_08309b70(a0, a1, a2, a3) };
    unsafe { ext_08309cb0(fbase + 1000 + 0x00000004, a1, a2, a3) };
    let mut v1 = a1;
    let head = read_word(a0);
    let mut v3 = head;
    if head == 0 {
        res = 0xFFFFFFFF;
    } else {
        v1 = read_word(head + 36);
        if unsafe { ext_083096d0(res, v1, a2, head) } != 0 {
            res = 0;
        } else {
            let f = read_word(read_word(a0) + 36);
            v3 = f;
            res = ((f as i64) - (res as i64)) as u32;
        }
    }
    unsafe { ext_0830a280(read_frame_word(frame, 1004), v1, a2, v3) };
    res
}

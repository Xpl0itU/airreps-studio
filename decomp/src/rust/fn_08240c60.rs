//! S865 stock function at 0x08240c60 — Rust port (Task
//! IR8) of the Task IJ2 readability rewrite in
//! `src/app/0824/app_fn_08240c60.c`. Written to the Task
//! IX idiom standard v2: the C's frame is a
//! function-local STATIC, so the backing store is a
//! static here too (the pack_fields_and_send__0824511c
//! precedent) — the first 1024 bytes are zeroed by an
//! explicit volatile loop in one scoped block at every
//! entry, the frame byte and word go through the shared
//! JD frame helpers (the struct base frame +1000, +12
//! in, is passed to two callees), the global stores go
//! through the shared JD volatile helpers, each FFI
//! call in its own unsafe block, control flow in safe
//! code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR8
//! / adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! byte 4 is parked at frame +1012, two setup calls and
//! a buffer call run, the global byte is set to 0x27 and
//! a register callee runs over the frame struct; on its
//! failure 0xFFFFFFFF is returned, on success the frame
//! head is stamped with the constant 0x08240CD5, a
//! computed word is stored to the global at 0x1423A428
//! and 0 is returned), but the exchange's meaning is
//! not established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{write_byte_wide, write_frame_byte, write_frame_word, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081d060c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08241650(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309040(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309920(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Frame backing store (the C's function-local static).
static mut FRAME: [u8; 2048] = [0; 2048];

#[no_mangle]
pub extern "C" fn fn_08240c60(_a0: u32, _a1: u32, a2: u32, a3: u32) -> u32 {
    let frame = core::ptr::addr_of_mut!(FRAME) as *mut u8;
    // Frame zeroing: one scoped block for the compound
    // raw operation (only the first 1024 bytes, as in
    // the C).
    unsafe {
        for off in 0..1024usize {
            core::ptr::write_volatile(frame.add(off), 0);
        }
    }
    let fbase = frame as u32;
    write_frame_byte(frame, 1012, 4);
    unsafe { ext_08309040(5, 5, a2, a3) };
    unsafe { ext_08309040(4, 5, a2, a3) };
    unsafe { ext_081d060c(1, fbase + 1000 + 12, a2, a3) };
    write_byte_wide(0x1423A42C, 0x27);
    let v = unsafe { ext_08241650(0x142077C4, fbase + 1000 + 12, 0x27, 0x1423A42C) };
    if v != 0 {
        return 0xFFFFFFFF;
    }
    write_frame_word(frame, 1000, 0x08240CD5);
    let w = unsafe { ext_08309920(0x0831683B, 0x0F, 0, 0) };
    write_word(0x1423A428, w);
    0
}

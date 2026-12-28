//! S865 stock function at 0x08236a6c — Rust port (Task IR7)
//! of the Task IJ3 readability rewrite in
//! `src/app/0823/app_fn_08236a6c.c`. Written to the Task
//! IX idiom standard v2: the frame is a `MaybeUninit`
//! buffer zeroed by an explicit volatile loop in one
//! scoped block, its field stores are the C's own
//! straight-line volatile store sequence through the
//! shared JD frame helpers (volatile stores cannot be
//! coalesced into a table materialisation — the IR6
//! 0x082d5760 lesson), each FFI call in its own unsafe
//! block, control flow in safe code. Proof is the
//! fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR7 /
//! adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! record at frame +952 is primed by a callee on its
//! +4 slot; a null first argument returns a log
//! callee's result; otherwise the record's fields are
//! stored in the C's order — 3, 1, 0xE, 0x300, 0x258,
//! 0x3E80 as words at +956..+988, the halfword 0x96 at
//! +1000, zeros at +972/+976/+980 — a callee runs on
//! the record and a final callee returns the result),
//! but the record's meaning is not established, so the
//! entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{write_frame_halfword, write_frame_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081d9428(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d96b0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08236a6c(a0: u32, _a1: u32, _a2: u32, a3: u32) -> u32 {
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
    let base = frame as u32;
    unsafe { ext_082665c0(base + 952 + 4, 0, 0x34, a3) };
    if a0 == 0 {
        return unsafe { ext_08309260(0x08338CF8, 0x06099878, 0, a3) };
    }
    unsafe { ext_08309260(0x08338CF8, 0x060998CB, 0, a3) };
    write_frame_word(frame, 956, 3);
    write_frame_word(frame, 960, 1);
    write_frame_word(frame, 964, 0xE);
    write_frame_word(frame, 968, 0x300);
    write_frame_word(frame, 984, 0x258);
    write_frame_word(frame, 988, 0x3E80);
    write_frame_halfword(frame, 1000, 0x96);
    write_frame_word(frame, 972, 0);
    write_frame_word(frame, 976, 0);
    write_frame_word(frame, 980, 0);
    let t = unsafe { ext_081d96b0(base + 952 + 4, 0x34, 0xB, 0x96) };
    unsafe { ext_081d9428(0x40, 0, t, 1) }
}

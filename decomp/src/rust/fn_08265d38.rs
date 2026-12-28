//! S865 stock function at 0x08265d38 — Rust port (Task
//! IR8) of the Task IJ2 readability rewrite in
//! `src/app/0826/app_fn_08265d38.c`. Written to the Task
//! IX idiom standard v2: the C's frame is a
//! function-local STATIC, so the backing store is a
//! static here too (the pack_fields_and_send__0824511c
//! precedent) — the first 1024 bytes are zeroed by an
//! explicit volatile loop in one scoped block at every
//! entry, and the descriptor entries are built through
//! the shared JD frame helpers in the C's order, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR8
//! / adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! table of descriptor entries at frame +944.. is built
//! from the second argument's offsets, a log call runs,
//! the +980 cell is reloaded and handed to the notify
//! callee, the table is rebuilt in a permuted order,
//! and a second log call runs; returns 3), but the
//! descriptors' meaning is not established, so the
//! entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_frame_word, write_frame_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08265d24(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Frame backing store (the C's function-local static).
static mut FRAME: [u8; 2048] = [0; 2048];

#[no_mangle]
pub extern "C" fn fn_08265d38(_a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    let frame = core::ptr::addr_of_mut!(FRAME) as *mut u8;
    // Frame zeroing: one scoped block for the compound
    // raw operation (only the first 1024 bytes, as in
    // the C).
    unsafe {
        for off in 0..1024usize {
            core::ptr::write_volatile(frame.add(off), 0);
        }
    }
    write_frame_word(frame, 944, a2);
    write_frame_word(frame, 948, a2 + 6);
    write_frame_word(frame, 980, a1);
    write_frame_word(frame, 960, a2 + 24);
    write_frame_word(frame, 964, a2 + 30);
    write_frame_word(frame, 952, a2 + 12);
    write_frame_word(frame, 956, a2 + 18);
    unsafe { ext_08309260(0x08339414, 0x060C1CC3 + 0x22D, 7, a1) };
    let cell = read_frame_word(frame, 980);
    unsafe { ext_08265d24(cell, 0x060C1CC3 + 0x22D, 7, cell) };
    write_frame_word(frame, 944, read_frame_word(frame, 980));
    write_frame_word(frame, 964, a2 + 24);
    write_frame_word(frame, 968, a2 + 30);
    write_frame_word(frame, 956, a2 + 12);
    write_frame_word(frame, 960, a2 + 18);
    write_frame_word(frame, 948, a2);
    write_frame_word(frame, 952, a2 + 6);
    unsafe { ext_08309260(0x08339414, 0x060C1CC3 + 0x287, 8, 3) };
    3
}

//! S865 stock function at 0x08240b68 — Rust port (Task
//! IR8) of the Task IJ2 readability rewrite in
//! `src/app/0824/app_fn_08240b68.c`. Written to the Task
//! IX idiom standard v2: the C's frame is a
//! function-local STATIC, so the backing store is a
//! static here too (the pack_fields_and_send__0824511c
//! precedent) — the first 1024 bytes are zeroed by an
//! explicit volatile loop in one scoped block at every
//! entry, the working byte at frame +999 is stored
//! through the shared JD frame helper (its address,
//! frame +992 +7, is passed to the first callee), the
//! global byte is read twice through the shared JD
//! volatile helper as the C reads it twice, each FFI
//! call in its own unsafe block, control flow in safe
//! code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR8
//! / adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced
//! (the first argument's low byte is parked in the
//! frame buffer, a lookup callee runs over the global
//! byte and the buffer address, and a second callee
//! runs with the reloaded global byte and the middle
//! arguments; the first callee's result is returned),
//! but the exchange's meaning is not established, so
//! the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, write_frame_byte_wide};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081d0730(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d075a(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Frame backing store (the C's function-local static).
static mut FRAME: [u8; 2048] = [0; 2048];

const GLOBAL_BYTE: u32 = 0x1423A42C;

#[no_mangle]
pub extern "C" fn fn_08240b68(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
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
    write_frame_byte_wide(frame, 999, a0);
    let b = read_byte(GLOBAL_BYTE);
    let v = unsafe { ext_081d0730(1, b, fbase + 992 + 7, 1) };
    let b2 = read_byte(GLOBAL_BYTE);
    unsafe { ext_081d075a(1, b2, a1, a2) };
    v
}

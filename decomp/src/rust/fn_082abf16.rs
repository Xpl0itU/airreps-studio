//! S865 stock function at 0x082abf16 — Rust port (Task
//! IR8) of the Task IJ4 readability rewrite in
//! `src/app/082a/app_fn_082abf16.c`. Written to the Task
//! IX idiom standard v2: the allocated buffer's header
//! fields are written through the shared JD volatile
//! helpers, each FFI call in its own unsafe block,
//! control flow in safe code. (The C rewrite's frame
//! slot only carried the size value between the calls;
//! it is the local `sz` here, as there.) Proof is the
//! fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! buffer of first-argument + 0xE bytes is allocated, 0
//! returned when the allocation fails; the buffer is
//! registered with the second callee and its header
//! halfword and three bytes planted from the
//! arguments), but the buffer's meaning is not
//! established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{write_byte, write_halfword};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309bb0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082abf16(a0: u32, a1: u32, _a2: u32, a3: u32) -> u32 {
    let sz = a0 + 0x0000000E;
    let v = unsafe { ext_08309bb0(sz, 0x00000002, sz, a3) };
    if v == 0 {
        return 0;
    }
    unsafe { ext_082665c0(v, 0, sz, a3) };
    write_halfword(v, 0x0000000C);
    write_byte(v + 12, 0x3E);
    write_byte(v + 13, a0 as u8);
    write_byte(v + 14, a1 as u8);
    v
}

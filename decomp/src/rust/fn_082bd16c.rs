//! S865 stock function at 0x082bd16c — Rust port (Task
//! IR8) of the Task IJ3 readability rewrite in
//! `src/app/082b/app_fn_082bd16c.c`. Written to the Task
//! IX idiom standard v2: the buffer fields are written
//! through the shared JD volatile helpers in the C's
//! order, each FFI call in its own unsafe block, control
//! flow in safe code. The ~0x7E argument reaches the
//! tail call untruncated (0xFFFFFF81) and is truncated
//! only at the byte store, exactly as the C rewrite
//! leaves it. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR8
//! / adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! masked flag byte at the second argument's +5 must
//! equal 0x10 with the fourth argument clear, else 0;
//! a buffer is allocated, its header halfword and bytes
//! planted, a mark byte of 0x81 or 0x01 chosen by the
//! third argument, and the buffer returned), but the
//! message's meaning is not established, so the entry
//! keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, write_byte, write_halfword};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_082abd14(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fd344(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082abc2c(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082bd16c(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let m = read_byte(a1 + 5) & 0xD0;
    if m != 0x10 || a3 != 0 {
        // SAFETY: FFI call to the chain-bound callee (stock's exit tail call).
        return unsafe { ext_081fd344(0, 0x0605AF6D, 0, m) };
    }
    let buf = unsafe { ext_082abd14(0xB, 3, a2, m) };
    if buf == 0 {
        // SAFETY: FFI call to the chain-bound callee (stock's exit tail call).
        return unsafe { ext_081fd344(0, 0x0605AFCD, 0, m) };
    }
    write_halfword(buf, 0xC);
    let p = buf + 12;
    write_byte(buf + 12, 3);
    write_byte(p + 1, 0xB);
    let mark = if a2 != 0 { 0x81u32 } else { 0x01u32 };
    write_byte(p + 2, a0 as u8);
    write_byte(p + 3, !0x7Eu8);
    write_byte(p + 4, a3 as u8);
    unsafe { ext_08309de0(buf + 0x11, 0x14242F14, 6, !0x7Eu32) };
    write_byte(p + 11, mark as u8);
    write_byte(p + 12, a3 as u8);
    // SAFETY: FFI call to the chain-bound callee (stock's exit tail call).
    unsafe { ext_082abc2c(buf, 0x14242F14, 6, !0x7Eu32) }
}

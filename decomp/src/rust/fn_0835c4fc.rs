//! S865 stock function at 0x0835c4fc — Rust port (Task IR7)
//! of the Task IJ4 readability rewrite in
//! `src/app/0835/app_fn_0835c4fc.c`. Written to the Task
//! IX idiom standard v2: the volatile stores go through
//! the shared JD helpers, each FFI call in its own
//! unsafe block, control flow in safe code. Proof is
//! the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR7 /
//! adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced
//! (three callees run in sequence on the last three
//! arguments, the third's input being the second's
//! result; four fixed register words are then written:
//! 0x1F at 0x0402445C+28, 0x040196B5 at 0x0402445C+20,
//! and 0x01000000 at 0xB0010700 and +4; the third
//! callee's result is returned; the first argument is
//! unused), but the registers' roles are not
//! established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::write_word;

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_0834baf4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835c0bc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083667e8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0835c4fc(_a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    unsafe { ext_0834baf4(0x13, a1, a2, a3) };
    let v = unsafe { ext_083667e8(0x0429025C, a1, a2, a3) };
    let w = unsafe { ext_0835c0bc(v, a1, a2, a3) };
    write_word(0x0402445C + 28, 0x1F);
    write_word(0x0402445C + 20, 0x040196B5);
    write_word(0xB0010700, 0x01000000);
    write_word(0xB0010700 + 4, 0x01000000);
    w
}

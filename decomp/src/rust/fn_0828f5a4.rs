//! S865 stock function at 0x0828f5a4 — Rust port (Task
//! NC2-C) of the C source of record in
//! `src/app/0828/app_fn_0828f5a4.c`. Written to the
//! Task IX idiom standard v2: the stream-field stores
//! go through the shared JD volatile helpers, control
//! flow in safe code. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-NC2C /
//! adjudication-nc2c.json).
//!
//! Understanding: partial — the mechanics are traced
//! (a stream-struct initialiser: the second
//! argument's low byte goes to +45, halfword 3 to
//! +42, the struct's own pointer to +36 and byte 1
//! to +41; the struct pointer is returned), but the
//! fields' meanings are not established, so the
//! entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{write_byte_wide, write_halfword_wide, write_word};

extern "C" {
    fn ext_0828f420(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0828f5a4(a0: u32, a1: u32, _a2: u32, a3: u32) -> u32 {
    write_byte_wide(a0 + 45, a1);
    write_halfword_wide(a0 + 42, 3);
    write_word(a0 + 36, a0);
    write_byte_wide(a0 + 41, 1);
    // SAFETY: FFI call to the chain-bound callee (stock's exit tail call).
    unsafe { ext_0828f420(a0, 1, 0, a3) }
}

//! S865 stock function at 0x0821e0c0 — Rust port (Task
//! IR8) of the Task IJ readability rewrite in
//! `src/app/0821/broadcast_byte_six_strided_fields__0821e0c0.c`.
//! Written to the Task IX idiom standard v2: the six
//! strided byte stores go through the shared JD
//! volatile helper, the one FFI call in its own unsafe
//! block, control flow in safe code. Proof is the
//! fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! Understanding: full — the first argument is logged,
//! then its low byte is written to six fields 20 bytes
//! apart starting at 0x142339C8 + 5; the log call's
//! result is returned.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::write_byte;

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const FIELDS: u32 = 0x142339C8;

#[no_mangle]
pub extern "C" fn broadcast_byte_six_strided_fields__0821e0c0(
    a0: u32,
    _a1: u32,
    _a2: u32,
    _a3: u32,
) -> u32 {
    let ret = unsafe { ext_08309260(0x08339484, 0x060813C8, 1, a0) };
    let b = a0 as u8;
    write_byte(FIELDS + 5, b);
    write_byte(FIELDS + 25, b);
    write_byte(FIELDS + 45, b);
    write_byte(FIELDS + 65, b);
    write_byte(FIELDS + 85, b);
    write_byte(FIELDS + 105, b);
    ret
}

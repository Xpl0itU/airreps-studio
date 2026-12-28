//! S865 stock function at 0x081f05d4 — Rust port (Task
//! IR8) of the Task IJ2 readability rewrite in
//! `src/app/081f/get_buffer_write_three_byte_header__081f05d4.c`.
//! Written to the Task IX idiom standard v2: the three
//! header bytes are written through the shared JD
//! volatile helper, each FFI call in its own unsafe
//! block, control flow in safe code. Proof is the
//! fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! Understanding: full — a buffer is obtained from the
//! first callee (failure returns 4), the three header
//! bytes are planted (first argument, the constant 7,
//! second argument), and the buffer is handed to the
//! two tail callees in sequence, the first's zero
//! result short-circuiting the second; the first tail
//! result is returned.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::write_byte;

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081ee06a(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f424a(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f4288(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn get_buffer_write_three_byte_header__081f05d4(
    a0: u32,
    a1: u32,
    a2: u32,
    a3: u32,
) -> u32 {
    let v = unsafe { ext_081f424a(1, 0x5D, 0x1C03, 3) };
    if v == 0 {
        return 4;
    }
    write_byte(v, a0 as u8);
    write_byte(v + 1, 7);
    write_byte(v + 2, a1 as u8);
    let t = unsafe { ext_081ee06a(v, a2, a3, 7) };
    if t == 0 {
        return t;
    }
    unsafe { ext_081f4288(v, a2, a3, 7) };
    t
}

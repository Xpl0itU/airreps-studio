//! S865 stock function at 0x082114b8 — Rust port (Task
//! IR8) of the Task IJ3 readability rewrite in
//! `src/app/0821/table_lookup_by_key__082114b8.c`.
//! Written to the Task IX idiom standard v2: the scan
//! is a bounded range loop in safe code, the records'
//! first bytes are read through the shared JD volatile
//! helper, each FFI call in its own unsafe block. Proof
//! is the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! Understanding: full — four records of stride 0xAC
//! from 0x14232D58 are scanned; a record whose first
//! byte is nonzero and whose +8 key block the compare
//! callee accepts (returns 0) is returned; a null key
//! argument returns 0 at once, and exhausting the table
//! logs and returns 0.

#![no_std]

#[path = "/home/hatch/workspace/airreps/mse-wt/decomp/src/rust/shared/mod.rs"]
mod shared;

use shared::read_byte;

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_0820e4ae(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const TABLE: u32 = 0x14232D58;

#[no_mangle]
pub extern "C" fn table_lookup_by_key__082114b8(
    a0: u32,
    _a1: u32,
    _a2: u32,
    a3: u32,
) -> u32 {
    if a0 == 0 {
        return 0;
    }
    let mut p = TABLE;
    for _ in 0..4u32 {
        let b = read_byte(p);
        if b != 0 && unsafe { ext_0820e4ae(p + 8, a0, 6, b) } == 0 {
            return p;
        }
        p += 0xAC;
    }
    unsafe { ext_08309260(0x08339484, 0x060756C2, 0, a3) };
    0
}

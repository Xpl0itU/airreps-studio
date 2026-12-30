//! S865 stock function at 0x081f41bc — Rust port (Task
//! IR8) of the Task IJ4 readability rewrite in
//! `src/app/081f/record_type_accept_check__081f41bc.c`.
//! Written to the Task IX idiom standard v2: the type
//! byte and value halfword are read through the shared
//! JD volatile helpers, the one FFI call in its own
//! unsafe block, control flow in safe code. Proof is
//! the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! Understanding: full — the record's +1 type byte is
//! logged; only the 0x5A type byte proceeds, and only
//! the +4 halfword values 0x210 and 0x211 are accepted,
//! returning the record pointer; everything else
//! returns 0.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_halfword_wide};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081f3ff8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f4050(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn record_type_accept_check__081f41bc(
    a0: u32,
    _a1: u32,
    a2: u32,
    _a3: u32,
) -> u32 {
    let b = read_byte(a0 + 1);
    unsafe { ext_08309260(0x083393DC, 0x0602476B, 0x00000003, b) };
    if b != 0x0000005A {
        return 0;
    }
    let h = read_halfword_wide(a0 + 4);
    // OC Phase 1 (NX R1 F13): stock tail-branches on the
    // accepted headers to the real processors with
    // (a0, a2, 3, h).
    if h == 0x00000210 {
        return unsafe { ext_081f4050(a0, a2, 0x00000003, h) };
    }
    if h == 0x00000211 {
        return unsafe { ext_081f3ff8(a0, a2, 0x00000003, h) };
    }
    0
}

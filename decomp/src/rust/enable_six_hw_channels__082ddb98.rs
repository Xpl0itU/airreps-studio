//! S865 stock function at 0x082ddb98 — Rust port (Task IR7)
//! of the Task IJ4 readability rewrite in
//! `src/app/082d/enable_six_hw_channels__082ddb98.c`.
//! Written to the Task IX idiom standard v2: the six
//! enable stores are the C's own straight-line store
//! sequence through the shared JD helper (no table — a
//! materialised store table is the IR6 memcpy lesson),
//! each FFI call in its own unsafe block, control flow
//! in safe code. Proof is the fw-opt adjudication of
//! this source through fw_opt_driver_rs.py (see
//! RESULTS-IR7 / adjudication-ir7.json).
//!
//! Understanding: full — two callees run in sequence
//! (the second on the first's result), then six enable
//! bytes at the register block 0xB0010000 offsets 962,
//! 890, 970, 898, 978, 906 are set to 1 in that order,
//! and the second callee's result is returned.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::write_byte;

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_082dde84(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08308ec0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The register block the enable bytes live in.
const BLOCK: u32 = 0xB0010000;

#[no_mangle]
pub extern "C" fn enable_six_hw_channels__082ddb98(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let u = unsafe { ext_082dde84(a0, a1, a2, a3) };
    let v = unsafe { ext_08308ec0(u, a1, a2, a3) };
    write_byte(BLOCK + 962, 1);
    write_byte(BLOCK + 890, 1);
    write_byte(BLOCK + 970, 1);
    write_byte(BLOCK + 898, 1);
    write_byte(BLOCK + 978, 1);
    write_byte(BLOCK + 906, 1);
    v
}

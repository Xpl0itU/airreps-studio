//! S865 stock function at 0x081d7508 — Rust port (Task
//! IR8) of the Task IJ3 readability rewrite in
//! `src/app/081d/bitmask_gated_byte_stores.c`. Written
//! to the Task IX idiom standard v2: the four gated
//! stores go through the shared JD volatile helper,
//! control flow in safe code, no FFI calls. (The C
//! rewrite's tail computation has no observable effect
//! and is not transcribed, as there.) Proof is the
//! fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! Understanding: full — bits 0..3 of the second
//! argument each gate one store of the first argument's
//! low byte into the block at 0x14209F80, at offsets
//! 72, 120, 168 and 216 (the render's sh_lsl sign tests
//! are the plain bit tests the rewrite states); then
//! (OC Phase 1, NX R1 F2) the unconditional tail call
//! to 0x081d9428 supplies the return value.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::write_byte;

const BLOCK: u32 = 0x14209F80;

// OC Phase 1 (NX R1 F2): stock ends in an unconditional
// tail branch to 0x081d9428 with (0x21, 0, a0 | (a1 << 16), 0).
extern "C" {
    fn ext_081d9428(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn bitmask_gated_byte_stores(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    if (a1 & 1) != 0 {
        write_byte(BLOCK + 72, a0 as u8);
    }
    if (a1 & 2) != 0 {
        write_byte(BLOCK + 120, a0 as u8);
    }
    if (a1 & 4) != 0 {
        write_byte(BLOCK + 168, a0 as u8);
    }
    if (a1 & 8) != 0 {
        write_byte(BLOCK + 216, a0 as u8);
    }
    unsafe { ext_081d9428(0x21, 0, a0 | (a1 << 16), 0) }
}

//! S865 stock function at 0x082dde84 — Rust port (Task IR7)
//! of the Task IJ2 readability rewrite in
//! `src/app/082d/init_hw_limit_registers.c`. Written to
//! the Task IX idiom standard v2: the stores are the
//! C's own straight-line volatile store sequence
//! through the shared JD helpers, no callees, control
//! flow in safe code. Proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR7 / adjudication-ir7.json).
//!
//! Understanding: full — two register blocks are
//! primed with limit values: at 0xB0010000 the halfwords
//! 0x1C at +440, 0x18 at +444, 0x2A4 at +452, 0xB30 at
//! +460, zero words at +448/+456/+464 and the byte 7 at
//! +468; at 0x14245FFC the halfwords 0x18 at +12, 0x2A4
//! at +14, 0xB30 at +16 and zero words at +0/+4/+8, all
//! in the C's store order. The first argument is
//! returned; the other three are unused.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{write_byte_wide, write_halfword, write_word};

/// The first register block.
const B1: u32 = 0xB0010000;
/// The second register block.
const B2: u32 = 0x14245FFC;

#[no_mangle]
pub extern "C" fn init_hw_limit_registers__082dde84(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    write_halfword(B1 + 440, 0x1C);
    write_halfword(B1 + 444, 0x18);
    write_halfword(B2 + 12, 0x18);
    write_halfword(B1 + 452, 0x2A4);
    write_halfword(B2 + 14, 0x2A4);
    write_halfword(B1 + 460, 0xB30);
    write_halfword(B2 + 16, 0xB30);
    write_word(B1 + 448, 0);
    write_word(B2, 0);
    write_word(B1 + 456, 0);
    write_word(B2 + 4, 0);
    write_word(B1 + 464, 0);
    write_word(B2 + 8, 0);
    write_byte_wide(B1 + 468, 7);
    a0
}

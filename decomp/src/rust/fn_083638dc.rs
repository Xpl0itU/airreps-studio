//! S865 stock function at 0x083638dc — Rust port (Task
//! NC2-C) of the C source of record in
//! `src/app/0836/app_fn_083638dc.c`. Written to the
//! Task IX idiom standard v2: every register
//! read-modify-write goes through the shared JD
//! volatile helpers in the C's exact sequence (the
//! set-then-clear pulses on the control registers
//! are kept as separate operations, as the C writes
//! them), control flow in safe code. Proof is the
//! fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-NC2C /
//! adjudication-nc2c.json).
//!
//! Understanding: partial — the mechanics are traced
//! (control register 1416 of the baseband block
//! 0xB0010000 is pulsed on bits 0x40 and 0x10,
//! register 1392 is pulsed on bit 0x02 and then set
//! on bit 0x02000000; the period registers are
//! programmed from the link byte at +22: register
//! 1360's low 21 bits take ((byte - 1) & 0x1FFFFF) *
//! 0x4E2 (masked to 21 bits) and register 1364's low
//! 21 bits take that stored value minus 0x270;
//! finally bit 0 is set in registers 1416, 1368 and
//! 1392, bytes 1342 and 1343 are set to 1, and bit 0
//! is set in register 1396; the link pointer is
//! returned), but the registers' meanings are not
//! established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_word, write_byte_wide, write_word};

const BASEBAND: u32 = 0xB0010000;
const FIELD_MASK: u32 = 0x001FFFFF;

#[no_mangle]
pub extern "C" fn fn_083638dc(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    write_word(BASEBAND + 1416, read_word(BASEBAND + 1416) | 0x40);
    write_word(BASEBAND + 1416, read_word(BASEBAND + 1416) & !0x40);
    write_word(BASEBAND + 1416, read_word(BASEBAND + 1416) | 0x10);
    write_word(BASEBAND + 1416, read_word(BASEBAND + 1416) & !0x10);
    write_word(BASEBAND + 1392, read_word(BASEBAND + 1392) | 0x02);
    write_word(BASEBAND + 1392, read_word(BASEBAND + 1392) & !0x02);
    write_word(BASEBAND + 1392, read_word(BASEBAND + 1392) | 0x02000000);
    let scaled = ((read_byte(a0 + 22).wrapping_sub(1)) & FIELD_MASK).wrapping_mul(0x4E2);
    let reg_1360 = read_word(BASEBAND + 1360);
    write_word(
        BASEBAND + 1360,
        (reg_1360 & !FIELD_MASK) | (scaled & FIELD_MASK),
    );
    let stored = read_word(BASEBAND + 1360) & FIELD_MASK;
    let offset = stored.wrapping_add(!0x270);
    let reg_1364 = read_word(BASEBAND + 1364);
    write_word(
        BASEBAND + 1364,
        (reg_1364 & !FIELD_MASK) | (offset & FIELD_MASK),
    );
    write_word(BASEBAND + 1416, read_word(BASEBAND + 1416) | 1);
    write_word(BASEBAND + 1368, read_word(BASEBAND + 1368) | 1);
    write_word(BASEBAND + 1392, read_word(BASEBAND + 1392) | 1);
    write_byte_wide(BASEBAND + 1342, 1);
    write_byte_wide(BASEBAND + 1343, 1);
    write_word(BASEBAND + 1396, read_word(BASEBAND + 1396) | 1);
    a0
}

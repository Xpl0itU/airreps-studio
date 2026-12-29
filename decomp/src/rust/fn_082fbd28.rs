//! S865 stock function at 0x082fbd28 — Rust port (Task
//! NC2-C) of the C source of record in
//! `src/app/082f/app_fn_082fbd28.c`. Written to the
//! Task IX idiom standard v2: the register and state
//! accesses go through the shared JD volatile
//! helpers (the render's sh_lsr is the shared
//! arm_lsr, whose carry side channel the C never
//! reads here; its flag-arithmetic equality test is
//! stated as the comparison it computes), each FFI
//! call in its own unsafe block, control flow in safe
//! code. The render's frame record is written but
//! never passed to a callee, so the port keeps only
//! the live state. Proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-NC2C / adjudication-nc2c.json).
//!
//! Understanding: partial — the mechanics are traced
//! (the audio register words at 0xA2000000 and
//! 0xA20A0200 are read; with a null output pointer
//! the second register's inverted bit 0 is returned
//! after a report call to 0x08235900 with the first
//! register's low halfword; otherwise the first
//! register's low halfword and the second's bit 0 go
//! to the output's +0/+2, the register at 0xA2010000
//! is shifted right 8 and its bits 0/2 tested — the
//! (bits == 0) flag goes to state byte 0x14247302 and
//! a (low 3 bits == 5) flag to 0x14247303 — the
//! register is re-read and reported through
//! 0x08235958, the stored flag byte is read back,
//! inverted into the output's +2, the output halfword
//! is reported through 0x08235900 and the flag byte
//! is returned), but the registers' field meanings
//! are not established, so the entry keeps its fn_
//! name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{arm_lsr, read_byte, read_halfword_wide, read_word, write_byte_wide, write_halfword_wide};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08235900(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08235958(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const REG_A: u32 = 0xA2000000;
const REG_B: u32 = 0xA20A0200;
const REG_C: u32 = 0xA2010000;
const FLAG_A: u32 = 0x14247302;
const FLAG_B: u32 = 0x14247303;

#[no_mangle]
pub extern "C" fn fn_082fbd28(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let reg_a = read_word(REG_A);
    let reg_b = read_word(REG_B);
    if a0 == 0 {
        let flag = (reg_b ^ 1) & 1;
        unsafe { ext_08235900(0, 0x06097A99, 3, reg_a & 0xFFFF) };
        return flag;
    }
    write_halfword_wide(a0, reg_a);
    write_byte_wide(a0 + 2, reg_b & 1);
    let shifted = arm_lsr(read_word(REG_C), 8);
    let bits_0_2 = shifted & 5;
    let flag_b = if bits_0_2 == 0 {
        1
    } else if (shifted & 7) == 5 {
        1
    } else {
        0
    };
    write_byte_wide(FLAG_A, if bits_0_2 == 0 { 1 } else { 0 });
    write_byte_wide(FLAG_B, flag_b);
    let reg_c = read_word(REG_C);
    unsafe { ext_08235958(0, 0x06095841, 2, reg_c) };
    let stored = read_byte(FLAG_B);
    write_byte_wide(a0 + 2, stored ^ 1);
    let out_half = read_halfword_wide(a0);
    unsafe { ext_08235900(0, 0x06097A99, 3, out_half) };
    stored
}

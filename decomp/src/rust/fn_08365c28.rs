//! S865 stock function at 0x08365c28 — Rust port (Task
//! IR9) of the Task IJ2 readability rewrite in
//! `src/app/0836/app_fn_08365c28.c`. Written to the Task
//! IX idiom standard v2: all memory access through the
//! shared JD volatile helpers, control flow in safe
//! code. The divisions are the rewrite's own signed
//! divisions (a zero divisor yields zero, as written),
//! and the duplicated halfword load at the base2 table
//! is the rewrite's duplicated load, kept. Proof is
//! the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR9 /
//! adjudication-ir9.json).
//!
//! Understanding: partial — the mechanics are traced
//! (a quotient of the first argument by a fixed divisor
//! byte is clamped to a fixed cap byte and indexes two
//! halfword tables whose entries land at a destination
//! record's +20 and in the device word at 0xB1000034;
//! a mode/sub-mode pair at 0x14245EE4 selects the byte
//! stored at the destination's +36 — a transformed
//! table byte, or the constants 0xE1 / 0xF7 — and the
//! second argument's value sets or clears two bits of
//! the device word at 0xB1000000; the index is
//! returned), but the record's meaning is not
//! established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_halfword_wide, read_word, write_byte, write_halfword, write_word};

const CAP_ADDR: u32 = 0x14208924;
const DIV_ADDR: u32 = 0x1420891D;
const MODE_ADDR: u32 = 0x14245EE4;

#[no_mangle]
pub extern "C" fn fn_08365c28(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    let hi = read_byte(CAP_ADDR);
    let div = read_byte(DIV_ADDR);
    let mut q = if div == 0 {
        0
    } else {
        ((a0 as i32) / (div as i32)) as u32
    };
    q &= 0xFF;
    if q >= hi {
        q = hi;
    }
    let mode = read_byte(MODE_ADDR);
    if mode != 0 {
        let sub = read_byte(MODE_ADDR + 1);
        if sub == 2 && div > 1 {
            let t = read_byte(0x14208925) >> 2;
            let q2 = if t == 0 {
                0
            } else {
                ((a0 as i32) / (t as i32)) as u32
            };
            q = q2 & 0xFF;
        }
    }
    let idx = ((q << 16) as i32) >> 16;
    let tbl = read_word(0x14241D8C);
    let dst = read_word(0x14208948);
    let val = read_halfword_wide(tbl.wrapping_add((idx << 1) as u32));
    write_halfword(dst + 20, val as u16);
    let byte = if mode == 0 {
        let p2 = read_word(0x14241DC8);
        let b2 = read_byte(p2 + q);
        ((b2 << 1) | !0x5Eu32) as u8
    } else {
        let sub2 = read_byte(MODE_ADDR + 1);
        if sub2 > 1 {
            if sub2 != 2 {
                let p2 = read_word(0x14241DC8);
                let b2 = read_byte(p2 + q);
                ((b2 << 1) | !0x5Eu32) as u8
            } else {
                0xE1
            }
        } else {
            0xF7
        }
    };
    write_byte(dst + 36, byte);
    let base2 = read_word(0x14241D50);
    let lo = read_halfword_wide(base2.wrapping_add((idx << 1) as u32));
    let hi2 = read_halfword_wide(base2.wrapping_add((idx << 1) as u32));
    write_word(0xB1000034, (lo & 0xFFFF) | (hi2 << 16));
    let set = (a1 == 8) || (a1 > 6 && (a1 & 1) != 0);
    let w = read_word(0xB1000000);
    if set {
        write_word(0xB1000000, w | 0x30);
    } else {
        write_word(0xB1000000, (w & !0x30) | 0x20);
    }
    idx as u32
}

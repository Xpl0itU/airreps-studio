//! S865 stock function at 0x082e5e74 — Rust port (Task
//! IR9) of the Task IJ3 readability rewrite in
//! `src/app/082e/app_fn_082e5e74.c`. Written to the Task
//! IX idiom standard v2: all memory access through the
//! shared JD volatile helpers, control flow in safe
//! code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR9
//! / adjudication-ir9.json).
//!
//! Understanding: partial — the mechanics are traced
//! (pure bit-field extraction from the argument into
//! the fixed record at 0x1424603C: shifted fields land
//! at +10 and +11, a five-source bit combination at
//! +12, the 9-bit field at +8 as a halfword, the whole
//! word at +4, and a second combination — which is
//! also the return value — at +13), but what the
//! fields mean is not established, so the entry keeps
//! its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{write_byte, write_halfword, write_word};

const RECORD: u32 = 0x1424603C;

#[no_mangle]
pub extern "C" fn fn_082e5e74(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    write_byte(RECORD + 10, ((a0 >> 23) & 0x1F) as u8);
    write_byte(RECORD + 11, ((a0 >> 19) & 0xF) as u8);
    let f6 = (a0 >> 3) & 0xFF;
    let f3 = (a0 >> 4) & 0xFF;
    let f5 = (a0 >> 2) & 0xFF;
    let f4 = (a0 >> 1) & 0xFF;
    let b12 = (f3 & 0x10) | (f6 & 8) | (a0 & 1) | (f5 & 4) | (f4 & 2);
    write_byte(RECORD + 12, b12 as u8);
    write_halfword(RECORD + 8, ((a0 >> 10) & 0x1FF) as u16);
    write_word(RECORD + 4, a0);
    let ret = ((a0 >> 5) & 0x10) | ((a0 >> 7) & 0x40) | ((a0 >> 6) & 0x20);
    let b13 = (f3 & 8) | ret | (f6 & 4) | (f5 & 2) | (f4 & 1);
    write_byte(RECORD + 13, b13 as u8);
    ret
}

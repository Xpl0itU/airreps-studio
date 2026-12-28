//! S865 stock function at 0x082b30e2 — Rust port (Task IR7)
//! of the Task IJ4 readability rewrite in
//! `src/app/082b/app_fn_082b30e2.c`. Written to the Task
//! IX idiom standard v2: every volatile access goes
//! through the shared JD helpers, no callees, control
//! flow in safe code. The return value is the
//! destination-plus-offset the loop leaves, tracked
//! explicitly as the IJ4 header records it. Proof is
//! the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR7 /
//! adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced
//! (the destination is the word at the first argument
//! +224; the halfwords at the second argument +1/+3/
//! +5/+7 land at the destination +43/+45/+47/+49 and
//! its byte +9 at +55; a six-step loop then copies the
//! halfwords at the second argument +(j<<1)+4 to the
//! destination +(j<<2)+3 for j = 4..9, leaving the
//! return value at the destination +36; finally the
//! destination's byte +1 has its bits 1 and 2 set; the
//! last two arguments are unused), but the records'
//! roles are not established, so the entry keeps its
//! fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_halfword, read_word, write_byte, write_halfword};

#[no_mangle]
pub extern "C" fn fn_082b30e2(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    let dst = read_word(a0 + 224);
    write_halfword(dst + 43, read_halfword(a1 + 1));
    write_halfword(dst + 45, read_halfword(a1 + 3));
    write_halfword(dst + 47, read_halfword(a1 + 5));
    write_halfword(dst + 49, read_halfword(a1 + 7));
    write_byte(dst + 55, read_byte(a1 + 9) as u8);
    let mut ret = a0;
    for i in 0..6u32 {
        let j = i + 4;
        ret = dst + (j << 2);
        write_halfword(ret + 3, read_halfword(a1 + (j << 1) + 4));
    }
    let b = read_byte(dst + 1);
    write_byte(dst + 1, ((b & !6) | 6) as u8);
    ret
}

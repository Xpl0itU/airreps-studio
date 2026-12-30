//! S865 stock function at 0x082d4994 — Rust port (Task
//! IR8) of the Task IJ3 readability rewrite in
//! `src/app/082d/app_fn_082d4994.c`. Written to the Task
//! IX idiom standard v2: every field transfer between
//! the record and the destination goes through the
//! shared JD volatile helpers in the C's order (the
//! C's two dead loads are kept as volatile reads, as
//! the rewrite keeps them), the one FFI call in its own
//! unsafe block, control flow in safe code. Proof is
//! the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! record pointer is loaded from the first argument's
//! +684 word; the destination is the second argument
//! plus the halfword it points at; a fixed set of
//! record fields is copied into the destination with
//! three constant bytes planted at +4/+6/+7 and the
//! +18 halfword taken through the record's +8 pointer),
//! but the structures' meaning is not established, so
//! the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{
    read_byte, read_halfword, read_halfword_wide, read_word, write_byte, write_byte_wide,
    write_halfword, write_word,
};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081fd344(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d11a0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082d4994(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    let rec = read_word(a0 + 684);
    let n = read_halfword_wide(a1);
    let _ = read_word(rec + 28);
    let dst = n + a1;
    let _ = read_byte(a0 + 4);
    let h18 = read_halfword_wide(dst + 18);
    unsafe { ext_081fd344(0, 0x060CB854, 3, h18) };
    write_byte(dst + 4, 0x14);
    write_byte(dst + 6, 0x10);
    write_byte(dst + 7, 0);
    write_word(dst + 11, read_word(rec + 20));
    write_byte_wide(dst + 8, read_byte(rec + 13));
    write_byte_wide(dst + 9, read_byte(rec + 16));
    write_byte_wide(dst + 10, read_byte(rec + 17));
    write_byte_wide(dst + 15, read_byte(rec + 12));
    write_byte_wide(dst + 16, read_byte(rec + 14));
    write_byte_wide(dst + 17, read_byte(rec + 15));
    let p8 = read_word(rec + 8);
    let inner = read_halfword(p8);
    write_halfword(dst + 18, inner);
    // SAFETY: FFI call to the chain-bound callee (stock's exit tail call).
    unsafe { ext_082d11a0(a1, 6, 3, inner as u32) }
}

//! S865 stock function at 0x082b8f64 — Rust port (Task
//! IR9) of the Task IJ4 readability rewrite in
//! `src/app/082b/app_fn_082b8f64.c`. Written to the Task
//! IX idiom standard v2: all memory access through the
//! shared JD volatile helpers (the halfword accesses
//! keep the C's access widths at the computed offsets),
//! the FFI call in its own unsafe block, control flow
//! in safe code. Proof is the fw-opt adjudication of
//! this source through fw_opt_driver_rs.py (see
//! RESULTS-IR9 / adjudication-ir9.json).
//!
//! Understanding: partial — the mechanics are traced
//! (a callee first runs over the third argument's
//! buffer; the byte 0x26 is stamped at the buffer's
//! head-halfword offset; five halfwords from the first
//! argument's +180..+188 are copied to the successive
//! odd offsets past that point; the third argument is
//! returned), but the record's meaning is not
//! established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_halfword, read_halfword_wide, write_byte, write_halfword};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_082cf634(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d11a0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082b8f64(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    unsafe { ext_082cf634(a1, 0, 0x0B, a2) };
    let h = read_halfword_wide(a2);
    write_byte(a2 + h, 0x26);
    let end = a2 + h;
    write_halfword(end + 1, read_halfword(a0 + 180));
    write_halfword(end + 3, read_halfword(a0 + 182));
    write_halfword(end + 5, read_halfword(a0 + 184));
    write_halfword(end + 7, read_halfword(a0 + 186));
    let last = read_halfword(a0 + 188);
    write_halfword(end + 9, last);
    // SAFETY: FFI call to the chain-bound callee (stock's exit tail call).
    unsafe { ext_082d11a0(a2, 2, last as u32, end) }
}

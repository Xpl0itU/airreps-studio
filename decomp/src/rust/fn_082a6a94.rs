//! S865 stock function at 0x082a6a94 — Rust port (Task
//! IR9) of the Task IJ4 readability rewrite in
//! `src/app/082a/app_fn_082a6a94.c`. Written to the Task
//! IX idiom standard v2: all memory access through the
//! shared JD volatile helpers, each FFI call in its own
//! unsafe block, control flow in safe code. Proof is
//! the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR9 /
//! adjudication-ir9.json).
//!
//! Understanding: partial — the mechanics are traced
//! (a callee allocates a header; the header pointer p
//! is the allocation plus its own head halfword; a
//! fixed byte pair (0xDC, 5) is stamped at p+6, bytes
//! from the constant record at 0x0832E936 are copied
//! to p+8 and, widened to halfwords, to p+9 and p+11 —
//! the two trailing callees receive those same two
//! bytes and p; returns 0, or 1 when the allocation
//! fails), but the record's meaning is not established,
//! so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_halfword_wide, write_byte, write_halfword};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_082abc2c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082abdb2(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const SOURCE_RECORD: u32 = 0x0832E936;

#[no_mangle]
pub extern "C" fn fn_082a6a94(a0: u32, _a1: u32, a2: u32, a3: u32) -> u32 {
    let v = unsafe { ext_082abdb2(0x1005, 8, a2, a3) };
    if v == 0 {
        return 1;
    }
    let p = v.wrapping_add(read_halfword_wide(v));
    write_byte(p + 6, !0x23u8);
    write_byte(p + 7, 5);
    write_byte(p + 8, read_byte(SOURCE_RECORD + 5) as u8);
    let b6 = read_byte(SOURCE_RECORD + 6);
    let b4 = read_byte(SOURCE_RECORD + 4);
    write_halfword(p + 9, b6 as u16);
    write_halfword(p + 11, b4 as u16);
    unsafe { ext_08309150(a0, b6, b4, p) };
    unsafe { ext_082abc2c(v, b6, b4, p) };
    0
}

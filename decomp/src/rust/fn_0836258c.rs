//! S865 stock function at 0x0836258c — Rust port (Task
//! IR9) of the Task IJ4 readability rewrite in
//! `src/app/0836/app_fn_0836258c.c`. Written to the Task
//! IX idiom standard v2: all memory access through the
//! shared JD volatile helpers, each FFI call in its own
//! unsafe block, control flow in safe code. Proof is
//! the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR9 /
//! adjudication-ir9.json).
//!
//! Understanding: partial — the mechanics are traced
//! (the slot at 0x14245D34 + 12*a1 is probed by a first
//! callee — failure returns 0 — and fetched by a
//! second; the fetched record's +16 halfword is copied
//! to +14, a flag byte at +12 records whether it is
//! nonzero (3 or 1), +13 takes the first argument's
//! high nibble over tag 3, +11 is cleared, and the
//! record pointer is returned), but the record's
//! meaning is not established, so the entry keeps its
//! fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_halfword_wide, write_byte, write_halfword};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08346f84(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083472b8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const TABLE: u32 = 0x14245D34;

#[no_mangle]
pub extern "C" fn fn_0836258c(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let idx3 = a1.wrapping_add(a1 << 1);
    let slot = TABLE + (idx3 << 2);
    if unsafe { ext_083472b8(slot, idx3, a2, a3) } == 0 {
        return 0;
    }
    let v = unsafe { ext_08346f84(slot, idx3, a2, a3) };
    let h = read_halfword_wide(v + 16);
    write_halfword(v + 14, h as u16);
    write_byte(v + 12, if h != 0 { 3 } else { 1 });
    write_byte(v + 13, ((a0 << 4) | 3) as u8);
    write_byte(v + 11, 0);
    v
}

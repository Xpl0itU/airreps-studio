//! S865 stock function at 0x0835f558 — Rust port (Task
//! IR9) of the Task IJ3 readability rewrite in
//! `src/app/0835/app_fn_0835f558.c`. Written to the Task
//! IX idiom standard v2: all memory access through the
//! shared JD volatile helpers, each FFI call in its own
//! unsafe block, control flow in safe code. The signed
//! test is on the shared helper's sign-extended byte
//! read, the render's own form. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR9 /
//! adjudication-ir9.json).
//!
//! Understanding: partial — the mechanics are traced
//! (the object's head halfword locates its tail record;
//! a log callee reports the tail's +2 halfword; a
//! per-byte table at the fixed base 0x04025B98 (stride
//! 0x1B4, word offset 1412) yields a pointer whose +192
//! word receives the doubled halfword; when the signed
//! byte at the base +340 is negative, a buffer is
//! allocated, stamped with a fixed header at its own
//! head-halfword offset, filled from the tail record,
//! and submitted; the first callee's result is
//! returned on the non-negative path), but the record's
//! meaning is not established, so the entry keeps its
//! fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_halfword_wide, read_sbyte, read_word, write_byte, write_halfword, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08347138(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08364e20(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08366168(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const BASE: u32 = 0x04025B98;

#[no_mangle]
pub extern "C" fn fn_0835f558(a0: u32, _a1: u32, _a2: u32, a3: u32) -> u32 {
    let hw0 = read_halfword_wide(a0);
    let base = a0.wrapping_add(hw0);
    let b = read_byte(base.wrapping_sub(2));
    let hw2 = read_halfword_wide(base + 2);
    let ret = unsafe { ext_08366168(1, 0x060D01E6, 1, hw2) };
    let prod = 0x1B4u32.wrapping_mul(b).wrapping_add(BASE);
    let w = read_word(prod + 1412);
    write_word(w + 192, hw2 << 1);
    let s8 = read_sbyte(BASE + 340);
    if s8 >= 0 {
        return ret;
    }
    let buf = unsafe { ext_08364e20(0xC, w, BASE, s8 as u32) };
    if buf == 0 {
        return 0;
    }
    let hw = read_halfword_wide(buf);
    write_word(buf + hw, 0x0009_0008);
    let e = buf + hw;
    write_byte(e + 4, 0x23);
    write_halfword(e + 6, 8);
    let hw2b = read_halfword_wide(base + 2);
    write_word(e + 8, hw2b);
    unsafe { ext_08347138(0x14245EA8, buf, hw2b, e) };
    unsafe { ext_08366168(1, 0x060D0223, 0, a3) }
}

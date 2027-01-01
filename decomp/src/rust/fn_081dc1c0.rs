//! S865 stock function at 0x081dc1c0 — Rust port (Task
//! IR8) of the Task IJ3 readability rewrite in
//! `src/app/081d/app_fn_081dc1c0.c`. Written to the Task
//! IX idiom standard v2: the fixed block at 0x1420A75C
//! is read and written through the shared JD volatile
//! helpers with each reload the C performs kept as its
//! own read, each FFI call in its own unsafe block, the
//! signed arithmetic in safe code (the sign-extended
//! product and the (q << 16) >> 16 narrowing are value
//! operations transcribed in the rewrite's own form).
//! Proof is the fw-opt adjudication of this source
//! through fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! byte of the block feeds a lookup; the result less 1,
//! masked to 16 bits, selects between 0 and the result
//! at the 0x1F boundary; a signed product of the second
//! lookup's low halfword adjusts the selection into the
//! word stored at block +16 and the halfword stored in
//! the byte-indexed slot), but the computation's
//! meaning is not established, so the entry keeps its
//! fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_halfword_wide, write_byte, write_halfword, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081dbaf8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081dc0e0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32, _: u32) -> u32;
}

const G: u32 = 0x1420A75C;

#[no_mangle]
pub extern "C" fn fn_081dc1c0(_a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    let b1 = read_byte(G + 1);
    write_byte(G + 2, 0);
    let t = unsafe { ext_081dc0e0(b1, a1, a2, 0) };
    let d = (t - 1) & 0xFFFF;
    let sel = if d >= 0x1F { 0 } else { t };
    let b1b = read_byte(G + 1);
    let u = unsafe { ext_081dbaf8(b1b, sel, a2, d) };
    let mut m = ((u & 0xFFFF) as i16 as i32) * ((0x72i16) as i32);
    if m < 0 {
        m += 3;
    }
    let h14 = read_halfword_wide(G + 14);
    let q = (sel as i32 + (m >> 2)) as u32;
    let q16 = (((q << 16) as i32) >> 16) as u32;
    write_word(G + 16, q16 * h14);
    let b1c = read_byte(G + 1);
    let slot = G + (b1c << 1);
    write_halfword(slot + 6, q16 as u16);
    let b2 = read_byte(G + 2);
    // OZ P1-L5B fix (ASM-AUDIT-P1K4 §4.1): stock stores
    // the packed q16 at [sp] as the log call's fifth,
    // stack-passed argument and calls by BL; the port
    // dropped the stack argument and its tail expression
    // compiled to a sibling call of the veneer. Pass q16
    // as the fifth argument, bind the result and take a
    // volatile post-call reload (P1-H form).
    let res = unsafe { ext_08309260(0x08338DBC, 0x0600F35F, 2, b2, q16) };
    let _ = read_byte(G + 2);
    res
}

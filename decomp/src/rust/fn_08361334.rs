//! S865 stock function at 0x08361334 — Rust port (Task IR7)
//! of the Task IJ2 readability rewrite in
//! `src/app/0836/app_fn_08361334.c`. Written to the Task
//! IX idiom standard v2: every volatile access goes
//! through the shared JD helpers, each FFI call in its
//! own unsafe block, control flow in safe code. Proof
//! is the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR7 /
//! adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! callee on the object's +0xA8/+0x88 fields returns a
//! value scaled by the byte at +202 plus 0xFA and
//! divided by 0xF4240, plus the halfword at +200 and an
//! adjustment of 0x10 or 0x08 by whether the value
//! exceeds 0x1388; the sum is clamped to half the word
//! at +124 — a word a log callee reports when it is at
//! most 0x15 — and feeds two callees; a bit extracted
//! through the pointer at +212 then splits a total
//! into a quotient stored shifted at +184 and a
//! remainder stored doubled at +188), but the object's
//! field roles are not established, so the entry keeps
//! its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_halfword_wide, read_word, write_halfword, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_0835e6c4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e6f4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e764(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08366848(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08361334(a0: u32, _a1: u32, a2: u32, a3: u32) -> u32 {
    let t = unsafe { ext_0835e764(a0 + 0xA8, a0 + 0x88, a2, a3) };
    let adj = if t > 0x1388 { 0x10 } else { 0x08 };
    let prod = t * (read_byte(a0 + 202) + 0xFA);
    let mut sum = prod / 0xF4240 + read_halfword_wide(a0 + 200) + adj;
    let fld = read_word(a0 + 124);
    let half = fld >> 1;
    if fld <= 0x15 {
        unsafe { ext_08366848(0x0832E881, 0x08331573, 0xBC, fld) };
    }
    if sum > half {
        sum = half;
    }
    let argp = a0 + 0x90;
    unsafe { ext_0835e6f4(sum, argp, a0 + 0x88, fld) };
    let ret = unsafe { ext_0835e6c4(0x0F, argp, a0 + 0x98, fld) };
    let p = read_word(a0 + 212);
    let bit = (read_byte(p + 8) >> 1) & 1;
    let tot = (0x40 >> bit) + (sum << 1);
    let quot = tot / 0x4E2;
    write_word(a0 + 184, quot << 2);
    write_halfword(a0 + 188, ((tot - 0x4E2 * quot) << 1) as u16);
    ret
}

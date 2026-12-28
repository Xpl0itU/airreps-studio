//! S865 stock function at 0x082dc4ec — Rust port (Task IR7)
//! of the Task IJ4 readability rewrite in
//! `src/app/082d/app_fn_082dc4ec.c`. Written to the Task
//! IX idiom standard v2: every volatile access goes
//! through the shared JD helpers, each FFI call in its
//! own unsafe block, control flow in safe code. Proof
//! is the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR7 /
//! adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced
//! (three sections gated by the flag bytes at the first
//! argument +228, +236 and +221 each build part of an
//! output record at the second argument from a
//! length-prefixed block reached through the pointer
//! beside the flag: section one fills +44..+56 with a
//! byte, five halfwords and the sibling byte at +229,
//! logging first; section two fills +58..+64 with five
//! bytes and a halfword and its log result becomes the
//! running return; section three fills +42/+43 and
//! +38..+40; a clear flag stores the flag itself at the
//! section's first output byte; the return is the last
//! log result that ran, or the first argument), but
//! the record's protocol role is not established, so
//! the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_halfword, read_halfword_wide, read_word, write_byte, write_halfword};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081fd344(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082dc4ec(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    let mut ret = a0;
    let b228 = read_byte(a0 + 228);
    if b228 == 0 {
        write_byte(a1 + 44, b228 as u8);
    } else {
        ret = unsafe { ext_081fd344(1, 0x060CE980, 0, b228) };
        let p = read_word(a0 + 232);
        let q = p + read_halfword_wide(p);
        write_byte(a1 + 44, 1);
        write_byte(a1 + 45, read_byte(a0 + 229) as u8);
        write_byte(a1 + 46, read_byte(q + 5) as u8);
        write_halfword(a1 + 48, read_halfword(q + 6));
        write_halfword(a1 + 50, read_halfword(q + 8));
        write_halfword(a1 + 52, read_halfword(q + 10));
        write_halfword(a1 + 54, read_halfword(q + 12));
        write_halfword(a1 + 56, read_halfword(q + 14));
    }
    let b236 = read_byte(a0 + 236);
    if b236 == 0 {
        write_byte(a1 + 58, b236 as u8);
    } else {
        let p = read_word(a0 + 240);
        let q = p + read_halfword_wide(p);
        write_byte(a1 + 58, 1);
        write_byte(a1 + 59, read_byte(q + 1) as u8);
        write_byte(a1 + 60, read_byte(q + 2) as u8);
        write_byte(a1 + 61, read_byte(q + 3) as u8);
        write_byte(a1 + 62, read_byte(q + 4) as u8);
        write_byte(a1 + 63, read_byte(q + 5) as u8);
        write_halfword(a1 + 64, read_halfword(q + 6));
        ret = unsafe { ext_081fd344(1, 0x060CE9C0, 6, read_byte(q + 1)) };
    }
    let b221 = read_byte(a0 + 221);
    if b221 == 0 {
        write_byte(a1 + 42, b221 as u8);
        return ret;
    }
    ret = unsafe { ext_081fd344(1, 0x060CEA10, 0, b221) };
    let p = read_word(a0 + 224);
    let q = p + read_halfword_wide(p);
    write_byte(a1 + 42, 1);
    write_byte(a1 + 43, read_byte(a0 + 222) as u8);
    write_byte(a1 + 38, read_byte(q + 2) as u8);
    write_byte(a1 + 39, read_byte(q + 3) as u8);
    write_halfword(a1 + 40, read_halfword(q + 4));
    ret
}

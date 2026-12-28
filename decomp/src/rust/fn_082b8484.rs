//! S865 stock function at 0x082b8484 — Rust port (Task IR7)
//! of the Task IJ4 readability rewrite in
//! `src/app/082b/app_fn_082b8484.c`. Written to the Task
//! IX idiom standard v2: every volatile access goes
//! through the shared JD helpers, each FFI call in its
//! own unsafe block, control flow in safe code. Proof
//! is the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR7 /
//! adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! lookup callee with the constants 0x14 and 0x18
//! returns a record — null returns 0 — whose length
//! halfword plus 2 gives a tail slot; a halfword
//! reached through the word at the first argument +424
//! is stored at the tail +2, the second argument's low
//! byte at the tail +1, a callee runs over the record
//! with the halfword and the tail, and 1 is returned),
//! but the record's role is not established, so the
//! entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_halfword_wide, read_word, write_byte, write_halfword};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_082abc2c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082abf16(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082b8484(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let v = unsafe { ext_082abf16(0x14, 0x18, a2, a3) };
    if v == 0 {
        return 0;
    }
    let e = v + 2 + read_halfword_wide(v);
    let h = read_halfword_wide(read_word(a0 + 424));
    write_halfword(e + 2, h as u16);
    write_byte(e + 1, a1 as u8);
    unsafe { ext_082abc2c(v, 0x18, h, e) };
    1
}

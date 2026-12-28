//! S865 stock function at 0x08219bf4 — Rust port (Task IR7)
//! of the Task IJ4 readability rewrite in
//! `src/app/0821/app_fn_08219bf4.c`. Written to the Task
//! IX idiom standard v2: every volatile access goes
//! through the shared JD helpers, each FFI call in its
//! own unsafe block, control flow in safe code. The
//! word test is the render's own shift form — the word
//! shifted left 0x1A and tested as a signed word, its
//! bit-5 test — transcribed literally. Proof is the
//! fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR7 /
//! adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! callee resolves a record from the constant 2 and the
//! first, third and fourth arguments; on a nonzero
//! record the word at +20 decides: its bit 5 set yields
//! 1, otherwise bit 5 of the byte at 0x14233170 +408 is
//! the result; the record is logged through a callee
//! and the result returned; a null record yields 0; the
//! second argument is unused), but the record's role is
//! not established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_082186b8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08219bf4(a0: u32, _a1: u32, a2: u32, a3: u32) -> u32 {
    let v = unsafe { ext_082186b8(2, a0, a2, a3) };
    let mut out = 0u32;
    if v != 0 {
        let w = read_word(v + 20);
        if ((w << 0x1A) as i32) < 0 {
            out = 1;
        } else {
            let byte = read_byte(0x14233170 + 408);
            out = (byte >> 5) & 1;
        }
    }
    unsafe { ext_08309260(0x08339484, 0x0607CFBE, 3, v) };
    out
}

//! S865 stock function at 0x0821c3a8 — Rust port (Task
//! IR8) of the Task IJ3 readability rewrite in
//! `src/app/0821/app_fn_0821c3a8.c`. Written to the Task
//! IX idiom standard v2: every field transfer goes
//! through the shared JD volatile helpers in the C's
//! order with each reload kept as its own read (the
//! source's +16 word is read three times, as the
//! rewrite reads it), the two packing steps keep the
//! rewrite's widths (a halfword store, then a byte
//! store over its low byte), each FFI call in its own
//! unsafe block, control flow in safe code. Proof is
//! the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! source record's fields are unpacked into the first
//! argument's record, two nibble fields packed into the
//! +10 halfword and its low byte in two steps, the +16
//! word's all-ones value clearing the low nibble again,
//! and two computed values stored back through the tail
//! callees), but the records' meaning is not
//! established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{
    read_byte, read_halfword_wide, read_word, write_byte, write_byte_wide, write_halfword,
    write_word,
};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_082186b0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08218d7c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082e6dd4(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0821c3a8(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let src = unsafe { ext_082186b0(a0, a1, a2, a3) };
    write_word(a0, 0);
    write_word(a0 + 16, read_word(src + 32));
    write_word(a0 + 12, read_word(src + 20));
    let h = read_halfword_wide(a0 + 10);
    let f1 = read_halfword_wide(src + 24);
    let packed = (h & !0xFFF0) | ((f1 << 4) & 0xFFF0);
    write_halfword(a0 + 10, packed as u16);
    let w16 = read_word(src + 16);
    let packed2 = (packed & !0xF) | (w16 & 0xF);
    write_byte(a0 + 10, packed2 as u8);
    let w16b = read_word(src + 16);
    if w16b + 1 == 0 {
        let cur = read_byte(a0 + 10);
        write_byte(a0 + 10, (cur & !0xF) as u8);
    }
    write_byte_wide(a0 + 5, read_byte(src + 10));
    let w28 = read_word(src + 28);
    write_halfword(a0 + 6, w28 as u16);
    let u = unsafe { ext_082e6dd4(src, w16, 0, w28) };
    write_halfword(a0 + 8, u as u16);
    let v = unsafe { ext_08218d7c(u, w16, 0, w28) };
    write_word(a0 + 20, v);
    v
}

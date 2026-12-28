//! S865 stock function at 0x08355214 — Rust port (Task IR7)
//! of the Task IJ4 readability rewrite in
//! `src/app/0835/app_fn_08355214.c`. Written to the Task
//! IX idiom standard v2: every volatile access goes
//! through the shared JD helpers, each FFI call in its
//! own unsafe block, control flow in safe code. Proof
//! is the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR7 /
//! adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! field of the register block at 0xB0010000+436 is
//! merged from the block at 0x0402445C+32; two flag
//! halfwords at +1536/+1544 gate an alternate path that
//! calls a callee with the tested halfword, sets two
//! words in the 0x0402445C block and returns the
//! callee's result; the main path walks a record pointer
//! from 0x0402445C+36, calls two callees on its fields,
//! publishes a word read from 0x14245CB0+4 into three
//! destinations — two of them through fresh reloads of
//! the record's +12 pointer — and returns the second
//! callee's result), but the registers' roles are not
//! established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_halfword_wide, read_word, write_byte, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_0835e5b8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835ec28(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08365b34(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08355214(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    let mmio: u32 = 0xB0010000;
    let misc: u32 = 0x0402445C;
    let w = read_word(mmio + 436);
    let f = read_word(misc + 32);
    write_word(mmio + 436, (w & !0x0FFF0000) | ((f << 16) & 0x0FFF0000));
    let h = read_halfword_wide(mmio + 1536);
    if (h & 1) == 0 {
        let res = unsafe { ext_0835ec28(a0, a1, a2, h) };
        write_word(misc + 28, 0xFF);
        write_word(misc + 20, 0);
        return res;
    }
    let h2 = read_halfword_wide(mmio + 1544);
    if ((h2 << 24) as i32) >= 0 {
        let res = unsafe { ext_0835ec28(a0, a1, a2, h2) };
        write_word(misc + 28, 0xFF);
        write_word(misc + 20, 0);
        return res;
    }
    let rec = read_word(misc + 36);
    let p0 = read_word(rec + 12);
    let b = read_byte(rec);
    unsafe { ext_0835e5b8(p0 + 0x48, b, a2, h2) };
    let res = unsafe { ext_08365b34(read_halfword_wide(rec + 276), b, a2, h2) };
    write_word(mmio + 416, 0x2B);
    write_byte(mmio + 420, 1);
    let t = read_word(0x14245CB0 + 4);
    write_word(read_word(rec + 12) + 80, t);
    write_word(read_word(rec + 12) + 88, t);
    write_word(rec + 88, t);
    write_word(misc + 20, 0x0401295D);
    res
}

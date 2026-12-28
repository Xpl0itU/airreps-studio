//! S865 stock function at 0x082201ac — Rust port (Task IR7)
//! of the Task IJ readability rewrite in
//! `src/app/0822/app_fn_082201ac.c`. Written to the Task
//! IX idiom standard v2: every volatile access goes
//! through the shared JD helpers (re-reads the C makes
//! are re-reads here), each FFI call in its own unsafe
//! block, control flow in safe code. The C's register
//! carry across the loop (the exit call receives
//! whatever the last loop call left in the argument
//! registers) is tracked as the explicit locals x1/x2/
//! last, as the IJ rewrite tracks them. Proof is the
//! fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR7 /
//! adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! log call and a first callee run on the fourth
//! argument; 0x20-byte records are then walked from the
//! third argument while the second argument exceeds the
//! index: a callee produces an output cursor, the
//! record's halfwords at +20/+22 and bytes at +24/+25
//! are copied to it, a log call reports the +20
//! halfword, and when the +25 byte is nonzero an inner
//! loop chains further callee outputs from the record's
//! +28 pointer in 0x18 steps, bounded by re-reads of
//! the +25 byte, copying the halfword at each step's
//! -4; an exit callee finally receives the last log
//! result and the tracked argument pair, and the output
//! cursor is returned), but the records' roles are not
//! established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_halfword, read_halfword_wide, read_word, write_byte, write_halfword};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_0821ec18(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0821ec48(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082200bc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082201ac(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let limit = a1;
    unsafe { ext_08309260(0x08338C88, 0x06083495, 0, a3) };
    let mut last = unsafe { ext_0821ec18(0x08338C88, 0x06083495, 0, a3) };
    let mut x1: u32 = 0x06083495;
    let mut x2: u32 = 0;
    let mut cursor = a0;
    let mut src = a2;
    let mut n: u32 = 0;
    while limit > n {
        let dst = unsafe { ext_082200bc(cursor, src, x2, limit) };
        let h20 = read_halfword_wide(src + 20);
        write_halfword(dst, h20 as u16);
        write_halfword(dst + 2, read_halfword(src + 22));
        let b24 = read_byte(src + 24);
        write_byte(dst + 4, b24 as u8);
        let b25 = read_byte(src + 25);
        write_byte(dst + 5, b25 as u8);
        last = unsafe { ext_08309260(0x08338C88, 0x060834DE, 4, h20) };
        x1 = 0x060834DE;
        x2 = 4;
        let mut cur = dst + 6;
        let b25 = read_byte(src + 25);
        if b25 != 0 {
            let mut nxt = read_word(src + 28) + 4;
            let mut cnt: u32 = 0;
            loop {
                let b = read_byte(src + 25);
                if !(b > cnt) {
                    break;
                }
                cur = unsafe { ext_082200bc(cur, nxt, x2, b) };
                let h = read_halfword_wide(nxt - 4);
                write_halfword(cur, h as u16);
                cur += 2;
                last = unsafe { ext_08309260(0x08338C88, 0x060834DE + 0x74, 1, h) };
                x1 = 0x060834DE + 0x74;
                x2 = 1;
                cnt += 1;
                nxt += 0x18;
            }
        }
        cursor = cur;
        n += 1;
        src += 0x20;
    }
    unsafe { ext_0821ec48(last, x1, x2, limit) };
    cursor
}

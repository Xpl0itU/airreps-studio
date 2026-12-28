//! S865 stock function at 0x083484c0 — Rust port (Task IR7)
//! of the Task IJ2 readability rewrite in
//! `src/app/0834/app_fn_083484c0.c`. Written to the Task
//! IX idiom standard v2: every volatile access goes
//! through the shared JD helpers, each FFI call in its
//! own unsafe block, control flow in safe code. Proof
//! is the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR7 /
//! adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! callee runs first and a nonzero result is returned
//! at once; the fixed block at 0x14244D50 selects one
//! of two 0x1BC-strided slots by its first byte, a
//! nonzero byte at the selected region +444 instead
//! returns a log callee's result, the slot's first
//! byte is set and its +4 byte cleared, a first
//! argument above 4 fires a second log call, and the
//! value 0x1B4 * a0 + 0x04026110 is stored at the
//! slot +8 with its +4 byte set, and returned), but the
//! block's role is not established, so the entry keeps
//! its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, write_byte, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_0834805c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08366848(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_083484c0(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let v = unsafe { ext_0834805c(a0, a1, a2, a3) };
    if v != 0 {
        return v;
    }
    let g: u32 = 0x14244D50;
    let n = read_byte(g);
    let flag: u32;
    if n != 0 {
        let b444 = read_byte(g + 444);
        if b444 != 0 {
            return unsafe { ext_08366848(0x0832E881, 0x08330E56, 0x14B, b444) };
        }
        flag = 1;
    } else {
        flag = 0;
    }
    let off = flag * 0x1BC;
    let addr = g + off;
    write_byte(g + off, 1);
    write_byte(addr + 4, 0);
    if a0 > 4 {
        unsafe { ext_08366848(0x0832E881, 0x08330E56, 0x146, 0) };
    }
    let rec = 0x1BC * flag + g;
    let val = 0x1B4 * a0 + 0x04026110;
    write_word(rec + 8, val);
    write_byte(rec + 4, 1);
    val
}

//! S865 stock function at 0x0829d42c — Rust port (Task IR7)
//! of the Task IJ2 readability rewrite in
//! `src/app/0829/app_fn_0829d42c.c`. Written to the Task
//! IX idiom standard v2: every volatile access goes
//! through the shared JD helpers (re-reads the C makes
//! are re-reads here), each FFI call in its own unsafe
//! block, control flow in safe code. Proof is the
//! fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR7 /
//! adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! callee is run with 0xFF, 3, 0x1A and the fourth
//! argument; a null result returns 0. The result is a
//! block whose length halfword gives the append point:
//! 0x2A is stored there, a flag byte combining the
//! bytes at the fixed block 0x14242404 +19/+20 follows,
//! and when those bytes re-read nonzero the +19 byte
//! is cleared and a callee forwards 5 bytes from
//! 0x14242404+0xE; the byte at +118 is appended at +7
//! and, when nonzero, cleared with a second forward of
//! 0x10 bytes from 0x1424246A; the block is returned),
//! but the block's protocol role is not established, so
//! the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_halfword_wide, write_byte};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_0829b5b2(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d11a0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0829d42c(_a0: u32, _a1: u32, _a2: u32, a3: u32) -> u32 {
    let p = unsafe { ext_0829b5b2(0xFF, 3, 0x1A, a3) };
    if p == 0 {
        return 0;
    }
    let g: u32 = 0x14242404;
    let h = read_halfword_wide(p);
    write_byte(p + h, 0x2A);
    let q = p + h;
    let b20 = read_byte(g + 20);
    let b19 = read_byte(g + 19);
    write_byte(q + 1, if (b19 | b20) != 0 { 1 } else { 0 });
    let c19 = read_byte(g + 19);
    let c20 = read_byte(g + 20);
    if (c19 | c20) != 0 {
        write_byte(g + 19, 0);
        unsafe { ext_08309de0(q + 2, g + 0xE, 5, 0) };
    }
    let b118 = read_byte(g + 118);
    write_byte(q + 7, b118 as u8);
    if b118 != 0 {
        write_byte(g + 118, 0);
        unsafe { ext_08309de0(q + 8, 0x1424246A, 0x10, 0) };
    }
    // SAFETY: FFI call to the chain-bound callee (stock's exit tail call).
    unsafe { ext_082d11a0(p, 0, 0, 0) }
}

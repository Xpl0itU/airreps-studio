//! S865 stock function at 0x082b8adc — Rust port (Task IR7)
//! of the Task IJ4 readability rewrite in
//! `src/app/082b/app_fn_082b8adc.c`. Written to the Task
//! IX idiom standard v2: every volatile access goes
//! through the shared JD helpers (re-reads the C makes
//! are re-reads here), each FFI call in its own unsafe
//! block, control flow in safe code. The state loop's
//! fourth-argument register, updated by the state-0
//! arm, is the tracked local v3, as the IJ rewrite
//! tracks it. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR7
//! / adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! state loop over the byte at the first argument: a
//! gate callee runs each round on the count byte of
//! the block at the cell 0x14242404 and a zero result
//! returns 1; state 1 builds a node record — appends
//! 0x28 at its length, a bit from the block's +78 byte,
//! and two computed bytes from the +79 byte under a
//! divide-by-5 scale with floor 5, the second stored
//! back — and returns 0; state 2 forwards a sub-block
//! and returns the state byte; other nonzero states log
//! and return 0; state 0 merges a mask into the block's
//! +78 halfword, runs a callee, marks the state 1 and
//! carries the merged value into the next round), but
//! the state machine's role is not established, so the
//! entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_halfword_wide, read_word, write_byte, write_halfword};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08267dd4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082cf634(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082cf654(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d11a0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d287c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d2d38(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d2e18(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The global block cell.
const GLOB_CELL: u32 = 0x14242404;

#[no_mangle]
pub extern "C" fn fn_082b8adc(a0: u32, _a1: u32, a2: u32, a3: u32) -> u32 {
    let glob = read_word(GLOB_CELL);
    let cnt = read_byte(glob + 4);
    let mut v3 = a3;
    loop {
        let v = unsafe { ext_082d2d38(cnt, a0, a2, v3) };
        if v == 0 {
            return 1;
        }
        let b = read_byte(a0);
        if b == 1 {
            let node = unsafe { ext_082d2e18(a0, a0, a2, v3) };
            unsafe { ext_082cf634(read_byte(glob + 4), b, 4, node) };
            let len = read_halfword_wide(node);
            let tail = node + len;
            write_byte(node + len, 0x28);
            write_byte(tail + 1, ((read_byte(glob + 78) >> 1) & 1) as u8);
            let mut q = ((read_byte(glob + 79) << 2) / 5) & 0xFF;
            if q < 5 {
                q = 5;
            }
            let s = ((q + (q << 1)) as i32 >> 1) as u32;
            write_byte(tail + 2, q as u8);
            let q2 = ((q + (s & 0xFF)) as i32 >> 1) as u32;
            write_byte(tail + 3, s as u8);
            write_byte(glob + 79, q2 as u8);
            unsafe { ext_082d11a0(node, 2, q2, tail) };
            write_byte(a0, 2);
            return 0;
        }
        if b == 2 {
            let v2 = unsafe { ext_082d287c(read_word(GLOB_CELL) + 0x190, 0x28, 5, v3) };
            if v2 == 0 {
                return 0;
            }
            unsafe { ext_08309150(v2, 0x28, 5, v3) };
            return b;
        }
        if b != 0 {
            unsafe { ext_08267dd4(0x0832E881, 0x0832FDF6, 0x121, v3) };
            return 0;
        }
        let nv = 0x502 | (read_halfword_wide(glob + 78) & 0xFD);
        write_halfword(glob + 78, nv as u16);
        let u = unsafe { ext_082cf654(4, a0, a2, nv) };
        write_byte(a0, 1);
        write_halfword(a0 + 8, u as u16);
        v3 = nv;
    }
}

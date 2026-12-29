//! S865 stock function at 0x082bef30 — Rust port (Task IR7)
//! of the Task IJ4 readability rewrite in
//! `src/app/082b/app_fn_082bef30.c`. Written to the Task
//! IX idiom standard v2: every volatile access goes
//! through the shared JD helpers (re-reads the C makes
//! are re-reads here, including the state-1 halfword's
//! triple pointer chase from a fresh read of the global
//! cell), each FFI call in its own unsafe block,
//! control flow in safe code. The state-0 arm's clz
//! computation in the C is register-only and its result
//! is voided there; the byte load it feeds on is
//! transcribed and the clz itself is not reproduced.
//! Proof is the fw-opt adjudication of this source
//! through fw_opt_driver_rs.py (see RESULTS-IR7 /
//! adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! state byte at the first argument dispatches over the
//! block at the cell 0x14242DCC: state 0 runs a callee
//! on the block +0x2E8, sets the state to 1 and returns
//! 1; state 1 builds a record at a looked-up node's
//! length offset — a cleared byte at +2, a halfword
//! chased through the global cell's +680 pointer at
//! +3, the block's bytes at +559/+560 and words at
//! +564/+568/+572/+576 at +5/+6/+7/+11/+15/+19 — runs
//! a callee and returns 0, a null node returning 2; any
//! other state logs and returns 1), but the state
//! machine's role is not established, so the entry
//! keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_halfword, read_halfword_wide, read_word, write_byte, write_halfword, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08267dd4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082abc2c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082abd14(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d31c8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The global block cell.
const GLOB_CELL: u32 = 0x14242DCC;

#[no_mangle]
pub extern "C" fn fn_082bef30(a0: u32, _a1: u32, a2: u32, _a3: u32) -> u32 {
    let st = read_byte(a0);
    let glob = read_word(GLOB_CELL);
    if st == 0 {
        let _b5 = read_byte(glob + 5);
        unsafe { ext_082d31c8(glob + 0x2E8, a0, 1, 0x54) };
        write_byte(a0, 1);
        return 1;
    }
    if st == 1 {
        let node = unsafe { ext_082abd14(0x15, 0xD, a2, st) };
        if node == 0 {
            return 2;
        }
        let dst = node + read_halfword_wide(node);
        write_byte(dst + 2, 0);
        write_halfword(dst + 3, read_halfword(read_word(read_word(GLOB_CELL) + 680)));
        // MS-G merged wide store: the bytes at dst+5/+6 are
        // the halfword at glob+559, written in one store.
        write_halfword(dst + 5, read_halfword_wide(glob + 559) as u16);
        // MS-G restatement: the four word copies glob+564..
        // -> dst+7.. are one walking loop, same order.
        let (mut d, mut g) = (dst + 7, glob + 564);
        let mut last = 0;
        for _ in 0..4 {
            last = read_word(g);
            write_word(d, last);
            d += 4;
            g += 4;
        }
        unsafe { ext_082abc2c(node, 0xD, last, dst) };
        return 0;
    }
    unsafe { ext_08267dd4(0x0832E881, 0x0832FEFD, 0x50D, st) };
    1
}

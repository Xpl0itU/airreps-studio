//! S865 stock function at 0x082263f0 — Rust port (Task
//! IR8) of the Task IJ2 readability rewrite in
//! `src/app/0822/ensure_global_initialised__082263f0.c`.
//! Written to the Task IX idiom standard v2: the global
//! cell is read and written through the shared JD
//! volatile helpers, each FFI call in its own unsafe
//! block, control flow in safe code. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! Understanding: full — the global at 0x1423520C is
//! initialised on first use: when it reads zero the
//! allocator callee's result (seeded with the old zero)
//! is stored back; the current value then goes to a
//! setup callee and the call is forwarded to the tail
//! callee, whose result is returned.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_word, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081e0c2c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08226388(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082263bc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309760(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const GLOBAL: u32 = 0x1423520C;

#[no_mangle]
pub extern "C" fn ensure_global_initialised__082263f0(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let g = read_word(GLOBAL);
    let mut cur = g;
    if g == 0 {
        cur = unsafe { ext_08309760(1, a1, a2, g) };
        write_word(GLOBAL, cur);
    }
    unsafe { ext_08226388(cur, a1, a2, a3) };
    // OZ P1-L7 fix (ASM-AUDIT-P1K6 §2.1): stock tail-calls the
    // sibling initialiser 0x82263bc after the 0x81e0c2c call;
    // its 0/-1 result is the return. See the C twin.
    let res = unsafe { ext_081e0c2c(a0, a1, a2, a3) };
    unsafe { ext_082263bc(res, a1, a2, a3) }
}

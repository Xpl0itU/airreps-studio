//! S865 stock function at 0x08288e00 — Rust port (Task NC2-B)
//! of the C source of record in
//! `src/app/0828/app_fn_08288e00.c`.
//! Written to the Task IX idiom standard v2: memory
//! access through the shared JD volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see
//! RESULTS-NC2B / adjudication-nc2b.json).
//!
//! Understanding: partial — HFP AT-command queue dequeue helper as rendered: with a zero count halfword at the queue head it returns 0; otherwise it logs the queue entry's tail byte through 0x081FC2E4, hands the entry to the queue function 0x08283798, decrements the count halfword and returns 1. The render's frame spills are dead and are not ported.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_halfword_wide, read_word, write_halfword};

extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08283798(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08288e00(a0: u32, a1: u32, _a2: u32, a3: u32) -> u32 {
    let count = read_halfword_wide(a0);
    if count == 0 {
        return 0;
    }
    let entry = read_word(a0 + (count << 3));
    let _ = read_byte(entry);
    let tail = read_byte(a0 + (count << 3) - 4);
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_081fc2e4(0x0832D44F, 0x0602FB2F, 2, tail) };
    let count2 = read_halfword_wide(a0);
    let slot = a0 + (count2 << 3) - 4;
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_08283798(a1, slot, 8, tail) };
    let count3 = read_halfword_wide(a0);
    write_halfword(a0, (count3 - 1) as u16);
    let _ = a3;
    1
}

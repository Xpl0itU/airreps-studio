//! S865 stock function at 0x08288ee0 — Rust port (Task NC2-B)
//! of the C source of record in
//! `src/app/0828/app_fn_08288ee0.c`.
//! Written to the Task IX idiom standard v2: memory
//! access through the shared JD volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see
//! RESULTS-NC2B / adjudication-nc2b.json).
//!
//! Understanding: partial — HFP AT-command queue enqueue helper as rendered: logs the node's first byte through 0x081FC2E4, hands the slot past the queue's counted entries to the queue function 0x08283798, increments the count halfword and returns 1. The render's frame spills are dead and are not ported.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_halfword_wide, read_word, write_halfword};

extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08283798(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08288ee0(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    let head = read_word(a1 + 4);
    let _ = read_byte(head);
    let first = read_byte(a1);
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_081fc2e4(0x0832D44F, 0x0602FB73, 2, first) };
    let count = read_halfword_wide(a0);
    let slot = a0 + (count << 3) + 4;
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_08283798(slot, a1, 8, first) };
    let count2 = read_halfword_wide(a0);
    write_halfword(a0, (count2 + 1) as u16);
    1
}

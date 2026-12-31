//! S865 stock function at 0x08298d18 — Rust port (Task IR7)
//! of the Task IJ2 readability rewrite in
//! `src/app/0829/hw_block_init_wait_ready.c`. Written to
//! the Task IX idiom standard v2: every volatile access
//! goes through the shared JD helpers (the ready poll
//! is a volatile read in the loop condition, so the
//! spin is preserved), no callees, control flow in safe
//! code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR7
//! / adjudication-ir7.json).
//!
//! Understanding: full — against the hardware block at
//! 0xB0000000: 0x10040 is written at +4, 0 at +8, 1 at
//! +0; the word at +16 is polled until its bit 0 sets;
//! then 0 is written at +256 and 1 at +272 and +276.
//! Task OI (2026-12-31): stock then loads the constant
//! 0x040041E5 and tail-branches to 0x081fd13c with
//! (0x040041E5, entry a1, 1, 0xB0000000); it does not
//! return the constant itself (NX-OA §3).

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_word, write_word};

/// The hardware block base.
const BLOCK: u32 = 0xB0000000;

extern "C" {
    fn ext_081fd13c(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn hw_block_init_wait_ready__08298d18(_a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    write_word(BLOCK + 4, 0x10040);
    write_word(BLOCK + 8, 0);
    write_word(BLOCK, 1);
    while (read_word(BLOCK + 16) & 1) == 0 {}
    write_word(BLOCK + 256, 0);
    write_word(BLOCK + 272, 1);
    write_word(BLOCK + 276, 1);
    unsafe { ext_081fd13c(0x040041E5, _a1, 1, BLOCK) }
}

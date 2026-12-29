//! S865 stock function at 0x08262a68 — Rust port (Task
//! IR9) of the Task IJ4 readability rewrite in
//! `src/app/0826/app_fn_08262a68.c`. Written to the Task
//! IX idiom standard v2: all memory access through the
//! shared JD volatile helpers, each FFI call in its own
//! unsafe block, control flow in safe code. Proof is
//! the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR9 /
//! adjudication-ir9.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! callee validates the object's head halfword; the
//! derived value — 0xFFFF on failure, else the halfword
//! at the callee result's +16 — is computed and
//! discarded exactly as the C computes it, its volatile
//! read included; the head halfword is then logged, and
//! a fixed six-byte pattern at 0x08329406 is copied over
//! the object's +4 word and +8 halfword; returns 0),
//! but the record's meaning is not established, so the
//! entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_halfword, read_halfword_wide, read_word, write_halfword, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_0820bba0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const PATTERN: u32 = 0x08329406;

#[no_mangle]
pub extern "C" fn fn_08262a68(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let v = unsafe { ext_0820bba0(read_halfword_wide(a0), a1, a2, a3) };
    // Computed and discarded in the C; the volatile read
    // on the success arm is part of the behaviour and
    // stays.
    let _derived = if v == 0 {
        0x0000_FFFF
    } else {
        read_halfword_wide(v + 16)
    };
    unsafe { ext_08309260(0x08338C18, 0x060BF317, 5, read_halfword_wide(a0)) };
    write_word(a0 + 4, read_word(PATTERN));
    write_halfword(a0 + 8, read_halfword(PATTERN + 4));
    0
}

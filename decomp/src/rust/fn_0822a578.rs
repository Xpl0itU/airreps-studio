//! S865 stock function at 0x0822a578 — Rust port (Task
//! NC2-A) of the C source of record in
//! `src/app/0822/app_fn_0822a578.c` (Task FQ gen_band
//! render). Written to the Task IX idiom standard v2:
//! all memory access through the shared JD volatile
//! helpers, control flow in safe code. Proof is the
//! fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-NC2A).
//!
//! Understanding: full — a single-field setter on the
//! +EAUDIO context struct at 0x142352F0: the argument
//! is stored as a word at +4 and also returned.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::write_word;

const CONTEXT: u32 = 0x142352F0;

#[no_mangle]
pub extern "C" fn fn_0822a578(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    write_word(CONTEXT + 4, a0);
    a0
}

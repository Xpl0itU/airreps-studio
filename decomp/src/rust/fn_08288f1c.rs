//! S865 stock function at 0x08288f1c — Rust port (Task NC2-B)
//! of the C source of record in
//! `src/app/0828/app_fn_08288f1c.c`.
//! Written to the Task IX idiom standard v2: memory
//! access through the shared JD volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see
//! RESULTS-NC2B / adjudication-nc2b.json).
//!
//! Understanding: partial — HFP AT-command parser as rendered: parses the response through 0x081FC270; when the input's +2 halfword minus 1 is non-zero it returns the error sentinel 0x03FFFFF1; otherwise it classifies the referenced byte (0x3E maps to 0x16, anything else to 0x15) into the output's first byte, calls 0x083063E4, stores the referenced word at output +4, and stores the call result minus that word (or the raw result when zero) as a halfword at output +8 before returning 0.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_halfword_wide, read_byte, read_word, write_byte, write_halfword, write_word};

extern "C" {
    fn ext_081fc270(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083063e4(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08288f1c(_a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    let referenced = read_word(a1 + 16);
    let first = read_byte(referenced);
    let length = read_halfword_wide(a1 + 12);
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_081fc270(0x0832D44C, 0x0832D45C, length, first) };
    let field2 = read_halfword_wide(a1 + 2);
    if field2 - 1 != 0 {
        return 0x03FFFFF1;
    }
    let referenced2 = read_word(a1 + 16);
    let class_byte = read_byte(referenced2);
    let class = if class_byte == 0x3E { 0x16 } else { 0x15 };
    write_byte(a2, class as u8);
    let referenced3 = read_word(a1 + 16);
    // SAFETY: FFI call to the chain-bound callee.
    let parsed = unsafe { ext_083063e4(referenced3, 0x08310E85, length, class) };
    let referenced4 = read_word(a1 + 16);
    write_word(a2 + 4, referenced4);
    if parsed != 0 {
        write_halfword(a2 + 8, (parsed - referenced4) as u16);
        return 0;
    }
    write_halfword(a2 + 8, parsed as u16);
    parsed
}

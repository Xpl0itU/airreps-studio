//! S865 stock function at 0x081e31bc — Rust port (Task
//! IR8) of the Task IJ2 readability rewrite in
//! `src/app/081e/advance_wrapping_cursor.c`. Written to
//! the Task IX idiom standard v2: the cursor record's
//! fields are read and written through the shared JD
//! volatile helpers, control flow in safe code, no FFI
//! calls. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR8
//! / adjudication-ir8.json).
//!
//! Understanding: full — the +32 cursor advances by the
//! second argument, wrapping against the +44 limit
//! through the +40 base when it would pass it; the +56
//! accumulator gains the same amount; the record
//! pointer is returned.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_word, write_word};

#[no_mangle]
pub extern "C" fn advance_wrapping_cursor(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    let field32 = read_word(a0 + 32);
    let f44 = read_word(a0 + 44);
    let v = if field32 + a1 >= f44 {
        let f40 = read_word(a0 + 40);
        f40 + field32 + a1 - f44
    } else {
        field32 + a1
    };
    write_word(a0 + 32, v);
    let f56 = read_word(a0 + 56);
    write_word(a0 + 56, a1 + f56);
    a0
}

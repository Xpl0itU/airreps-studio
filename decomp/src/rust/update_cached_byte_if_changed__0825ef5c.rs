//! S865 stock function at 0x0825ef5c — Rust port (Task
//! IR9) of the Task IJ4 readability rewrite in
//! `src/app/0825/update_cached_byte_if_changed__0825ef5c.c`.
//! Written to the Task IX idiom standard v2: all memory
//! access through the shared JD volatile helpers, the
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR9
//! / adjudication-ir9.json).
//!
//! Understanding: full — the log callee runs first and
//! its result is the return value on every path; then,
//! when the record pointer cached at 0x1423B3A0 is
//! non-null, the byte at the record's +12 is compared
//! against the full first argument and, where it
//! differs, replaced by the argument's low byte.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_word, write_byte};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const CACHED_RECORD_PTR: u32 = 0x1423B3A0;

#[no_mangle]
pub extern "C" fn update_cached_byte_if_changed__0825ef5c(
    a0: u32,
    _a1: u32,
    _a2: u32,
    _a3: u32,
) -> u32 {
    let res = unsafe { ext_08309260(0x08339008, 0x060BAB37, 1, a0) };
    let record = read_word(CACHED_RECORD_PTR);
    if record != 0 {
        // The C compares the zero-extended byte against
        // the full argument word; the store writes the
        // argument's low byte.
        if read_byte(record + 12) != a0 {
            write_byte(record + 12, a0 as u8);
        }
    }
    res
}

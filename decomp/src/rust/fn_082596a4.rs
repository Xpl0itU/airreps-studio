//! S865 stock function at 0x082596a4 — Rust port (Task
//! IR8) of the Task IJ3 readability rewrite in
//! `src/app/0825/app_fn_082596a4.c`. Written to the Task
//! IX idiom standard v2: all memory access through the
//! shared JD volatile helpers, the six-byte copy in the
//! C's exact read/store order (source bytes 2, 3, 0, 1
//! interleaved read-then-store; bytes 4 and 5 both read
//! before either store, as the rewrite leaves them),
//! each FFI call in its own unsafe block, control flow
//! in safe code. Proof is the fw-opt adjudication of
//! this source through fw_opt_driver_rs.py (see
//! RESULTS-IR8 / adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! null first argument logs and returns 0x03FFFFF1; the
//! argument's +4 byte is logged, reloaded, and when it
//! equals 0x20 the six bytes at the argument's +12
//! pointer are copied in permuted order into the fixed
//! block at 0x1423B243), but the record's meaning is
//! not established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_word, write_byte_wide};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const DEST: u32 = 0x1423B243;

#[no_mangle]
pub extern "C" fn fn_082596a4(a0: u32, _a1: u32, _a2: u32, a3: u32) -> u32 {
    if a0 == 0 {
        unsafe { ext_08309260(0x08339008, 0x060B5771, 0, a3) };
        return 0x03FFFFF1;
    }
    let mut b4 = read_byte(a0 + 4);
    unsafe { ext_08309260(0x08339008, 0x060B57C3, 1, b4) };
    b4 = read_byte(a0 + 4);
    if b4 == 0x20 {
        let src = read_word(a0 + 12);
        write_byte_wide(DEST, read_byte(src + 2));
        write_byte_wide(DEST + 1, read_byte(src + 3));
        write_byte_wide(DEST + 2, read_byte(src));
        write_byte_wide(DEST + 3, read_byte(src + 1));
        let v4 = read_byte(src + 4);
        let v5 = read_byte(src + 5);
        write_byte_wide(DEST + 4, v4);
        write_byte_wide(DEST + 5, v5);
    }
    0
}

//! S865 stock function at 0x082fcedc — Rust port (Task
//! IR9) of the Task IJ readability rewrite in
//! `src/app/082f/alloc_five_word_table_slot__082fcedc.c`.
//! Written to the Task IX idiom standard v2: all memory
//! access through the shared JD volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR9
//! / adjudication-ir9.json).
//!
//! Understanding: full — after a first callee runs, the
//! five-word table at 0x14247080 is scanned for a zero
//! word: a nonzero word advances the scan; a zero word
//! is claimed (the first argument stored in the slot,
//! the second as a halfword in the parallel array at
//! +20, the third as a byte at +30) and reported,
//! returning 0; a full table is reported with the
//! second callee and returns -1.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_word, write_byte, write_halfword, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_082f91f0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082f9218(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const TABLE: u32 = 0x14247080;

#[no_mangle]
pub extern "C" fn alloc_five_word_table_slot__082fcedc(
    a0: u32,
    a1: u32,
    a2: u32,
    a3: u32,
) -> u32 {
    let ret = unsafe { ext_082f91f0(a0, a1, a2, a3) };
    let mut cur = TABLE;
    let mut i = 0u32;
    loop {
        if i == 5 {
            unsafe { ext_082f9218(ret, a1, TABLE, i) };
            return 0xFFFF_FFFF;
        }
        let w = read_word(cur);
        cur += 4;
        if w == 0 {
            write_halfword(TABLE + i * 2 + 20, a1 as u16);
            write_byte(TABLE + i + 30, a2 as u8);
            write_word(TABLE + i * 4, a0);
            unsafe { ext_082f9218(ret, TABLE + i, TABLE, i) };
            return 0;
        }
        i += 1;
    }
}

//! S865 stock function at 0x0823f23c — Rust port (Task IR7)
//! of the Task IJ3 readability rewrite in
//! `src/app/0823/sum_strided_words.c`. Written to the
//! Task IX idiom standard v2: every volatile access
//! goes through the shared JD helpers, including the
//! accumulator's reload at the loop head on every
//! iteration (the exiting one too), as the IJ3 header
//! records it; no callees, control flow in safe code.
//! Proof is the fw-opt adjudication of this source
//! through fw_opt_driver_rs.py (see RESULTS-IR7 /
//! adjudication-ir7.json).
//!
//! Understanding: full — the block at 0x1423A00C is
//! primed (zeros at +4/+8/+16, the count argument at
//! +12, the array argument at +0); the words at
//! array +4 striding 8 are summed into the block's +16
//! accumulator, one per iteration, until the index
//! reaches the count, when the accumulator is stored at
//! +20; the array argument +4 is returned.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_word, write_word};

/// The accumulator block.
const G: u32 = 0x1423A00C;

#[no_mangle]
pub extern "C" fn sum_strided_words__0823f23c(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    write_word(G + 4, 0);
    write_word(G + 8, 0);
    write_word(G + 12, a1);
    write_word(G + 16, 0);
    write_word(G, a0);
    let mut i = 0u32;
    loop {
        let mut acc = read_word(G + 16);
        if i == a1 {
            write_word(G + 20, acc);
            break;
        }
        acc += read_word(a0 + 4 + (i << 3));
        write_word(G + 16, acc);
        i += 1;
    }
    a0 + 4
}

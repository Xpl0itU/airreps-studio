//! S865 stock function at 0x0835b94c — Rust port (Task
//! IR9) of the Task IJ2 readability rewrite in
//! `src/app/0835/register_value_two_slot_table__0835b94c.c`.
//! Written to the Task IX idiom standard v2: all memory
//! access through the shared JD volatile helpers (the
//! discarded volatile byte read at the first argument
//! is the C's own and stays), the FFI call in its own
//! unsafe block, control flow in safe code. Proof is
//! the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR9 /
//! adjudication-ir9.json).
//!
//! Understanding: full — a two-slot table at the fixed
//! base 0x04025B98 (slots at +560 and +564): a value
//! already present in either slot returns at once; an
//! empty first slot takes the value at index 0, an
//! empty second at index 1 (an occupied first slot
//! with a different value marks the search missed,
//! 0xFF, and a full table also returns the argument
//! unchanged); a registered value is stored in its
//! slot and announced through the callee, whose result
//! is returned.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_word, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08366168(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const BASE: u32 = 0x04025B98;

#[no_mangle]
pub extern "C" fn register_value_two_slot_table__0835b94c(
    a0: u32,
    _a1: u32,
    _a2: u32,
    _a3: u32,
) -> u32 {
    let x = read_word(BASE + 560);
    let mut idx;
    if x != 0 {
        if a0 == x {
            return a0;
        }
        idx = 0xFF;
    } else {
        idx = 0;
    }
    let y = read_word(BASE + 564);
    if y == 0 {
        idx = 1;
    } else {
        if a0 == y {
            return a0;
        }
        if idx == 0xFF {
            return a0;
        }
    }
    let slot = BASE + (idx << 2);
    write_word(slot + 560, a0);
    // The C's discarded volatile byte read at a0.
    let _ = read_byte(a0);
    unsafe { ext_08366168(1, 0x060CDDC1, 2, a0) }
}

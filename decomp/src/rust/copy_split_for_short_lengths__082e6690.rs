//! S865 stock function at 0x082e6690 — Rust port (Task
//! IR9) of the Task IJ readability rewrite in
//! `src/app/082e/copy_split_for_short_lengths__082e6690.c`.
//! Written to the Task IX idiom standard v2: the head
//! halfword read goes through the shared JD volatile
//! helpers, each FFI call in its own unsafe block,
//! control flow in safe code. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR9 /
//! adjudication-ir9.json).
//!
//! Understanding: full — the length halfword at the
//! second argument's +6 selects the path: lengths
//! outside 8..=9 are copied in one call with the length
//! as the count; lengths 8 and 9 are copied in two
//! calls split at 12 — the first covers the head, the
//! second the remainder, whose length is the third
//! argument minus 12, masked to a halfword.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::read_halfword_wide;

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081fd344(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn copy_split_for_short_lengths__082e6690(
    a0: u32,
    a1: u32,
    a2: u32,
    _a3: u32,
) -> u32 {
    let h6 = read_halfword_wide(a1 + 6);
    if h6.wrapping_sub(8) > 1 {
        unsafe { ext_081fd344(0, 0x0605A9FD, 1, h6) };
        return unsafe { ext_08309de0(a0, a1, a2, h6) };
    }
    let d = a2.wrapping_sub(0xC) & 0xFFFF;
    unsafe { ext_081fd344(0, 0x060D3342, 2, d) };
    unsafe { ext_08309de0(a0, a1, 0xC, d) };
    unsafe { ext_08309de0(a0 + 0xC, a1 + 0xC, d, d) }
}

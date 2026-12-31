//! S865 stock function at 0x08361df4 — Rust port (Task IR7)
//! of the Task IJ3 readability rewrite in
//! `src/app/0836/append_byte_pair_at_offset__08361df4.c`.
//! Written to the Task IX idiom standard v2: the
//! volatile accesses go through the shared JD helpers,
//! the one FFI call in its own unsafe block, control
//! flow in safe code. Proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR7 / adjudication-ir7.json).
//!
//! Understanding: full — a callee run with 0xFF, 0, 2
//! and the fourth argument returns a block (null
//! returns the constant 0x0832E881); the byte 0x18 is
//! stored at the block plus its length halfword, the
//! first argument's low byte at the following byte, and
//! the block is returned.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_halfword_wide, write_byte};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_0835ee90(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0836240c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08366848(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn append_byte_pair_at_offset__08361df4(a0: u32, _a1: u32, _a2: u32, a3: u32) -> u32 {
    let p = unsafe { ext_0836240c(0xFF, 0, 2, a3) };
    if p == 0 {
        // OC fix (NX R3 F19): the null path tail-calls
        // thunk 0x08366848 with the logger arguments
        // (0x0832E881, 0x0833158E, 0x86B, a3); the
        // logger's result is the return, not its first
        // argument.
        return unsafe { ext_08366848(0x0832E881, 0x0833158E, 0x86B, a3) };
    }
    let n = read_halfword_wide(p);
    write_byte(p + n, 0x18);
    write_byte(p + n + 1, a0 as u8);
    // OC fix (NX R3 F19): the success path tail-calls
    // 0x0835EE90 (p, 7, length halfword, a3); its result
    // is the return.
    unsafe { ext_0835ee90(p, 7, n, a3) }
}

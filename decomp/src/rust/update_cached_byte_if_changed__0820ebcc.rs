//! S865 stock function at 0x0820ebcc — Rust port (Task IR7)
//! of the Task IJ4 readability rewrite in
//! `src/app/0820/update_cached_byte_if_changed__0820ebcc.c`.
//! Written to the Task IX idiom standard v2: the volatile
//! accesses go through the shared JD helpers, each FFI
//! call in its own unsafe block, control flow in safe
//! code. Proof is the fw-opt adjudication of this source
//! through fw_opt_driver_rs.py (see RESULTS-IR7 /
//! adjudication-ir7.json).
//!
//! Understanding: full — the result starts as the first
//! argument; a null first argument is first replaced by
//! a resolver callee's result (the byte at the original
//! first argument + 11 is read either way, as the C
//! computes it). When that byte differs from the second
//! argument under a full-word compare, a log callee
//! runs, the byte is updated to the second argument's
//! low byte, and the log result replaces the result.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, write_byte};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08267e20(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn update_cached_byte_if_changed__0820ebcc(a0: u32, a1: u32, _a2: u32, a3: u32) -> u32 {
    let mut res = a0;
    if a0 == 0 {
        res = unsafe { ext_08267e20(0x060727BF + 0x4D, 0x060727BF, 0xDD, a3) };
    }
    let b = read_byte(a0 + 11);
    if b != a1 {
        res = unsafe { ext_08309260(0x08339484, 0x06072813, 1, a1) };
        write_byte(a0 + 11, a1 as u8);
    }
    res
}

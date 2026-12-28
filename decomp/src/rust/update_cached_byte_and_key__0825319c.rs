//! S865 stock function at 0x0825319c — Rust port (Task
//! IR8) of the Task IJ3 readability rewrite in
//! `src/app/0825/update_cached_byte_and_key__0825319c.c`.
//! Written to the Task IX idiom standard v2: the cached
//! byte in the fixed block at 0x1423B00C is read and
//! written through the shared JD volatile helpers (the
//! second read is a genuine reload — the log call in
//! between may change it — and stays a second read),
//! each FFI call in its own unsafe block, control flow
//! in safe code. Proof is the fw-opt adjudication of
//! this source through fw_opt_driver_rs.py (see
//! RESULTS-IR8 / adjudication-ir8.json).
//!
//! Understanding: full — a cached byte at block +4 is
//! logged, re-read, and when it differs from the first
//! argument the new byte is stored and the change is
//! reported through the two follow-up calls (the second
//! only when the second argument is nonzero). Returns 0.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, write_byte};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081e640c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0825315c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0825317c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const BLOCK: u32 = 0x1423B00C;

#[no_mangle]
pub extern "C" fn update_cached_byte_and_key__0825319c(
    a0: u32,
    a1: u32,
    _a2: u32,
    _a3: u32,
) -> u32 {
    let mut cached = read_byte(BLOCK + 4);
    let t = unsafe { ext_08309260(0x08339008, 0x060AE07F, 2, cached) };
    cached = read_byte(BLOCK + 4);
    if cached != a0 {
        write_byte(BLOCK + 4, a0 as u8);
        unsafe { ext_0825315c(t, 0x060AE07F, 2, cached) };
        let u = unsafe { ext_081e640c(0xF324, BLOCK, 8, cached) };
        if a1 != 0 {
            unsafe { ext_0825317c(u, BLOCK, 8, cached) };
        }
    }
    0
}

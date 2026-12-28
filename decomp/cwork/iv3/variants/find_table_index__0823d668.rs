//! S865 stock function at 0x0823d668 — Rust port (Task IR2)
//! of the Task IJ3 readability rewrite in
//! `src/app/0823/app_fn_0823d668.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json). Rewritten to
//! idiom standard v2 under Task IV3 (the scan is an
//! iterator `find`, reads through a scoped helper).
//!
//! Name evidence: the body scans the six-entry table at
//! 0x14207690 (stride 0x2C) for a word equal to its
//! second argument and returns the entry index, or logs
//! and returns 0xFF when no entry matches.

#![no_std]

extern "C" {
    fn ext_08267e20(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Entry table base.
const TABLE: u32 = 0x14207690;
/// Entry stride.
const STRIDE: u32 = 0x2C;
/// Entries scanned (the C's bound).
const ENTRY_COUNT: u32 = 6;

/// Volatile word read at a raw address (the fixed
/// table, read through the C's volatile discipline).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Table word at entry `i`.
#[inline(always)]
fn entry_word(i: u32) -> u32 {
    read_u32(TABLE.wrapping_add(STRIDE * i))
}

#[no_mangle]
pub extern "C" fn find_table_index__0823d668(_a0: u32, key: u32, _a2: u32, _a3: u32) -> u32 {
    // `find` stops at the first match, as the C's
    // early return does; the reads stay in order.
    if let Some(i) = (0..ENTRY_COUNT).find(|&i| entry_word(i) == key) {
        return i & 0xFF;
    }
    unsafe { ext_08309260(0x0833928C, 0x0609E8B0, 3, key) };
    unsafe { ext_08267e20(0x0609E8FC + 0x4A, 0x0609E8FC, 0x134, key) };
    0xFF
}

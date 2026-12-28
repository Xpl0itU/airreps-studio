//! S865 stock function at 0x081fc234 — Rust port (Task IR5)
//! of the Task IJ4 readability rewrite in
//! `src/app/081f/parallel_table_first_mismatch__081fc234.c`
//! (entry renamed by Task IS). Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: full — scans the 8-byte-stride table at
//! 0x0830F904: for each entry it probes through the two
//! callees and returns the parallel-table word at
//! 0x0830F900 + i*8 for the first index whose probe fails;
//! at the 0x1A bound it returns the word at 0x0830F900.

#![no_std]

extern "C" {
    fn ext_081cb184(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083056a8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Parallel result table base.
const RESULTS: u32 = 0x0830F900;
/// Probe table base (first entry at +4).
const ENTRIES: u32 = 0x0830F904;

#[no_mangle]
pub extern "C" fn parallel_table_first_mismatch__081fc234(
    a0: u32,
    a1: u32,
    a2: u32,
    a3: u32,
) -> u32 {
    // FFI calls and volatile reads of the fixed tables:
    // the unsafe boundary.
    unsafe {
        let mut i = 0u32;
        loop {
            if i == 0x1A {
                return core::ptr::read_volatile(RESULTS as *const u32);
            }
            let ent = core::ptr::read_volatile(ENTRIES.wrapping_add(i << 3) as *const u32);
            let u = ext_081cb184(a0, a1, a2, a3);
            let v = ext_083056a8(ent, a0, u, a3);
            if v == 0 {
                return core::ptr::read_volatile(RESULTS.wrapping_add(i << 3) as *const u32);
            }
            i = i.wrapping_add(1);
        }
    }
}

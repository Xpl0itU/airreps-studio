//! S865 stock function at 0x081eb1b8 — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/081e/count_matching_records__081eb1b8.c`
//! (entry renamed by Task IS). Behaviour transcribed
//! statement by statement; proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR4 /
//! adjudication-ir4.json).
//!
//! Understanding: full (mechanics) — scans the four
//! records at 0x1423095C (stride 0x1C); each record
//! whose length halfword at +4, minus one, stays
//! within 0xFFFD is compared through a callee over
//! its +8 field, and every match adds 7 to the
//! accumulator (kept to a byte). A null key logs and
//! returns zero before the scan.

#![no_std]

extern "C" {
    fn ext_083056a8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Record table base; four records of 0x1C bytes.
const TABLE: u32 = 0x1423095C;
const STRIDE: u32 = 0x1C;

#[no_mangle]
pub extern "C" fn count_matching_records__081eb1b8(
    key: u32,
    _a1: u32,
    _a2: u32,
    a3: u32,
) -> u32 {
    // FFI calls and volatile accesses over the record
    // table: the unsafe boundary (a fixed address
    // whose records are raw memory).
    unsafe {
        if key == 0 {
            ext_08309260(0x08338DD8, 0x0601F6C7, 0, a3);
            return 0;
        }
        let mut acc = 0u32;
        for i in 0..4u32 {
            let rec = TABLE + STRIDE * i;
            ext_08309260(0x08338DD8, 0x0601F719, 1, i);
            let len = ((core::ptr::read_volatile((rec as *const u8).add(4) as *const u16)
                as u32)
                .wrapping_sub(1))
                & 0xFFFF;
            if len <= 0xFFFD {
                let matched = ext_083056a8(rec + 8, key, 6, len);
                if matched == 0 {
                    acc = (acc + 7) & 0xFF;
                }
            }
        }
        ext_08309260(0x08338DD8, 0x0601F769, 1, acc);
        acc
    }
}

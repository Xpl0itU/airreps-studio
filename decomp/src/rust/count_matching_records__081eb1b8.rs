//! S865 stock function at 0x081eb1b8 — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/081e/count_matching_records__081eb1b8.c`
//! (entry renamed by Task IS). Behaviour transcribed
//! statement by statement; proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR4 /
//! adjudication-ir4.json). Rewritten to idiom standard
//! v2 under Task IV4 (scoped volatile helpers, the
//! scan as an iterator `fold`, FFI calls in their own
//! scoped blocks).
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
const RECORD_COUNT: u32 = 4;
/// The length halfword is at record + 4 and the
/// compared field at record + 8.
const LEN_OFF_4: u32 = 4;
const FIELD_OFF_8: u32 = 8;

/// Volatile halfword read at a raw address (the
/// record table's length fields, read through the
/// C's volatile discipline).
#[inline(always)]
fn read_u16(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

#[no_mangle]
pub extern "C" fn count_matching_records__081eb1b8(
    key: u32,
    _unused1: u32,
    _unused2: u32,
    fwd3: u32,
) -> u32 {
    if key == 0 {
        // FFI call: the unsafe boundary.
        unsafe { ext_08309260(0x08338DD8, 0x0601F6C7, 0, fwd3) };
        return 0;
    }
    let acc = (0..RECORD_COUNT).fold(0u32, |acc, i| {
        let rec = TABLE.wrapping_add(STRIDE * i);
        // FFI call: the unsafe boundary.
        unsafe { ext_08309260(0x08338DD8, 0x0601F719, 1, i) };
        let len = read_u16(rec.wrapping_add(LEN_OFF_4)).wrapping_sub(1) & 0xFFFF;
        if len <= 0xFFFD {
            // FFI call: the unsafe boundary.
            let matched = unsafe { ext_083056a8(rec.wrapping_add(FIELD_OFF_8), key, 6, len) };
            if matched == 0 {
                return (acc + 7) & 0xFF;
            }
        }
        acc
    });
    // FFI call: the unsafe boundary.
    unsafe { ext_08309260(0x08338DD8, 0x0601F769, 1, acc) };
    acc
}

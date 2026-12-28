//! S865 stock function at 0x082131d4 — Rust port (Task IR6)
//! of the Task IJ4 readability rewrite in
//! `src/app/0821/table_find_word_entry__082131d4.c`
//! (entry under its Task IS name). Written to the Task
//! IX idiom standard v2: a scoped volatile helper, the
//! scan in safe code, the notify call in its own unsafe
//! block. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: full — walks the fixed four-entry
//! table (0x18 stride) comparing the word at +16 with
//! the key; a match logs the index and returns the
//! entry address, otherwise the key is returned
//! unchanged.

#![no_std]

extern "C" {
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Fixed table base; four entries of 0x18 bytes, the
/// compared word at +16.
const TABLE_BASE: u32 = 0x14233018;
const ENTRY_COUNT: u32 = 4;
const STRIDE: u32 = 0x18;

/// One volatile word read (the compared key word).
#[inline(always)]
unsafe fn read_word(addr: u32) -> u32 {
    core::ptr::read_volatile(addr as *const u32)
}

#[no_mangle]
pub extern "C" fn table_find_word_entry__082131d4(key: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let mut p = TABLE_BASE;
    for i in 0..ENTRY_COUNT {
        let v = unsafe { read_word(p.wrapping_add(16)) };
        p = p.wrapping_add(STRIDE);
        if v == key {
            unsafe { ext_08309260(0x08339484, 0x060762F0, 2, i) };
            return STRIDE.wrapping_mul(i).wrapping_add(TABLE_BASE);
        }
    }
    key
}

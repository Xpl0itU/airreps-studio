//! S865 stock function at 0x081fcb3c — Rust port (Task IR6)
//! of the Task IJ4 readability rewrite in
//! `src/app/081f/find_nearest_entry_above.c` (entry under
//! its Task IS name). Written to the Task IX idiom
//! standard v2: scoped volatile helpers, the scan in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: full — scans the fixed 14-entry table
//! (16-byte stride) and returns the entry whose key at
//! +8 has the smallest positive signed difference from
//! the target, skipping empty entries; 0 when none is
//! above. The signed difference semantics are the C's,
//! transcribed exactly.

#![no_std]

/// Fixed table base; 14 entries of 16 bytes.
const TABLE_BASE: u32 = 0x142319CC;
const ENTRY_COUNT: u32 = 14;

/// One volatile word read (entry word or key).
#[inline(always)]
unsafe fn read_word(addr: u32) -> u32 {
    core::ptr::read_volatile(addr as *const u32)
}

#[no_mangle]
pub extern "C" fn find_nearest_entry_above__081fcb3c(target: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let mut best: u32 = 0;
    let mut ent = TABLE_BASE;
    for _ in 0..ENTRY_COUNT {
        if (unsafe { read_word(ent) }) != 0 {
            let d = (unsafe { read_word(ent.wrapping_add(8)) }).wrapping_sub(target);
            if (d as i32) > 0 {
                if best == 0 {
                    best = ent;
                } else {
                    let cur = (unsafe { read_word(best.wrapping_add(8)) }).wrapping_sub(target);
                    if (d.wrapping_sub(cur) as i32) < 0 {
                        best = ent;
                    }
                }
            }
        }
        ent = ent.wrapping_add(16);
    }
    best
}

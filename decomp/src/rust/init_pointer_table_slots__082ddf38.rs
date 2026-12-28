//! S865 stock function at 0x082ddf38 — Rust port (Task IR6)
//! of the Task IJ4 readability rewrite in
//! `src/app/082d/init_pointer_table_slots.c` (entry under
//! its Task IS name). Written to the Task IX idiom
//! standard v2: a scoped volatile helper, the three
//! derived pointers as locals, all stores in the C's
//! order. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: full — initialises eight pointer
//! slots of the table at 0x04025B98 with three pointers
//! derived from the table base itself (+0xE9C into
//! slots 3740/3744, +0xE94 into 3588/3664, +0xE04 into
//! 3736/3660, +0xE4C into 3592/3732) and returns the
//! entry argument unchanged.

#![no_std]

/// The pointer table being initialised.
const TABLE_BASE: u32 = 0x04025B98;

/// One volatile word write (a table slot).
#[inline(always)]
unsafe fn write_word(addr: u32, value: u32) {
    core::ptr::write_volatile(addr as *mut u32, value)
}

#[no_mangle]
pub extern "C" fn init_pointer_table_slots__082ddf38(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let p1 = TABLE_BASE.wrapping_add(0xE9C);
    unsafe { write_word(TABLE_BASE.wrapping_add(3740), p1) };
    unsafe { write_word(TABLE_BASE.wrapping_add(3744), p1) };
    let p2 = TABLE_BASE.wrapping_add(0xE94);
    let q = TABLE_BASE.wrapping_add(0xE04);
    unsafe { write_word(TABLE_BASE.wrapping_add(3588), p2) };
    unsafe { write_word(TABLE_BASE.wrapping_add(3664), p2) };
    let p3 = TABLE_BASE.wrapping_add(0xE4C);
    unsafe { write_word(TABLE_BASE.wrapping_add(3736), q) };
    unsafe { write_word(TABLE_BASE.wrapping_add(3660), q) };
    unsafe { write_word(TABLE_BASE.wrapping_add(3592), p3) };
    unsafe { write_word(TABLE_BASE.wrapping_add(3732), p3) };
    a0
}

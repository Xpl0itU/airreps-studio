//! S865 stock function at 0x081d7228 — Rust port (Task IR6)
//! of the Task IJ3 readability rewrite in
//! `src/app/081d/set_register_field_from_arg.c` (entry
//! under its Task IT clean name). Written to the Task IX
//! idiom standard v2: scoped volatile helpers, control
//! flow in safe code, masks as named constants. Proof is
//! the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: full — validates the value (at most
//! 0x1000, else returns ~1), then updates the register
//! reached through the base pointer stored at the fixed
//! address 0x14206D6C: clears bits 16..27 of the word at
//! base + 12 (the C's two masks, in the C's order),
//! writes it back, re-reads, ORs the value in at bit 16
//! and writes again. Returns 0.

#![no_std]

/// Fixed address holding the register block's base
/// pointer.
const BASE_SLOT_ADDR: u32 = 0x14206D6C;
/// Offset of the target register word from the base.
const FIELD_OFFSET: u32 = 12;
/// The C's two clear masks: bits 20..27, then bits
/// 16..19.
const FIELD_BITS_HI: u32 = 0x0FF0_0000;
const FIELD_BITS_LO: u32 = 0x000F_0000;

/// One volatile word read — the register block is
/// device memory reached through the stored base.
#[inline(always)]
unsafe fn read_word(addr: u32) -> u32 {
    core::ptr::read_volatile(addr as *const u32)
}

/// One volatile word write to the register block.
#[inline(always)]
unsafe fn write_word(addr: u32, value: u32) {
    core::ptr::write_volatile(addr as *mut u32, value)
}

#[no_mangle]
pub extern "C" fn set_register_field_from_arg__081d7228(field_value: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    if field_value > 0x1000 {
        return !1u32;
    }
    let field_addr = unsafe { read_word(BASE_SLOT_ADDR) }.wrapping_add(FIELD_OFFSET);
    let mut w = unsafe { read_word(field_addr) };
    w &= !FIELD_BITS_HI;
    w &= !FIELD_BITS_LO;
    unsafe { write_word(field_addr, w) };
    // The C re-reads the register before OR-ing the
    // value in; the re-read is observable and stays.
    let cur = unsafe { read_word(field_addr) };
    unsafe { write_word(field_addr, cur | (field_value << 16)) };
    0
}

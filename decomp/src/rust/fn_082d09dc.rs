//! S865 stock function at 0x082d09dc — Rust port (Task IR6)
//! of the Task IJ3 readability rewrite in
//! `src/app/082d/app_fn_082d09dc.c`. Written to the Task
//! IX idiom standard v2: scoped volatile helpers, the
//! log call's tracked arguments held in two locals
//! exactly as the C's registers flow, each FFI call in
//! its own unsafe block. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: partial — the mechanics are traced
//! (three conditions each raise a log call with a
//! per-condition code and overwrite the tracked
//! argument pair; the per-index slot at the fixed table
//! (8-byte stride) is then marked occupied with a byte
//! store and the second argument stored beside it, and
//! two tail calls plus the send callee consume the
//! tracked values), but the slot table's meaning is not
//! established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081fd344(_: u32, _: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08267dd4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082af5a8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d40a4(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Fixed slot table base; the per-index slot is at
/// base + (index << 3).
const SLOT_TABLE: u32 = 0x14242F8C;

/// One volatile byte read.
#[inline(always)]
unsafe fn read_byte(addr: u32) -> u8 {
    core::ptr::read_volatile(addr as *const u8)
}

/// One volatile byte write.
#[inline(always)]
unsafe fn write_byte(addr: u32, value: u8) {
    core::ptr::write_volatile(addr as *mut u8, value)
}

/// One volatile word write.
#[inline(always)]
unsafe fn write_word(addr: u32, value: u32) {
    core::ptr::write_volatile(addr as *mut u32, value)
}

#[no_mangle]
pub extern "C" fn fn_082d09dc(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let mut l1 = a1;
    let mut l2 = a2;
    if a0 > 7 {
        unsafe { ext_08267dd4(0x0832E881, 0x083306B4, 0x5A3, a3) };
        l1 = 0x083306B4;
        l2 = 0x5A3;
    }
    if a1 == 0 {
        unsafe { ext_08267dd4(0x0832E881, 0x083306B4, 0x5A4, a3) };
        l1 = 0x083306B4;
        l2 = 0x5A4;
    }
    let slot = SLOT_TABLE.wrapping_add(a0 << 3);
    let b = unsafe { read_byte(slot) } as u32;
    if b != 0 {
        unsafe { ext_08267dd4(0x0832E881, 0x083306B4, 0x5A5, b) };
        l1 = 0x083306B4;
        l2 = 0x5A5;
    }
    unsafe { write_byte(slot, 1) };
    unsafe { write_word(slot.wrapping_add(4), a1) };
    unsafe { ext_082d40a4(a1, l1, l2, 1) };
    unsafe { ext_082af5a8(a0, a1, l2, 1) };
    // OZ P1-L5B fix (ASM-AUDIT-P1K4 §4.3): stock stores
    // a1 at [sp] as the final call's fifth, stack-passed
    // argument (the callee loads it from the caller's
    // [sp]) and calls by BL; the port dropped the stack
    // argument and its tail expression compiled to a
    // sibling call. Pass a1 as the fifth argument, bind
    // the result and take a volatile post-call reload
    // (P1-H form).
    let res = unsafe { ext_081fd344(0, 0x060CAD60, 2, a0, a1) };
    let _ = unsafe { read_byte(slot) };
    res
}

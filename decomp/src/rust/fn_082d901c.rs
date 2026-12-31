//! S865 stock function at 0x082d901c — Rust port (Task IR6)
//! of the Task IJ3 readability rewrite in
//! `src/app/082d/app_fn_082d901c.c`. Written to the Task
//! IX idiom standard v2: scoped volatile helpers, the
//! two kept dead loads transcribed as discarded reads
//! exactly as the C keeps them, the send call in its
//! own unsafe block. Proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR6 / adjudication-ir6.json).
//!
//! Understanding: partial — the mechanics are traced
//! (the base pointer is read from the argument record
//! at +216, two loads through it are performed and
//! discarded as the C keeps them, and the low halfword
//! of the register word at 0xB0010000 + 1556 is sent
//! through the send callee), but the purpose is not
//! established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081fd344(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309650(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Register block whose word at +1556 is sent.
const REG_BLOCK: u32 = 0xB0010000;

/// One volatile word read.
#[inline(always)]
unsafe fn read_word(addr: u32) -> u32 {
    core::ptr::read_volatile(addr as *const u32)
}

/// One volatile byte read.
#[inline(always)]
unsafe fn read_byte(addr: u32) -> u8 {
    core::ptr::read_volatile(addr as *const u8)
}

#[no_mangle]
pub extern "C" fn fn_082d901c(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let base = unsafe { read_word(a0.wrapping_add(216)) };
    let _ = unsafe { read_word(base.wrapping_add(52)) };
    let _ = unsafe { read_byte(base.wrapping_add(56)) };
    let w = unsafe { read_word(REG_BLOCK.wrapping_add(1556)) };
    // Task OY-B: re-applied OC P1C fix (was reverted) — stock
    // takes 0x081fd344's return value v and tail-calls thunk
    // 0x08309650 (v, 0x060CDA66, 3, w & 0xFFFF).
    let v = unsafe { ext_081fd344(1, 0x060CDA66, 3, w & 0xFFFF) };
    unsafe { ext_08309650(v, 0x060CDA66, 3, w & 0xFFFF) }
}

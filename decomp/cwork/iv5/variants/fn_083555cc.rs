//! S865 stock function at 0x083555cc — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/0835/app_fn_083555cc.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a fixed call script driven by the record selected by
//! the index byte at 0x0402445C from the 0x1B4-stride table
//! at 0x04025B98: two record words are routed through three
//! chained callees and into fixed cells, then a tail of
//! constant stores programs the globals at 0x0402445C and
//! the block at 0xB0010000), but what the script configures
//! is not established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_0834baf4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e14c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e52c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e598(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Globals block holding the record index byte.
const GLOBALS: u32 = 0x0402445C;
/// Record table base (stride 0x1B4).
const RECORDS: u32 = 0x04025B98;
/// Register block base.
const MB: u32 = 0xB0010000;
/// Cell the chained result lands in.
const RESULT_CELL: u32 = 0x14245CB0;
/// Record offsets (mechanical).
const REC_WORD_OFF_1404: u32 = 1404;
const REC_WORD_OFF_1412: u32 = 1412;
const REC_OFF_0X578: u32 = 0x578;
const REC_STRIDE: u32 = 0x1B4;

/// Volatile byte read at a raw address (the fixed
/// globals and records are raw memory).
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile word read at a raw address.
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile word store at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

#[no_mangle]
pub extern "C" fn fn_083555cc(_unused0: u32, fwd1: u32, fwd2: u32, fwd3: u32) -> u32 {
    let index = read_u8(GLOBALS);
    let mut chained = unsafe { ext_0834baf4(8, fwd1, fwd2, fwd3) };
    let record = RECORDS.wrapping_add(REC_STRIDE.wrapping_mul(index));
    let word_at_1404 = read_u32(record.wrapping_add(REC_WORD_OFF_1404));
    write_u32(MB.wrapping_add(388), word_at_1404);
    chained = unsafe { ext_0835e14c(chained, fwd1, fwd2, word_at_1404) };
    let word_at_1412 = read_u32(record.wrapping_add(REC_WORD_OFF_1412));
    chained = unsafe { ext_0835e598(word_at_1412.wrapping_add(0x48), fwd1, fwd2, word_at_1404) };
    chained = unsafe { ext_0835e52c(chained, fwd1, fwd2, word_at_1404) };
    write_u32(RESULT_CELL.wrapping_add(4), chained);
    write_u32(MB.wrapping_add(416), 0xE3);
    write_u8(MB.wrapping_add(420), 1);
    write_u32(GLOBALS.wrapping_add(28), 6);
    write_u32(GLOBALS.wrapping_add(20), 0x04012BF9);
    write_u8(GLOBALS.wrapping_add(40), 0);
    write_u32(GLOBALS.wrapping_add(36), record.wrapping_add(REC_OFF_0X578));
    chained
}

//! S865 stock function at 0x082a2608 — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/082a/app_fn_082a2608.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV3 (scoped volatile
//! helpers, control flow in safe code).
//!
//! Understanding: full (mechanics) — copies the two
//! header bytes at record + 2/+3 (record located by
//! the leading halfword) into the target struct's
//! bytes at +274/+273, forwards both through the
//! dispatch callee, runs the buffer-fill callee over
//! the target, and logs success or failure by its
//! result. Returns zero.

#![no_std]

extern "C" {
    fn ext_081fd344(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082b4a98(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Record and target field offsets (sparse layout, so
// the offsets survive as named constants per v2 §3).
const REC_BYTE_2: u32 = 2;
const REC_BYTE_3: u32 = 3;
const TARGET_BYTE_273: u32 = 273;
const TARGET_BYTE_274: u32 = 274;

/// Volatile halfword read at a raw address (the
/// record and the target struct are raw addresses of
/// unprovable extent).
#[inline(always)]
fn read_u16(addr: u32) -> u16 {
    unsafe { core::ptr::read_volatile(addr as *const u16) }
}

/// Volatile byte read at a raw address.
#[inline(always)]
fn read_u8(addr: u32) -> u8 {
    unsafe { core::ptr::read_volatile(addr as *const u8) }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

#[no_mangle]
pub extern "C" fn copy_header_and_forward__082a2608(record: u32, target: u32, _a2: u32, _a3: u32) -> u32 {
    let header = read_u16(record) as u32;
    let rec = record.wrapping_add(header);
    let b2 = read_u8(rec + REC_BYTE_2) as u32;
    write_u8(target + TARGET_BYTE_274, b2 as u8);
    let b3 = read_u8(rec + REC_BYTE_3) as u32;
    write_u8(target + TARGET_BYTE_273, b3 as u8);
    unsafe { ext_08309150(record, target, b2, b3) };
    let v = unsafe { ext_082b4a98(target, 0, b2, b3) };
    unsafe { ext_081fd344(0, if v == 0 { 0x060C4FB6 } else { 0x060C4F64 }, 0, b3) };
    0
}

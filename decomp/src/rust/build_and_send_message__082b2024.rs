//! S865 stock function at 0x082b2024 — Rust port (Task IR3)
//! of the Task IJ4 readability rewrite in
//! `src/app/082b/app_fn_082b2024.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json). Rewritten to
//! idiom standard v2 under Task IV3 (scoped volatile
//! helpers, control flow in safe code).
//!
//! Understanding: partial (mechanics, from the shipped
//! port) — reads a table pointer from the fixed cell
//! 0x14242404, a base pointer at table + 172 and a kind
//! byte at table + 4, obtains a buffer of that kind,
//! appends the marker byte 0x0B at its length end, and
//! runs three send helpers over base-relative regions
//! before submitting the buffer. All four arguments
//! are unused, as in the C.

#![no_std]

extern "C" {
    fn ext_0829b5b2(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082aee70(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d11a0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Fixed cell holding the table pointer.
const TABLE_CELL: u32 = 0x14242404;
// Table field offsets.
const TBL_BASE_172: u32 = 172;
const TBL_KIND_4: u32 = 4;
// Base-relative region offsets for the send helpers.
const BASE_OFF_08: u32 = 0x08;
const BASE_OFF_10: u32 = 0x10;
const BASE_OFF_20: u32 = 0x20;
const BASE_OFF_30: u32 = 0x30;

/// Volatile word read at a raw address.
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile byte read at a raw address.
#[inline(always)]
fn read_u8(addr: u32) -> u8 {
    unsafe { core::ptr::read_volatile(addr as *const u8) }
}

/// Volatile halfword read at a raw address.
#[inline(always)]
fn read_u16(addr: u32) -> u16 {
    unsafe { core::ptr::read_volatile(addr as *const u16) }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

#[no_mangle]
pub extern "C" fn build_and_send_message__082b2024(_a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let tbl = read_u32(TABLE_CELL);
    let base = read_u32(tbl.wrapping_add(TBL_BASE_172));
    let kind = read_u8(tbl.wrapping_add(TBL_KIND_4)) as u32;
    let buf = unsafe { ext_0829b5b2(kind, 3, 0x19, tbl) };
    if buf == 0 {
        return 0;
    }
    let h = read_u16(buf) as u32;
    let end = buf.wrapping_add(h);
    write_u8(end, 0x0B);
    unsafe {
        ext_082aee70(
            base.wrapping_add(BASE_OFF_10),
            base.wrapping_add(BASE_OFF_20),
            base.wrapping_add(BASE_OFF_30),
            h,
        )
    };
    unsafe { ext_08309de0(end.wrapping_add(1), base.wrapping_add(BASE_OFF_08), 8, h) };
    unsafe { ext_08309de0(end.wrapping_add(9), base.wrapping_add(BASE_OFF_30), 0x10, h) };
    unsafe { ext_082d11a0(buf, 0, 0x10, h) };
    1
}

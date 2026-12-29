//! S865 stock function at 0x08210a60 — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/0821/app_fn_08210a60.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV3 (scoped volatile
//! helpers with named offsets, the scan in safe code).
//!
//! Understanding: full (mechanics) — searches the
//! four-entry table at 0x14232D58 (stride 0xAC) for
//! the entry whose key word at +164 equals the first
//! argument. A match is cleared (flag byte at +0,
//! key word at +164) and reinitialised through a
//! callee over its +4 field, whose result is
//! returned; no match returns the table base.

#![no_std]

extern "C" {
    fn ext_0820e48e(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Table base; four entries of 0xAC bytes, key word
/// at entry + 164.
const TABLE: u32 = 0x14232D58;
const STRIDE: u32 = 0xAC;
/// Entries scanned.
const ENTRY_COUNT: u32 = 4;
/// The key word's offset within an entry; the flag
/// byte is at +0, the reinitialised field at +4.
const KEY_OFF_164: u32 = 164;
const FIELD_OFF_4: u32 = 4;

/// Volatile word read at a raw address (the fixed
/// table's entries are raw memory, not safe
/// references).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

/// Volatile word store at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn find_table_entry__08210a60(key: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    unsafe { ext_08309260(0x08339484, 0x060752C2, 1, key) };
    for i in 0..ENTRY_COUNT {
        let off = STRIDE * i;
        let entry = TABLE + off;
        let found = read_u32(entry + KEY_OFF_164);
        if found == key {
            write_u8(entry, 0);
            let result = unsafe { ext_0820e48e(entry + FIELD_OFF_4, 0, 0xA0, off + 4) };
            write_u32(entry + KEY_OFF_164, 0);
            return result;
        }
    }
    TABLE
}

//! S865 stock function at 0x08206cd0 — Rust port (Task IR3)
//! of the Task IJ3 readability rewrite in
//! `src/app/0820/app_fn_08206cd0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json). Rewritten to
//! idiom standard v2 under Task IV3 (the scan is an
//! iterator `find_map`, reads through scoped helpers).
//!
//! Understanding: full (mechanics, from the shipped
//! port) — scans four fixed entries of stride 0x4C at
//! 0x142325D0, testing the word at entry + 16 with the
//! C's signed test on word - 1; the first entry whose
//! word passes is reported through the callee with its
//! leading halfword, a flag byte is set, and a constant
//! is returned. No passing entry returns zero.

#![no_std]

extern "C" {
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Entry table base.
const BASE: u32 = 0x142325D0;
/// Entry stride.
const ENTRY_STRIDE: u32 = 0x4C;
/// The tested word is at entry + 16.
const WORD_OFF_16: u32 = 16;
/// Entries scanned.
const ENTRY_COUNT: u32 = 4;
/// Flag byte set on a hit.
const FLAG_CELL: u32 = 0x14232700;

/// Volatile word read at a raw address (fixed
/// addresses, read through the C's volatile
/// discipline).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile halfword read at a raw address.
#[inline(always)]
fn read_u16(addr: u32) -> u16 {
    unsafe { core::ptr::read_volatile(addr as *const u16) }
}

/// Volatile byte store at a fixed address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

#[no_mangle]
pub extern "C" fn find_active_entry__08206cd0(_a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // The scan continues while (int32)(word - 1) <= 0,
    // the C's signed test on word - 1; `find_map`
    // stops at the first passing entry, as the C's
    // break does.
    let found = (0..ENTRY_COUNT).find_map(|i| {
        let w = read_u32(BASE.wrapping_add(i * ENTRY_STRIDE + WORD_OFF_16));
        if (w.wrapping_sub(1) as i32) > 0 {
            Some(i)
        } else {
            None
        }
    });
    let Some(found) = found else {
        return 0;
    };
    let h = read_u16(BASE.wrapping_add(found * ENTRY_STRIDE)) as u32;
    unsafe { ext_08309260(0x08338CC0, 0x06068271, 1, h) };
    write_u8(FLAG_CELL, 1);
    0x03FFFFF9
}

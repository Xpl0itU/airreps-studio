//! S865 stock function at 0x082045e0 — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/0820/app_fn_082045e0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV4 (the slot scan is an
//! iterator `find_map`, reads/writes through scoped
//! helpers, FFI calls in their own scoped blocks).
//!
//! Understanding: full (mechanics) — claims a slot in
//! the eight-byte table at 0x1423250C: the first byte
//! still holding 0xFF is overwritten with the first
//! argument's byte and zero is returned; a full table
//! logs twice and returns 0x03FFFFF1.

#![no_std]

extern "C" {
    fn ext_08204110(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Slot table base; eight byte slots, 0xFF means free.
const TABLE: u32 = 0x1423250C;
/// Slot count.
const SLOT_COUNT: u32 = 8;
/// The full-table error word.
const ERROR_WORD: u32 = 0x03FFFFF1;

/// Volatile byte read at a raw address (the slot
/// table's slots are raw memory at a fixed address).
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

#[no_mangle]
pub extern "C" fn claim_byte_slot__082045e0(value: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    // FFI calls: each is its own scoped block.
    unsafe { ext_08309260(0x08338C6C, 0x06064167, 1, value) };
    unsafe { ext_08204110(value, 0x06064167, 1, value) };
    unsafe { ext_08309260(0x08338C6C, 0x060641C1, 1, value & 0xFF) };
    // The first free slot (still 0xFF) is claimed with
    // the value's byte; the scan stops there, as the
    // C's early return does.
    let claimed = (0..SLOT_COUNT).find_map(|i| {
        let slot = TABLE.wrapping_add(i);
        if read_u8(slot) == 0xFF {
            write_u8(slot, value as u8);
            Some(())
        } else {
            None
        }
    });
    if claimed.is_some() {
        return 0;
    }
    unsafe { ext_08309260(0x08338C6C, 0x06064218, 0, SLOT_COUNT) };
    unsafe { ext_08309260(0x08338C6C, 0x0606427A, 1, value) };
    ERROR_WORD
}

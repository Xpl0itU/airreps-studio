//! S865 stock function at 0x082045e0 — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/0820/app_fn_082045e0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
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

#[no_mangle]
pub extern "C" fn claim_byte_slot__082045e0(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses over the slot
    // table: the unsafe boundary (a fixed address
    // whose slots are raw memory).
    unsafe {
        ext_08309260(0x08338C6C, 0x06064167, 1, a0);
        ext_08204110(a0, 0x06064167, 1, a0);
        ext_08309260(0x08338C6C, 0x060641C1, 1, a0 & 0xFF);
        for i in 0..8u32 {
            let slot = (TABLE + i) as *mut u8;
            if core::ptr::read_volatile(slot) == 0xFF {
                core::ptr::write_volatile(slot, a0 as u8);
                return 0;
            }
        }
        ext_08309260(0x08338C6C, 0x06064218, 0, 8);
        ext_08309260(0x08338C6C, 0x0606427A, 1, a0);
        0x03FFFFF1
    }
}

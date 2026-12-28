//! S865 stock function at 0x08256e44 — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/0825/app_fn_08256e44.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Understanding: full — the destination is the fixed
//! table at 0x1423B058, slot size 0x1C, indexed by the
//! first argument. The record at the third argument is
//! copied into the slot field by field (in the C's
//! order, which interleaves reads and writes), the
//! second argument lands as a halfword at slot + 4,
//! the fourth argument's byte at slot + 16, and the
//! halfword copied to slot + 8 is the return value.

#![no_std]

/// Fixed table base; slot stride is 0x1C.
const TABLE: u32 = 0x1423B058;
const STRIDE: u32 = 0x1C;

#[no_mangle]
pub extern "C" fn copy_record_to_slot__08256e44(index: u32, a1: u32, src: u32, a3: u32) -> u32 {
    // Volatile accesses over the table slot and the
    // caller-supplied source record: the unsafe
    // boundary (both are raw addresses of unprovable
    // extent, so neither can be a safe slice).
    unsafe {
        let slot = TABLE.wrapping_add(STRIDE.wrapping_mul(index));
        let d = slot as *mut u8;
        let s = src as *mut u8;
        let v = core::ptr::read_volatile(s as *const u32);
        core::ptr::write_volatile(d as *mut u32, v);
        let v = core::ptr::read_volatile(s.add(4) as *const u16);
        core::ptr::write_volatile(d.add(6) as *mut u16, v);
        let v = core::ptr::read_volatile(s.add(12) as *const u32);
        core::ptr::write_volatile(d.add(20) as *mut u32, v);
        let copied = core::ptr::read_volatile(s.add(6) as *const u16) as u32;
        core::ptr::write_volatile(d.add(8) as *mut u16, copied as u16);
        core::ptr::write_volatile(d.add(16), a3 as u8);
        let v = core::ptr::read_volatile(s.add(8) as *const u32);
        core::ptr::write_volatile(d.add(12) as *mut u32, v);
        core::ptr::write_volatile(d.add(24), 0);
        core::ptr::write_volatile(d.add(4) as *mut u16, a1 as u16);
        copied
    }
}

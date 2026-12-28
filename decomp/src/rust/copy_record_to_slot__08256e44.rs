//! S865 stock function at 0x08256e44 — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/0825/app_fn_08256e44.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Name evidence: the destination is the fixed table
//! base 0x1423B058 plus 0x1C times the first argument;
//! the body copies the record at the third argument
//! into that slot field by field (in the C's order),
//! stores the second argument and the fourth argument's
//! byte into the slot, and returns the halfword copied
//! to slot + 8.

#![no_std]

#[no_mangle]
pub extern "C" fn copy_record_to_slot__08256e44(index: u32, a1: u32, src: u32, a3: u32) -> u32 {
    // Volatile accesses over the table slot and the
    // source record: the unsafe boundary.
    unsafe {
        let slot = 0x1423B058u32.wrapping_add(0x1C.wrapping_mul(index));
        let d = slot as *mut u8;
        let s = src as *mut u8;
        let v = core::ptr::read_volatile(s as *const u32);
        core::ptr::write_volatile(d as *mut u32, v);
        let v = core::ptr::read_volatile(s.add(4) as *const u16);
        core::ptr::write_volatile(d.add(6) as *mut u16, v);
        let v = core::ptr::read_volatile(s.add(12) as *const u32);
        core::ptr::write_volatile(d.add(20) as *mut u32, v);
        let h = core::ptr::read_volatile(s.add(6) as *const u16) as u32;
        core::ptr::write_volatile(d.add(8) as *mut u16, h as u16);
        core::ptr::write_volatile(d.add(16), a3 as u8);
        let v = core::ptr::read_volatile(s.add(8) as *const u32);
        core::ptr::write_volatile(d.add(12) as *mut u32, v);
        core::ptr::write_volatile(d.add(24), 0);
        core::ptr::write_volatile(d.add(4) as *mut u16, a1 as u16);
        h
    }
}

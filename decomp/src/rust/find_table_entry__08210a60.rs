//! S865 stock function at 0x08210a60 — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/0821/app_fn_08210a60.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Name evidence: the body scans the four entries of
//! the table at 0x14232D58 (stride 0xAC) for the entry
//! whose word at +164 equals the key argument; on a
//! match it clears the entry's head byte and key word,
//! calls the reset callee on the entry body, and
//! returns its result; with no match it returns the
//! table base.

#![no_std]

extern "C" {
    fn ext_0820e48e(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn find_table_entry__08210a60(key: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses over the fixed
    // table: the unsafe boundary.
    unsafe {
        ext_08309260(0x08339484, 0x060752C2, 1, key);
        let base: u32 = 0x14232D58;
        let mut p = base;
        let mut i: u32 = 0;
        while i != 4 {
            let w = core::ptr::read_volatile((p as *mut u8).add(164) as *const u32);
            if w == key {
                let off = i.wrapping_mul(0xAC);
                core::ptr::write_volatile(base.wrapping_add(off) as *mut u8, 0);
                let q = base.wrapping_add(off).wrapping_add(4);
                let v = ext_0820e48e(q, 0, 0xA0, off.wrapping_add(4));
                core::ptr::write_volatile((base.wrapping_add(off) as *mut u8).add(164) as *mut u32, 0);
                return v;
            }
            p = p.wrapping_add(0xAC);
            i = i.wrapping_add(1);
        }
        base
    }
}

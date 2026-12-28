//! S865 stock function at 0x082045e0 — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/0820/app_fn_082045e0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Name evidence: after the three log calls, the body
//! scans the eight bytes at 0x1423250C for the first
//! 0xFF slot, writes the argument's byte into it and
//! returns 0; exhausting all eight slots logs twice
//! more and returns 0x03FFFFF1.

#![no_std]

extern "C" {
    fn ext_08204110(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn claim_byte_slot__082045e0(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile byte accesses: the unsafe
    // boundary.
    unsafe {
        ext_08309260(0x08338C6C, 0x06064167, 1, a0);
        ext_08204110(a0, 0x06064167, 1, a0);
        ext_08309260(0x08338C6C, 0x060641C1, 1, a0 & 0xFF);
        let mut p: u32 = 0x1423250C;
        let mut i: u32 = 0;
        loop {
            if i == 8 {
                ext_08309260(0x08338C6C, 0x06064218, 0, i);
                ext_08309260(0x08338C6C, 0x0606427A, 1, a0);
                return 0x03FFFFF1;
            }
            let c = core::ptr::read_volatile(p as *const u8) as u32;
            p = p.wrapping_add(1);
            if c == 0xFF {
                core::ptr::write_volatile((0x1423250Cu32.wrapping_add(i)) as *mut u8, a0 as u8);
                return 0;
            }
            i = i.wrapping_add(1);
        }
    }
}

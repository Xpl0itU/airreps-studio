//! S865 stock function at 0x081d8d58 — Rust port (Task IR5)
//! of the Task IJ3 readability rewrite in
//! `src/app/081d/log_dump_four_records__081d8d58.c`
//! (entry renamed by Task IS). Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: full — dumps the four 6-byte records at
//! 0x1420A14E through the log callee: for each record, its
//! fields (byte at +0, halfword at +2, bytes at +4/+5) are
//! loaded as volatile reads in order — the loads are the
//! observable part — and one log call per field carries
//! the record index. Returns 0. No argument is used.

#![no_std]

extern "C" {
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Record array base (four 6-byte records).
const BASE: u32 = 0x1420A14E;

#[no_mangle]
pub extern "C" fn log_dump_four_records__081d8d58(_a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI calls and the discarded volatile field loads
    // (they are observable): the unsafe boundary (fixed
    // address).
    unsafe {
        for i in 0..4u32 {
            let rec = BASE.wrapping_add(6 * i);
            let _ = core::ptr::read_volatile(rec as *const u8);
            ext_08309260(0x08339318, 0x0600D5D6, 2, i);
            let _ = core::ptr::read_volatile(rec.wrapping_add(2) as *const i16);
            ext_08309260(0x08339318, 0x0600D5D6u32.wrapping_add(0x38), 2, i);
            let _ = core::ptr::read_volatile(rec.wrapping_add(4) as *const u8);
            ext_08309260(0x08339318, 0x0600D649, 2, i);
            let _ = core::ptr::read_volatile(rec.wrapping_add(5) as *const u8);
            ext_08309260(0x08339318, 0x0600D67F, 2, i);
        }
        0
    }
}

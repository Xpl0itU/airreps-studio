//! S865 stock function at 0x081d8d58 — Rust port (Task IR5)
//! of the Task IJ3 readability rewrite in
//! `src/app/081d/log_dump_four_records__081d8d58.c`
//! (entry renamed by Task IS). Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV4 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, the
//! record walk in safe code).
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
/// Record stride and count.
const STRIDE: u32 = 6;
const RECORD_COUNT: u32 = 4;

/// Volatile byte read at a raw address (the discarded
/// field loads are observable, exactly as in the C).
#[inline(always)]
fn read_u8(addr: u32) {
    unsafe { core::ptr::read_volatile(addr as *const u8) };
}

/// Volatile halfword read at a raw address.
#[inline(always)]
fn read_i16(addr: u32) {
    unsafe { core::ptr::read_volatile(addr as *const i16) };
}

#[no_mangle]
pub extern "C" fn log_dump_four_records__081d8d58(_unused0: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    for i in 0..RECORD_COUNT {
        let rec = BASE.wrapping_add(STRIDE * i);
        read_u8(rec);
        // FFI calls: each is its own scoped block.
        unsafe { ext_08309260(0x08339318, 0x0600D5D6, 2, i) };
        read_i16(rec.wrapping_add(2));
        unsafe { ext_08309260(0x08339318, 0x0600D5D6u32.wrapping_add(0x38), 2, i) };
        read_u8(rec.wrapping_add(4));
        unsafe { ext_08309260(0x08339318, 0x0600D5D6u32.wrapping_add(0x73), 2, i) };
        read_u8(rec.wrapping_add(5));
        unsafe { ext_08309260(0x08339318, 0x0600D5D6u32.wrapping_add(0xA9), 2, i) };
    }
    0
}

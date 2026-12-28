//! S865 stock function at 0x083555cc — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/0835/app_fn_083555cc.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a fixed call script driven by the record selected by
//! the index byte at 0x0402445C from the 0x1B4-stride table
//! at 0x04025B98: two record words are routed through three
//! chained callees and into fixed cells, then a tail of
//! constant stores programs the globals at 0x0402445C and
//! the block at 0xB0010000), but what the script configures
//! is not established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_0834baf4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e14c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e52c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e598(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Globals block holding the record index byte.
const GLOBALS: u32 = 0x0402445C;
/// Record table base (stride 0x1B4).
const RECORDS: u32 = 0x04025B98;
/// Register block base.
const MB: u32 = 0xB0010000;

#[no_mangle]
pub extern "C" fn fn_083555cc(_a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile accesses to the fixed
    // globals, records and register block: the unsafe
    // boundary (fixed addresses).
    unsafe {
        let idx = core::ptr::read_volatile(GLOBALS as *const u8) as u32;
        let mut v = ext_0834baf4(8, a1, a2, a3);
        let rec = RECORDS.wrapping_add(0x1B4u32.wrapping_mul(idx));
        let w = core::ptr::read_volatile(rec.wrapping_add(1404) as *const u32);
        core::ptr::write_volatile(MB.wrapping_add(388) as *mut u32, w);
        v = ext_0835e14c(v, a1, a2, w);
        let w2 = core::ptr::read_volatile(rec.wrapping_add(1412) as *const u32);
        v = ext_0835e598(w2.wrapping_add(0x48), a1, a2, w);
        v = ext_0835e52c(v, a1, a2, w);
        core::ptr::write_volatile(0x14245CB0u32.wrapping_add(4) as *mut u32, v);
        core::ptr::write_volatile(MB.wrapping_add(416) as *mut u32, 0xE3);
        core::ptr::write_volatile(MB.wrapping_add(420) as *mut u8, 1);
        core::ptr::write_volatile(GLOBALS.wrapping_add(28) as *mut u32, 6);
        core::ptr::write_volatile(GLOBALS.wrapping_add(20) as *mut u32, 0x04012BF9);
        core::ptr::write_volatile(GLOBALS.wrapping_add(40) as *mut u8, 0);
        core::ptr::write_volatile(
            GLOBALS.wrapping_add(36) as *mut u32,
            rec.wrapping_add(0x578),
        );
        v
    }
}

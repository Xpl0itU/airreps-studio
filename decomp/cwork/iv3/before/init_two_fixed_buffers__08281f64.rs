//! S865 stock function at 0x08281f64 — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/0828/init_two_fixed_buffers__08281f64.c`
//! (entry renamed by Task IS). Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: full — initialises the two fixed
//! buffers at 0x14241700 (0x198 bytes) and 0x1424189C
//! (0xC bytes) through the callee, stamps the halfword
//! 0x9800 at the head of the first, and publishes both
//! addresses through the out-pointers at a0 and a1.
//! Returns the second call's result.

#![no_std]

extern "C" {
    fn ext_0828380c(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// First buffer base.
const BUF1: u32 = 0x14241700;
/// Second buffer base.
const BUF2: u32 = 0x1424189C;

#[no_mangle]
pub extern "C" fn init_two_fixed_buffers__08281f64(a0: u32, a1: u32, _a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile stores to the buffers and
    // the out-pointers: the unsafe boundary (fixed
    // addresses, caller pointers).
    unsafe {
        ext_0828380c(BUF1, 0, 0x198, a3);
        let ret = ext_0828380c(BUF2, 0, 0xC, a3);
        core::ptr::write_volatile(BUF1 as *mut u16, 0x9800);
        core::ptr::write_volatile(a0 as *mut u32, BUF1);
        core::ptr::write_volatile(a1 as *mut u32, BUF2);
        ret
    }
}

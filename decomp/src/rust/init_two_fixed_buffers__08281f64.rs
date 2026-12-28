//! S865 stock function at 0x08281f64 — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/0828/init_two_fixed_buffers__08281f64.c`
//! (entry renamed by Task IS). Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV3 (scoped volatile
//! helpers, control flow in safe code).
//!
//! Understanding: full — initialises the two fixed
//! buffers at 0x14241700 (0x198 bytes) and 0x1424189C
//! (0xC bytes) through the callee, stamps the halfword
//! 0x9800 at the head of the first, and publishes both
//! addresses through the two out-pointers. Returns the
//! second call's result.

#![no_std]

extern "C" {
    fn ext_0828380c(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// First buffer base.
const BUF1: u32 = 0x14241700;
/// Second buffer base.
const BUF2: u32 = 0x1424189C;

/// Volatile halfword store at a fixed address.
#[inline(always)]
fn write_u16(addr: u32, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
}

/// Volatile word store at a raw address (the
/// out-pointers are caller pointers).
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn init_two_fixed_buffers__08281f64(
    out_first: u32,
    out_second: u32,
    _a2: u32,
    ctx: u32,
) -> u32 {
    unsafe { ext_0828380c(BUF1, 0, 0x198, ctx) };
    let ret = unsafe { ext_0828380c(BUF2, 0, 0xC, ctx) };
    write_u16(BUF1, 0x9800);
    write_u32(out_first, BUF1);
    write_u32(out_second, BUF2);
    ret
}

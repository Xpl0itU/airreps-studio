//! S865 stock function at 0x081ed070 — Rust port (Task IR2),
//! refactored under Task IV to the human-written bar.
//! Original: the Task IJ3 readability rewrite in
//! `src/app/081e/app_fn_081ed070.c`.
//!
//! What it does (traced from the body): logs `value`
//! through the trace helper, then classifies its low two
//! bits: both set returns 3, the low bit set returns 1,
//! otherwise the value of bit 1 (0 or 2).

#![no_std]

extern "C" {
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081ed070(value: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    // The FFI call is the unsafe boundary.
    unsafe {
        ext_08309260(0x083393DC, 0x060215B9, 1, value);
    }
    let low_bits = value & 3;
    if low_bits == 3 {
        return 3;
    }
    if value & 1 != 0 {
        return 1;
    }
    value & 2
}

//! S865 stock function at 0x082b2c50 — Rust port (Task IR3)
//! of the Task IJ2 readability rewrite in
//! `src/app/082b/app_fn_082b2c50.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_08309c00(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082b2c50(a0: u32, _a1: u32, a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses: the unsafe boundary.
    unsafe {
        let mask = core::ptr::read_volatile((0xB0010000u32 + 752) as *const u32);
        let base = core::ptr::read_volatile(0x14242C4C as *const u32);
        let mut i: u32 = 0;
        loop {
            if i == 8 {
                return 0xFF;
            }
            let bit = 1u32 << (i & 0xFF);
            if (bit & mask) != 0 {
                let w0 = core::ptr::read_volatile(a0 as *const u8) as u32;
                let w1 = core::ptr::read_volatile(a0.wrapping_add(1) as *const u8) as u32;
                let w4 = core::ptr::read_volatile(a0.wrapping_add(4) as *const u8) as u32;
                let w2 = core::ptr::read_volatile(a0.wrapping_add(2) as *const u8) as u32;
                let w3 = core::ptr::read_volatile(a0.wrapping_add(3) as *const u8) as u32;
                let w5 = core::ptr::read_volatile(a0.wrapping_add(5) as *const u8) as u32;
                let lo = w0 | (w1 << 8) | (w2 << 16);
                let mid = w3 | (w4 << 8);
                let hi = mid | (w5 << 16);
                let t = ext_08309c00(
                    base.wrapping_add(0x30u32.wrapping_mul(i)).wrapping_add(0x10),
                    hi,
                    a2,
                    mid,
                );
                if lo == t {
                    return i & 0xFF;
                }
            }
            i = i.wrapping_add(1);
        }
    }
}

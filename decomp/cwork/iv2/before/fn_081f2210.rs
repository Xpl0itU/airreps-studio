//! S865 stock function at 0x081f2210 — Rust port (Task IR3)
//! of the Task IJ2 readability rewrite in
//! `src/app/081f/app_fn_081f2210.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_081f4214(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0822600c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309e10(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081f2210(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses: the unsafe boundary.
    unsafe {
        let v = ext_081f4214(0x5B, 0x0E12, 1, a1);
        if v == 0 {
            return v;
        }
        if a0 != 0 {
            let b = core::ptr::read_volatile(a0.wrapping_add(6) as *const u8) as u32;
            if b == 1 {
                let t = ext_0822600c(b, b, 3, b);
                if t != 0 {
                    ext_08309e10(0x083393DC, 0x06023723, 0, b);
                }
            }
        }
        core::ptr::write_volatile(v as *mut u8, 0u8);
        v
    }
}

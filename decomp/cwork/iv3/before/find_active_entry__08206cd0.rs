//! S865 stock function at 0x08206cd0 — Rust port (Task IR3)
//! of the Task IJ3 readability rewrite in
//! `src/app/0820/app_fn_08206cd0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn find_active_entry__08206cd0(_a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    const BASE: u32 = 0x142325D0;
    // Volatile accesses at fixed addresses: the unsafe
    // boundary. The scan continues while
    // (int32)(word - 1) <= 0, the C's signed test on
    // word - 1; the found index is the pre-increment
    // value, as in the C.
    unsafe {
        let mut p = BASE;
        let mut found: u32 = 0;
        let mut hit = false;
        for i in 0..4u32 {
            let w = core::ptr::read_volatile(p.wrapping_add(16) as *const u32);
            found = i;
            p = p.wrapping_add(0x4C);
            if (w.wrapping_sub(1) as i32) > 0 {
                hit = true;
                break;
            }
        }
        if !hit {
            return 0;
        }
        let h = core::ptr::read_volatile(
            BASE.wrapping_add(found.wrapping_mul(0x4C)) as *const u16,
        ) as u32;
        ext_08309260(0x08338CC0, 0x06068271, 1, h);
        core::ptr::write_volatile(0x14232700 as *mut u8, 1u8);
        0x03FFFFF9
    }
}

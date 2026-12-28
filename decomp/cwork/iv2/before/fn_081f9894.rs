//! S865 stock function at 0x081f9894 — Rust port (Task IR3)
//! of the Task IJ4 readability rewrite in
//! `src/app/081f/app_fn_081f9894.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_081f9878(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08225ed0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08259824(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081f9894(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile accesses: the unsafe boundary.
    // Each odd byte of the three pairs flags its even
    // partner with 0x80; the first two flagged bytes swap
    // store order on the probe result, as in the C.
    unsafe {
        let u = ext_08259824(a0, a1, a2, a3);
        if u == 0 {
            return 0;
        }
        let v = ext_08225ed0(u, a1, a2, a3);
        let mut c0 = core::ptr::read_volatile(u as *const u8) as u32;
        if core::ptr::read_volatile(u.wrapping_add(1) as *const u8) != 0 {
            c0 |= 0x80;
        }
        let mut c2 = core::ptr::read_volatile(u.wrapping_add(2) as *const u8) as u32;
        if core::ptr::read_volatile(u.wrapping_add(3) as *const u8) != 0 {
            c2 |= 0x80;
        }
        let mut c4 = core::ptr::read_volatile(u.wrapping_add(4) as *const u8) as u32;
        if core::ptr::read_volatile(u.wrapping_add(5) as *const u8) != 0 {
            c4 |= 0x80;
        }
        if v == 0 {
            core::ptr::write_volatile(0x142313A8 as *mut u8, c2 as u8);
            core::ptr::write_volatile((0x142313A8 + 1) as *mut u8, c0 as u8);
        } else {
            core::ptr::write_volatile(0x142313A8 as *mut u8, c0 as u8);
            core::ptr::write_volatile((0x142313A8 + 1) as *mut u8, c2 as u8);
        }
        core::ptr::write_volatile((0x142313A8 + 2) as *mut u8, c4 as u8);
        let w = ext_081f9878(v, c4, c2, c0);
        core::ptr::write_volatile((0x142313A8 + 3) as *mut u8, w as u8);
        w
    }
}

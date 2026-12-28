//! S865 stock function at 0x081f4618 — Rust port (Task IR3)
//! of the Task IJ3 readability rewrite in
//! `src/app/081f/app_fn_081f4618.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_081ed0f0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081ed10c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f45ac(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn build_and_send_record__081f4618(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile accesses: the unsafe boundary.
    unsafe {
        let p = ext_081ed0f0(2, a1, a2, a3);
        if p == 0 {
            return 1;
        }
        core::ptr::write_volatile(p.wrapping_add(1) as *mut u8, a1 as u8);
        core::ptr::write_volatile(p as *mut u8, a0 as u8);
        let q = ext_081f45ac(0x18, p, a2, a3);
        if q != 0 {
            ext_081ed10c(p, p, a2, a3);
        }
        q
    }
}

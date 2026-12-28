//! S865 stock function at 0x08362708 — Rust port (Task IR2)
//! of the Task IJ4 readability rewrite in
//! `src/app/0836/app_fn_08362708.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

extern "C" {
    fn ext_0834b45c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835f008(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08361ca4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08362d14(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08364cc4(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08362708(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses: the unsafe boundary,
    // mirroring the C's access mix.
    unsafe {
        let cnt_addr = 0x04025B98u32.wrapping_add(0x100D);
        let cnt = core::ptr::read_volatile(cnt_addr as *const u8);
        core::ptr::write_volatile(cnt_addr as *mut u8, cnt.wrapping_add(1));
        let p = core::ptr::read_volatile(a0.wrapping_add(4) as *const u32);
        core::ptr::write_volatile(p.wrapping_add(15) as *mut u8, 1);
        ext_08362d14(a0, a1, 0x100D, p);
        core::ptr::write_volatile(0x04025B98u32.wrapping_add(184) as *mut u8, 0);
        ext_0835f008(a0, a1, 0x100D, p);
        ext_08364cc4(a0.wrapping_add(0x11C), 0x0A, 0x100D, p);
        let b = core::ptr::read_volatile(a0 as *const u8) as u32;
        ext_08361ca4(0x01, b, 0x100D, p);
        let b2 = core::ptr::read_volatile(a0 as *const u8) as u32;
        let z = ext_0834b45c(b2, b, 0x100D, p);
        core::ptr::write_volatile(a0.wrapping_add(50) as *mut u16, 0);
        z
    }
}

//! S865 stock function at 0x0821abdc — Rust port (Task IR3)
//! of the Task IJ3 readability rewrite in
//! `src/app/0821/app_fn_0821abdc.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_0821a1f0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0821a27a(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0821af54(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082221a8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0821abdc(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and the volatile load: the unsafe boundary.
    // The shifted word is the C's bit test on (0xA0B >> b);
    // b is at most 0x0B past the guard, so the shifts are
    // in range.
    unsafe {
        let u = ext_082221a8(a0, a1, a2, a3);
        let v = ext_0821a1f0(u, a1, a2, a3);
        if u == 0 {
            return 0x03FFFFF1;
        }
        let b = core::ptr::read_volatile(u.wrapping_add(8) as *const u8) as u32;
        if b > 0x0B {
            return 0x03FFFFF1;
        }
        let shifted = (0x0A0Bu32 >> b) << 0x1F;
        if (shifted as i32) >= 0 {
            return 0x03FFFFF1;
        }
        let w = ext_0821a27a(v, u, b, shifted);
        if w == 0 {
            return 0x03FFFFF1;
        }
        ext_0821af54(v, w, a0, shifted);
        0
    }
}

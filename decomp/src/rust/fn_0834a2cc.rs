//! S865 stock function at 0x0834a2cc — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/0834/app_fn_0834a2cc.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_0834ae68(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0834a2cc(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI call and the volatile halfword store: the
    // unsafe boundary. The callee's first argument is
    // the entry a3, as the C leaves it in the first
    // argument register.
    unsafe {
        let v = ext_0834ae68(a3, a1, a2, a3);
        let d = v.wrapping_sub(a1);
        if (0x0FFF0000 & d) != 0 {
            core::ptr::write_volatile((a0 as *mut u8).add(4) as *mut u16, 1);
            return v;
        }
        let q = (d >> 2) & 0x3FFF;
        let mut s = (((q.wrapping_sub(a2)) << 16) as i32) >> 16;
        if s >= 0 {
            s = ((q << 16) as i32) >> 16;
        }
        core::ptr::write_volatile((a0 as *mut u8).add(4) as *mut u16, s as u16);
        v
    }
}

//! S865 stock function at 0x0835ead4 — Rust port (Task IR3)
//! of the Task IJ2 readability rewrite in
//! `src/app/0835/app_fn_0835ead4.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_08366848(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0835ead4(_a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI call and volatile loads: the unsafe boundary.
    unsafe {
        let v = (core::ptr::read_volatile((0xB0010000u32 + 468) as *const u8) as u32) & 7;
        const TBL: u32 = 0x14245FFC;
        if v == 2 {
            return core::ptr::read_volatile((TBL + 4) as *const u32);
        }
        if v == 4 {
            return core::ptr::read_volatile((TBL + 8) as *const u32);
        }
        if v == 1 {
            return core::ptr::read_volatile(TBL as *const u32);
        }
        ext_08366848(0x0832E881, 0x08331212, 0x8E, v);
        0
    }
}

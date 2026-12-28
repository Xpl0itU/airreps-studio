//! S865 stock function at 0x082bb9d0 — Rust port (Task IR2)
//! of the Task IJ4 readability rewrite in
//! `src/app/082b/app_fn_082bb9d0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

extern "C" {
    fn ext_082bb9ac(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d0e64(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082bb9d0(obj: u32, a1: u32, a2: u32, ctx: u32) -> u32 {
    // Volatile byte reads through the caller's object,
    // plus the ext_ calls: the unsafe boundary, mirroring
    // the C's access mix.
    unsafe {
        ext_082bb9ac(obj, a1, a2, ctx);
        let v = ext_082d0e64(obj, 0x02, a2, ctx);
        let b5 = core::ptr::read_volatile(obj.wrapping_add(5) as *const u8) as u32;
        if b5 == 1 {
            if core::ptr::read_volatile(obj.wrapping_add(128) as *const u8) as u32 != 1 {
                return v;
            }
            ext_082d0e64(obj, 0x01, a2, b5);
            return obj;
        }
        if core::ptr::read_volatile(obj.wrapping_add(116) as *const u8) as u32 != 1 {
            return v;
        }
        ext_082d0e64(obj, 0x01, a2, b5);
        obj
    }
}

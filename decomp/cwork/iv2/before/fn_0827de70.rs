//! S865 stock function at 0x0827de70 — Rust port (Task IR2)
//! of the Task IJ2 readability rewrite in
//! `src/app/0827/app_fn_0827de70.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

extern "C" {
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0827cfdc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0827d050(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0827de4c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082824b0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0827de70(obj: u32, a1: u32, a2: u32, ctx: u32) -> u32 {
    // Volatile accesses through the caller's object, plus
    // the ext_ calls: the unsafe boundary, mirroring the
    // C's access mix.
    unsafe {
        ext_0827cfdc(obj, a1, a2, ctx);
        ext_0827d050(obj, a1, a2, ctx);
        ext_0827de4c(obj.wrapping_add(0x24), 0, a2, ctx);
        ext_0827de4c(obj.wrapping_add(0x28), 0, a2, ctx);
        ext_0827de4c(obj.wrapping_add(0x2C), 1, a2, ctx);
        ext_0827de4c(obj.wrapping_add(0x30), 1, a2, ctx);
        let mut r3v = ctx;
        let w60 = core::ptr::read_volatile(obj.wrapping_add(60) as *const u32);
        if w60 != 0 {
            ext_082824b0(1, w60.wrapping_sub(0x1C), 0x0832CD8E, 0x65B);
            r3v = 0x65B;
        }
        let w52 = core::ptr::read_volatile(obj.wrapping_add(52) as *const u32);
        if w52 != 0 {
            ext_082824b0(0, w52.wrapping_sub(0x1C), 0x0832CD8E, 0x65F);
            r3v = 0x65F;
        }
        let w56 = core::ptr::read_volatile(obj.wrapping_add(56) as *const u32);
        if w56 != 0 {
            ext_082824b0(0, w56.wrapping_sub(0x1C), 0x0832CD8E, 0x663);
            r3v = 0x663;
        }
        let v = ext_082665c0(obj.wrapping_add(0x24), 0, 0x38, r3v);
        let h = core::ptr::read_volatile(obj.wrapping_add(20) as *const u16);
        core::ptr::write_volatile(
            obj.wrapping_add(20) as *mut u16,
            h & !0x4000u16,
        );
        v
    }
}

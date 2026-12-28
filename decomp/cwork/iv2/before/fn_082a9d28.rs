//! S865 stock function at 0x082a9d28 — Rust port (Task IR2)
//! of the Task IJ4 readability rewrite in
//! `src/app/082a/app_fn_082a9d28.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

extern "C" {
    fn ext_082abc2c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082abdb2(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082b9894(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082a9d28(a0: u32, _a1: u32, a2: u32, ctx: u32) -> u32 {
    // FFI calls and volatile accesses: the unsafe boundary,
    // mirroring the C's access mix.
    unsafe {
        let v = ext_082abdb2(0x204B, 0x03, a2, ctx);
        if v == 0 {
            return 1;
        }
        let e = v.wrapping_add(core::ptr::read_volatile(v as *const u16) as u32);
        let tag = core::ptr::read_volatile(0x1420892F as *const u8) as u32;
        let w = ext_082b9894(tag, 0x03, a2, 0x1420892F);
        core::ptr::write_volatile(e.wrapping_add(7) as *mut u8, w as u8);
        core::ptr::write_volatile(e.wrapping_add(6) as *mut u8, 0);
        ext_08309150(a0, 0x03, a2, 0x1420892F);
        ext_082abc2c(v, 0x03, a2, 0x1420892F);
        0
    }
}

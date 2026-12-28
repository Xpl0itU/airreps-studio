//! S865 stock function at 0x082a2608 — Rust port (Task IR4)
//! of the Task IJ readability rewrite in
//! `src/app/082a/app_fn_082a2608.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_081fd344(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082b4a98(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082a2608(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses: the unsafe
    // boundary.
    unsafe {
        let base = a0.wrapping_add(core::ptr::read_volatile(a0 as *const u16) as u32);
        let b2 = core::ptr::read_volatile((base as *mut u8).add(2)) as u32;
        core::ptr::write_volatile((a1 as *mut u8).add(274), b2 as u8);
        let b3 = core::ptr::read_volatile((base as *mut u8).add(3)) as u32;
        core::ptr::write_volatile((a1 as *mut u8).add(273), b3 as u8);
        ext_08309150(a0, a1, b2, b3);
        let v = ext_082b4a98(a1, 0, b2, b3);
        ext_081fd344(0, if v == 0 { 0x060C4FB6 } else { 0x060C4F64 }, 0, b3);
        0
    }
}

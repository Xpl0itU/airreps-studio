//! S865 stock function at 0x081f4838 — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/081f/app_fn_081f4838.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081f4838(_a0: u32, _a1: u32, _a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile accesses over the fixed
    // state cell: the unsafe boundary. The cell is
    // lazily initialised to 0x142312A4 when zero, then
    // re-read before the header writes, as in the C.
    unsafe {
        ext_08309260(0x083393DC, 0x0602491C, 0, a3);
        let mut v = core::ptr::read_volatile(0x142312B0 as *const u32);
        if v == 0 {
            core::ptr::write_volatile(0x142312B0 as *mut u32, 0x142312A4);
            v = 0x142312A4;
        }
        ext_082665c0(v, 0, 0xC, v);
        let p = core::ptr::read_volatile(0x142312B0 as *const u32);
        core::ptr::write_volatile((p as *mut u8).add(6) as *mut u16, 0xFFFF);
        core::ptr::write_volatile((p as *mut u8).add(8) as *mut u16, 0xFFFF);
        core::ptr::write_volatile((p as *mut u8).add(10) as *mut u16, 0xFFFF);
        0x0D
    }
}

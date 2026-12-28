//! S865 stock function at 0x082b4a98 — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/082b/app_fn_082b4a98.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_082abf16(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082af3ec(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082b4a98(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile accesses: the unsafe
    // boundary, in the C's order (the byte at a0 + 274
    // is read after the a0 + 273 copy).
    unsafe {
        let v = ext_082abf16(6, 0x0C, a2, a3);
        if v == 0 {
            return 0;
        }
        let e = v.wrapping_add(2)
            .wrapping_add(core::ptr::read_volatile(v as *const u16) as u32);
        let eb = e as *mut u8;
        core::ptr::write_volatile(eb.add(1), a1 as u8);
        let inner = core::ptr::read_volatile((a0 as *mut u8).add(424) as *const u32);
        let hv = core::ptr::read_volatile(inner as *const u16);
        core::ptr::write_volatile(eb.add(2) as *mut u16, hv);
        let bv = core::ptr::read_volatile((a0 as *mut u8).add(273));
        core::ptr::write_volatile(eb.add(4), bv);
        let b = core::ptr::read_volatile((a0 as *mut u8).add(274)) as u32;
        core::ptr::write_volatile(eb.add(5), b as u8);
        ext_082af3ec(v, a0, b, e);
        1
    }
}

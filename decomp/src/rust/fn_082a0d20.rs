//! S865 stock function at 0x082a0d20 — Rust port (Task IR)
//! of the Task IJ2 readability rewrite in
//! `src/app/082a/app_fn_082a0d20.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR / adjudication-ir.json).

#![no_std]

extern "C" {
    fn ext_081fd344(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082bb9d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d0ab0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d0d90(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d2fdc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082a0d20(base: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls: the chain binds each ext_ name to the
    // stock callee.
    unsafe {
        let p = base.wrapping_add(
            core::ptr::read_volatile(base as *const u16) as u32);
        let b = core::ptr::read_volatile((p - 3) as *const u8) as u32;
        let v = ext_082d0ab0(b, a1, a2, p);
        let cell = v.wrapping_add(0x2B0);
        let mut t = ext_082d2fdc(0x1B, cell, a2, a3);
        if t == 0 {
            t = ext_082d2fdc(0x32, cell, a2, a3);
        }
        if t == 0 {
            t = ext_082d2fdc(0x47, cell, a2, a3);
        }
        if t == 0 {
            t = ext_082d2fdc(0x46, cell, a2, a3);
        }
        if t != 0 {
            ext_08309150(base, cell, a2, a3);
            return 0;
        }
        let flag = core::ptr::read_volatile((0x14242DCCu32 + 131) as *const u8) as u32;
        if flag == 1 {
            ext_081fd344(t, 0x060C46AE, t, flag);
            return 5;
        }
        let b4 = core::ptr::read_volatile((v + 4) as *const u8) as u32;
        ext_081fd344(t, 0x060C4717, 1, b4);
        ext_082bb9d0(v, 0x060C4717, 1, b4);
        ext_082d0d90(v, 0x32, base, b4);
        core::ptr::write_volatile((v + 594) as *mut u8, 1);
        t
    }
}

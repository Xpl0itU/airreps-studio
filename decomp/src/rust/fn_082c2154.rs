//! S865 stock function at 0x082c2154 — Rust port (Task IR4)
//! of the Task IJ readability rewrite in
//! `src/app/082c/app_fn_082c2154.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_081fd344(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08267dd4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082bba9c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082cc2b8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d31c8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d32dc(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082c2154(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses: the unsafe
    // boundary. The state byte is read once before the
    // first call and again after it, as in the C.
    unsafe {
        let g = core::ptr::read_volatile(0x14242DCC as *const u32);
        let mut b = core::ptr::read_volatile(a0 as *const u8) as u32;
        let r8v = core::ptr::read_volatile((g as *mut u8).add(684) as *const u32);
        ext_081fd344(0, 0x060599B8, 1, b);
        b = core::ptr::read_volatile(a0 as *const u8) as u32;
        if b > 3 {
            ext_08267dd4(0x0832E881, 0x0832FF4E, 0x0AA8, b);
            return 1;
        }
        match b {
            0 => {
                ext_082d32dc(g.wrapping_add(0x2E8), a0, 10, b);
                core::ptr::write_volatile(a0 as *mut u8, 1);
                1
            }
            1 => {
                let v = ext_082bba9c(g.wrapping_add(6), g.wrapping_add(0xBA), 1, b);
                let b2 = if (v & 0xFF00) == 0 { v & 0xFF } else { 0 };
                if b2 > 3 {
                    ext_08267dd4(0x0832E881, 0x0832FF4E, 0x0A83, b2);
                } else {
                    core::ptr::write_volatile((r8v as *mut u8).add(53), b2 as u8);
                }
                core::ptr::write_volatile(a0 as *mut u8, 2);
                2
            }
            2 => {
                let w = core::ptr::read_volatile(0x14242DCC as *const u32);
                // The C reads this byte and discards it;
                // the volatile read stays.
                let _b5 = core::ptr::read_volatile((w as *mut u8).add(5));
                ext_082d31c8(g.wrapping_add(0x2E8), a0, 1, 0x3C);
                core::ptr::write_volatile(a0 as *mut u8, 3);
                1
            }
            _ => {
                let w = core::ptr::read_volatile(0x14242DCC as *const u32);
                let b5 = core::ptr::read_volatile((w as *mut u8).add(5)) as u32;
                if b5 == 0 {
                    ext_082cc2b8(w.wrapping_add(0x324), 2, 10, b);
                }
                0
            }
        }
    }
}

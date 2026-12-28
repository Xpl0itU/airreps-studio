//! S865 stock function at 0x0826378c — Rust port (Task IR4)
//! of the Task IJ3 readability rewrite in
//! `src/app/0826/app_fn_0826378c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_082630c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0826378c(_a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile byte accesses: the unsafe
    // boundary. The two entry byte loads are the C's
    // discarded volatile reads, kept as reads.
    unsafe {
        let g5: u32 = 0x142404B0;
        let g8: u32 = 0x142404AF;
        let _ = core::ptr::read_volatile(g5 as *const u8);
        let _ = core::ptr::read_volatile(g8 as *const u8);
        let mut ret = ext_08309260(0x08338C18, 0x060C004C, 5, a1);
        if a2 == 1 {
            if a1 == 0x40 {
                let _ = core::ptr::read_volatile(g8 as *const u8);
            }
            return ret;
        }
        if a2 == 2 {
            let b5 = core::ptr::read_volatile(g5 as *const u8) as u32;
            if b5 != 0 && ((a3 != 0 && a1 == 0x40) || (a3 == 0 && a1 == 0x20)) {
                let t = ext_08309260(0x08338C18, 0x060C00C4, 1, a1);
                ret = ext_082630c0(t, 0x060C00C4, 1, a1);
            }
            core::ptr::write_volatile(g5 as *mut u8, 0);
        }
        ret
    }
}

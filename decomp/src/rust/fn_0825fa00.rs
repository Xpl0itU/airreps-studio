//! S865 stock function at 0x0825fa00 — Rust port (Task IR2)
//! of the Task IJ3 readability rewrite in
//! `src/app/0825/app_fn_0825fa00.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

extern "C" {
    fn ext_0824b548(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0825cdb4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0825f71a(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0825f954(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0825fa00(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    const G: u32 = 0x1423B3DC;
    // FFI calls and volatile flag-byte accesses at G: the
    // unsafe boundary, mirroring the C's access mix.
    unsafe {
        if a2 != 1 {
            return a0;
        }
        if a1 != 0x40 {
            return a0;
        }
        let t = ext_0825cdb4(a0, a1, a2, a3);
        if t == 0 {
            return 0;
        }
        ext_08309260(0x08339008, 0x060BB93C, 0, a3);
        let b2 = core::ptr::read_volatile(G.wrapping_add(2) as *const u8) as u32;
        if b2 != 0 {
            core::ptr::write_volatile(G.wrapping_add(2) as *mut u8, 0);
            ext_0825f71a(a2, 0x060BB93C, 0, 0);
        }
        let b3 = core::ptr::read_volatile(G.wrapping_add(3) as *const u8) as u32;
        if b3 != 0 {
            core::ptr::write_volatile(G.wrapping_add(3) as *mut u8, 0);
            ext_0825f71a(7, 0x060BB93C, 0, 0);
        }
        let b4 = core::ptr::read_volatile(G.wrapping_add(4) as *const u8) as u32;
        ext_0825f954(b4, 0x060BB93C, 0, 0);
        core::ptr::write_volatile(G.wrapping_add(4) as *mut u8, 0);
        core::ptr::write_volatile(G as *mut u8, 0);
        core::ptr::write_volatile(G.wrapping_add(1) as *mut u8, 0);
        let v = ext_0824b548(1, 0x060BB93C, 0, 0);
        if v == 0 {
            return 0;
        }
        1
    }
}

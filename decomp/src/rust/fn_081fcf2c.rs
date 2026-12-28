//! S865 stock function at 0x081fcf2c — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/081f/app_fn_081fcf2c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_081fcb74(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fcb78(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08267e20(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081fcf2c(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The argument registers are tracked explicitly
    // (r0v–r3v), as in the C: the final call's arguments
    // are whatever the entry path and the loop body last
    // left in them. FFI calls and volatile accesses are
    // the unsafe boundary.
    let mut r0v = a0;
    let mut r1v = a1;
    let mut r2v = a2;
    let mut r3v = a3;
    unsafe {
        if a0 == 0 {
            if a1 == 0 {
                r0v = ext_08267e20(0x06053C79u32.wrapping_add(0x47), 0x06053C79, 0xE4, a3);
                r1v = 0x06053C79;
                r2v = 0xE4;
            }
            let g = core::ptr::read_volatile(0x1420701C as *const u32);
            r3v = 0x1420701C;
            if g != 0 {
                let mut off: u32 = 0;
                while off != 0xE0 {
                    let w = core::ptr::read_volatile((g as *mut u8).add(off as usize) as *const u32);
                    if w != 0 {
                        let v = ext_081fcb74(r0v, r1v, r2v, w);
                        let src = g.wrapping_add(off);
                        let dst = a1.wrapping_add(off);
                        let sv = core::ptr::read_volatile(src as *const u32);
                        core::ptr::write_volatile(dst as *mut u32, sv);
                        let u = core::ptr::read_volatile((src as *mut u8).add(8) as *const u32);
                        let dd = u.wrapping_sub(v) as i32;
                        let mag: u32 = if dd < 0 { 0 } else { dd as u32 };
                        core::ptr::write_volatile((dst as *mut u8).add(8) as *mut u32, mag);
                        let v4 = core::ptr::read_volatile((src as *mut u8).add(4) as *const u32);
                        core::ptr::write_volatile((dst as *mut u8).add(4) as *mut u32, v4);
                        let v12 = core::ptr::read_volatile((src as *mut u8).add(12) as *const u32);
                        core::ptr::write_volatile((dst as *mut u8).add(12) as *mut u32, v12);
                        let w2 = core::ptr::read_volatile(src as *const u32);
                        r3v = w2;
                        r0v = ext_08309260(0x08338D68, 0x06053CC5, 2, w2);
                        r1v = 0x06053CC5;
                        r2v = 2;
                    }
                    off = off.wrapping_add(0x10);
                }
            }
            ext_081fcb78(r0v, r1v, r2v, r3v);
        }
    }
    0
}

//! S865 stock function at 0x082cd3b8 — Rust port (Task IR)
//! of the Task IJ3 readability rewrite in
//! `src/app/082c/app_fn_082cd3b8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR / adjudication-ir.json).

#![no_std]

extern "C" {
    fn ext_081fd28a(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fd344(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08267dd4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082cc2c8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d2ac4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d31c8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082cd3b8(state_ptr: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    const G: u32 = 0x14242DCC;
    // FFI calls: the chain binds each ext_ name to the
    // stock callee. The state byte at state_ptr is read,
    // dispatched on, and rewritten (1 or 2) on the paths
    // that advance it, exactly as the C does.
    unsafe {
        let st = core::ptr::read_volatile(state_ptr as *const u8) as u32;
        ext_081fd344(0, 0x0605AAEE, 1, st);
        let w = core::ptr::read_volatile(G as *const u32);
        let tgt = w.wrapping_add(0x2E8);
        let st2 = core::ptr::read_volatile(state_ptr as *const u8) as u32;
        if st2 == 1 {
            let b130 = core::ptr::read_volatile((G + 130) as *const u8) as u32;
            if b130 != 0 {
                ext_081fd344(0, 0x0605C7E9, 0, st);
                core::ptr::write_volatile((G + 86) as *mut u8, 0);
                core::ptr::write_volatile(state_ptr as *mut u8, 2);
                return 2;
            }
            let _ = core::ptr::read_volatile((w + 5) as *const u8);
            ext_082d31c8(tgt, state_ptr, 0, 0x4E);
            core::ptr::write_volatile((G + 88) as *mut u8, 0x40);
            core::ptr::write_volatile((G + 86) as *mut u8, 0);
            core::ptr::write_volatile(state_ptr as *mut u8, 2);
            return 1;
        }
        if st2 == 2 {
            let mut ret: u32;
            let mut c3 = st;
            let b130 = core::ptr::read_volatile((G + 130) as *const u8) as u32;
            if b130 == 0 {
                ret = 0;
            } else {
                let q = core::ptr::read_volatile((G + 56) as *const u32);
                if q != 0 {
                    let nib = (core::ptr::read_volatile((q + 5) as *const u8) as u32) & 0xF0;
                    c3 = nib;
                    if nib == 0x60 {
                        ext_081fd28a(0, 0x0605AAEE, 1, nib);
                    }
                }
                let p = core::ptr::read_volatile(G as *const u32);
                if ext_082cc2c8(p, 0x0605AAEE, 1, c3) == 0 {
                    ret = 2;
                } else {
                    core::ptr::write_volatile((G + 130) as *mut u8, 0);
                    ret = 0;
                }
            }
            let mut v = core::ptr::read_volatile((G + 116) as *const u32);
            if v != 0 {
                ext_08309150(v, 0x0605AAEE, 1, c3);
                core::ptr::write_volatile((G + 116) as *mut u32, 0);
                c3 = 0;
            }
            v = core::ptr::read_volatile((G + 92) as *const u32);
            if v != 0 {
                ext_08309150(v, 0x0605AAEE, 1, c3);
                core::ptr::write_volatile((G + 92) as *mut u32, 0);
                c3 = 0;
            }
            v = core::ptr::read_volatile((G + 96) as *const u32);
            if v != 0 {
                ext_08309150(v, 0x0605AAEE, 1, c3);
                core::ptr::write_volatile((G + 96) as *mut u32, 0);
            }
            core::ptr::write_volatile(0x142465CC as *mut u8, 0);
            return ret;
        }
        if st2 != 0 {
            ext_08267dd4(0x0832E881, 0x083305EC, 0x93E, st);
            return 1;
        }
        let p = core::ptr::read_volatile(G as *const u32);
        let r = ext_082d2ac4(p.wrapping_add(0x334), 0xFDBA, 1, st);
        let mut c1: u32 = 0xFDBA;
        let mut c2: u32 = 1;
        if r == 0 {
            ext_08267dd4(0x0832E881, 0x083305EC, 0x8F2, st);
            c1 = 0x083305EC;
            c2 = 0x8F2;
        }
        ext_08309150(r, c1, c2, st);
        let _ = core::ptr::read_volatile((w + 5) as *const u8);
        ext_082d31c8(tgt, state_ptr, 0, 0x4D);
        core::ptr::write_volatile(state_ptr as *mut u8, 1);
        core::ptr::write_volatile((G + 86) as *mut u8, 1);
        1
    }
}

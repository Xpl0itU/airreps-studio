//! S865 stock function at 0x082cac18 — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/082c/app_fn_082cac18.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_08267dd4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082cab84(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082cf614(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082cf654(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d261e(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d2d38(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d2e18(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082cac18(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The C's 2048-byte frame, retained for the one
    // saved byte at frame + 996 on the state-1 path,
    // stored and reloaded exactly as the C does. The
    // frame's first three stores are plain writes in
    // the C; the saved-byte store and reload are
    // volatile. FFI calls and the remaining accesses
    // are the unsafe boundary.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        core::ptr::write(bp.add(992) as *mut u32, a0);
        core::ptr::write(bp.add(996) as *mut u32, a1);
        core::ptr::write(bp.add(1000) as *mut u32, a2);
        let glob = core::ptr::read_volatile(0x14242DCC as *const u32);
        let gb = glob as *mut u8;
        let cnt = core::ptr::read_volatile(gb.add(4)) as u32;
        let v = ext_082d2d38(cnt, a0, a2, a3);
        if v == 0 {
            return 1;
        }
        let b = core::ptr::read_volatile(a0 as *const u8) as u32;
        if b == 1 {
            let addr = (core::ptr::read_volatile(0xB0010104 as *const u32) & !3)
                .wrapping_add(core::ptr::read_volatile(gb.add(176) as *const u32));
            let cnt2 = core::ptr::read_volatile(gb.add(4)) as u32;
            let w12 = core::ptr::read_volatile((a0 as *mut u8).add(12) as *const u32);
            ext_082cf614(cnt2, b, 0x0C, w12);
            let saved = core::ptr::read_volatile((a0 as *mut u8).add(1)) as u32;
            core::ptr::write_volatile(bp.add(996) as *mut u32, saved);
            let w12 = core::ptr::read_volatile((a0 as *mut u8).add(12) as *const u32);
            let node = ext_082d2e18(a0, saved, 0x0C, w12);
            let sv = core::ptr::read_volatile(bp.add(996) as *const u32);
            let w12 = core::ptr::read_volatile((a0 as *mut u8).add(12) as *const u32);
            ext_082cab84(glob, sv, node, w12);
            let mut calc = addr & !0xF0000000;
            calc &= !1;
            calc = calc.wrapping_add((core::ptr::read_volatile(gb.add(124) as *const u16) as u32) << 1);
            calc &= !0xF0000000;
            core::ptr::write_volatile(gb.add(140) as *mut u32, calc);
            core::ptr::write_volatile(a0 as *mut u8, 2);
            return 0;
        }
        if b == 2 {
            let g2 = core::ptr::read_volatile(0x14242DCC as *const u32);
            let byte1 = core::ptr::read_volatile((a0 as *mut u8).add(1)) as u32;
            let u = ext_082d261e(g2.wrapping_add(0x334), byte1 | 0xFE, 0x11, 4);
            if u == 0 {
                return 1;
            }
            core::ptr::write_volatile(0x142422A4u32.wrapping_add(122) as *mut u8, 0);
            let byte1 = core::ptr::read_volatile((a0 as *mut u8).add(1)) as u32;
            ext_08309150(u, byte1 | 0xFE, 0, 0x142422A4);
            return b;
        }
        if b == 0 {
            let u = ext_082cf654(0x0C, a0, a2, a3);
            core::ptr::write_volatile((a0 as *mut u8).add(8) as *mut u16, u as u16);
            core::ptr::write_volatile(a0 as *mut u8, 1);
            return 1;
        }
        ext_08267dd4(0x0832E881, 0x083304F9, 0x313, a3);
        0
    }
}

//! S865 stock function at 0x083652c8 — Rust port (Task IR2)
//! of the Task IJ2 readability rewrite in
//! `src/app/0836/app_fn_083652c8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

extern "C" {
    fn ext_08364e74(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_083652c8(a0: u32, fwd1: u32, _a2: u32, _a3: u32) -> u32 {
    const B: u32 = 0x04025B98;
    // Every access below is a volatile read or write
    // through the fixed state block or through pointers
    // loaded from it, plus the one ext_ call — the unsafe
    // block mirrors the C's access pattern exactly.
    unsafe {
        let mode = core::ptr::read_volatile(B.wrapping_add(340) as *const u8) as u32;
        if mode & 0x20 != 0 {
            return a0;
        }
        if mode & 0x80 != 0 {
            return a0;
        }
        let obj = core::ptr::read_volatile(B.wrapping_add(556) as *const u32);
        let x = core::ptr::read_volatile(obj.wrapping_add(184) as *const u32);
        let y = core::ptr::read_volatile(obj.wrapping_add(176) as *const u32);
        if x == y {
            return a0;
        }
        let hdrp = core::ptr::read_volatile(B.wrapping_add(736) as *const u32);
        let hp = hdrp.wrapping_add(core::ptr::read_volatile(hdrp as *const u16) as u32);
        let old16 = core::ptr::read_volatile(hp.wrapping_add(16) as *const u16) as u32;
        ext_08364e74(
            3,
            fwd1,
            x.wrapping_sub(y),
            core::ptr::read_volatile(hdrp as *const u16) as u32,
        );
        let obj_r = core::ptr::read_volatile(B.wrapping_add(556) as *const u32);
        let y2 = core::ptr::read_volatile(obj_r.wrapping_add(176) as *const u32);
        core::ptr::write_volatile(hp.wrapping_add(8) as *mut u32, y2);
        core::ptr::write_volatile(
            hp.wrapping_add(12) as *mut u32,
            y2.wrapping_add(0x40) & !0xF0000000,
        );
        let obj2 = core::ptr::read_volatile(B.wrapping_add(556) as *const u32);
        let n16 = core::ptr::read_volatile(obj2.wrapping_add(192) as *const u16) as u32;
        let b31 = core::ptr::read_volatile(hp.wrapping_add(31) as *const u8) as u32;
        core::ptr::write_volatile(hp.wrapping_add(16) as *mut u16, n16 as u16);
        core::ptr::write_volatile(hp.wrapping_add(32) as *mut u8, 7);
        let nb31 = (b31 | !7) & !1;
        let b33 = core::ptr::read_volatile(hp.wrapping_add(33) as *const u8) as u32;
        let ne = n16 != old16;
        core::ptr::write_volatile(hp.wrapping_add(31) as *mut u8, nb31 as u8);
        core::ptr::write_volatile(hp.wrapping_add(33) as *mut u8, (b33 & !7) as u8);
        if ne {
            core::ptr::write_volatile(B.wrapping_add(852) as *mut u8, 1);
        }
        let b31b = core::ptr::read_volatile(hp.wrapping_add(31) as *const u8) as u32 & !2;
        core::ptr::write_volatile(hp.wrapping_add(31) as *mut u8, b31b as u8);
        let b30 = core::ptr::read_volatile(B.wrapping_add(0x100D) as *const u8);
        core::ptr::write_volatile(hp.wrapping_add(30) as *mut u8, b30);
        core::ptr::write_volatile(hp.wrapping_add(18) as *mut u8, 0xFF);
        core::ptr::write_volatile(hp.wrapping_add(19) as *mut u8, 0xFF);
        core::ptr::write_volatile(hp.wrapping_add(20) as *mut u8, 0xFF);
        core::ptr::write_volatile(hp.wrapping_add(21) as *mut u8, 0xFF);
        core::ptr::write_volatile(hp.wrapping_add(22) as *mut u8, 0);
        core::ptr::write_volatile(hp.wrapping_add(23) as *mut u8, 0);
        core::ptr::write_volatile(hp.wrapping_add(24) as *mut u8, 0xFF);
        core::ptr::write_volatile(hp.wrapping_add(25) as *mut u8, 0xFF);
        core::ptr::write_volatile(hp.wrapping_add(26) as *mut u8, 0xFF);
        core::ptr::write_volatile(hp.wrapping_add(27) as *mut u8, 0xFF);
        core::ptr::write_volatile(hp.wrapping_add(28) as *mut u8, 0);
        core::ptr::write_volatile(hp.wrapping_add(29) as *mut u8, 0);
        let obj3 = core::ptr::read_volatile(B.wrapping_add(556) as *const u32);
        let tail = core::ptr::read_volatile(obj3.wrapping_add(176) as *const u32);
        core::ptr::write_volatile(obj3.wrapping_add(184) as *mut u32, tail);
    }
    a0
}

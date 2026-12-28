//! S865 stock function at 0x082afc58 — Rust port (Task IR2)
//! of the Task IJ3 readability rewrite in
//! `src/app/082a/app_fn_082afc58.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

extern "C" {
    fn ext_082aed98(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082aeda8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082afc14(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082b5ba8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082b7878(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082afc58(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses at the two register
    // blocks: the unsafe boundary, mirroring the C's
    // widths and order.
    unsafe {
        let g: u32 = 0x14242404;
        core::ptr::write_volatile(g.wrapping_add(122) as *mut u16, 0xE2BA);
        core::ptr::write_volatile(g.wrapping_add(124) as *mut u32, 0x00280030);
        core::ptr::write_volatile(g.wrapping_add(128) as *mut u16, 0x20);
        let mut t = ext_082afc14(a0, a1, a2, 0x20);
        t = ext_08309de0(0x14242C0C, 0x0832F9EA, 0x18, 0x20);
        core::ptr::write_volatile(g.wrapping_add(2049) as *mut u8, 3);
        t = ext_082aed98(t, 0x0832F9EA, 0x18, 3);
        t = ext_082aeda8(t, 0x0832F9EA, 0x18, 3);
        t = ext_082b5ba8(t, 0x0832F9EA, 0x18, 3);
        t = ext_082b7878(t, 0x0832F9EA, 0x18, 3);
        let m: u32 = 0xB0010000;
        core::ptr::write_volatile(0x14242C50 as *mut u32, 0x0429708C);
        core::ptr::write_volatile(m.wrapping_add(748) as *mut u32, 0x0429708C);
        let v = 0x0429708Cu32.wrapping_add(0x40);
        core::ptr::write_volatile(0x14242C4C as *mut u32, v);
        core::ptr::write_volatile(m.wrapping_add(760) as *mut u32, v);
        core::ptr::write_volatile(0x14242400 as *mut u32, 0x04249340);
        let hw = core::ptr::read_volatile(m.wrapping_add(758) as *const u16) as u32;
        core::ptr::write_volatile(m.wrapping_add(758) as *mut u16, (hw | 0x1000) as u16);
        let hw2 = core::ptr::read_volatile(m.wrapping_add(758) as *const u16) as u32;
        core::ptr::write_volatile(m.wrapping_add(758) as *mut u16, (hw2 & !0x4000) as u16);
        t
    }
}

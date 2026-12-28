//! S865 stock function at 0x083439e0 — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/0834/app_fn_083439e0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_08342dd8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08342e1c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083431e4(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_083439e0(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile accesses over the fixed
    // register block: the unsafe boundary. The C's
    // frame cell is an address-taken local, modelled
    // the same way; the argument register r3 is
    // tracked explicitly (r3v), as in the C.
    unsafe {
        let b: u32 = 0xA2020000;
        let bb = b as *mut u8;
        let mut cell: u32 = 0;
        let cell_addr = &mut cell as *mut u32 as u32;
        ext_08342dd8(cell_addr, a1, a2, a3);
        let mut w = core::ptr::read_volatile(bb.add(1028) as *const u32);
        w = w & !0x10000;
        core::ptr::write_volatile(bb.add(1028) as *mut u32, w);
        w = core::ptr::read_volatile(bb.add(1028) as *const u32) | 0x01000000;
        core::ptr::write_volatile(bb.add(1028) as *mut u32, w);
        w = core::ptr::read_volatile(bb.add(1028) as *const u32);
        w = w & !0x01000000;
        core::ptr::write_volatile(bb.add(1028) as *mut u32, w);
        core::ptr::write_volatile(
            bb.add(548) as *mut u32,
            a1.wrapping_add(a0 << 8),
        );
        w = core::ptr::read_volatile(bb.add(1024) as *const u32);
        w = (w & !0x1FFFFF) | (a2 & 0x1FFFFF);
        core::ptr::write_volatile(bb.add(1024) as *mut u32, w);
        w = core::ptr::read_volatile(bb.add(1028) as *const u32) | 0x10000;
        core::ptr::write_volatile(bb.add(1028) as *mut u32, w);
        let r3v = w;
        ext_08342e1c(cell, a1, a2, r3v);
        let arg = if a0 == 1 {
            0x64
        } else if a0.wrapping_sub(4) <= 2 {
            0x64
        } else {
            5
        };
        ext_083431e4(arg, a1, a2, r3v);
        while (core::ptr::read_volatile(bb.add(1028) as *const u32) & 0x80) != 0 {}
        core::ptr::read_volatile(bb.add(1036) as *const u32)
    }
}

//! S865 stock function at 0x0825c210 — Rust port (Task IR)
//! of the Task IJ readability rewrite in
//! `src/app/0825/app_fn_0825c210.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR / adjudication-ir.json).

#![no_std]

extern "C" {
    fn ext_081e6474(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08259ef4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0825bdb8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0825c01c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309090(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083096b0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn build_and_send_two_messages__0825c210(handle: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls: the chain binds each ext_ name to the
    // stock callee. Buffer/pointer accesses mirror the
    // C's volatile/plain mix; the halfword store at p4+7
    // is unaligned in the original and uses
    // write_unaligned here (same memory effect).
    let v = unsafe { ext_0825bdb8(handle, a1, a2, a3) };
    if v == 0 {
        return unsafe { ext_08309260(0x08339008, 0x060B7F7A, v, a3) };
    }
    let mut fbuf = core::mem::MaybeUninit::<[u32; 4]>::uninit();
    let bp = fbuf.as_mut_ptr() as *mut u8;
    unsafe {
        let mut zp = bp;
        while zp < bp.add(16) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let fbufaddr = bp as u32;
        core::ptr::write(bp as *mut u32, 0x00040004);
        core::ptr::write(bp.add(4) as *mut u32, 0);
        ext_081e6474(0xF203, fbufaddr.wrapping_add(4), v, 0x00040004);
        let h6 = core::ptr::read(bp.add(4) as *const u16) as u32;
        let s16v = (h6.wrapping_add(0xDE)) & 0xFFFF;
        let x8 = (h6.wrapping_add(0xF0)) & 0xFFFF;
        let mut p4 = ext_083096b0(x8, fbufaddr.wrapping_add(4), v,
                                  h6.wrapping_add(0xF0));
        let x11 = (h6.wrapping_add(0xE5)) & 0xFFFF;
        if p4 == 0 {
            return p4;
        }
        ext_082665c0(p4, 0, x8, h6.wrapping_add(0xF0));
        ext_08309de0(p4, fbufaddr, 4, h6.wrapping_add(0xF0));
        core::ptr::write_unaligned((p4 + 7) as *mut u16,
                                   (h6.wrapping_add(0xE7)) as u16);
        core::ptr::write_volatile((p4 + 9) as *mut u8, 8);
        core::ptr::write_volatile((p4 + 4) as *mut u8, 0x1D);
        core::ptr::write_volatile((p4 + 5) as *mut u8, 0);
        core::ptr::write_volatile((p4 + 6) as *mut u8, 2);
        core::ptr::write_volatile((p4 + 10) as *mut u8, 0);
        ext_0825c01c(1, p4.wrapping_add(0xB), x11, h6.wrapping_add(0xF0));
        let x11b = (h6.wrapping_add(0xE9)) & 0xFFFF;
        ext_08259ef4(handle, p4, x8, h6.wrapping_add(0xF0));
        ext_08309090(p4, p4, x8, h6.wrapping_add(0xF0));
        p4 = ext_083096b0(x11b, p4, x8, h6.wrapping_add(0xF0));
        if p4 == 0 {
            return p4;
        }
        ext_082665c0(p4, 0, x11b, h6.wrapping_add(0xF0));
        ext_08309de0(p4, fbufaddr, 4, h6.wrapping_add(0xF0));
        let h6b = h6.wrapping_add(0xE0);
        core::ptr::write_volatile((p4 + 9) as *mut u8, 4);
        core::ptr::write_volatile((p4 + 4) as *mut u8, 0x1D);
        core::ptr::write_volatile((p4 + 5) as *mut u8, 0);
        core::ptr::write_volatile((p4 + 6) as *mut u8, 2);
        core::ptr::write_unaligned((p4 + 7) as *mut u16, h6b as u16);
        core::ptr::write_volatile((p4 + 10) as *mut u8, 0);
        ext_0825c01c(0, p4.wrapping_add(0xB), s16v, 4);
        ext_08259ef4(handle, p4, x11b, 4);
        ext_08309090(p4, p4, x11b, 4)
    }
}

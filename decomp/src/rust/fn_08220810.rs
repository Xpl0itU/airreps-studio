//! S865 stock function at 0x08220810 — Rust port (Task IR2)
//! of the Task IJ readability rewrite in
//! `src/app/0822/app_fn_08220810.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

extern "C" {
    fn ext_0820c1e6(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0821eb68(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0821ec18(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0821ec48(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082207cc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309830(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309e90(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08220810(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile accesses: the unsafe boundary,
    // mirroring the C's access mix (the buf stores are
    // plain in the C and plain here; its zeroing is
    // volatile in both).
    unsafe {
        ext_0821ec18(a0, a1, a2, a3);
        ext_08309260(0x08338C88, 0x06083EAE, 0, a3);
        let saved = ext_08309830(0x3E8, 0x06083EAE, 0, a3);
        if saved == 0 {
            let v = ext_08309260(0x08338C88, 0x06083EEC, 0, a3);
            return ext_0821ec48(v, 0x06083EEC, 0, a3);
        }
        let mut buf = core::mem::MaybeUninit::<[u32; 10]>::uninit();
        let bp = buf.as_mut_ptr() as *mut u8;
        let mut zp = bp;
        while zp < bp.add(40) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let bufaddr = bp as u32;
        let mut base: u32 = 0x142347A0;
        let mut i: u32 = 0;
        let mut x3: u32 = a3;
        loop {
            if i == 4 {
                ext_082665c0(0x1423479C, 0, i, x3);
                core::ptr::write(bp.add(28) as *mut u32, 0);
                core::ptr::write(bp.add(36) as *mut u32, 0);
                core::ptr::write(bp.add(28) as *mut u16, 0x101);
                core::ptr::write(bp.add(32) as *mut u32, 0x1864);
                let v = ext_0821eb68(0xE, bufaddr.wrapping_add(28), 0x1423479C, i);
                let v = ext_08309e90(saved, bufaddr.wrapping_add(28), 0x1423479C, i);
                return ext_0821ec48(v, bufaddr.wrapping_add(28), 0x1423479C, i);
            }
            core::ptr::write_volatile(base.wrapping_add(6) as *mut u8, i as u8);
            let v = ext_082207cc(base, saved, 0x3E8, x3);
            if v != 0 {
                ext_08309260(0x08338C88, 0x06083F35, 1, i);
            } else {
                ext_0820c1e6(base, saved, 6, x3);
            }
            for k in 0..6u32 {
                let byte =
                    core::ptr::read_volatile(base.wrapping_add(5 - k) as *const u8) as u32;
                core::ptr::write(bp.add(((5 - k) * 4) as usize) as *mut u32, byte);
            }
            base = base.wrapping_add(12);
            ext_08309260(0x08338C88, 0x06083F35 + 0x5D, 7, i);
            x3 = i;
            i = i.wrapping_add(1);
        }
    }
}

//! S865 stock function at 0x081e05d8 — Rust port (Task IR)
//! of the Task IJ3 readability rewrite in
//! `src/app/081e/app_fn_081e05d8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR / adjudication-ir.json).

#![no_std]

extern "C" {
    fn ext_081df5e0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081df604(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081df6e0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081e18ac(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081e05d8(default_ret: u32, obj: u32, a2: u32, _a3: u32) -> u32 {
    // The C's _frame[2048] stack area ([u32; 512] here,
    // 4-aligned by construction), first 1024 bytes zeroed
    // with the C's volatile loop; every access below is a
    // raw-pointer access into it or through obj/G, exactly
    // as the C does. FFI calls: the chain binds each ext_
    // name to the stock callee.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let fp = frame.as_mut_ptr() as *mut u8;
    unsafe {
        let mut p = fp;
        while p < fp.add(1024) {
            core::ptr::write_volatile(p, 0);
            p = p.add(1);
        }
        core::ptr::write_volatile(fp.add(992) as *mut u32, a2);
        if obj == 0 {
            return default_ret;
        }
        if a2 == 0 {
            return default_ret;
        }
        if core::ptr::read_volatile((obj + 4) as *const u32) != 0 {
            return default_ret;
        }
        if (core::ptr::read_volatile((obj + 260) as *const u32) & 0x300) == 0 {
            return default_ret;
        }
        const G: u32 = 0x1420A904;
        core::ptr::write_volatile(fp.add(984) as *mut u32, 4);
        core::ptr::write_volatile(fp.add(988) as *mut u32, 0x16);
        let w272 = core::ptr::read_volatile((G + 272) as *const u32);
        let mut c1: u32 = 0x16;
        let mut c2: u32 = a2;
        let mut c3: u32 = w272;
        if (w272 & 2) == 0 {
            ext_081df6e0(1, 0x11, a2, w272);
            ext_08309260(0x08339318, 0x06012F1A, 1, 0x11);
            c1 = 0x06012F1A;
            c2 = 1;
            c3 = 0x11;
        }
        let w336 = core::ptr::read_volatile((G + 336) as *const u32);
        c3 = w336;
        if (w336 & 2) == 0 {
            let t = ext_081df5e0(0x15, c1, w336 << 30, w336);
            if t == 0 {
                ext_08309260(0x08339318, 0x06012F55, t, w336);
                ext_081e18ac(3, 1, t, w336);
            }
            ext_081df604(1, 0x15, a2, w336);
            c1 = 0x15;
            c2 = a2;
            c3 = w336;
        }
        let mut ret = default_ret;
        let e0 = core::ptr::read_volatile(fp.add(984) as *const u32);
        if e0 != 0x16 {
            let t = ext_081df5e0(e0, c1, c2, c3);
            ret = t;
            if t != 0 {
                let w2 = core::ptr::read_volatile(
                    (G.wrapping_add(e0 << 4)) as *const u32);
                if (w2 & 2) == 0 {
                    ext_081df6e0(1, e0, a2, w2);
                    ret = ext_08309260(0x08339318, 0x06012F8A, 1, e0);
                }
            }
        }
        let w32 = core::ptr::read_volatile((G + 32) as *const u32);
        let w0 = core::ptr::read_volatile(G as *const u32);
        let m = (w32 | w0) & 2;
        if m != 0 {
            return ret;
        }
        ext_081df604(1, 2, a2, w0);
        ext_081df604(1, m, a2, w0);
        ext_08309260(0x08339318, 0x06012FCD, m, w0)
    }
}

//! S865 stock function at 0x082006a4 — Rust port (Task IR3)
//! of the Task IJ readability rewrite in
//! `src/app/0820/app_fn_082006a4.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_081febf4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fec5c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fecdc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081ff084(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081ff3a4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081ff6d4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081ff7fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081ff8a0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082011d4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820c1e6(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820c214(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0821e998(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0821f4a4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0821f954(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08221b84(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08252344(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08277440(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082777dc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082778e0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082840a4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082006a4(a0: u32, a1: u32, _a2: u32, a3: u32) -> u32 {
    // The C's 56-byte stack block, 4-aligned here by
    // construction ([u32; 14]); only raw-pointer accesses
    // below touch it, exactly as the C does. Several calls
    // receive whatever the preceding blocks left in the
    // argument registers; those values are tracked
    // explicitly (x3j at the central join, x3t in the
    // tail), as the C rewrite tracks them.
    let mut fbuf = core::mem::MaybeUninit::<[u32; 14]>::uninit();
    let bp = fbuf.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses: the unsafe boundary.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(56) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let fbufaddr = bp as u32;
        ext_082665c0(fbufaddr.wrapping_add(24), 0, 0x14, a3);
        let b18 = core::ptr::read_volatile(a0.wrapping_add(18) as *const u8) as u32;
        core::ptr::write(bp.add(42), b18 as u8);
        let w32 = core::ptr::read_volatile(a0.wrapping_add(32) as *const u32);
        core::ptr::write(bp.add(44) as *mut u32, w32);
        core::ptr::write(bp.add(48) as *mut u32, w32);
        ext_081fec5c(0, a0, 0x14, w32);
        let b18v = core::ptr::read_volatile(a0.wrapping_add(18) as *const u8) as u32;
        if b18v & 0xFD == 0 {
            core::ptr::write_volatile(
                a0.wrapping_add(44) as *mut u32,
                b18v & 0xFD,
            );
            let b36 = core::ptr::read_volatile(a0.wrapping_add(36) as *const u8);
            core::ptr::write_volatile(
                a0.wrapping_add(36) as *mut u8,
                b36 | 2u8,
            );
        }
        let h = core::ptr::read_volatile(a1.wrapping_add(4) as *const u16) as u32;
        let w8 = core::ptr::read_volatile(a1.wrapping_add(8) as *const u32);
        let mut x3j: u32;
        let mut last: u32;
        if h > 0x8000 {
            ext_0821f4a4(w8, 1, 0x14, h);
            core::ptr::write_volatile(a0.wrapping_add(18) as *mut u8, 5u8);
            ext_08309260(0x08338C50, 0x06060A1F, 0, 5);
            last = ext_081ff8a0(0, 0x06060A1F, 0, 5);
            x3j = 5;
        } else {
            let v = ext_081fecdc(w8, a0, 0x14, h);
            if v == 0 {
                core::ptr::write_volatile(a0.wrapping_add(18) as *mut u8, 4u8);
                last = ext_081ff084(0xFF, 0xFF, 0x14, 4);
                x3j = 4;
            } else {
                core::ptr::write_volatile(a0.wrapping_add(18) as *mut u8, 5u8);
                let v2 = ext_08221b84(v, a0, 0x14, 5);
                if v2 == 0x40 {
                    last = ext_081ff084(0xFF, 0xFF, 0x14, 5);
                    x3j = 5;
                } else {
                    let saved6 = ext_0821e998(v2, a0, 0x14, 5);
                    ext_081ff8a0(0, a0, 0x14, 5);
                    ext_08309260(0x08338C50, 0x06060A7F, 0, 5);
                    core::ptr::write_volatile(0x14231F44 as *mut u8, 0u8);
                    let w8b = core::ptr::read_volatile(a1.wrapping_add(8) as *const u32);
                    let v4 = ext_0820c214(saved6, w8b, 6, 0x14231F44);
                    if v4 == 0 {
                        last = v4;
                    } else {
                        let v5 = ext_081ff3a4(saved6, w8b, 6, 0x14231F44);
                        if v5 <= 3 {
                            last = v5;
                        } else {
                            last = ext_081ff6d4(0, w8b, 6, 0x14231F44);
                        }
                    }
                    x3j = 0x14231F44;
                }
            }
        }
        // Central join (the render's L08200706).
        last = ext_0820c1e6(
            fbufaddr.wrapping_add(24),
            core::ptr::read_volatile(a1.wrapping_add(8) as *const u32),
            6,
            x3j,
        );
        let mut x2t: u32 = 6;
        let mut x3t: u32 = x3j;
        let b18c = core::ptr::read_volatile(a0.wrapping_add(18) as *const u8) as u32;
        core::ptr::write(bp.add(43), b18c as u8);
        let w48 = core::ptr::read_volatile(a0.wrapping_add(48) as *const u32);
        let mut w24 = w48;
        let mut joined = false;
        if w48 != 0 {
            w24 = core::ptr::read_volatile(a0.wrapping_add(24) as *const u32);
            joined = w24 != 0;
        }
        let _ = w24;
        if !joined {
            ext_08252344(0xF8210002, fbufaddr.wrapping_add(24), 0x14, 0);
            last = ext_081ff7fc(0xF8210002, fbufaddr.wrapping_add(24), 0x14, 0);
            x2t = 0x14;
            x3t = 0;
        }
        if b18v > 3 {
            return last;
        }
        let w0 = core::ptr::read_volatile(a1 as *const u32);
        core::ptr::write_volatile(a0.wrapping_add(8) as *mut u32, w0);
        let v = ext_08277440(w0, a0.wrapping_add(0x13), x2t, x3t);
        if v == 0x10000004 {
            return v;
        }
        let p6 = a0.wrapping_add(0x0C);
        ext_0820c1e6(
            p6,
            core::ptr::read_volatile(a1.wrapping_add(8) as *const u32),
            6,
            x3t,
        );
        ext_081febf4(1, a0, 2, x3t);
        let g1 = core::ptr::read_volatile(0x14231F50 as *const u32);
        let bb = core::ptr::read_volatile(g1.wrapping_add(2) as *const u8);
        core::ptr::write_volatile(g1.wrapping_add(2) as *mut u8, bb.wrapping_add(1));
        let g2 = core::ptr::read_volatile(0x14231F50 as *const u32);
        let b2v = core::ptr::read_volatile(g2.wrapping_add(2) as *const u8) as u32;
        let b0v = core::ptr::read_volatile(g2 as *const u8) as u32;
        core::ptr::write(bp as *mut u32, b0v);
        ext_08309260(0x08338C50, 0x06060ACB, 2, b2v);
        let vd = ext_081fecdc(p6, 0x06060ACB, 2, b2v);
        if vd != 0 {
            let b36 = core::ptr::read_volatile(a0.wrapping_add(36) as *const u8);
            core::ptr::write_volatile(
                a0.wrapping_add(36) as *mut u8,
                b36 | 2u8,
            );
        } else {
            ext_082777dc(0x400, 0x12, 2, b2v);
            ext_082778e0(
                core::ptr::read_volatile(a0.wrapping_add(8) as *const u32),
                0x1F40,
                2,
                b2v,
            );
            let w12 = core::ptr::read_volatile(a0.wrapping_add(12) as *const u32);
            ext_08309260(0x08338C50, 0x06060B13, 1, w12);
            let v9 = ext_0821f954(p6, fbufaddr.wrapping_add(12), 1, w12);
            if v9 != 0 {
                core::ptr::write(bp.add(24) as *mut u16, 7u16);
                core::ptr::write(bp.add(20) as *mut u32, p6);
                core::ptr::write(bp.add(28) as *mut u32, 0x0830FB12);
                core::ptr::write(bp.add(32) as *mut u32, p6);
                ext_082840a4(
                    fbufaddr.wrapping_add(20),
                    fbufaddr.wrapping_add(12),
                    1,
                    0x0830FB12,
                );
            }
        }
        ext_082011d4(0x88040001, 10, 0x08200391, 0)
    }
}

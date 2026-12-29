//! S865 stock function at 0x0822d1fc — Rust port (Task IR3)
//! of the Task IJ4 readability rewrite in
//! `src/app/0822/app_fn_0822d1fc.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_081cb184(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0822adc0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0822adda(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0822b1f4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0822d1e8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083062e0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08306434(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08306458(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083064d4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08306788(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08308fc0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0822d1fc(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The C's 2048-byte frame, 4-aligned here by
    // construction ([u32; 512]); the record at frame + 944
    // is built and passed to callees on the mode-2 and
    // mode-3 paths, exactly as in the C.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses: the unsafe
    // boundary. The C's goto tail is the shared statement
    // sequence after the dispatch; each path leaves its
    // third argument in tail_r3, tracked explicitly as
    // the C rewrite tracks it.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let frame_addr = bp as u32;
        let obj = ext_0822adc0(0x00000408, a1, a2, a3);
        core::ptr::write_volatile(obj.wrapping_add(1028) as *mut u32, 0);
        let f10 = frame_addr.wrapping_add(944).wrapping_add(0x10);
        let f24 = frame_addr.wrapping_add(944).wrapping_add(0x24);
        ext_082665c0(f10, 0, 0x14, a3);
        ext_082665c0(f24, 0, 0x14, a3);
        let mode = core::ptr::read_volatile(a0.wrapping_add(16) as *const u8) as u32;
        let tail_r3: u32;
        if mode == 3 {
            let s = ext_081cb184(0x08311FD6, 0, 0x14, mode);
            ext_08306458(obj, 0x08311FD6, s.wrapping_add(1), mode);
            let t = ext_081cb184(obj, 0x08311FD6, s.wrapping_add(1), mode);
            core::ptr::write_volatile(obj.wrapping_add(1024) as *mut u16, t as u16);
            core::ptr::write_volatile(obj.wrapping_add(1028) as *mut u32, 0x40);
            ext_0822b1f4(obj, 0x08311FD6, s.wrapping_add(1), mode);
            let u = ext_083062e0(obj, 0x00000400, 0x08312824, 0x0F);
            core::ptr::write_volatile(bp.add(956) as *mut u32, u);
            ext_0822d1e8(
                frame_addr.wrapping_add(944).wrapping_add(0x0C),
                obj,
                0x08312824,
                0x0F,
            );
            tail_r3 = 0x0F;
        } else if mode == 2 {
            let s = ext_081cb184(0x083123EF, 0, 0x14, mode);
            ext_08306458(obj, 0x083123EF, s.wrapping_add(1), mode);
            let t = ext_081cb184(obj, 0x083123EF, s.wrapping_add(1), mode);
            core::ptr::write_volatile(obj.wrapping_add(1028) as *mut u32, 0x40);
            core::ptr::write_volatile(obj.wrapping_add(1024) as *mut u16, t as u16);
            ext_0822b1f4(obj, 0x083123EF, s.wrapping_add(1), mode);
            let a0w = core::ptr::read_volatile(a0 as *const u32);
            let u = ext_083064d4(a0w, 0x0830FEC3, s.wrapping_add(1), mode);
            let s2 = ext_081cb184(0x08312868, 0x0830FEC3, s.wrapping_add(1), mode);
            let v = ext_08306434(u, 0x08312868, s2, mode);
            if v != 0 {
                let s3 = ext_081cb184(0x083127D3, 0x08312868, s2, mode);
                ext_08306458(obj, 0x083127D3, s3.wrapping_add(1), mode);
                let t3 = ext_081cb184(obj, 0x083127D3, s3.wrapping_add(1), mode);
                core::ptr::write_volatile(obj.wrapping_add(1024) as *mut u16, t3 as u16);
                core::ptr::write_volatile(obj.wrapping_add(1028) as *mut u32, 0x80);
                ext_0822b1f4(obj, 0x083127D3, s3.wrapping_add(1), 0x80);
                tail_r3 = 0x80;
            } else {
                let p1 = ext_083064d4(v, 0x083153CD, s2, mode);
                let p2 = ext_083064d4(v, 0x083153CD, s2, mode);
                let p3 = ext_083064d4(v, 0x083153CD, s2, mode);
                let q = ext_081cb184(p2, 0x083153CD, s2, mode);
                if q > 0x13 {
                    // The C's first goto tail.
                    tail_r3 = mode;
                } else {
                    let q2 = ext_081cb184(p3, 0x083153CD, s2, mode);
                    if q2 > 0x13 {
                        // The C's second goto tail.
                        tail_r3 = mode;
                    } else {
                        let s3 = ext_081cb184(p2, 0x083153CD, s2, mode);
                        ext_08306458(f10, p2, s3.wrapping_add(1), mode);
                        let s4 = ext_081cb184(p3, 0x083153CD, s2, mode);
                        ext_08306458(f24, p3, s4.wrapping_add(1), mode);
                        let w1 = ext_08306788(f10, v, 0x10, mode);
                        let w2 = ext_08306788(f24, v, 0x10, mode);
                        let bb = (core::ptr::read_volatile(p1 as *const u8) as u32) & 0xDF;
                        let mid_r2: u32;
                        if bb == 0x57 {
                            core::ptr::write_volatile(w1 as *mut u32, w2);
                            ext_08308fc0(1, v, 0x10, bb);
                            core::ptr::write_volatile(bp.add(944) as *mut u32, w2);
                            let w1w = core::ptr::read_volatile(w1 as *const u32);
                            core::ptr::write_volatile(bp.add(948) as *mut u32, w1w);
                            ext_083062e0(obj, 0x00000400, 0x08312876, w1);
                            mid_r2 = 0x08312876;
                        } else {
                            let w1w = core::ptr::read_volatile(w1 as *const u32);
                            core::ptr::write_volatile(bp.add(944) as *mut u32, w1w);
                            ext_083062e0(obj, 0x00000400, 0x083128AC, w1);
                            mid_r2 = 0x083128AC;
                        }
                        let tm = ext_081cb184(obj, 0x00000400, mid_r2, w1);
                        core::ptr::write_volatile(
                            obj.wrapping_add(1024) as *mut u16,
                            tm as u16,
                        );
                        core::ptr::write_volatile(obj.wrapping_add(1028) as *mut u32, 0x10);
                        ext_0822b1f4(obj, 0x00000400, mid_r2, 0x10);
                        tail_r3 = 0x10;
                    }
                }
            }
        } else {
            let s = ext_081cb184(0x083127D3, 0, 0x14, mode);
            ext_08306458(obj, 0x083127D3, s.wrapping_add(1), mode);
            let t = ext_081cb184(obj, 0x083127D3, s.wrapping_add(1), mode);
            core::ptr::write_volatile(obj.wrapping_add(1024) as *mut u16, t as u16);
            core::ptr::write_volatile(obj.wrapping_add(1028) as *mut u32, 0x80);
            ext_0822b1f4(obj, 0x083127D3, s.wrapping_add(1), 0x80);
            tail_r3 = 0x80;
        }
        // tail:
        ext_083062e0(obj, 0x00000400, 0x083127E9, tail_r3);
        let tt = ext_081cb184(obj, 0x00000400, 0x083127E9, tail_r3);
        core::ptr::write_volatile(obj.wrapping_add(1024) as *mut u16, tt as u16);
        core::ptr::write_volatile(obj.wrapping_add(1028) as *mut u32, 0x10);
        ext_0822b1f4(obj, 0x00000400, 0x083127E9, 0x10);
        ext_0822adda(obj, 0x00000400, 0x083127E9, 0x10);
        0
    }
}

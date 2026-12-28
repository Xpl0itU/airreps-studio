//! S865 stock function at 0x0823ed18 — Rust port (Task IR2)
//! of the Task IJ4 readability rewrite in
//! `src/app/0823/app_fn_0823ed18.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

extern "C" {
    fn ext_081d0f8c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081e479c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0823dd64(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0823dff0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0823ebe4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0823ecc4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309850(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0823ed18(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The C's 2048-byte frame; the record at frame + 968
    // is passed to callees.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses: the unsafe boundary,
    // mirroring the C's access mix. The halfword read at
    // 0x1423A026 + 13 is unaligned in the C and uses the
    // unaligned helper, as in the Task IR ports.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let frame_addr = bp as u32;
        ext_081e479c(0x0609FA16, a1, a2, a3);
        let rec = frame_addr.wrapping_add(968).wrapping_add(0x0C);
        ext_082665c0(rec, 0, 0x14, a3);
        let g = core::ptr::read_volatile(0x14239FE8 as *const u32);
        let mut res5: u32 = 0;
        let mut v1: u32;
        let mut v2: u32;
        let mut v3: u32;
        let mut main_path = false;
        let mut w4: u32 = 0;
        if g != 0 {
            core::ptr::write_volatile(bp.add(968) as *mut u32, 0);
            let c = ext_08309850(g, 0x03, 0, 0);
            if c == 1 {
                main_path = true;
                core::ptr::write_volatile(0x0428FD28 as *mut u8, c as u8);
                core::ptr::write_volatile(bp.add(985), 0);
                w4 = core::ptr::read_volatile((0x142077A4 + 4) as *const u32);
                core::ptr::write_volatile(bp.add(981), w4 as u8);
                ext_0823dff0(rec, 0x03, 0, w4);
                let e = ext_0823dd64(
                    core::ptr::read_volatile(0x14239FE8 as *const u32),
                    0,
                    0,
                    w4,
                );
                res5 = ext_0823ebe4(e, 0, 0, w4);
                v1 = 0;
                v2 = 0;
                v3 = w4;
            } else {
                v1 = 0x03;
                v2 = 0;
                v3 = 0;
            }
        } else {
            v1 = 0;
            v2 = 0x14;
            v3 = a3;
        }
        if !main_path {
            ext_081e479c(0x0609FA29, v1, v2, v3);
            res5 = !0x02;
        }
        if a0 != 0 {
            let h = ext_0823ecc4(
                core::ptr::read_unaligned((0x1423A026 + 13) as *const u16) as u32,
                v1,
                v2,
                0x1423A026,
            );
            ext_081e479c(0x0609FA4D, h, v2, 0x1423A026);
            ext_081d0f8c(if h != 0 { 1 } else { 0 }, h, v2, 0x1423A026);
        } else {
            ext_081d0f8c(0x05, v1, v2, v3);
        }
        ext_08309260(0x08338F0C, 0x0609FA78, 0x01, res5)
    }
}

//! S865 stock function at 0x0833a06c — Rust port (Task IR2)
//! of the Task IJ3 readability rewrite in
//! `src/app/0833/app_fn_0833a06c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

extern "C" {
    fn ext_0833fcf0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0833fd30(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0833fd60(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0833ffb0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08340010(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0833a06c(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The C's 2048-byte frame; the entry saves of a0/a1 at
    // frame + 1008/+1012 are plain in the C (callees
    // receive those addresses) and plain here.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    const R: u32 = 0xA0070000;
    // FFI calls and volatile register accesses at R: the
    // unsafe boundary, mirroring the C's access mix.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let frame_addr = bp as u32;
        core::ptr::write(bp.add(1008) as *mut u32, a0);
        core::ptr::write(bp.add(1012) as *mut u32, a1);
        let mut t = ext_0833ffb0(0x12, a1, a2, a3);
        let w = core::ptr::read_volatile(R as *const u32);
        let w2 = core::ptr::read_volatile(R as *const u32);
        let mut c2 = w2 << 0x11;
        if w2 & 0x4000 != 0 {
            let mut v = core::ptr::read_volatile(R as *const u32);
            core::ptr::write_volatile(R as *mut u32, v | 0x8000);
            v = core::ptr::read_volatile(R as *const u32);
            core::ptr::write_volatile(R as *mut u32, v & !0x8000);
            c2 = v & !0x8000;
        }
        if w & 0x700000 != 0 {
            ext_0833fd30(frame_addr.wrapping_add(1012), w, c2, R);
            let mut n: u32 = 0xB;
            loop {
                n = n.wrapping_sub(1);
                if n == 0 {
                    break;
                }
                let v = core::ptr::read_volatile(R as *const u32);
                core::ptr::write_volatile(R as *mut u32, v | 0xE0000);
            }
            let mut m: u32 = 0xB;
            loop {
                m = m.wrapping_sub(1);
                if m == 0 {
                    break;
                }
                let v = core::ptr::read_volatile(R as *const u32);
                core::ptr::write_volatile(R as *mut u32, v & !0xE0000);
            }
            t = ext_08340010(
                core::ptr::read(bp.add(1012) as *const u32),
                w,
                0,
                R,
            );
            let flag = core::ptr::read_volatile(0x04249350 as *const u8) as u32;
            if flag == 0 {
                core::ptr::write_volatile(0x04249350 as *mut u8, 1);
                core::ptr::write_volatile(0x0402452C as *mut u32, 0);
                core::ptr::write_volatile(0x04024530 as *mut u32, 0);
                t = ext_0833fd60(1, 0x0402452C, flag, 0x04024530);
            }
        }
        {
            let mut v = core::ptr::read_volatile(R as *const u32);
            core::ptr::write_volatile(R as *mut u32, v | 0x100);
            v = core::ptr::read_volatile(R as *const u32);
            core::ptr::write_volatile(R as *mut u32, v & !0x100);
            c2 = v & !0x100;
        }
        t = ext_0833fcf0(0x12, w, c2, R);
        let f1 = core::ptr::read_volatile(0x04249350 as *const u8) as u32;
        if f1 != 0 {
            let f2 = core::ptr::read_volatile(0x142096B5 as *const u8) as u32;
            if f2 != 0 {
                t = ext_0833fd60(1, frame_addr.wrapping_add(1008), c2, f2);
            }
        }
        t
    }
}
